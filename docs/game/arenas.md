# The arenas

The arenas of [Maktar](levels/maktar_nebula.md) and [Joba](levels/joba.md) work the same way. Joba has its own copy of the code, with more
kinds of enemies. The tables are from the USA version. The structs are in [`arena.h`](../../include/structs/arena.h), the state of a running challenge
is in [`maktar_nebula_arena.h`](../../include/pvars/maktar_nebula_arena.h) and [`joba_arena.h`](../../include/pvars/joba_arena.h).

## A challenge

[`UpdateArenaController`](../../src/levels/02_maktar_nebula/update_arena_controller.c) and
[`arena_controller_update`](../../src/levels/11_joba/arena_controller_update.c) run it.

- **Rounds.** A round is over when all its enemies came in and none is left alive.
- **Carriers.** The enemies come in on carriers. A round says how many carriers may bring enemies at the same time.
- **Crates.** The crates come in through teleporters. When crates are gone, new ones come until there are as many as the round wants.
- **Voice.** The announcer says each line at most once in a challenge (`said_lines`).
- **Locked.** A challenge opens when another one is won. The last two of each arena are only in challenge mode.
- **Prize.** Each time the same challenge was won before, the bolts are multiplied by 0.3, but there are 500 at least. In challenge mode
  the result is multiplied by 10 (`arena_get_prize`).

## Who may attack

Only a few enemies attack the hero at the same time. The arena has a number of attack turns for each kind of enemy. An enemy takes a
turn before it attacks (`arena_take_attack_turn_l02`, `_l11`) and gives it back when it dies or goes home. An enemy without a turn walks about, and
the gladiators of Maktar and the security robots of Joba can fight each other for show (`fight_kind` 2).

| Maktar | Turns | | Joba | Turns |
|---|---|---|---|---|
| Gladiator | 3 | | Security robot | 5 |
| Chainsaw robot | 4 | | Smasher robot | 8 |
| Flamethrower robot | 0 | | Flamethrower robot | 0 |
| Blade Ball | 5 | | Blade Ball v2.0 | 10 |
| | | | Fighter | 2 |
| | | | Flying enemy | 10 |

## Maktar

| | Challenge | Rounds | Opens after | Bolts |
|---|---|---|---|---|
| 0 | Battle for the Electrolyzer | 6 | none | 5,000 |
| 1 | Hazard Challenge | 5 | 0 | 1,500 |
| 2 | Chainblade Challenge | 1 | 0 | 4,000 |
| 3 | Kill 30 enemies in 30 seconds | 2 | 0 | 1,500 |
| 4 | Battle the B2 Brawler | 1 | 2 | 5,000 |
| 5 | Kill 60 enemies in 60 seconds | 4 | 3 | 2,000 |
| 6 | Mega Challenge | 10 | 4 | 3,000 |
| 7 | Only 300 Heavy Lancer shots | 15 | 1 | 1,500 |
| 8 | Kill all enemies with 8 Mini-Nuke shots | 4 | 7 | 2,000 |
| 9 | Chainblade and B2 Brawler | 1 | 6 | 6,000 |
| 10 | Endurance Challenge | 20 | 5 | 2,000 |
| 11 | Ultimate Challenge | 16 | 10 | 7,000 |
| 12 | Dodge the Chainblade for 2 minutes | 1 | 0 | 6,000 |
| 13 | Only the Wrench and no hit | 9 | 12 | 9,000 |

The rounds. Hazards A and B are the two groups of dangers on the floor: the number says how many are switched on.

