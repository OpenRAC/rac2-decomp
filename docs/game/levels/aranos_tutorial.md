# Aranos: Flying Lab (level 0)

The first level. The hero moves through the flying base with lifts and vents, and the level teaches the controls. It ends when the thief gets away.

The code is in [`src/levels/00_aranos_tutorial/`](../../../src/levels/00_aranos_tutorial) (20 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Missions

| Mission | In the list when | Done when |
|---|---|---|
| Infiltrate the flying base | from the start | scene 34 has played |
| Escape the thief's security robots | scene 34 has played | never by itself |

## Enemies in the Monsterpedia

| Name | Class | Placed |
|---|---|---|
| MSR I - Chainsaw Model | 2827 | 31 |
| MSR II - Flamethrower Model | 2826 | 14 |
| Blade Ball | 2460 | 13 |

## Blade Ball (2460)

`path_walker_update` and its shared helpers (`flyer_init_check_death`, `flyer_tick_timers`). `behavior` is the plan, `state`
the step it is in.

| Behavior | What it does |
|---|---|
| 0, 1 | turns on its place; goes to 2 when it sees its target |
| 2 | attacks; back to 1 when the target is out of sight |
| 3 | a hit threw it: it explodes when that killed it, else it goes back to 2 or waits |

| State | What it does | Goes on when |
|---|---|---|
| 1 | bobs up and down | 26 ticks are over |
| 4 | comes out of its place on a path | the path is at its end |
| 5 | goes to the hero | it is nearer than 1.3 metres |
| 7 | waits | 30 ticks are over |
| 6 | opens its blades | the animation is over |
| 8 | spins; each of its 4 blades can hit | it hit the hero, or he is away and 120 ticks are over |
| 9, 10 | stops, closes the blades | the animation is over: back to 5 |

## The two scenes

`aranos_controller_update` runs two scenes with objects that hold the wings of other mobys (`enemy_spawn_child_parts`). In the
first one it opens two doors at frame 223. It counts itself in the table of things that were done, so the
doors stay open when the player comes back.

## Help messages

`tutorial_prompt_trigger_update` tests cuboids and plays one voice line in each, only once. For the crate with health it
uses the distance: 10 metres when the hero is hurt, 1 metre when he is not. Two more cuboids are the vents that lift
the hero (`g_hero.vent_updraft`).

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 2460 | [`path_walker_update`](../../../src/levels/00_aranos_tutorial/aranos_spark_spawn.c) | **Blade Ball**. Updates a path-following enemy that idles, walks toward the player, reacts to hits and explodes when destroyed. | 13 |
| 2752 | [`ring_of_light_update`](../../../src/levels/00_aranos_tutorial/ring_of_light_update.c) | Moves a ring of light along its heading and resets it after a while, and sprays sparks when the player is close. | 4 |
| 2753 | [`UpdateAranosVerticalLift`](../../../src/levels/00_aranos_tutorial/update_aranos_vertical_lift.c) | Moves the lift between its two heights and updates its child object and looping sound. | 1 |
| 2754 | [`UpdateAranosLift`](../../../src/levels/00_aranos_tutorial/update_aranos_lift.c) | Moves the lift between its two heights and updates its child and looping sound. | 1 |
| 2757 | [`triggered_push_update`](../../../src/levels/00_aranos_tutorial/triggered_push_update.c) | Waits for a trigger, then pushes the object along its heading for about 100 frames and removes it. | 2 |
| 2758 | [`aranos_drift_update`](../../../src/levels/00_aranos_tutorial/aranos_spark_spawn.c) | Once its flag is set, drifts the object along its heading for 100 frames, then removes it. | 2 |
| 2759 | [`triggered_turn_update`](../../../src/levels/00_aranos_tutorial/triggered_turn_update.c) | Turns the object by a set angle when triggered, with a sound and an optional camera cut, then settles at the final angle. | 3 |
| 2760 | [`random_turner_update`](../../../src/levels/00_aranos_tutorial/aranos_spark_spawn.c) | Slowly turns the object to random angles and pauses between turns. | 1 |
| 2761, 3082, 3083, 3084, 3085, 3585 and 1 more | [`aranos_spark_burst_update`](../../../src/levels/00_aranos_tutorial/aranos_spark_spawn.c) | Spawns a burst of sparks around the object, then fades them until the timer runs out. | 7 |
| 2762 | [`UpdateAranosButtonLift`](../../../src/levels/00_aranos_tutorial/update_aranos_button_lift.c) | Moves the lift between its top and bottom heights when the player steps on its button, with a blinking light and a looping sound. | 1 |
| 2779 | [`UpdatePairedSparkEmitter`](../../../src/levels/00_aranos_tutorial/update_paired_spark_emitter.c) | Spawns glowing exhaust particles behind the object while it is active. | 9 |
| 2882 | [`moby_init_on_first_frame_a`](../../../src/levels/00_aranos_tutorial/tutorial_draw_aim_marker_sprite.c) | Marks the object as ready on its first frame by setting a flag. | 1 |
| 2885 | [`moby_init_on_first_frame_b`](../../../src/levels/00_aranos_tutorial/tutorial_draw_aim_marker_sprite.c) | Marks the object as ready on its first frame by setting a flag. | 2 |
| 2893 | [`moby_init_on_first_frame_c`](../../../src/levels/00_aranos_tutorial/tutorial_draw_aim_marker_sprite.c) | Marks the object as ready on its first frame by setting a flag. | 1 |
| 2898 | [`moby_init_on_first_frame_d`](../../../src/levels/00_aranos_tutorial/tutorial_draw_aim_marker_sprite.c) | Marks the object as ready on its first frame by setting a flag. | 1 |
| 2899 | [`moby_init_on_first_frame_e`](../../../src/levels/00_aranos_tutorial/tutorial_draw_aim_marker_sprite.c) | Marks the object as ready on its first frame by setting a flag. | 1 |
| 3074 | [`moby_init_on_first_frame_f`](../../../src/levels/00_aranos_tutorial/tutorial_draw_aim_marker_sprite.c) | Marks the object as ready on its first frame by setting a flag. | 1 |
| 3106 | [`tutorial_prompt_trigger_update`](../../../src/levels/00_aranos_tutorial/tutorial_draw_aim_marker_sprite.c) | Shows tutorial help prompts when the hero reaches the matching trigger area, and locks interaction while a prompt is up. | 1 |
| 3135 | [`moby_init_on_first_frame_g`](../../../src/levels/00_aranos_tutorial/tutorial_draw_aim_marker_sprite.c) | Marks the object as ready on its first frame by setting a flag. | 1 |
| 3164 | [`particle_burst_emitter_update`](../../../src/levels/00_aranos_tutorial/tutorial_draw_aim_marker_sprite.c) | Emits bursts of small particles from the object, waiting a random time between bursts. | 7 |
| 3211 | [`hero_proximity_value_update`](../../../src/levels/00_aranos_tutorial/tutorial_draw_aim_marker_sprite.c) | Sets a global value to 30 when the hero is inside the area, otherwise to 95. | 1 |
| 3290 | [`part_spawn_three_bursts`](../../../src/levels/00_aranos_tutorial/tutorial_draw_aim_marker_sprite.c) | Spawns three particle bursts at the object. | 4 |
| 3859 | [`aranos_controller_update`](../../../src/levels/00_aranos_tutorial/tutorial_draw_aim_marker_sprite.c) | Updates the Aranos controller object, which runs the two scripted camera and object sequences. | 1 |
| 3950 | [`trigger_zone_update_l00`](../../../src/levels/00_aranos_tutorial/trigger_zone_update.c) | Waits for the player to enter the trigger zone, checks the required items, and fires the linked actions. | 3 |
| 4419 | [`hit_flash_update_l00`](../../../src/levels/00_aranos_tutorial/hit_flash_update.c) | Spawns a small flash effect where the object hits something, then removes itself. | 27 |
| 4857 | [`linked_pair_watcher_update`](../../../src/levels/00_aranos_tutorial/linked_pair_watcher_update.c) | Waits until the two linked objects are gone, then plays a spark effect and removes itself. | 3 |
| 4912 | [`aranos_launch_update`](../../../src/levels/00_aranos_tutorial/aranos_launch_update.c) | State machine for the launch object: drives its child along a path, then hands off to the next state. | 1 |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 500, 501, 511 | [`CrateUpdate`](../../../src/game/gameplay/crate_update.c) | **Crate** \*. Updates a crate each frame. It handles hits, breaking, detonating, and coming back after a while. | 61 |
| 679 | [`hero_steer_along_rail_paths`](../../../src/levels/shared/hero/hero_steer_along_rail_paths.c) | Measures the rail paths once, then pulls the hero along the nearest path while the hero is riding it. | 1 |
| 805 | [`checkpoint_trigger_update`](../../../src/levels/shared/gameplay/level/checkpoint_trigger_update.c) | **Spawn Point** \*. Applies a regional activation trigger and records its checkpoint flags. | 4 |
| 832 | [`visibomb_missile_watcher_update`](../../../src/levels/shared/weapons/visibomb_missile_watcher_update.c) | Marks the object not drawable, finds the first object of the global list with id 0xAC and counts one more frame in the object's state; checks the sixteen-byte regions of the state against the target's position and releases the count as soon as one holds. | 1 |
| 2329 | [`cam_override_moby_update`](../../../src/levels/shared/gameplay/objects/cam_override_moby_update.c) | Starts the settings override when the player gets close and its condition is met, and undoes it again when the condition stops being true. | 8 |
| 2503 | [`target_follower_update_l00`](../../../src/levels/shared/moby/target_follower_update.c) | Per-frame update of the moby class 2503 object: it waits for its group, spawns a helper moby, then follows the target and blows up when hit. | 2 |
| 2616 | [`tracked_state_update`](../../../src/levels/shared/gameplay/objects/hypnomatic_update.c) | State 0: unless the first two words of pvars are both -1, sets byte +0x30 to 0xFF, starts the track at pvars+0x30 and goes to state 1. | 6 |
| 2755 | [`proximity_trigger_update`](../../../src/levels/shared/effects/owner_effect_draw_active.c) | Per-frame update of a trigger object. | 2 |
| 2756 | [`gate_update_l00`](../../../src/levels/shared/gameplay/objects/gate_update.c) | Updates a gate: opens when the player is near, closes again, and breaks if a linked object is destroyed. | 4 |
| 2826 | [`flying_enemy_update_l00`](../../../src/levels/shared/enemies/flying_enemy_update.c) | **MSR II - Flamethrower Model**. Per-frame update of a flying enemy. It idles, hovers and chases the player, takes hits, and crashes and explodes when its health runs out. | 14 |
| 2827 | [`robot_update`](../../../src/game/enemies/robot_update.c) | **MSR I - Chainsaw Model**. Updates a robot enemy of moby class 2827: chooses what it does from its state, chases and attacks the player, and blows up when destroyed. | 31 |
| 2881 | [`effect_moby_start`](../../../src/levels/shared/gameplay/objects/wave_line_update.c) | Marks the object as started and raises the high bit of its flag word, once. | 1 |
| 2897 | [`moby_activate_once`](../../../src/levels/shared/render/gfx_init_large_sprite_packet.c) | Switches a moby on the first time it runs. | 1 |
| 3148 | [`sweeping_scale_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Slides an object back and forth along one axis and shrinks it near both ends. | 55 |
| 3171 | [`collectible_pickup_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Updates a collectible pickup: when the player touches it, it is marked as collected and the counters go up. | 7 |
| 3174 | [`rotating_parts_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Updates an object made of several parts that spin, and keeps its parts turning. | 2 |
| 3212 | [`object_group_toggle_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Switches a group of objects on and off in two steps, waiting for the level data each time. | 11 |
| 3305 | [`color_fade_update_l00`](../../../src/levels/shared/moby/moby_pulse_axis_scale.c) | Fades a group of lights or objects between two colors over time, and passes the new color to every object in the group. | 21 |
| 3358 | [`twin_trail_effect_update`](../../../src/levels/shared/effects/twin_trail_effect_update.c) | Grows the object with its parent and spawns two glowing trails each frame. | 51 |
| 3551 | [`trigger_linked_records_update`](../../../src/levels/shared/weapons/thief_weapon_update.c) | Turns a group of linked records on and off depending on whether one of two triggers is active. | 2 |
| 4853 | [`moby_update_via_shared_handler`](../../../src/levels/shared/gameplay/objects/stub_nop_3.c) | Update handler that just calls the shared update. | 1 |
| 4858 | [`lamp_update`](../../../src/levels/shared/gameplay/objects/lamp_update.c) | **Lamp** \*. Updates a Lamp: when it breaks it throws out a burst of sparks and then removes itself. | 18 |
| 4909 | [`lens_flare_update`](../../../src/levels/shared/moby/moby_place_part_from_direction.c) | Updates the lens flare object. | 1 |

## Other files

| File | What is in it |
|---|---|
| [`gfx_draw_scrolling_rings.c`](../../../src/levels/00_aranos_tutorial/gfx_draw_scrolling_rings.c) | Draws two rings of glowing points around the object that scroll slowly |
| [`hero_find_aim_target.c`](../../../src/levels/00_aranos_tutorial/hero_find_aim_target.c) | Target selection: the nearest visible candidate in front of the player within the aim cone |
| [`hero_set_move_state.c`](../../../src/levels/00_aranos_tutorial/hero_set_move_state.c) | Changes the player's action, initializes its movement parameters and selects animation |
| [`hero_tether_beam_update.c`](../../../src/levels/00_aranos_tutorial/hero_tether_beam_update.c) | Updates the player's tether beam: finds the best nearby target, locks on to it and animates the rope |
| [`menu_fill_entries_from_item_list.c`](../../../src/levels/00_aranos_tutorial/menu_fill_entries_from_item_list.c) | Fills the menu entry list from the saved item list and selects the entry that is currently chosen |
| [`tutorial_probe_points_update.c`](../../../src/levels/00_aranos_tutorial/tutorial_probe_points_update.c) | While the timer is in its window, builds four points around the 0xD54 moby and selects an object |
| [`tutorial_scene_objects_update.c`](../../../src/levels/00_aranos_tutorial/tutorial_scene_objects_update.c) | Sets up the scene objects each frame and draws the highlighted screen object for the current step |
