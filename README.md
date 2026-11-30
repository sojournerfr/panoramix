# panoramix

A multithreaded simulation in C of a Gaulish village at war: villagers drink magic potion from a shared pot before each fight, and the druid refills the pot when it runs dry.

Behind the story, it is a classic concurrency exercise: several threads share one limited resource and must coordinate with POSIX threads, semaphores and a mutex, without deadlock or lost wake-ups.

## Quick start

```bash
make CC=gcc
./panoramix 3 5 3 1
```

That starts 3 villagers, a pot of 5 servings, 3 fights per villager and 1 refill available to the druid.

## How it works, in short

- Each **villager** is a thread. To fight, it must first take one serving from the pot. After its last fight it goes to sleep.
- The **druid** is one more thread. It sleeps until a villager finds the pot empty and wakes it, then refills the pot, a limited number of times.
- The **pot** is a counting semaphore: one unit per serving. Taking a serving blocks when the pot is empty.
- A **mutex** protects the moment a villager looks into the pot and decides whether to call the druid, so that only one villager calls at a time.

The simulation ends when every villager has finished its fights. If the potion runs out first, see the known limitation in [Usage](docs/USAGE.md#known-limitation).

More detail in [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

## Documentation

- [Installation](docs/INSTALLATION.md): requirements, build and clean-up
- [Usage](docs/USAGE.md): arguments, example output, exit codes
- [Architecture](docs/ARCHITECTURE.md): threads, shared state and synchronisation

## Project layout

```
include/        structures, constants and prototypes
src/parsing/    command-line arguments
src/battle/     shared state, thread creation and clean-up
src/villager/   villager thread
src/druid/      druid thread
```

## Author

David Caron, as part of the Epitech concurrent programming module.