| Challenge | Round | Gladiators | Chainsaw robots | Flamethrower robots | Blade Balls | Hazards B | Hazards A | Crates | Boss |
|---|---|---|---|---|---|---|---|---|---|
| 0 | 1 | 5 | | | | | | 3 | |
| | 2 | | 5 | | | | | 1 | |
| | 3 | | | | 15 | | | 3 | |
| | 4 | 8 | | | | | 6 | 1 | |
| | 5 | | | 4 | | 6 | 6 | 4 | |
| | 6 | 3 | 3 | | 3 | 12 | 6 | 4 | |
| 1 | 1 | 4 | 4 | | | 6 | 6 | 3 | |
| | 2 | | | | 16 | 6 | 6 | 3 | |
| | 3 | | | 4 | 10 | 12 | 6 | 3 | |
| | 4 | | 8 | | 10 | 12 | 6 | 3 | |
| | 5 | 4 | | 4 | | 12 | 6 | 3 | |
| 2 | 1 | | | | | | | 6 | Chainblade |
| 3 | 1 | 5 | 5 | | 5 | | | 6 | |
| | 2 | | | 5 | 10 | | | 6 | |
| 4 | 1 | | | | | | | 6 | B2 Brawler |
| 5 | 1 | 5 | | | 10 | | | 6 | |
| | 2 | | 5 | | 10 | | | 6 | |
| | 3 | 2 | 3 | | 10 | | | 6 | |
| | 4 | | | 5 | 10 | | | 6 | |
| 6 | 1 | 8 | | | | | 6 | 3 | |
| | 2 | 4 | 4 | | | 6 | 6 | 3 | |
| | 3 | | 4 | 2 | 6 | 6 | 6 | 3 | |
| | 4 | 4 | 4 | | | 6 | 6 | 3 | |
| | 5 | | 8 | | 6 | 6 | 6 | 3 | |
| | 6 | 2 | 4 | 2 | | | | 3 | |
| | 7 | | 8 | | | | | 3 | |
| | 8 | | | | 16 | 6 | 6 | 3 | |
| | 9 | 2 | | 4 | 10 | 6 | 6 | 3 | |
| | 10 | | | | | | | 3 | Chainblade |
| 7 | 1 | 6 | | | | | | 6 | |
| | 2 | | 6 | | | | | | |
| | 3 | | | 4 | | | | | |
| | 4 | | | | 10 | | | | |
| | 5 | 4 | 2 | | | | | | |
| | 6 | | 4 | 2 | | | | | |
| | 7 | 4 | | 2 | | | | | |
| | 8 | | | | 16 | | | | |
| | 9 | 3 | 3 | 2 | | | | | |
| | 10 | 6 | | | 8 | | | | |
| | 11 | | 6 | | 8 | | | | |
| | 12 | | | 4 | 8 | | | | |
| | 13 | 4 | 2 | | 8 | | | | |
| | 14 | | 4 | 2 | 8 | | | | |
| | 15 | 4 | | 2 | 8 | | | | |
| 8 | 1 | | 5 | | | | | | |
| | 2 | 3 | 3 | | 3 | | | | |
| | 3 | | | 6 | | | | | |
| | 4 | 4 | 3 | | 6 | | | | |
| 9 | 1 | | | | | 12 | | 12 | Chainblade, B2 Brawler |
| 10 | 1 | 8 | | | | | | 3 | |
| | 2 | 4 | 4 | | | | | 3 | |
| | 3 | | | 6 | 10 | | | 3 | |
| | 4 | | 8 | | | | | 3 | |
| | 5 | 4 | | 4 | 10 | 6 | | 3 | |
| | 6 | 2 | 2 | 2 | | | | 3 | |
| | 7 | | 8 | | | | | 3 | |
| | 8 | | | | 16 | | | 3 | |
| | 9 | 2 | 2 | 4 | 10 | | | 3 | |
| | 10 | 6 | | 2 | | | | 3 | |
| | 11 | | 4 | 4 | | | | 3 | |
| | 12 | 4 | | | 12 | | | 3 | |
| | 13 | | 6 | | | | | 3 | |
| | 14 | 4 | | 4 | 10 | | | 3 | |
| | 15 | | 4 | 2 | 10 | | | 3 | |
| | 16 | 4 | 4 | | | | | 3 | |
| | 17 | | 8 | | 10 | 6 | | 3 | |
| | 18 | 6 | | 3 | | 6 | | 3 | |
| | 19 | | 8 | | | 12 | | 3 | |
| | 20 | | | | 16 | 12 | | 3 | |
| 11 | 1 | 4 | | 4 | | 6 | 6 | 3 | |
| | 2 | | | | 16 | 6 | | 3 | |
| | 3 | | 2 | 4 | | 6 | 6 | 3 | |
| | 4 | | 6 | | 8 | 6 | | 3 | |
| | 5 | 4 | 4 | | | 6 | 6 | 3 | |
| | 6 | | | | | | | 6 | Chainblade |
| | 7 | | 4 | | 12 | 12 | 6 | 3 | |
| | 8 | | | 4 | 12 | 12 | 6 | 3 | |
| | 9 | 8 | | | | 12 | 6 | 3 | |
| | 10 | | 8 | | | 12 | 6 | 3 | |
| | 11 | | | | | | | 6 | B2 Brawler |
| | 12 | 4 | 4 | | | 6 | 6 | 3 | |
| | 13 | | | 4 | 12 | 12 | | 3 | |
| | 14 | | | | 16 | 12 | | 3 | |
| | 15 | | | | 8 | 12 | | 6 | Chainblade |
| | 16 | | | | 8 | 12 | | 6 | B2 Brawler |
| 12 | 1 | | | | | | | | Chainblade |
| 13 | 1 | | | | 16 | 12 | | | |
| | 2 | | | 4 | | | 6 | | |
| | 3 | 6 | | | 8 | 6 | 6 | | |
| | 4 | | 8 | | | 6 | 6 | | |
| | 5 | 4 | | 4 | 4 | 12 | 6 | | |
| | 6 | | 4 | 4 | | 12 | 6 | | |
| | 7 | 3 | | | 12 | | | | |
| | 8 | 2 | 2 | 2 | | | | | |
| | 9 | | | | 16 | 12 | | | Chainblade |

