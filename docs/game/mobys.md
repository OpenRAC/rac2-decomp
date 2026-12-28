# Mobys

A moby is every object that does something: the hero, enemies, crates, shots, doors. All of them are in one table with
0x100 bytes for each. This page says what the record holds and what goes with it.

Where facts come from: **(code)** read from the C, which is what a line without a tag is; **(rac1)** rac1-decomp's
meaning for the same place, not proven here; **(assumed)** a guess that fits. Nothing was tested in a running game.
The offsets are the same in the USA, PAL and USA v2.00 releases.

## The records

| Record | Header | What |
|---|---|---|
| `Moby` | [moby.h](../../include/structs/moby.h) | place, turn, animation, state, collision |
| `MobyClass` | [moby.h](../../include/structs/moby.h) | what all mobys of a class share: model, animations, scale. `Moby.pclass` points to it |
| pvars | [include/pvars/](../../include/pvars) | the private data of one moby. `Moby.pvars` points to it, and each class has its own layout |
| blocks | [moby_blocks.h](../../include/structs/moby_blocks.h) | parts of pvars that many classes share |

`Moby.oclass` is the class number (`MOBY_CLASS_*` in [moby_classes.h](../../include/moby_classes.h)). It picks the update
function: [moby-dispatch-tables.md](moby-dispatch-tables.md) lists them for each level.

## State

- `Moby.state` is what the moby does now, `Moby.behavior` is what it wants. `moby_set_state` sets both; -1 leaves one of
  them as it is. Each class has its own numbers.
- `Moby.pending_flags` tells that a state or a behaviour is new. `moby_enters_state` returns 1 the first time that
  it is called after a new state, `moby_enters_behavior` after a new behaviour. That is where a state sets itself up.
- `Moby.state_time` counts the frames.
- `MOBY_FREE` and `MOBY_DELETED` in `Moby.state` mean that there is no moby here. Code that keeps a pointer to another moby
  tests both, and mostly its class as well, because the slot may have been used again.

## Flags

`Moby.flags` (0x34). A new moby gets them from `MobyClass.flags`.

| Flag | Bit | What |
|---|---|---|
| `MOBY_HIDDEN` | 0x1 | not drawn. Code that sets it mostly sets `in_view` to 0 as well |
| `MOBY_NO_UPDATE` | 0x2 | its update does not run (rac1) |
| `MOBY_NO_BOUNDS` | 0x4 | its matrix and bounds are not worked out each frame (rac1) |
| `MOBY_GLOWS` | 0x10 | set when `MobyClass.glow_color` is not 0 |
| `MOBY_HAS_BLOCKS` | 0x20 | its pvars start with a `MobyBlocks` |
| `MOBY_NO_ANIM` | 0x40 | its animation stands still (rac1) |
| `MOBY_OWN_MATRIX` | 0x100 | its code sets `rot_rows`, and `rot` is not used |
| `MOBY_HAS_SHADOW` | 0x400 | set when `MobyClass.has_shadow` is not 0 |
| `MOBY_IS_TARGET` | 0x1000 | weapons can aim at it (rac1) |
| `MOBY_TAKES_HITS` | 0x4000 | a collision query can give it a hit (rac1) |
| `MOBY_MIRRORED` | 0x8000 | its model is mirrored (rac1) |

The other bits have no name yet.

## Blocks in pvars

With `MOBY_HAS_BLOCKS` the pvars start with eight pointers, `MobyBlocks`. Each leads to a block that is further on in the
same pvars, or is 0. So the code that makes a hit or finds a target works for every class, whatever its layout is.

