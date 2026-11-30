# Architecture

## Threads

`start_battle` creates one druid thread and `nb_villagers` villager threads, waits for all of them with `pthread_join`, then releases the shared state.

## Shared state

Everything the threads share lives in one `battle_t` structure:

| Field | Type | Role |
|---|---|---|
| `sem_potions` | semaphore | Servings left in the pot. Starts at `pot_size`. |
| `sem_druid` | semaphore | Wake-up signal for the druid. Starts at 0, so the druid sleeps. |
| `mutex_pot` | mutex | Protects looking into the pot and the counters below. |
| `druid_call` | flag | A villager has already called the druid. |
| `nb_refills_done` | counter | Refills made so far. |
| `nb_villagers_out` | counter | Villagers that have stopped fighting. |

## A villager's loop

1. Lock the mutex and read how many servings are left.
2. If the pot is empty and no refill remains, stop fighting.
3. If the pot is empty and nobody has called the druid yet, set `druid_call`, unlock, and wake the druid through `sem_druid`.
4. Take a serving with `sem_wait(sem_potions)`. This blocks until a serving is available.
5. Fight, and start again until `nb_fights` is reached.

## The druid's loop

1. Sleep on `sem_wait(sem_druid)`.
2. Once woken, lock the mutex.
3. If the pot is empty and refills remain, add `pot_size` servings with `sem_post` and count the refill.
4. Clear `druid_call`, unlock, and go back to sleep.

The druid stops when it has used all its refills or when every villager is done.

## Why this is safe

- **No two villagers call the druid for the same empty pot**: the check and the `druid_call` flag are under the same mutex.
- **No lost wake-up**: the call is a semaphore post, so it is remembered even if the druid is not yet waiting.
- **No villager fights without potion**: taking a serving is a blocking `sem_wait`.
- **The druid always gets to leave**: a villager that finishes posts `sem_druid` one last time, so the druid can notice that everyone is done and exit.

One case is not covered: if the potion runs out before all fights are done, a villager already blocked in `sem_wait(sem_potions)` is never woken. See the known limitation in [Usage](USAGE.md#known-limitation).
