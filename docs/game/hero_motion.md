# How the hero moves

The movement and animation of the hero on foot and on ledges: from the stick to the pose on the screen. The states, the
heights of the jumps and the kinds of ground are in [hero.md](hero.md).
Code: `src/levels/shared/hero/` and `src/levels/shared/hero/movement/`. The record of everything about the hero is `Hero`
(`include/structs/hero.h`, the global `g_hero`).

Everything here is read from the C, unless it says (assumed), which is a guess that fits. Nothing was watched in the
running game.

## Words

- **Body**: who the player is, `vehicle_mode` (`HERO_AS_RATCHET`, `HERO_AS_CLANK` and so on).
- **State**: what they do, `state.current` (`HERO_STATE_*`). **Mode**: a group of states that move alike,
  `state.control_mode` (`HERO_MODE_*`).
- **Units**: speeds in the code are per frame. `PER_SEC(x)` is x units a second, `PER_SEC_SQ(x)` is x units a second, each
  second. Times are in frames, 60 a second.

## Where things are

| File | What is in it |
|---|---|
| `update_hero_input_and_history.c` | the stick, and the movement of each state |
| `hero_resolve_stick_direction.c` | the stick as a direction and a speed, as seen from the camera |
| `movement/hero_set_turn_rates.c` | how fast the hero turns on the ground |
| `hero_update_airborne_steering.c` | steering in the air, state by state |
| `movement/hero_update_ground_contact.c` | the ground under the hero and under each foot |
| `probe_hero_airborne_wall_contact.c` | looks for a wall to jump from |
| `hero_find_ledge_grab.c` | looks for a ledge to hold |
| `hero_update_lean_reference.c` | which way is up |
| `advance_hero_animation.c`, `set_hero_animation.c` | playing animations |
| `hero_update_walk_anim_speed.c` | the walk and the run fit the speed |
| `update_hero_*_targets.c` | the joints on top of the animation |
| `hero_choose_idle_anim.c` | the small moves while standing |
| `hero_apply_hazard_contact.c` | being hit |

## Steering

- `hero_resolve_stick_direction` turns the stick into `move_yaw`, as seen from the camera, and `target_speed`. With its
  mode 1 it snaps to straight: a stick pushed more than 0.7 one way and less than 0.12 the other counts as straight.
- Without the stick, `move_yaw` is where the hero looks, so they do not turn.
- While locked on a target the four sides of the stick are four strafe moves, each 90 degrees wide
  (`strafe_anim_state`).
- With the cheat for mirrored levels left and right are exchanged.
- Wading is a fifth slower, but not below 2.5 units a second (`hero_update_target_speed`).

`hero_set_turn_rates` turns the hero to `move_yaw` with a spring. The fastest turn depends on how far the stick is
pushed:

| | Degrees a second, at most |
|---|---|
| Stick all the way | 320 |
| Less | 220 for a full stick, by how far it is pushed; never below 110 |
| A quick turn while running (`run_quick_turn`) | 670 |
| With some of the items in use | 500, or 270 by how far the stick is pushed |

`hero_approach_speed` eases the speed on the ground to the wanted one, with one rate for faster and one for slower.

## In the air

`ApproachHeroVelocity` pulls the velocity to where the stick points. Turning back is up to three times faster than going
on. The pull is 20 units a second, each second. Without the stick it is 8, over a moby that is not to be stood on 11, and
with something in the way 2.

Some jumps have rules of their own in `hero_update_airborne_steering`:

- **Long jump of the pack**: flies at its own speed for 55 frames, then falls faster and slows to 3.5 units a second.
- **High jump to a side**: drifts to that side with 2 to 5 units a second, by the stick.
- **Wall jump**: turns away from the wall by itself, and from the 9th frame on moves away with 4.9 units a second.
- **From ice**: hardly any steering, 0.5 units a second each second, unless the stick points at ground that is not ice.

## Ground

`hero_update_ground_contact_l00` sends a ray down through the hero. The other levels have a copy.

