# Feltzin System: Thug Rendezvous (level 5)

A space level: the hero flies the ship and fights the ships of Thugs-4-Less. After the mission it offers challenges, chosen by the challenge controller.

The code is in [`src/levels/05_feltzin_system/`](../../../src/levels/05_feltzin_system) (28 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Missions

| Mission | In the list when | Done when |
|---|---|---|
| Defeat the Thug Ships | from the start | the player has the coordinates of Notak (level 6) |

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 3950 | [`item_trigger_update_l05`](../../../src/levels/05_feltzin_system/item_trigger_update.c) | Trigger zone that waits for the hero to step in, checks the required items, then plays the pickup or unlock sequence and removes itself. | 3 |
| 3955 | [`feltzin_enemy_a_update`](../../../src/levels/05_feltzin_system/feltzin_init_scene_objects.c) | Per-frame update. | 10 |
| 3958 | [`feltzin_enemy_b_update`](../../../src/levels/05_feltzin_system/feltzin_init_scene_objects.c) | Per-frame update. | 5 |
| 3969 | [`homing_helper_update`](../../../src/levels/05_feltzin_system/homing_helper_update.c) | Per-frame update of the small homing helper object: it follows its owner, curves toward the hero, drifts in a short flight, and ends by bursting and freeing itself. | made by code |
| 4341 | [`feltzin_enemy_c_update`](../../../src/levels/05_feltzin_system/feltzin_init_scene_objects.c) | Per-frame update. | 30 |
| 4355 | [`feltzin_challenge_controller_update`](../../../src/levels/05_feltzin_system/feltzin_challenge_controller_update.c) | Per-frame update. | 1 |
| 4378 | [`feltzin_target_spawner_update`](../../../src/levels/05_feltzin_system/feltzin_target_spawner_update.c) | State 0 waits for state_get_stored_pointer_value, then enters state 1. | 12 |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 2374 | [`space_pickup_home_and_heal`](../../../src/levels/shared/vehicles/space_pickup_home_and_heal.c) | Flies the pickup toward the player, shrinking as it nears, and heals the player when it is collected. | 1 |
| 2391 | [`space_enemy_move_and_fire`](../../../src/levels/shared/vehicles/space_enemy_move_and_fire.c) | Update of a space enemy. State 0 initializes it; states 1 and 2 move it, handle hits, fire at the target and keep its looping sound playing. | 15 |
| 2399 | [`space_spawn_enemy_wave`](../../../src/levels/shared/vehicles/space_spawn_enemy_wave.c) | On its first frame, spawns a wave of small enemies of three kinds around the spawner. | 6 |
| 2428 | [`space_enemy_aim_and_fire`](../../../src/levels/shared/vehicles/space_enemy_aim_and_fire.c) | Runs the object each frame, aiming at its target, firing and keeping its looping sound alive. | 5 |
| 3174 | [`rotating_parts_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Updates an object made of several parts that spin, and keeps its parts turning. | 18 |
| 3970 | [`moby_follow_point_route`](../../../src/levels/shared/moby/moby_follow_point_route.c) | Moves the object along a route of points each frame and restarts it from the route start when it is new. | 1 |
| 4031 | [`equipment_holder_update`](../../../src/levels/shared/gameplay/objects/equipment_holder_update.c) | Updates the equipment holder object (moby class 4031). | 1 |
| 4548 | [`nanotech_upgrade_update`](../../../src/levels/shared/gameplay/objects/nanotech_upgrade_update.c) | **Nanotech Upgrade** \*. Updates the Nanotech Upgrade pickup (moby class 4548). | 1 |

## Other files

| File | What is in it |
|---|---|
| [`aim_find_target_in_cone.c`](../../../src/levels/05_feltzin_system/aim_find_target_in_cone.c) | Target selection: the nearest visible candidate in front of the player within the aim cone |
| [`beam_draw_owned_records_b.c`](../../../src/levels/05_feltzin_system/beam_draw_owned_records_b.c) | Draws a two-layer beam from position to next and four glow sprites at origin and next for every interpolation record the object owns |
| [`beam_update_records.c`](../../../src/levels/05_feltzin_system/beam_update_records.c) | Moves every beam record this object owns toward the hero, releases finished ones, and shakes the camera the first time a beam hits the hero; Once the record has a target and the state+0x268 countdown is clear: casts a ray over five times the offset to the target (shaking the camera on a 0xFBF hit), emits three random particles from the object's origin and restarts the countdown at 4 |
| [`donor_transform_copy.c`](../../../src/levels/05_feltzin_system/donor_transform_copy.c) | Copies the donor record into the object: the header quadword, then the two transform rows that its mode selects, then the last row |
| [`draw_feltzin_combat_hud.c`](../../../src/levels/05_feltzin_system/draw_feltzin_combat_hud.c) | Scales a HUD position by the screen scale and rounds it to a whole pixel, adding offset when the display mode is 1; Returns a HUD label's y position scaled and rounded to a whole pixel; Draws the Feltzin combat HUD: wave and objective text, the timer, the health and ammo bars, the weapon icons and the corner sprites |
| [`draw_owned_beam_records.c`](../../../src/levels/05_feltzin_system/draw_owned_beam_records.c) | Draws a two-layer beam from position to next and four glow sprites at origin and next for every interpolation record the object owns |
| [`feltzin_challenge_reset_free_records.c`](../../../src/levels/05_feltzin_system/feltzin_challenge_reset_free_records.c) | Same reset, plus the shutdown of the two cached records; The moby's death timer: it ticks the stored time down and, once it reaches zero, fires the object's effect and takes the moby down, which it reports; Resets the shared spawn table and copies the mode record into the live one; and 1 more functions |
| [`feltzin_mission_clamp_save_counts.c`](../../../src/levels/05_feltzin_system/feltzin_mission_clamp_save_counts.c) | Caps each of the four mission counters at 127 and saves them in the save data |
| [`feltzin_mission_one_update.c`](../../../src/levels/05_feltzin_system/feltzin_mission_one_update.c) | Controls the first Feltzin mission: on the first frame it sets up the scene and points the nearby objects at a target, later it moves the camera and hands over to the reward code |
| [`feltzin_mission_three_update.c`](../../../src/levels/05_feltzin_system/feltzin_mission_three_update.c) | Controls the third Feltzin mission: sets up the scene once, then starts the reward |
| [`feltzin_mission_two_update.c`](../../../src/levels/05_feltzin_system/feltzin_mission_two_update.c) | Controls the second Feltzin mission: sets up the scene once, then starts the reward when the timer is done or reports a failure when the time runs out |
| [`feltzin_target_spawn_random.c`](../../../src/levels/05_feltzin_system/feltzin_target_spawn_random.c) | Spawns a target object at a random point of the given object and gives it a facing |
| [`hud_draw_feltzin_mission_reward.c`](../../../src/levels/05_feltzin_system/hud_draw_feltzin_mission_reward.c) | The shape of scaled_screen_coord in src/game/ui/menus/old_options_page_draw.c, with this level's display scale; label_y, the HUD label idiom for text and sprite label y coordinates (accepted 7 November 2026; one shared definition, `active` the literal 1 at every call); Draws the Feltzin System mission reward panel on the HUD: the two panel sprites, the title with the selected entry's number, a wrapped text box, the reward amount (or a different line when it is zero) and two option labels; and 1 more functions |
| [`hud_draw_feltzin_mission_sprites.c`](../../../src/levels/05_feltzin_system/hud_draw_feltzin_mission_sprites.c) | The shape of scaled_screen_coord in src/game/ui/menus/old_options_page_draw.c, with this level's display scale; label_y, the HUD label idiom for text and sprite label y coordinates (accepted 7 November 2026; one shared definition, `active` the literal 1 at every call); Draws the mission HUD sprites, including a fading timed icon with a counter |
| [`menu_draw_feltzin_mission_result.c`](../../../src/levels/05_feltzin_system/menu_draw_feltzin_mission_result.c) | MenuY with label_y's two dead handle tests, for the two sprite rows (allowed by owner ruling, 7 November 2026, as the dead-test helper); Scales a menu row's y position to a whole screen pixel, adding the adjustment when the display mode is 1; label_y: the accepted HUD label helper (src/levels/10_hrugis_cloud/draw_hrugis_mission_hud.c); and 2 more functions |
| [`menu_fill_item_list.c`](../../../src/levels/05_feltzin_system/menu_fill_item_list.c) | Fills the level's menu list from the global item list and sets the highlighted row to the currently selected item |
| [`object_step_along_direction.c`](../../../src/levels/05_feltzin_system/object_step_along_direction.c) | Moves the object by a step based on its speed, turned by its own direction, and adds that step to its position |
| [`tail_trail_spawn_burst.c`](../../../src/levels/05_feltzin_system/tail_trail_spawn_burst.c) | Takes a point 0.8 units behind the object (along its own axes), makes three copies with small random offsets and spawns one particle of each of three kinds from them, each with a random negative speed in the first velocity component |
| [`tail_trail_spawn_marks_a.c`](../../../src/levels/05_feltzin_system/tail_trail_spawn_marks_a.c) | Spawns three trail marks at the object's tail: copies the aimed vector three times, shrinks each and releases it with a random sideways drift |
| [`tail_trail_spawn_marks_b.c`](../../../src/levels/05_feltzin_system/tail_trail_spawn_marks_b.c) | Spawns three trail marks at the object's tail: copies the aimed vector three times, shrinks each and releases it with a random sideways drift |
| [`tether_update_lock_on.c`](../../../src/levels/05_feltzin_system/tether_update_lock_on.c) | Updates the lock-on tether chain |
| [`update_feltzin_gate_course.c`](../../../src/levels/05_feltzin_system/update_feltzin_gate_course.c) | Mission 3 of the Feltzin dispatcher: gates (class 0x114A) are spawned along the selected path, two at a time, each facing along the path |
| [`update_feltzin_mission_reward.c`](../../../src/levels/05_feltzin_system/update_feltzin_mission_reward.c) | Once per mission slot: pays the bolt reward for this completion (the table's column is capped at the third, times ten when g_extras_unlocked_flag is set), then waits for the prompt's buttons |
