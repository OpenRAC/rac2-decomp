# Siberius: Frozen Base (level 7)

An ice planet with the base of the thief. The level is one way to the fight with the thief.

The code is in [`src/levels/07_siberius/`](../../../src/levels/07_siberius) (74 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Missions

| Mission | In the list when | Done when |
|---|---|---|
| Find and confront the thief | from the start | the player has the coordinates of Tabora (level 8) |

## Enemies in the Monsterpedia

| Name | Class | Placed |
|---|---|---|
| Blade Ball | 3357 | 16 |
| MSR I - Chainsaw v2.0 | 3369 | 37 |
| MSR II - Flamethrower v2.0 | 3370 | 34 |
| The Unknown Thief | 3679 | 1 |

## The thief (3679)

`boss_update`. The fight starts when the hero is in a cuboid: scene 79 plays once.

| State | What it does | Goes on when |
|---|---|---|
| 1 | waits for the hero; also takes the camera back | the scene started |
| 2, 3 | the scene, then a short wait | 120 ticks are over |
| 4 | picks what to do next | at once |
| 5 | gets ready, with a sound that tells the player what comes | the timer of that attack is over |
| 6 to 9 | the four attacks: a wave from a joint, a beam, thrown mobys, and new enemies | the animation is over: 4, or 5 to do it again |
| 10, 11 | goes away | nobody sees it: back to 1 |
| 12 | takes a hit | alive: 4; dead: 13 |
| 13, 14 | plays scenes 80 to 82 and movie 8 | |

When it is hit during an attack that moves along a path, the path starts from its first point again.

## The robots

`behavior` is the same for both: 0 and 1 wait, 2 attacks, 3 is thrown back by a hit (and explodes when that killed it).

- **Chainsaw (3369)**: state 6 runs to the hero, 7 swings its saw, 9 and 10 come out of a closed place when its group is beaten
  or something hits it. A robot that rides on a platform does not walk.
- **Flamethrower (3370)**: state 3 fires at frame 17 of its animation if the hero is in front, 5 goes to another place for at
  most 120 ticks, 7 to 10 come out of a closed place and go to their area.

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 3113 | [`UpdateRotatingTransformGroups`](../../../src/levels/07_siberius/update_rotating_transform_groups.c) | Slowly spins the linked groups of level pieces around their own centers. | 1 |
| 3356 | [`entity_sender_update`](../../../src/levels/07_siberius/entity_sender_update.c) | Per-frame update for moby class 3356: it waits, then looks for a group member to send off while giving off sparks. | 11 |
| 3357 | [`group_entity_update`](../../../src/levels/07_siberius/group_entity_update.c) | **Blade Ball**. Per-frame update for moby class 3357: runs its behaviour states and eases the object toward its goals. | 16 |
| 3361 | [`moby_destroy_when_level_flag`](../../../src/levels/07_siberius/moby_destroy_when_level_flag.c) | Per-frame update for moby class 3361: removes the object once the level flag is set. | 2 |
| 3369 | [`UpdateSiberiusEntityActions`](../../../src/levels/07_siberius/update_siberius_entity_actions.c) | **MSR I - Chainsaw v2.0**. Update the entity's submode, movement target and timed attack actions. | 37 |
| 3370 | [`shooter_entity_update`](../../../src/levels/07_siberius/shooter_entity_update.c) | **MSR II - Flamethrower v2.0**. Per-frame update for moby class 3370: it moves between its behaviour states, aims at its target and shoots. | 34 |
| 3387 | [`burst_debris_update`](../../../src/levels/07_siberius/burst_debris_update.c) | Per-frame update for moby class 3387: a burst effect that spawns nine short-lived pieces and then goes away. | 1 |
| 3388 | [`timed_trigger_slots_update`](../../../src/levels/07_siberius/entity_tick_timers.c) | Per-frame update for moby class 3388: when each of up to eight conditions is met, it triggers the linked object once. | 1 |
| 3396 | [`launcher_sequence_update`](../../../src/levels/07_siberius/launcher_sequence_update.c) | Per-frame update for moby class 3396. | 4 |
| 3613 | [`spark_trail_shot_update`](../../../src/levels/07_siberius/spark_trail_shot_update.c) | Moves a shot with a trail of sparks and, when it hits something, turns it into a fading impact effect. | made by code |
| 3624 | [`beam_update`](../../../src/levels/07_siberius/beam_update.c) | Updates the beam: fades it in, then fades it out and removes it. While alive it spins, draws itself and hurts what it touches. | made by code |
| 3632 | [`platform_update`](../../../src/levels/07_siberius/platform_update.c) | Updates the moving platform: starts it up, moves it along its path and makes it pulse in colour. | 1 |
| 3660 | [`siberius_turret_update`](../../../src/levels/07_siberius/siberius_turret_update.c) | Updates the turret: sets itself up, plays its shot animation, then fires a projectile at regular intervals. | 4 |
| 3666 | [`homing_bomb_update`](../../../src/levels/07_siberius/beam_update.c) | Updates the homing bomb: it flies toward the player and, when it touches something, explodes with a sound and damage, then waits to be reset. | 3 |
| 3679 | [`boss_update`](../../../src/levels/07_siberius/boss_update.c) | **The Unknown Thief**. Updates the boss. It runs the boss's states: waiting, intro, walking, several attacks, taking hits and the final death, and keeps its parts up to date every frame. | 1 |
| 3756 | [`moby_update_unless_paused`](../../../src/levels/07_siberius/flag_block_clear.c) | Updates the object with the standard code, unless a global flag is set, in which case it only marks the object. | 1 |
| 3943 | [`siberius_trigger_update`](../../../src/levels/07_siberius/siberius_trigger_update.c) | Updates a Siberius trigger object (moby class 3943): waits for a touch, plays an effect and sound once, then removes itself after a timer. | 1 |
| 4569, 4570, 4571, 4572, 4573 | [`siberius_ship_update`](../../../src/levels/07_siberius/siberius_ship_update.c) | Main update for the Siberius ship objects (moby classes 4569 to 4573): starts them, runs the ride along the path, and plays the final crash sequence. | 10 |
| 4776 | [`siberius_debris_update`](../../../src/levels/07_siberius/siberius_debris_update.c) | Updates a falling Siberius debris piece (moby class 4776): it drifts down, hurts what it touches, then bursts into an effect and disappears. | 344 |
| 4844 | [`snowfall_update`](../../../src/levels/07_siberius/snowfall_update.c) | Makes snow fall around the hero, with a stronger burst when the hero moves fast or is in a snow zone. | 1 |
| 4853 | [`level_hook_update`](../../../src/levels/07_siberius/level_hook_update.c) | Per-frame update for moby class 4853; it just calls the level's own update code. | 1 |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 11 | [`megacorp_vendor_update`](../../../src/levels/shared/gameplay/objects/megacorp_vendor_update.c) | **Megacorp Vendor** \*. Updates the Megacorp Vendor: pulses its glow, and when the hero stands close and presses the button, starts the vendor menu. | 3 |
| 500, 501, 505, 511 | [`CrateUpdate`](../../../src/game/gameplay/crate_update.c) | **Crate** \*. Updates a crate each frame. It handles hits, breaking, detonating, and coming back after a while. | 73 |
| 758 | [`swingshot_node_update`](../../../src/levels/shared/gameplay/objects/swingshot_node_update.c) | **Swingshot Node** \*. Updates a Swingshot node moby: sets it up, aims it at the hero, shoots sparks, and re-arms it when its trigger turns on. | 3 |
| 805 | [`checkpoint_trigger_update`](../../../src/levels/shared/gameplay/level/checkpoint_trigger_update.c) | **Spawn Point** \*. Applies a regional activation trigger and records its checkpoint flags. | 4 |
| 832 | [`visibomb_missile_watcher_update`](../../../src/levels/shared/weapons/visibomb_missile_watcher_update.c) | Marks the object not drawable, finds the first object of the global list with id 0xAC and counts one more frame in the object's state; checks the sixteen-byte regions of the state against the target's position and releases the count as soon as one holds. | 1 |
| 1134 | [`platinum_bolt_update`](../../../src/levels/shared/gameplay/objects/platinum_bolt_update.c) | **Platinum Bolt** \*. Updates the Platinum Bolt: it floats and spins, throws off sparkles, and is collected when the hero touches it. | 2 |
| 2487 | [`lamp_controller_update`](../../../src/levels/shared/math/math_random_curved_scale.c) | **Scenery Ship** \*. State machine of the controller object that owns a group id list. | 5 |
| 3061 | [`elevator_l02_update`](../../../src/levels/shared/gameplay/objects/elevator_update.c) | Runs an elevator. It moves between its stops, changes direction when the player stands on it or calls it, and plays a sound while moving. | 1 |
| 3168 | [`teleporter_l02_update`](../../../src/levels/shared/gameplay/objects/teleporter_update_2.c) | **Teleporter** \*. Run the control's activation, orbit and captured-object transition states. | 3 |
| 3171 | [`collectible_pickup_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Updates a collectible pickup: when the player touches it, it is marked as collected and the counters go up. | 3 |
| 3174 | [`rotating_parts_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Updates an object made of several parts that spin, and keeps its parts turning. | 13 |
| 3305 | [`color_l00_fade_update`](../../../src/levels/shared/moby/moby_pulse_axis_scale.c) | Fades a group of lights or objects between two colors over time, and passes the new color to every object in the group. | 2 |
| 3325 | [`pulsing_glow_update`](../../../src/levels/shared/effects/light/pulsing_glow_update.c) | Pulsing glow marker: spins a phase stored in its record, derives a pulsing alpha from it and, while the distance test passes, spawns a 0xC0-tick light effect with that colour. | 28 |
| 4769 | [`effect_l07_spawner_update`](../../../src/levels/shared/particles/spawn/part_spawn_falling_puff.c) | Updates a moby that breaks (class 4769): it waits for a hit, then flies into pieces and is deleted. | 4 |
| 4909 | [`lens_flare_update`](../../../src/levels/shared/moby/moby_place_part_from_direction.c) | Updates the lens flare object. | 1 |

## Other files

| File | What is in it |
|---|---|
| [`beam_get_end_points.c`](../../../src/levels/07_siberius/beam_get_end_points.c) | Gets the world positions of the two ends of the beam, following its support object if it has one |
| [`beam_spawn.c`](../../../src/levels/07_siberius/beam_spawn.c) | Spawns a beam object (moby class 3624) at the owner, running from the first point to the second and optionally attached to a support object |
| [`boss_fire_beam_attack.c`](../../../src/levels/07_siberius/boss_fire_beam_attack.c) | Fires a beam from the boss toward its target: works out the line, stops it at the first thing in the way, and spawns the beam object |
| [`boss_move_toward_target.c`](../../../src/levels/07_siberius/boss_move_toward_target.c) | Moves the boss toward its target point, either riding its platform or facing the player, with limited speed |
| [`boss_place_attached_parts.c`](../../../src/levels/07_siberius/boss_place_attached_parts.c) | Places each of the four attached parts relative to the object |
| [`boss_start_move_tier.c`](../../../src/levels/07_siberius/boss_start_move_tier.c) | Starts the boss's moving state: clears flags on it and its two helpers, remembers the target, and sets the timers for the given tier |
| [`draw_segmented_beam.c`](../../../src/levels/07_siberius/draw_segmented_beam.c) | Draws the glowing beam between its two end points: a flat strip along it plus a string of sprites that spin and fade with the beam's strength |
| [`enemy_choose_action.c`](../../../src/levels/07_siberius/enemy_choose_action.c) | Picks the enemy's next action from its current phase and a random roll, and sets up the timer and handlers for it |
| [`entity_draw_glow_disc.c`](../../../src/levels/07_siberius/entity_draw_glow_disc.c) | Draws a glowing disc at the object's position, with colours that change with its state |
| [`entity_finish_update.c`](../../../src/levels/07_siberius/entity_finish_update.c) | Finishes the entity's frame: counts up its timer, saves its old position and hands it to the shared launcher |
| [`entity_handle_death_or_respawn.c`](../../../src/levels/07_siberius/entity_handle_death_or_respawn.c) | Handles the entity's death: stops its sound, spawns an explosion and flying pickups, then respawns it with one life fewer or removes it |
| [`entity_move_to_tracked_height.c`](../../../src/levels/07_siberius/entity_move_to_tracked_height.c) | Follow the camera height between the moby's home and the hero, never under the floor |
| [`entity_ride_platform_snap_height.c`](../../../src/levels/07_siberius/entity_ride_platform_snap_height.c) | With no platform recorded at +0x314, probe from 2 above to 3 below the object and record a hit object whose flags have bit 1; otherwise carry the object along with its platform (states 7 and 11 use coll_apply_push_to_object) and, in mode 3, recompute its height on it |
| [`entity_send_and_shrink.c`](../../../src/levels/07_siberius/entity_send_and_shrink.c) | Sends an idle entity to a new spot and shrinks it to a tenth of its size, ready to be launched |
| [`entity_spawn_particle_pair.c`](../../../src/levels/07_siberius/entity_spawn_particle_pair.c) | Emit two particles at opposite local offsets, including platform motion |
| [`flyer_steer.c`](../../../src/levels/07_siberius/flyer_steer.c) | Works out where a flying enemy should drift next |
| [`fuse_tick_explode.c`](../../../src/levels/07_siberius/fuse_tick_explode.c) | Counts the object's fuse down. When it runs out the object explodes with a sound and effect and resets |
| [`gfx_draw_fading_beam_pair.c`](../../../src/levels/07_siberius/gfx_draw_fading_beam_pair.c) | Draws a glowing beam effect that fades its colours over time, with a few sparks at the object |
| [`group_entity_base_update.c`](../../../src/levels/07_siberius/group_entity_base_update.c) | Sets up the group entity on its first frame, then keeps its sound, alert checks and platform following going |
| [`group_launch_members.c`](../../../src/levels/07_siberius/group_launch_members.c) | Launches every member of the object's group away from it at a fixed speed |
| [`group_spawn_member_effect.c`](../../../src/levels/07_siberius/group_spawn_member_effect.c) | Picks an active moby from the group at pvars +0x184 and, if there is one, plays sound 5 and launches it as a homing bomb from this moby's joint 0, using the mount record's value at +0x38 plus 0.5 (probably its speed) |
| [`hero_decide_state_transition.c`](../../../src/levels/07_siberius/hero_decide_state_transition.c) | Looks at the buttons and the world each frame and decides when the hero should switch to a new state |
| [`hero_queue_action_from_input.c`](../../../src/levels/07_siberius/hero_queue_action_from_input.c) | Reads the newest button command and starts the matching hero action, such as an attack, a hover or a ledge grab |
| [`hero_set_move_state.c`](../../../src/levels/07_siberius/hero_set_move_state.c) | Changes the player's action, initializes its movement parameters and selects animation |
| [`hero_update_state_machine.c`](../../../src/levels/07_siberius/hero_update_state_machine.c) | Runs the hero's behaviour every frame for the current state, such as walking, jumping, swimming or falling |
| [`homing_bomb_init.c`](../../../src/levels/07_siberius/homing_bomb_init.c) | Sets up a newly spawned homing bomb: places it, remembers who made it, picks a random turn, and switches it to state 2 |
| [`homing_bomb_move_to_target.c`](../../../src/levels/07_siberius/homing_bomb_move_to_target.c) | Moves the homing bomb toward a target point with smooth speed changes and turns it to face the way it moves |
| [`homing_bomb_tick_fuse.c`](../../../src/levels/07_siberius/homing_bomb_tick_fuse.c) | Starts the homing bomb on its first update |
| [`joint_query_pose_effect.c`](../../../src/levels/07_siberius/joint_query_pose_effect.c) | Looks up a joint position and direction on the object and passes them, with the target and a power value, to an effect routine |
| [`lift_keep_height.c`](../../../src/levels/07_siberius/lift_keep_height.c) | Nudges the object up or down in small steps to stay level with the lift beside it |
| [`lock_on_tether_update.c`](../../../src/levels/07_siberius/lock_on_tether_update.c) | Per-frame update of the lock-on tether: picks up to two targets, lays out the twenty-point chain with waves and collision, and spawns sparks |
| [`moby_get_pos_rel_parent.c`](../../../src/levels/07_siberius/moby_get_pos_rel_parent.c) | Turns the stored position into one relative to the parent part, or copies it directly when there is no parent |
| [`moby_start_timer_state.c`](../../../src/levels/07_siberius/moby_start_timer_state.c) | Starts a timer on the object: stores how fast it counts down for the given length, then switches the object to state 1 |
| [`moby_store_attached_pos.c`](../../../src/levels/07_siberius/moby_store_attached_pos.c) | Stores a position for the object, adjusted by its parent part when it has one |
| [`part_scatter_around_camera.c`](../../../src/levels/07_siberius/part_scatter_around_camera.c) | Scatter 200 particles around the camera target, then set the moby's position 4 ahead of it |
| [`part_spawn_between_points_depth_push.c`](../../../src/levels/07_siberius/part_spawn_between_points_depth_push.c) | Spawns an effect between two points, pushing it forward and back along the depth axis by 40 percent of the gap between them |
| [`part_spawn_snow.c`](../../../src/levels/07_siberius/part_spawn_snow.c) | Creates one falling snow particle at source position with source random size, color and spin |
| [`path_reset_follower_to_point.c`](../../../src/levels/07_siberius/path_reset_follower_to_point.c) | Resets the object and snaps it to its current path point |
| [`ship_attach_parts.c`](../../../src/levels/07_siberius/ship_attach_parts.c) | Keeps the two parts attached to the object in place: copies position and rotation to the first and places the second using the object transform |
| [`ship_build_joint_pointers.c`](../../../src/levels/07_siberius/ship_build_joint_pointers.c) | Briefly moves the object to its saved start position to build its attached joint pointers, then puts its real position back |
| [`ship_move_riders_along_path.c`](../../../src/levels/07_siberius/ship_move_riders_along_path.c) | Moves the five path riders along their path every frame and updates their sounds and effects |
| [`ship_run_sequence_events.c`](../../../src/levels/07_siberius/ship_run_sequence_events.c) | Runs the 16 scripted events of the Siberius ship sequence |
| [`ship_start_chain.c`](../../../src/levels/07_siberius/ship_start_chain.c) | Starts the chain of the object's group: the rates at +0x1A0/+0x1A4 from 1 / the length of record g_path_l07_table[state + 0x90] (its points at +0x10 and +0x20), then for i = 1 to 4 every entity of the group whose class is 0x11D9 + i: shown, scaled like the object, its time accumulated from g_ship_chain_time_offsets, stored as member i and set up |
| [`ship_start_second_phase.c`](../../../src/levels/07_siberius/ship_start_second_phase.c) | Starts the second phase of the object: its two position vectors, the shared timer record, the effect call and the camera-facing vector, then raises bit 2 of every record of the group |
| [`ship_update_attached_parts.c`](../../../src/levels/07_siberius/ship_update_attached_parts.c) | Creates the two side parts and the top attachment of a Siberius ship and keeps them attached to its body every frame |
| [`shooter_entity_base_update.c`](../../../src/levels/07_siberius/shooter_entity_base_update.c) | Initialize the entity, handle nearby collision targets, and update its animation |
| [`shooter_entity_base_update_b.c`](../../../src/levels/07_siberius/shooter_entity_base_update_b.c) | Initialize the entity, handle nearby collision targets, and update its animation |
| [`siberius_gun_update_aim.c`](../../../src/levels/07_siberius/siberius_gun_update_aim.c) | Updates a Siberius gun enemy: turns its body and head joints to face the player within limits |
| [`snow_emitter_update_effect.c`](../../../src/levels/07_siberius/snow_emitter_update_effect.c) | Moves the snowfall effect along with a path rider: samples a path (index at pvars +0x14 of the snowfall object) 45 units past `path_distance` (probably wrapped at 1000) and hands that point to the emitter data at pvars +0x20; Places four marker points around the level object, scaled and turned to match the object it follows |
| [`steer_toward_target.c`](../../../src/levels/07_siberius/steer_toward_target.c) | Moves the object smoothly toward its target point (relative to the platform it rides, if any) and eases its turning angles |
| [`swing_update_yaw.c`](../../../src/levels/07_siberius/swing_update_yaw.c) | Swings the object's yaw back and forth: adds the step to a swing angle and sets the yaw around its rest yaw |
| [`update_collision_ring.c`](../../../src/levels/07_siberius/update_collision_ring.c) | Draws a ring-shaped wave around the object, hurts whatever it touches and throws sparks off the ring |
| [`update_phased_damage_state.c`](../../../src/levels/07_siberius/update_phased_damage_state.c) | Updates a Siberius enemy that has several health stages |