| Place | Block | What | Who reads it |
|---|---|---|---|
| 0 | `TargetInfo` | health, height to aim at, damage that it does, who hit it last | `moby_apply_damage_to_object`, the weapons |
| 1 | | not known: no code here reads it | |
| 2 | `MobyRide` | how it moved and turned in this frame, for what stands on it | `coll_apply_push_to_object` |
| 3 | `AimTarget` | whom it fights | `weapon_select_aim_target` |
| 4 | `HitReaction` | how a hit throws it | `moby_apply_damage_to_object`, `moby_update_ground_motion` |
| 5 | `FlightMotion` | how a ship flies in the space levels | `moby_get_flight_motion` |
| 6 | `MoveController` | how it walks | `moby_step_controller` |
| 7 | `BreakableParts` | which part falls off at which health | `part_spawn_damage_debris` |

More of them have no pointer. The class hands them to the function itself:

| Block | What | Who uses it |
|---|---|---|
| `ColorFade` | the flash of a hit | `gfx_start_color_fade`, `gfx_update_color_fade` |
| `Manipulator` | the turn, size and shift of one joint | `AttachManipulator`, `moby_detach_manipulator` |
| `JointTurn` | turns a joint softly, such as the head | `joint_turn_update` |
| `WanderState` | strolls about a place | `moby_wander_around_home_point` |
| `MobyPush` | the hero pushes or drags it | `pushable_moby_update` |
| `MobySway` | swings when something pushes it | `moby_update_sway` |
| `Knockback` | thrown through the air: falls, lands and slides along walls | `knockback_step` |

### A hit

`moby_apply_damage_to_object` does this, once a frame:

1. It gets the hit (`moby_get_hit`). While `TargetInfo.hit_timer` runs a hit does nothing.
2. A hit by a moby of the same class counts `HitReaction.own_class_damage` times, unless that is 0.
3. It takes the damage from the health, and `part_spawn_damage_debris` breaks parts off.
4. It returns how strong the hit was, and `moby_start_hit_reaction` starts the reaction.

| Result | When |
|---|---|
| 0 | no damage |
| 1 | a small hit, below `small_hit` |
| 2 | at least `small_hit`, a part of `max_health` |
| 3 | at least `big_hit` |
| 4 | the health is used up |
| 6 | the caller asked for a special hit. It counts `special_damage` times |

A moby that has not reacted for 90 frames (300 for a small hit) reacts to a small one as if it was `small_hit`, unless
`ignores_small` is set.

### A target

`weapon_select_aim_target` fills in `AimTarget`. With an area it takes the best target in there. Without one it takes the best
of these within the range: the hero, a Decoy, a moby of the list `g_weapon_target_candidates_2`, a sheep of the Black Sheepinator
(`MOBY_CLASS_DARK_SHEEP`). `AimTarget.kind` (`AIM_*`) tells which. It finds nothing while the hero is in state 0x6F.

### Walking

`moby_step_controller` moves a moby towards a place, keeps it on the ground and off the walls, and returns `MOVED_*` bits: it
has arrived, it is at an edge, a step is too high. `moby_set_controller_speed_limits` sets the four speeds. They are per frame,
so the C has numbers such as `4.0f / 60.0f` written out.

## pvars

A class that is written down has a header in [include/pvars/](../../include/pvars):

| Header | Class |
|---|---|
| [bot.h](../../include/pvars/bot.h) | the bots that walk about on Endako |
| [guard.h](../../include/pvars/guard.h) | 3747 and 3748, the guards |
| [hopping_enemy.h](../../include/pvars/hopping_enemy.h) | 4587 |
| [hover_enemy.h](../../include/pvars/hover_enemy.h) | 2484 |
| [receiver_bot.h](../../include/pvars/receiver_bot.h) | 3776, 3796 and the Receiver Bot |
| [robot.h](../../include/pvars/robot.h) | 2826 and 2827 |
| [robot_guard.h](../../include/pvars/robot_guard.h) | the Megacorp Robot Guard |
| [trooper.h](../../include/pvars/trooper.h) | the Megacorp Trooper, its legs and its torso |

About 650 more structs are made from the code and the level files: [pvars.md](pvars.md). All classes:
[moby-classes.md](moby-classes.md).

The level places a moby with part of its pvars filled in: its areas, paths and health come from there. The first frame of its
update sets the rest. The game never checks the layout, so a cast to the wrong one compiles.
