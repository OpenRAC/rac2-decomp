# Enemies that levels share

Enemies whose code is used by more than one level. [mobys.md](mobys.md) explains the words used here: state, behaviour,
blocks, pvars.

Where facts come from: **(code)** read from the C, which is what a line without a tag is; **(assumed)** a guess that fits.
Nothing was tested in a running game. Lengths are in game units. "Levels" are those whose dispatch table has the class
([moby-dispatch.tsv](moby-dispatch.tsv)). That says that the code is there, not that one is placed there.

The code is in [src/levels/shared/enemies/](../../src/levels/shared/enemies), and for the first three in
[src/game/](../../src/game) as well. PAL and USA v2.00 have the same enemies in `src/pal/` and `src/us2/`. PAL runs 50 frames a
second, so its timers and speeds are scaled.

## The enemies

| Class | Enemy | Update | Pvars | Levels |
|---|---|---|---|---|
| 2484 | hovering enemy | `hover_enemy_update`, `shooting_enemy_update` | `HoverEnemyVars` | Aranos (both visits) |
| 2826 | hovering robot | `hovering_robot_update` | `HoveringRobotVars` | Aranos (first visit) |
| 2827 | robot with two blades | `robot_update` | `RobotVars` | Aranos (first visit) |
| 3007 | Megacorp Robot Guard | `robot_guard_update` | `RobotGuardVars` | Todano, Smolg |
| 3343, 3342, 3430 | Megacorp Trooper: legs, torso, arms | `trooper_legs_update` | `TrooperVars`, `TrooperTorsoVars` | Dobbo, Yeedil |
| 3747 | guard | `guard_l13_update` | `GuardVars` | Boldan, Aranos (second visit), Snivelak |
| 3748 | guard with a gun of its own | `guard_alt_update` | `GuardAltVars` | Boldan, Snivelak |
| 3776, 3809 | receiver bots (3809 is `MOBY_CLASS_RECEIVER_BOT`) | `receiver_bot_update` | `ReceiverBotVars` | Damosel, Grelbin; 3809 also on Yeedil |
| 4587 | hopping enemy | `hopping_enemy_update` | `HoppingEnemyVars` | Todano, Boldan |

Class 3796 uses the receiver bot's code as well, but no level dispatches it. The health of most of them comes from the level, not
from the code.

## What most of them have in common

A frame goes like this:

1. A helper sets the enemy up in its first frame, takes the hits (`moby_apply_damage_to_object`) and looks for a target
   (`weapon_select_aim_target`).
2. A `switch` over `Moby.behavior` decides what it wants: it is calm, it has noticed the hero, it fights, it was hit.
3. A `switch` over `Moby.state` does it: it moves and plays the animation.
4. When it dies: `SetDeathBits` writes that in the save data, pieces fly, and `DeleteMoby` ends it.

- An **area** is a cuboid or a closed path of the level. Many enemies have two: they notice the hero in the small one, and go on
  fighting while the hero is in the big one. -1 means none, and a range counts then.
- An enemy that was hit warns its **group** (`Moby.group`, 0xFF: none). The others then fight as well.
- Where a group takes **turns**, one field that they share says who may attack. The others wait at a distance.
- Hits of enemies on each other count less or nothing (`HitReaction.own_class_damage`).
- An **alert timer** counts down while the hero is not seen. At 0 the enemy is calm again.

## Robots of Aranos

`robot.h`. Both robots share their states (`ROBOT_*`) and most of their code. They stand or stroll, notice the hero, fly up to
the target from one side and hit it. A robot can also hang high up at first (`starts_high`) until it is called or shot down.

- The robot with blades makes two mobys of class 2722 for them. `may_fight` lets one of its group fight; when that one is hit the
  next one gets it.
- One that falls deep calls help once, then breaks up. It leaves a trail while it falls.

## Hovering enemy

`hover_enemy.h`. It stands on the ground or waits high up (`HOVER_ENEMY_WAITS_HIGH`), and drops when it sees the hero. With
`fight_height` set it stays in the air at that height and shoots from there; otherwise it lands.

- On the ground it turns to the target and shoots at frame 17 of its animation. About one time in six it uses its claws instead.
- A target that is more than 10 degrees to the side gets a shot that is turned by 10 degrees from where the enemy looks, so it
  misses.
- Of a group in the air one leads. After three volleys it hands that on and flies to another height.
- When it was called from far away it comes along `launch_path`, once the hero is in `start_area`.

## Megacorp Robot Guard

`robot_guard.h`. It walks along a path of the level and rests at each point. When it sees the hero it goes to a point that it can
see the hero from, charges, and shoots.

- `robot_guard_init_update_state` runs first in each frame: set up, hit, target.
- A shot has three parts: it charges for 40 frames with smoke at its gun, shoots, and waits 50 frames. It
  shoots after 20 when the hero is within 4.