- They touch the ground when it is less than 0.02 away, and stand on it when it is no steeper than 50 degrees. When
  gravity is not straight down the slope does not count.
- `air_frames` counts since they last stood, `frames_off_ground` since they last touched, `grounded_frames` how long they
  have stood.
- The ray goes on through water, ice water and quicksand to the ground below. Their height is kept in `water_surface_z` and
  `sink_surface_z`.
- Some mobys are not to be stood on (`on_no_walk_moby`): some classes, and those that say so in their blocks.
- Two more rays, 0.2 to the left and the right, find the ground under each foot. A foot is put there when it is no more
  than 0.4 higher or lower, and tilted by less than 45 degrees.

## Which way is up

`gravity_mode` is one of three (`HERO_GRAVITY_*`): straight down, into the ground (magnet ground and the small round
worlds), or to or from a point. `cam_get_view_space_height` and the functions like it work in that frame: "how far up, as the
hero sees it".

`hero_update_lean_reference` turns the hero upright with a spring. On a magnet wall they stand square on the ground, and
in the air they turn around their middle, 0.8 up, not around the feet.

## Walls and ledges

**Wall jump.** `ProbeHeroAirborneWallContact` looks where the hero will be in 20 frames. The wall must

- be steeper than 75 degrees and within 50 degrees of straight ahead;
- reach up to 3 above that place, or 1.7 for some mobys and for the next jump;
- be no further than 0.72 away, or 0.95 for the next jump.

Then `wall_jump_window` is 6 frames, 7 after another wall jump. The next wall must face the other way (170 degrees). Only
walls of one kind (material 15) allow more than one jump. A ledge in reach wins over a wall.

**Ledge.** `hero_find_ledge_grab` works for Ratchet and Clank, once they fall or are late in a jump:

1. Four rays down look for a flat top (within 20 degrees) in front of the hands. Three kinds of ground are left out, and
   mobys that do not allow it.
2. Nothing may be in the way. The top must be at least 1.8 over the ground under Ratchet, 0.7 for Clank.
3. Five rays forward find the front of the ledge. The hero must face it within 65 degrees.
4. The hero hangs 0.5 in front of the edge and 1.43 below it; Clank 0.32 and 0.71.

## The animation

`AdvanceHeroAnimation` plays the animation of the hero's moby. A change to another one is a blend: with a fixed time, or
along a curve (`anim_blend_curve`). The frames go through a buffer, so a new animation can start in the middle of a blend.

`hero_update_walk_anim_speed` plays the walk and the run as fast as the feet need, and changes between them on the frame
where the same foot is in front.

**Joints.** An animation gives the pose; then the records in `g_hero_joint_eases` (`HeroEase`) each turn, move or scale
one joint more. A target counts for one frame only: whoever wants the joint turned sets it again each frame, or it eases
back.

- On a magnet wall the head, the arms and the tail hang toward the real ground (`UpdateHeroTiltPoseTargets`).
- At an edge with a drop of more than 1.4 the head looks down, up to 27 degrees; the deeper, the more.
- Standing still, the hero looks somewhere at random every 1.5 to 5 seconds; near a wall further to the side.
- Two cheats make the head of Ratchet or of Clank bigger, with the same records.

## Standing still

`hero_choose_idle_anim` starts a small extra move now and then, from the four rows of `g_hero_idle_choice_table`. One of
them comes only on Siberius and Grelbin, the snow levels, with nothing for 8 over the hero. With one health left there is one
move of its own, one time in three.

## Being hit

`hero_apply_hazard_contact_l01`, and its copies in other levels, look for an `Impact` for the hero's moby. Nothing happens
while they are hurt, dying, riding or still invulnerable.

- For Ratchet something can take a part of the damage first, or all of it (`fade_reduce_value`; assumed: a shield).
- The push is the one of the message; or away from the sender; or backwards. On magnet ground there is none along the
  ground, so that nobody falls off a wall.
- A message may be marked (`HIT_PUSH_MARK`): then the numbers multiply its push.
- While looking around, or with an item that is aimed, the hero only loses health and cannot be hurt again for 77 frames.
