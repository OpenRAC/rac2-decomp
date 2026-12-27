# The hero

How the player character works: Ratchet, and Clank and Giant Clank, who use the same record `g_hero`
(`include/structs/hero.h`) and the same code. It is RAC1's hero, extended. The files:

- `src/levels/shared/hero/movement/hero_set_move_state.c`: starts a state. Thirteen levels have a copy of their own
  (`src/levels/<level>/hero_set_move_state.c`) for the items and enemies they add.
- `src/levels/shared/hero/movement/hero_update_state_machine.c`: moves the hero, one `case` per state.
- `src/levels/shared/hero/hero_update_actions.c` and `movement/hero_decide_state.c`: look for the next state.
- `src/levels/shared/hero/hero_update.c` and `hero_update_frame*.c`: the order of one frame.
- `include/enums/hero_state.h`, `include/enums/ground_type.h`: the states, control modes, cameras and kinds of ground,
  with a comment on each.

Tags: everything here is what the matched C does, unless it says (assumed), which has no proof. Nothing was watched in
the running game. A name that is rac1-decomp's is used only where the code of both games does the same.

Speeds in the code are per frame. Times are in frames, 60 a second. Lengths are world units.

How they move is in [hero_motion.md](hero_motion.md), and what they hold and wear in [hero_items.md](hero_items.md).

## One frame

`hero_update` is the whole frame of the hero:

1. `AdvanceHeroAnimation` moves the animation on.
2. `UpdateHeroInputAndHistory` reads the stick, runs the movement `switch` and goes through the collision.
3. `hero_process_action_command` turns the kind of ground (`ground_type`) into the `on_...` flags, and starts the states
   that the ground forces: slide, burning, quicksand, sinking.
4. Clank looks for a ledge. For Giant Clank a sound and the camera follow.
5. `hero_update_actions`: one `switch` on the state, which starts the next one.
6. The rest is for the eye and the ear: late sounds, the things in the hands, the moby, the glow and the joints.

So a new state is chosen after the hero has moved, and moves them for the first time in the next frame. The steps that
only Clank or Giant Clank need ask `vehicle_mode` (`enum HeroForm`).

In Damosel, Grelbin and Yeedil the player can also be a receiver bot, the small robot that the Hypnomatic steers
(`HERO_AS_RECEIVER_BOT`). `receiver_bot_update` hands the hero over with `hero_attach_to_object`. The bot has six states
of its own, `HERO_STATE_RECEIVER_BOT_IDLE` and the ones after it, and Triangle leaves it.

## State and control mode

`g_hero.state.current` is the state (`enum HeroStateId`): exactly what the hero does. `g_hero.state.control_mode`
(`enum HeroControlMode`) is the kind of move: the many kinds of jump are many states, but one mode, `HERO_MODE_JUMP`.
Other code mostly asks for the mode. `state.step` is a small counter inside a state. `state_timer` counts the frames of
the state, `control_mode_timer` those of the mode and `step_frames` those of the step.

**Starting a state.** `hero_set_move_state_l22(state, animate)`; the other levels' copies are named after their level:

1. Says no (returns 0) in some cases. A dying hero changes only to a cutscene that is forced (`animate` 2). While a
   cinematic runs, only a forced change works. A hero without health who falls or is hurt can only go to one of the
   states of dying or falling.
2. Copies the state and mode into `prev`, and the ones before into `prev2`. Many choices depend on where the hero came
   from.
3. Undoes what the old state may have changed: hidden items, the tilt, the vibration.
4. Runs the `case` of the state: mode, camera (`camera_id`), first speeds, animation. A state can hand over to another
   one here: `IDLE` on ice while moving becomes `ICE_RUN`, on a slope that slips `SLIP`.
5. Brings back the items that the old state had put away, and sets the timers to 0.

`animate` 0 sets the state up without starting its animation.

**Ending a state.** `hero_update_actions` asks in this order, and the first that applies wins:

1. a hit (`hero_apply_hazard_contact_l22`);
2. no health left while standing or running: `DYING`;
3. an item button (`ProcessHeroEquippedItemInput`);
4. into the water or out of it;
5. Triangle, for the quick select;
6. below the bottom of the level and more than 2 above any ground: `FATAL_FALL` (not Giant Clank);
7. the `case` of the state, for example `IDLE` to `RUN` when the stick is pushed by more than 0.22.

## Jumps

All jumps share one `case`. What makes them different is what the state sets when it starts:

