# Hrugis Cloud: Deep Space Disposal (level 10)

A space level at the Deep Space Disposal. It has a race through rings, waves of enemies, and a big ship as the last enemy.

The code is in [`src/levels/10_hrugis_cloud/`](../../../src/levels/10_hrugis_cloud) (36 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Missions

| Mission | In the list when | Done when |
|---|---|---|
| Meet Fizzwidget at Deep Space Disposal Facility | the player has the coordinates of Hrugis Cloud (level 10) | scene 104 has played |
| Disable the Disposal Facility's defenses | scene 104 has played | the player has the coordinates of Todano (level 12) |

## The big ship (3973)

`hrugis_boss_update`. State 1 flies with two objects that hang from it and aim at the player's ship. It makes light smoke under
25 health and dark smoke under 15. When it is beaten it drops both with an explosion (state 2), and a new part of it flies in
along a curve and gets ready; then it is back in state 1.

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 3262 | [`hrugis_beam_update`](../../../src/levels/10_hrugis_cloud/hrugis_beam_update.c) | Update of the beam moby. It starts up, then each frame it follows a joint of its target moby, slowly turns around its own axis and draws the beam. | 16 |
| 3950 | [`trigger_l10_zone_update`](../../../src/levels/10_hrugis_cloud/trigger_zone_update.c) | Update of a trigger moby that waits for the player to step into it. It then checks the conditions, plays the short sequence and gives the player the item, then removes itself. | 2 |
| 3973 | [`hrugis_boss_update`](../../../src/levels/10_hrugis_cloud/hrugis_boss_update.c) | Update of the Hrugis boss moby. It floats and bobs, carries two objects and throws out smoke. When it is hit it drops them and sends a child flying along a curve at the player, then waits for it to land. | 6 |
| 3974 | [`hanging_object_update`](../../../src/levels/10_hrugis_cloud/hrugis_get_boss_difficulty.c) | Update of a hanging object carried by the boss. It copies the position of its parent and aims its joints at the target when the boss is active. | made by code |
| 3981 | [`cloud_puff_update`](../../../src/levels/10_hrugis_cloud/hrugis_get_boss_difficulty.c) | Update step of the cloud object: the state byte at +0x20 picks the step (0 re-arms the object and queues its effect, 1 spawns it), and the object's own record in the shared table g_sound_state is then looked up before its effect of kind 0xF8D is created. | 8 |
| 3982 | [`mission_target_ship_update`](../../../src/levels/10_hrugis_cloud/mission_target_ship_update.c) | Per-frame update of the class 3982 ship: on the first frame it starts up, afterwards it plays its hit reaction, keeps its sound effect alive and leaves trail marks. | 30 |
| 4362 | [`pulsing_l10_light_update`](../../../src/levels/10_hrugis_cloud/hrugis_get_boss_difficulty.c) | Update of the pulsing light: sets it up once loading is ready, then pulses its color between dim grey and white. Probably hidden on level 10 while level_get_pending_value returns 2. | 32 |
| 4437 | [`UpdateHrugisController`](../../../src/levels/10_hrugis_cloud/update_hrugis_controller.c) | Update of the Hrugis mission controller. State 0 sets up the mission state, its callbacks and the controller's timers, finds the first record of g_ship_items_l10 with both fields set and loads the saved completion counts. | 1 |
| 4537 | [`cloud_sparkle_field_update`](../../../src/levels/10_hrugis_cloud/cloud_sparkle_field_update.c) | Two-state update. | 1 |
| 4552 | [`cloud_body_update`](../../../src/levels/10_hrugis_cloud/cloud_check_object_blocked.c) | Two-state update of a cloud body with a kind-0x11CD partner. | 2 |
| 4553 | [`cloud_puff_startup_update`](../../../src/levels/10_hrugis_cloud/mission_first_update.c) | Two-state start-up for a cloud puff: state 0 lays the record at +0x10 out (position reset, colour limits, the builder call, its handle in the $gp variable), and states 0 and 1 both fade the +0xF8 value down; anything else goes straight to the update. | 1 |
| 4885, 4903, 4904 | [`cloud_object_update`](../../../src/levels/10_hrugis_cloud/cloud_object_update.c) | Update of a cloud object spawned by cloud_spawn_object. | made by code |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 3970 | [`moby_follow_point_route`](../../../src/levels/shared/moby/moby_follow_point_route.c) | Moves the object along a route of points each frame and restarts it from the route start when it is new. | 1 |
| 3987 | [`flying_l10_enemy_update`](../../../src/levels/shared/enemies/flying_enemy_update_2.c) | Update for moby class 3987, a flying enemy. It attacks, picks a live target and keeps its sound going. | 20 |
| 4031 | [`equipment_holder_update`](../../../src/levels/shared/gameplay/objects/equipment_holder_update.c) | Updates the equipment holder object (moby class 4031). | 1 |

## Other files

| File | What is in it |
|---|---|
| [`cloud_destroy_leftover_objects.c`](../../../src/levels/10_hrugis_cloud/cloud_destroy_leftover_objects.c) | Removes the leftover effect and decoration objects of several classes from the object list |
| [`cloud_drop_reward.c`](../../../src/levels/10_hrugis_cloud/cloud_drop_reward.c) | Select an available reward kind, update the per-kind and total spawn counts, and optionally roll an additional reward using the current level chance |
| [`cloud_probe_object_obstacle.c`](../../../src/levels/10_hrugis_cloud/cloud_probe_object_obstacle.c) | Probes ahead of a cloud object and sets its drift: along the ship's heading if the ship is in the way, otherwise a default push |
| [`cloud_spawn_object.c`](../../../src/levels/10_hrugis_cloud/cloud_spawn_object.c) | Spawns one of three cloud classes (0x1315, 0x1328, 0x1327) at a random start point from g_cloud_start_points, jittered by +-5 on each axis, with a random orientation and timer |
| [`draw_fading_hud_icon_pairs.c`](../../../src/levels/10_hrugis_cloud/draw_fading_hud_icon_pairs.c) | The shape of scaled_screen_coord in src/game/ui/menus/old_options_page_draw.c, with this level's display scale; label_y, the HUD label idiom for text and sprite label y coordinates (accepted 7 November 2026; one shared definition, `active` the literal 1 at every call); Draws the HUD icon pairs (and the fading counter) used by the mission screens |
| [`draw_hrugis_beam_effect.c`](../../../src/levels/10_hrugis_cloud/draw_hrugis_beam_effect.c) | Draws the beam from the moby to a joint of its target moby: two scrolling layers (each frame one of two textures at random) and a wider glow, each a quad either side of the line facing g_view_origin_vec, then two sprites at the far end |
| [`draw_hrugis_mission_hud.c`](../../../src/levels/10_hrugis_cloud/draw_hrugis_mission_hud.c) | The shape of scaled_screen_coord in src/game/ui/menus/old_options_page_draw.c, with this level's display scale; label_y, the HUD label idiom for text and sprite label y coordinates (accepted 7 November 2026; one shared definition, `active` the literal 1 at every call); Draws the mission HUD each frame: the mission text, the health and ammo bars, the weapon icons and the corner sprites |
| [`gadget_update_lock_on_tether.c`](../../../src/levels/10_hrugis_cloud/gadget_update_lock_on_tether.c) | Update of the lock-on tether |
| [`hrugis_drop_reward.c`](../../../src/levels/10_hrugis_cloud/hrugis_drop_reward.c) | Drops a reward at the object: one roll in four picks a kind (an unavailable kind falls back to another drop) |
| [`hrugis_finish_mission_reward.c`](../../../src/levels/10_hrugis_cloud/hrugis_finish_mission_reward.c) | Stops the owner's effect |
| [`hrugis_launch_child_on_curve.c`](../../../src/levels/10_hrugis_cloud/hrugis_launch_child_on_curve.c) | Creates a small flying object next to the nearest of four marked spots and sets up the curved path it will follow towards the player |
| [`hrugis_play_carried_flash.c`](../../../src/levels/10_hrugis_cloud/hrugis_play_carried_flash.c) | When the target is close enough, plays a sound and a green flash on both carried objects, then waits a random time before it can happen again |
| [`hrugis_take_boss_flag_a.c`](../../../src/levels/10_hrugis_cloud/hrugis_take_boss_flag_a.c) | Returns the first boss flag and clears it, so each event is seen only once; Returns the second boss flag and clears it, so each event is seen only once; Clears the arena's 128 records of 0x60 bytes and then walks the entry's two-byte id list, flagging every live object of one class; and 2 more functions |
| [`hrugis_update_scene_effects.c`](../../../src/levels/10_hrugis_cloud/hrugis_update_scene_effects.c) | Per-frame effects for the level 10 story scene: marks some objects as always drawn, and in the boss scene sets off explosions and random sparks on the boss |
| [`hrugis_update_scene_markers.c`](../../../src/levels/10_hrugis_cloud/hrugis_update_scene_markers.c) | In the level 10 story scenes, finds the scene object and moves four marker points to sit around it |
| [`menu_draw_mission_reward.c`](../../../src/levels/10_hrugis_cloud/menu_draw_mission_reward.c) | MenuY with label_y's two dead handle tests, for the two sprite rows (allowed by owner ruling, 7 November 2026, as the dead-test helper); Scales a menu row by the screen scale and rounds it to an integer, adding the adjustment in screen layout mode 1; label_y: the accepted HUD label helper (src/levels/10_hrugis_cloud/draw_hrugis_mission_hud.c); and 2 more functions |
| [`menu_draw_reward_panel.c`](../../../src/levels/10_hrugis_cloud/menu_draw_reward_panel.c) | The shape of scaled_screen_coord in src/game/ui/menus/old_options_page_draw.c, with this level's display scale; label_y, the HUD label idiom for text and sprite label y coordinates (accepted 7 November 2026; one shared definition, `active` the literal 1 at every call); Draws the reward panel shown after a mission, with the number of coins earned |
| [`mission_store_completion_counts.c`](../../../src/levels/10_hrugis_cloud/mission_store_completion_counts.c) | Caps each of the four mission completion counts at 127 and copies their low bytes into the mission save block at +0x66 to +0x69 |
| [`mission_third_update.c`](../../../src/levels/10_hrugis_cloud/mission_third_update.c) | Mission controller for the third challenge: sets up on the first frame, then ends the round once every class 3982 target is gone |
| [`part_spawn_dark_smoke_radius.c`](../../../src/levels/10_hrugis_cloud/part_spawn_dark_smoke_radius.c) | Throws out one dark puff of smoke from the object, flying away at a random angle |
| [`part_spawn_large_tail_trail.c`](../../../src/levels/10_hrugis_cloud/part_spawn_large_tail_trail.c) | Spawns three trail marks at the object's tail |
| [`part_spawn_small_tail_trail.c`](../../../src/levels/10_hrugis_cloud/part_spawn_small_tail_trail.c) | Spawns three trail marks at the object's tail |
| [`part_spawn_smoke_puff.c`](../../../src/levels/10_hrugis_cloud/part_spawn_smoke_puff.c) | Throws out one dark puff of smoke from the object, flying away at a random angle |
| [`process_object_collision_damage.c`](../../../src/levels/10_hrugis_cloud/process_object_collision_damage.c) | Hit callback of the Hrugis controller: plays the moby's colour flash, takes the damage of the hit it took off its health (class 0xCBE only from a class 0xF93 moby) with a sound, and at zero health blows it up and drops a reward; the moby is then retired unless keep is set |
| [`pulsing_light_draw_group_glows.c`](../../../src/levels/10_hrugis_cloud/pulsing_light_draw_group_glows.c) | Draw a pulsing glow at every live moby of this moby's group |
| [`update_gate_course.c`](../../../src/levels/10_hrugis_cloud/update_gate_course.c) | Runs the gate course: keeps the next two gate markers ahead, scores the player when passing through one and shows a warning after too many misses |