- With `takes_turns` only one of a group attacks (`group_try_claim_attack_slot`). It keeps the turn for 300 frames. The others
  wait, but one that is hit attacks anyway.
- With `saves_death` it stays dead. The save data has four bits for each moby, which count how often it was killed, up to 7.
- It can come out of nowhere: hidden until it sees the hero, or along `entry_path`.

## Megacorp Trooper

`trooper.h`. A trooper is four mobys. The legs think and walk, the torso turns to the hero, the two arms shoot. The legs make
the other three in `trooper_legs_init`, and `trooper_legs_update_frame` hands state, health and colour on to them.

- It starts asleep, or comes along `entry_path`. The hero in `sleep_area` or a hit wakes it, and then it wakes others of its group
  after `wake_delay`.
- `max_shooters` of a group may shoot at the same time. `shooters` points to the counter that they share.
- A wall between it and the target makes it aim higher, or go on along its path.
- Without its head (part 7 of the torso) it cannot see: it turns round and shoots wildly.
- `enemy_process_activation` hides all four mobys while the hero is outside `show_area`.
- With `waits_for_moby` it sleeps until another moby is gone. One with a `squad` stays hidden while fewer
  than `min_squad` of that squad are awake.
- Todano has an older copy of this code for its own classes (legs 3889, torso 4427, arms 3430): `todano_guard_update`, with the
  same record and the same numbers for behaviour and state. It has no squads and never rides.

## Guards

`guard.h`. Two classes with much the same behaviour. They notice the hero, run to a place, kneel or stand, and fire a few
shots (`min_shots` plus up to three), then move.

- Both can stay behind another moby until that is destroyed (`hiding_moby`), walk a path while nothing happens, and walk on
  round ground.
- Two of them play rock, paper, scissors while they are calm (`plays_rps`, `rps_opponent`, `rps_hand`).
- Class 3747 can also walk behind a shield and run at the target when the shield is gone (`shield_moby`, `charges`; assumed).
- The gun of class 3748 is a moby of its own, class 3753.

Behaviour of class 3747: 0 calm, 1 lost the hero, 2 fights, 3 goes to its warn point, 4 was hit, 5 hides, 6 leaves its hiding
place, 7 behind the shield, 8 not there until it is called. Its states (class 3748 has other numbers):

| State | What the body does | Goes on when |
|---|---|---|
| 1 | stands | |
| 3, 4 | walks up and down `walk_path`, waits at each end | |
| 5 to 8 | shakes its hand, shows rock, paper or scissors, is glad or not | nobody won: 5; else 8 and 6 again |
| 9 | looks around | the animation is over: 1 |
| 10, 13 | walks behind the shield, waits behind it | the shield is gone: 11 or 22; nothing in the way: 22 |
| 11 | runs at the target | after 100 frames, by chance: 22 |
| 14, 15 | runs along `attack_path`, or to `attack_point` | it is there: 24, or 20 |
| 16 | walks along `patrol_path` | the end: 2, then 1 |
| 19, 21 | waits until nothing is in the way, kneeling or standing (at least 121 frames) | 20 or 22 |
| 20, 22 | shoots, kneeling or standing | `shots_to_fire` are out: 24, else 19 or 21 |
| 23 | runs to `warn_point` | it is there: 20 |
| 24 | ends its shots | 21, or 19 when it kneels; 25 on a vehicle; 29 when it is far from its start |
| 25 | shoots from a vehicle | `shots_to_fire` are out: 24 |
| 27, 28 | hides, leaves along `leave_path` | the hero is nearer than 8 metres: 22 |
| 29 | runs back to `start_position` | it is there: 20 |

## Receiver bots

`receiver_bot.h`. The Receiver Bot is one that the hero can take over.

- They sleep until they see the hero, or jump in at one of `jump_points`. `jump_delay` and `jumper_count` are shared by the group, so
  that they do not all jump at once.
- When one is gone, `spawner_activate_nearest_enemy` wakes the sleeping one of the group that is nearest to the hero, and gives it
  the paths and areas of the old one.
- **Taking over:** `RECEIVER_BOT_IS_TAKEN` flies the camera into the bot for `take_over_timer` frames. Then the bot is
  `RECEIVER_BOT_IS_CONTROLLED`: `Moby.unk_BC` is 1, and hits no longer reach it that way. When the hero leaves, it explodes.
- One can also be brought by a moby of class 4429 (`carrier_slot`). It waits inside until that has opened.

## Hopping enemy

`hopping_enemy.h`. A small enemy that hops about its home, inside a cuboid and a path. It also walks on round ground.

- A hero that comes too close makes it back off. One that it sees makes it chase, and it bites when it is within 1.25.
- `hopping_enemy_alert_group` warns the group.
- Each has a random size, from 1 to 1.333, and its walk fits that.
- Hit hard enough it blows up (`hopping_enemy_play_death_blast`).
