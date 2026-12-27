# How the game is put together

The programs, where their code is, and where to look for something. How it runs: [system.md](system.md).

## One boot program and 27 levels

`SCUS_972.68` is the program that starts. It has two parts:

| Addresses | What | Sources |
|---|---|---|
| below `0x1A7C80` | what stays: Sony's libraries, the C library, the sound driver, the start, the save, the settings | `src/core/`, some of `src/game/` |
| from `0x1A7C80` | the game as the title screen needs it | `src/game/` |

Each level has its own larger program that goes over the second part. So most functions of the engine are 28 times on the
disc, at other addresses each time, and a level has its own code besides. RAC1 works the same way. A program is seven
sections: `.lit`, `.bss`, `.data`, the three tables below, and `.text`. The levels and their numbers:
[levels/](levels/README.md). The format: [levels.md](../build/levels.md).

This repository has each function once:

| Folder | What |
|---|---|
| `src/core/` | the libraries: disc, GS, kernel, memory card, MPEG, pad, sound |
| `src/game/` | what the boot program has; the levels use most of it too |
| `src/levels/shared/` | what several levels have, and the boot does not |
| `src/levels/NN_name/` | what one level has |
| `src/data/` | the data, by program |
| `src/pal/`, `src/us2/` | what is different in PAL and in the USA version 2.00 |

A name such as `g_level_state_l04` is the address of a variable in one level: most variables are at another place in each.
`config/names.tsv` has every name.

## Three tables of functions

What a level brings along is found by number. Each level has three tables ([more](moby-dispatch-tables.md)):

| Section | An entry | Used for |
|---|---|---|
| `lvl.vtbl` | class, update function, pointer | the update of each [moby](mobys.md) class |
| `lvl.camvtbl` | number, init, activate, update, exit | the [cameras](camera.md) |
| `lvl.sndvtbl` | number, function | sounds that change while they play |

## Where do I look for ...

| Question | Page |
|---|---|
| what one kind of object does | [moby-classes.md](moby-classes.md) finds its function, [pvars.md](pvars.md) its data |
| what is in a level | [levels/](levels/README.md) |
| a crate, door, teleporter or other object that is in several levels | [shared_objects.md](shared_objects.md) |
| an enemy that is in several levels | [shared-enemies.md](shared-enemies.md) |
| how Ratchet and Clank move | [hero.md](hero.md), [hero_motion.md](hero_motion.md) |
| a weapon, its price or its damage | [weapons.md](weapons.md) |
| what happens in a frame, checkpoints, hits | [gameplay.md](gameplay.md) |
| start, loading, memory | [system.md](system.md), [disc.md](disc.md) |
| how a frame is drawn | [render.md](render.md), [vu-microprograms.md](vu-microprograms.md) |
| particles, explosions, trails | [effects.md](effects.md) |
| movies and cutscenes | [movie.md](movie.md) |
| menus, HUD, the shop | [ui.md](ui.md) |
| sounds and music | [audio.md](audio.md) |
| what a record is | [data-structures.md](data-structures.md) |
| mistakes of the original | [original_bugs.md](original_bugs.md) |
| what the other games have in common | [shared-with-rac1.md](../research/shared-with-rac1.md), [shared-with-rac3.md](../research/shared-with-rac3.md) |
