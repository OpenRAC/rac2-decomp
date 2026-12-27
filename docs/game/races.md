# Hoverbike races

How the races of Barlow (level 4) and Joba (level 11) work. Both levels hold the same code, in
[`src/levels/shared/vehicles`](../../src/levels/shared/vehicles). The records are in
[`hoverbike_racer.h`](../../include/pvars/hoverbike_racer.h) (Ratchet's bike) and
[`enemy_hoverbike.h`](../../include/pvars/enemy_hoverbike.h) (the others).

Tags: everything here is what the matched C and the tables of the level do, unless it says (assumed). Nothing was
watched in the running game. The numbers are those of the USA version, at 60 frames a second.

## The parts

| Object | Class | Update |
|---|---:|---|
| Ratchet's bike, which also runs the race | 3004 | [`UpdateHoverbikeRace`](../../src/levels/shared/vehicles/update_hoverbike_race.c) |
| Another racer, up to 21 | 2861 | [`enemy_hoverbike_update`](../../src/levels/shared/enemies/enemy_hoverbike_update.c) |
| Item box | 2744 | [`hoverbike_race_item_box_update`](../../src/levels/shared/vehicles/hoverbike_race_item_box_update.c) |
| Turbo, to pick up | `MOBY_CLASS_ROTATING_EFFECT` | taken in `racer_update_boost` |
| Boost pad | `MOBY_CLASS_HOVERBOARD_BOOST_PAD` | used in `racer_update_boost` |

`Moby.state` of Ratchet's bike says where the game is:

| State | What happens |
|---:|---|
| 0 | It sets itself up |
| 1 | The bike waits. Triangle, close to it, opens the menu. In Barlow it first has to be repaired (`broken_bike`) |
| 2 | The race. `Moby.command` is the step: 0 menu, 1 the short show before the start, 2 and 3 set up, 4 countdown, 5 the race itself, 6 Ratchet fell and comes back |
| 3 | The race is over. The bike drives on by itself along `route` |
| 4 | Back to the menu, or out of the race |

## The table of races

`g_race_challenge_table` has five `RaceChallengeEntry` for the level. A race opens after a win in the one before it.

| Race | Barlow: bolts for win 1, 2, 3 and later | Joba | What is on (Barlow and Joba) |
|---:|---|---|---|
| 1 | -, 250, 250 | -, 400, 400 | Barlow: only turbos. Joba: weapons, one turret |
| 2 | 2000, 750, 250 | 4000, 1200, 400 | weapons |
| 3 | 3000, 1000, 350 | 5000, 1750, 600 | weapons, the long course |
| 4 | 4000, 1200, 400 | 6000, 2000, 750 | weapons, the long course, rivals attack |
| 5 | 6000, 2000, 750 | 8000, 2750, 900 | weapons, the long course, rivals attack |

The first win of the first race gives no bolts but the story goes on: the way to Feltzin, or the Charge Boots. In the
challenge mode the bolts are ten times as many.

A race has three laps. A lap counts when the bike goes into `finish_area` after it was in `checkpoint_area`.

## Speed

- A turbo lasts 240 frames and adds up to 6 units a second. R1 or R2 uses one, and the bike holds three at most.
- **Start boost:** let go of Cross before the countdown ends and press it within the first 12 frames of the race. The bike
  then goes as if it was on a boost pad for 240 frames. With Cross held when the race starts there is none.
- A boost pad adds up to 10 units a second, for as many frames as the pad says.

## Weapons

An item box gives one of `RACE_WEAPON_*`: its own, or another one than the bike has now. It is back after 300 frames.

| Weapon | How many | How |
|---|---|---|
| Shots | 100 | hold L1 or L2 |
| Rockets | 3 | one for each press. Each looks for a target in front |
| Blast | 1 | a dome around the bike |
| Shield | 600 frames | at once, besides the weapon that the bike already has |

## The other racers

They are not faster or slower by themselves: they want to need `race_time` frames for the race
([`update_route_follower_pace.c`](../../src/levels/shared/moby/update_route_follower_pace.c)).

- Each frame a racer works out the speed that it needs for the rest of its lap, and stays between 13.29 and 28.15
  units a second.
- One that is 12 to 150 units behind Ratchet is faster, the more the further it is behind.
- In the first race each lost race adds 120 frames to the time, so it gets easier.

**Side by side.** The racer that is nearest to Ratchet can become his `rival`: only one at a time, on the same part of
the course. It stays beside him for `fight_frames`, moves away by `side_distance` and rams him
([`hoverbike_update_racing_movement.c`](../../src/levels/shared/vehicles/hoverbike_update_racing_movement.c)). After four bumps (`ram_count`) it crashes as soon as it also hits something else twice in a row.

**A rocket from behind.** This is "Racers attack Ratchet", in the last two races
([`race_update_rival_aim.c`](../../src/levels/shared/vehicles/race_update_rival_aim.c)):

1. A rival 1 to 15 units behind Ratchet aims at him, if the last time was 900 frames ago (600 in race 5).
2. A mark on the bike goes from green to red.
3. A quick flick of the stick or of the direction buttons pushes the mark to the side. Pushed far enough, the rival
   gives up. A flick also starts the count again.
4. After 41 frames without a flick a homing rocket comes.

The shield keeps a rival from starting to aim.

## The course

The paths of the level are the routes: one main path and up to nine branches (`path`, `branches`, `extra_branches`).
`course_path` and `course_point` say where a racer is, -1 is the main path. A racer picks a branch by chance
([`update_racer_route_choice.c`](../../src/levels/shared/vehicles/update_racer_route_choice.c)), and after some crashes in a row it takes a safer way.

When Ratchet falls, he comes back in the last of the `respawn_areas` that he was in.

## Skill points

| Skill point | Time | Level |
|---|---|---|
| Speed Demon | 7800 frames (2:10) | Barlow |
| How Fast Was That? | 8820 frames (2:27) | Joba |

[`race_update_player_progress`](../../src/levels/shared/vehicles/race_update_player_progress.c) gives them, and the prizes. Any of the five races counts.