| State | `jump_height`, at most | Notes |
|---|---|---|
| `JUMP` | 1.28, 2.3 | |
| `RUN_JUMP` | 1.0, 2.7 | |
| `PACK_JUMP` | 1.9 | |
| `PACK_LONG_JUMP` | 1.5 | flat and fast |
| `WALL_JUMP` | 1.8, or 3.3 with `low_wall_jumps` | |
| `GRIND_JUMP` | 7.1 on ground that boosts | |
| `GRIND_RAIL_TRANSFER` | 2.5 | from one rail to the next |
| `QUICKSAND_JUMP` | 1.7 above the surface | |
| `BURN_JUMP` | 5.5 | thrown up by burning ground |
| `MAGNET_JUMP` | 2.7 | |
| `CLANK_JUMP` | 1.3 | |
| `GIANT_CLANK_JUMP` | 4.2 | |

- The hero leaves the ground at `takeoff_frame`. Before it they only crouch.
- Holding Cross raises the jump from `jump_height_start` toward `jump_height_max`.
- The animation is fitted to the flight: `apex_anim_frame` comes at the top, and `target_anim_frame` at the landing.
- `fall_start_distance` is one and a half times the height, unless the state sets its own.

## Water

- 0.25 to 0.85 deep, the hero wades (`wading`). Deeper, they are at the surface (`HERO_MODE_WATER_SURFACE`), or under it
  (`HERO_MODE_SWIM`).
- A surface with something solid less than 0.3 above it, such as a tunnel, makes the hero dive by itself.
- R1 or R2 dives with the Hydro-Pack (`HYDRO_PACK_DASH`) if it is not disabled.
- `underwater_air` starts at 10000 and is filled up again as soon as the hero is out of the water, unless they drown.

## Ground that does something

| `ground_type` | What happens |
|---|---|
| `GROUND_WATER`, `GROUND_SHALLOW_WATER` | see above; the shallow one is always 0.2 deep |
| `GROUND_BURNING` | throws the hero up (`BURN_JUMP`), kills one without health, and always kills Clank |
| `GROUND_MAGNET` | `magnet_mode` 1 for Ratchet: the way down is the ground's normal |
| `GROUND_QUICKSAND` | `QUICKSAND_STUCK`; without health `DEADLY_GROUND_SINK` |
| `GROUND_SLIDE` | `SLIDE`: carried along |
| `GROUND_ICE` | `ICE_RUN`: speed is kept, and the stick changes it slowly |
| `GROUND_SLIPPERY`, `GROUND_SLIPPERY_NO_LEDGE` | `SLIP`: slides down |
| `GROUND_DEADLY` | `DEADLY_GROUND_SINK`; on Boldan `FATAL_FALL` |
| `GROUND_ICE_WATER` | `FREEZE_IN_WATER`, dead at once |

## New since RAC1

- States from 0x80 on: thrown up by a moby (`BOUNCE_JUMP`), the Levitator (`LEVITATOR`), the Charge Boots
  (`CHARGE_BOOTS`, 0x7B), the hoverbike (`BIKE_85`, `BIKE_RACE`), and a Swingshot that pulls things to the hero
  (`PULL_SHOOT`, `PULL`).
- The states of RAC1's Hologuise and hoverboard are gone or unused, and the numbers after a gap moved down. The modes
  kept their numbers.
- The record grew in the middle. [What moved](../research/shared-with-rac1.md#the-hero).

## Giant Clank's weapons

Giant Clank is the hero on the two moons (levels 22 and 23). He shares the kind of ammo with the space ships
(`SpaceShipAmmo`, and `g_giant_clank_ammo` is his own one).

- **Circle** shoots while it is held (`giant_clank_update_weapons`). The shooting is a second animation that fades in over
  his own one, so he can walk and jump at the same time. Both hands shoot in the same frame of that animation, never
  sooner than 5 frames after the last time (4 on PAL).
- **Triangle** throws a bomb.
- `ammo` counts the shots and `second_ammo` the bombs. `pickup_reset_tables` fills both at the start.
- While `boost_frames` is not 0 the shots are stronger.

The fields in `g_hero` are the ones that start with `giant_clank_`.

## What is not named yet

- `unk_XX` in `hero.h` is read by the code, but what it means is not known. `pad_XX` is read by nothing here.
- Some reads of the hero stay in an older form, because the compiler only gives the game's code that way: through
  `HeroWords` (the same memory as plain words), through a record of the file, or through a second name such as
  `g_hero_position`.