## Joba

| | Challenge | Rounds | Opens after | Bolts |
|---|---|---|---|---|
| 0 | Battle for the Gravity Boots | 8 | none | 6,000 |
| 1 | Cage Match for the Infiltrator | 6 | 0 | 6,000 |
| 2 | Arachnoid Battle | 1 | 1 | 7,500 |
| 3 | Don't take a hit | 5 | 1 | 5,000 |
| 4 | Hazard Cage Match | 9 | 2 | 5,000 |
| 5 | Kill 90 enemies in 90 seconds | 6 | 1 | 5,000 |
| 6 | Megapede Battle | 1 | 3 | 12,500 |
| 7 | Only the Wrench | 6 | 5 | 5,000 |
| 8 | Lancer all enemies in 60 seconds | 2 | 7 | 10,000 |
| 9 | Kill the Megapede in 3 minutes | 1 | 6 | 10,000 |
| 10 | The Impossible Challenge | 60 | 7 | 200,000 |
| 11 | Don't get hit by the Megapede | 1 | 1 | 10,000 |
| 12 | Cage match: kill 100 enemies in 100 seconds | 7 | 11 | 10,000 |

In a cage match the fight is on the inside of a ball. A shock ring grows and shrinks in some of these rounds.

| Challenge | Round | Security | Smasher | Flamethrower | Blade Balls | Fighters | Flying | Hazards B | Hazards A | Crates | Also |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 0 | 1 | | | | | 1 | | | | 3 | |
| | 2 | | | | | | 10 | | | | |
| | 3 | 3 | 3 | | | | | | | 3 | |
| | 4 | | | 6 | | | | | | | |
| | 5 | | | | 16 | | | 12 | | 3 | |
| | 6 | | 2 | | | 2 | | | 16 | | |
| | 7 | 2 | | 3 | | | 6 | | 16 | 3 | |
| | 8 | | 2 | 2 | 10 | 2 | | | 24 | | |
| 1 | 1 | 6 | | | | | | | | | cage |
| | 2 | | 6 | | | | | | | | cage |
| | 3 | | | | 10 | | | | | | cage |
| | 4 | 3 | 3 | | | | | | | | cage, ring |
| | 5 | | | | | | 10 | | | | cage, ring |
| | 6 | 2 | | 2 | 10 | | | | | | cage, ring |
| 2 | 1 | | | | | | | | | | Arachnoid, cage |
| 3 | 1 | | 4 | | 10 | | | 12 | 16 | 3 | |
| | 2 | 8 | | | | | | 12 | 16 | | |
| | 3 | | 4 | | | | 8 | 12 | 16 | 3 | |
| | 4 | | | 4 | 10 | | | 12 | 24 | | |
| | 5 | | | | | 4 | | 12 | 24 | 3 | |
| 4 | 1 | 5 | | | | | | | | | cage, ring |
| | 2 | | | | 10 | | | | | | cage, ring |
| | 3 | | | | | | 10 | | | | cage, ring |
| | 4 | | 6 | | | | | | | | cage, ring |
| | 5 | | | 5 | | | | | | | cage, ring |
| | 6 | 4 | | | | | 6 | | | | cage, ring |
| | 7 | | | | 12 | | | | | | cage, ring |
| | 8 | | 3 | 3 | | | | | | | cage, ring |
| | 9 | | | | | | 12 | | | | cage, ring |
| 5 | 1 | 4 | 4 | | 7 | | | | | 8 | |
| | 2 | | | 5 | | | 10 | | | 8 | |
| | 3 | 3 | | | 10 | 2 | | | | 8 | |
| | 4 | | 5 | | | | 10 | | | 8 | |
| | 5 | | | 5 | 10 | | | | | 8 | |
| | 6 | | 2 | | 5 | 3 | 5 | | | 8 | |
| 6 | 1 | | | | | | | | | 6 | Megapede |
| 7 | 1 | | 6 | | | | | | | 3 | |
| | 2 | 4 | | | | | 10 | | | | |
| | 3 | | | 6 | | | | | 16 | 3 | |
| | 4 | | 4 | | | 1 | | | | | |
| | 5 | | | | 10 | | | 12 | | 3 | |
| | 6 | | | | | 4 | 6 | | 24 | | |
| 8 | 1 | 2 | | | | 2 | 6 | | | 6 | |
| | 2 | | 3 | 3 | 10 | | | | | 6 | |
| 9 | 1 | | | | | | | 12 | | 6 | Megapede |
| 10 | 1 | | | | | 4 | | | | 3 | |
| | 2 | 4 | | | | | 6 | | | | |
| | 3 | | | 6 | | | | | | 3 | |
| | 4 | | 6 | | 8 | | | | | | |
| | 5 | 4 | | | | 2 | | | | 3 | |
| | 6 | | 6 | | | | | | | | cage |
| | 7 | | | 6 | | | | | | | cage |
| | 8 | | | | 6 | | 6 | | | | cage |
| | 9 | 6 | | | | | | | | | cage |
| | 10 | | 6 | | 6 | | | | | | cage |
| | 11 | 4 | 2 | | | | | 12 | | | |
| | 12 | | | | | | 8 | 12 | | 3 | |
| | 13 | | 2 | | | 4 | | 12 | | | |
| | 14 | 4 | | | 10 | | | 12 | | 3 | |
| | 15 | | 2 | 2 | | | 6 | 12 | 16 | | |
| | 16 | | | 6 | | | | | | | cage |
| | 17 | | | | 8 | | | | | | cage |
| | 18 | | | | | | 8 | | | | cage |
| | 19 | | 6 | | | | | | | | cage |
| | 20 | 4 | | | 6 | | | | | | cage |
| | 21 | 4 | 2 | | | | 6 | 12 | 16 | 3 | |
| | 22 | | | 5 | 6 | | | 12 | 16 | | |
| | 23 | | | | | 4 | | 12 | 16 | 3 | |
| | 24 | 6 | | | | | 6 | 12 | 24 | | |
| | 25 | | 4 | 4 | | | | 12 | 24 | 3 | |
| | 26 | | 8 | | | | | | | | cage |
| | 27 | | | | 12 | | | | | | cage |
| | 28 | 4 | | | | | 4 | | | | cage |
| | 29 | | | 4 | 6 | | | | | | cage |
| | 30 | | 4 | | | | 6 | | | | cage |
| | 31 | | | 4 | | | 6 | 12 | | 3 | |
| | 32 | 4 | | | 10 | | | 12 | | | |
| | 33 | | 6 | | | | 6 | 12 | 16 | 3 | |
| | 34 | 2 | | | | 4 | | | | | |
| | 35 | | | 4 | 8 | | | 12 | | 3 | |
| | 36 | 3 | 3 | | | | | | | | cage, ring |
| | 37 | | | 4 | | | 6 | | | | cage, ring |
| | 38 | | 6 | | 6 | | | | | | cage, ring |
| | 39 | 3 | | 3 | | | | | | | cage, ring |
| | 40 | | 4 | | 4 | | 4 | | | | cage, ring |
| | 41 | | | | | 4 | 6 | | | 3 | |
| | 42 | | | 4 | 6 | | | | | | |
| | 43 | 3 | 3 | | | | 3 | | | 3 | |
| | 44 | | | 2 | | 2 | | | | | |
| | 45 | 4 | | | 8 | | | 12 | | 3 | |
| | 46 | | 4 | 2 | | | | | | | cage, ring |
| | 47 | 4 | | | 8 | | | | | | cage, ring |
| | 48 | | 4 | | | | 8 | | | | cage, ring |
| | 49 | 2 | | 4 | | | | | | | cage, ring |
| | 50 | | | | 12 | | | | | | cage, ring |
| | 51 | | | | | 2 | 8 | 12 | | | |
| | 52 | 3 | | 3 | 6 | | | 12 | | 3 | |
| | 53 | | 3 | | | 3 | 6 | 12 | | | |
| | 54 | | | 3 | | 3 | | 12 | | 3 | |
| | 55 | 2 | | 2 | 6 | 2 | | 12 | 16 | | |
| | 56 | | | | | | 10 | | | | cage, ring |
| | 57 | | | 4 | 8 | | | | | | cage, ring |
| | 58 | | 4 | | 4 | | 4 | | | | cage, ring |
| | 59 | 3 | | 3 | | | 6 | | | | cage, ring |
| | 60 | | | | 6 | | 6 | 12 | 24 | 6 | Megapede |
| 11 | 1 | | | | | | | | | 6 | Megapede |
| 12 | 1 | | | 6 | 10 | | | | | 6 | cage |
| | 2 | 3 | 3 | | | | 9 | | | 6 | cage |
| | 3 | 3 | | 3 | 10 | | | | | 6 | cage |
| | 4 | | 3 | | | | 12 | | | 6 | cage, ring |
| | 5 | 5 | | | 10 | | | | | 6 | cage, ring |
| | 6 | | 5 | | | | 10 | | | 6 | cage, ring |
| | 7 | 4 | | 4 | | | | | | 6 | cage, ring |
