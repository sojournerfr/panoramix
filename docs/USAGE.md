# Usage

```bash
./panoramix <nb_villagers> <pot_size> <nb_fights> <nb_refills>
```

| Argument | Meaning |
|---|---|
| `nb_villagers` | Number of villagers going into battle |
| `pot_size` | Servings in the pot when it is full |
| `nb_fights` | Fights each villager takes part in |
| `nb_refills` | Times the druid can refill the pot |

All four values must be integers greater than 0. `./panoramix --help` prints the usage.

## Example

```bash
./panoramix 3 5 3 1
```

```
Villager 0: Going into battle!
Villager 0: I need a drink... I see 5 servings left.
Villager 0: Take that roman scum! Only 2 left.
...
Villager 1: I need a drink... I see 0 servings left.
Villager 1: Hey Pano wake up! We need more potion.
Druid: Ah! Yes, yes, I'm awake! Working on it! Beware I can only make 0 more refills after this one.
Druid: I'm out of viscum. I'm going back to... zZz
...
Villager 2: I'm going to sleep now.
```

The threads run concurrently, so the order of the lines changes from one run to the next. What stays true on every run:

- a villager always drinks before it fights
- the druid is called only when the pot is empty
- the druid never refills more than `nb_refills` times

## Things to try

- `./panoramix 5 1 3 20`: a tiny pot, so the druid is woken constantly
- `./panoramix 10 5 2 3`: more villagers than servings, so they queue for the pot

## Known limitation

When there is not enough potion for every fight (`pot_size * (nb_refills + 1)` smaller than `nb_villagers * nb_fights`), a villager can be left waiting for a serving that will never come, and the program may not exit. Stop it with `Ctrl+C`.

## Exit codes

| Code | Meaning |
|---|---|
| 0 | The simulation ran to the end |
| 84 | Wrong number of arguments or invalid value |
