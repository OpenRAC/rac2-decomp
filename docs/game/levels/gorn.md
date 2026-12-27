# Gorn: Thugs-4-Less Fleet (level 15)

A space level: the fight with the fleet of Thugs-4-Less. The mission controller is a copy of the one of [Hrugis](hrugis_cloud.md).

The code is in [`src/levels/15_gorn/`](../../../src/levels/15_gorn) (29 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Missions

| Mission | In the list when | Done when |
|---|---|---|
| Defeat the Thug Fleet | scene 129 has played | the player has the coordinates of Snivelak (level 16) |

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 2501 | [`ranged_enemy_update_l15`](../../../src/levels/15_gorn/ranged_enemy_update.c) | **Thugs-4-Less Brute**. Ranged enemy on Gorn (USA v2.00): a state machine that idles, walks, aims at the hero and shoots, or bites up close, and can follow a path. | made by code |
| 3950 | [`item_trigger_update_l15`](../../../src/levels/15_gorn/item_trigger_update.c) | Updates a trigger object that waits for the player, plays its message or cutscene, and then hands out its item or opens its link. | 2 |
| 4511 | [`UpdateGornController`](../../../src/levels/15_gorn/update_gorn_controller.c) | Update of the Gorn mission controller; the same body as Hrugis's UpdateHrugisController. | 1 |
| 4522 | [`gorn_armed_update`](../../../src/levels/15_gorn/moby_set_record_callback.c) | Per-frame update of this moby (class 4522): runs the level update once it is armed. | made by code |
| 4625 | [`gorn_ship_update`](../../../src/levels/15_gorn/gorn_draw_ribbon_effects.c) | Per-frame update of the Gorn enemy ship moby (class 4625): arms it, runs its route, fades it in and out, and drops it when it falls out of the level. | 4 |
| 4630 | [`UpdateGornPathMover`](../../../src/levels/15_gorn/gorn_draw_ribbon_effects.c) | Advance through the path points, pausing when an odd encoded action supplies a duration in seconds. The path has a 16-byte header and 16-byte points. | 1 |
| 4724 | [`gorn_register_grid_draw_callbacks`](../../../src/levels/15_gorn/gorn_draw_ribbon_effects.c) | Registers the three scrolling grid draw callbacks for the object. | 1 |
| 4729 | [`gorn_group_aim_update`](../../../src/levels/15_gorn/gorn_draw_ribbon_effects.c) | Per-frame update of a Gorn moby (class 4729): finds the nearest group, aims at it and spins its parts. | 10 |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 1400 | [`UpdateWeatherParticles`](../../../src/levels/shared/particles/update_weather_particles.c) | Makes the drops of rain or snow that fall around the camera in each frame, and splashes on the ground for rain. | 1 |
| 2391 | [`space_enemy_move_and_fire`](../../../src/levels/shared/vehicles/space_enemy_move_and_fire.c) | Update of a space enemy. State 0 initializes it; states 1 and 2 move it, handle hits, fire at the target and keep its looping sound playing. | 35 |
| 3174 | [`rotating_parts_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Updates an object made of several parts that spin, and keeps its parts turning. | 4 |
| 3970 | [`moby_follow_point_route`](../../../src/levels/shared/moby/moby_follow_point_route.c) | Moves the object along a route of points each frame and restarts it from the route start when it is new. | 1 |
| 3987 | [`flying_enemy_update_l10`](../../../src/levels/shared/enemies/flying_enemy_update_2.c) | Update for moby class 3987, a flying enemy. It attacks, picks a live target and keeps its sound going. | 32 |
| 4031 | [`equipment_holder_update`](../../../src/levels/shared/gameplay/objects/equipment_holder_update.c) | Updates the equipment holder object (moby class 4031). | 1 |

## Other files

| File | What is in it |
|---|---|
| [`apply_gorn_stage_materials.c`](../../../src/levels/15_gorn/apply_gorn_stage_materials.c) | Applies both material passes to matching objects once, then advances the stage |
| [`backdrop_draw_fade_layers.c`](../../../src/levels/15_gorn/backdrop_draw_fade_layers.c) | Draws the backdrop's scrolling translucent layers on one quad, with alpha set by the tracked moby's height |
| [`backdrop_update_effects.c`](../../../src/levels/15_gorn/backdrop_update_effects.c) | Draws the backdrop's scrolling grid and, each time a random timer of 90 to 350 frames runs out, spawns one or two effects between heights 800 and 400 around the tracked moby |
| [`gfx_draw_ribbon_with_halo.c`](../../../src/levels/15_gorn/gfx_draw_ribbon_with_halo.c) | Draws the ribbon (texture 14) and its camera-facing halo (texture 16) along the point chain |
| [`draw_gorn_stage_hud.c`](../../../src/levels/15_gorn/draw_gorn_stage_hud.c) | The shape of scaled_screen_coord in src/game/ui/menus/old_options_page_draw.c, with this level's display scale; label_y, the HUD label idiom for text and sprite label y coordinates (accepted 7 November 2026; one shared definition, `active` the literal 1 at every call); Draws the Gorn stage HUD: mission text, health and ammo bars, weapon icons and corner sprites |
| [`draw_scrolling_grid_layers.c`](../../../src/levels/15_gorn/draw_scrolling_grid_layers.c) | Draws the scrolling grid of layered quads that forms the backdrop, and scrolls its texture a little each frame |
| [`gfx_draw_scrolling_grid_if_enabled.c`](../../../src/levels/15_gorn/gfx_draw_scrolling_grid_if_enabled.c) | Draws the scrolling grid layers when the grid is switched on |
| [`gorn_challenge_menu_draw.c`](../../../src/levels/15_gorn/gorn_challenge_menu_draw.c) | MenuY with label_y's two dead handle tests, for the two sprite rows (allowed by owner ruling, 7 November 2026, as the dead-test helper); Converts a menu row y to screen pixels using the display scale, rounding to nearest; adds adjustment in screen mode 1; label_y: the accepted HUD label helper (src/levels/10_hrugis_cloud/draw_hrugis_mission_hud.c); and 2 more functions |
| [`gorn_cutscene_update.c`](../../../src/levels/15_gorn/gorn_cutscene_update.c) | Runs the Gorn cutscene stage: starts the scene, aims the camera at the target, then hands control back |
| [`gorn_finish_challenge_stage.c`](../../../src/levels/15_gorn/gorn_finish_challenge_stage.c) | Ends a Gorn challenge stage: stops its sound, pays the reward, shows the reward panel and then picks the next menu entry |
| [`gorn_hud_draw_sprites.c`](../../../src/levels/15_gorn/gorn_hud_draw_sprites.c) | The shape of scaled_screen_coord in src/game/ui/menus/old_options_page_draw.c, with this level's display scale; label_y, the HUD label idiom for text and sprite label y coordinates (accepted 7 November 2026; one shared definition, `active` the literal 1 at every call); Draws the Gorn HUD sprite pairs, including the timed pair with its countdown and fade |
| [`gorn_part_spawn_puff.c`](../../../src/levels/15_gorn/gorn_part_spawn_puff.c) | Spawns one short-lived puff particle near a joint of the object and flings it away from the camera heading |
| [`gorn_path_marker_course_update.c`](../../../src/levels/15_gorn/gorn_path_marker_course_update.c) | Runs the Gorn path-marker course: spawns marker rings along a path and scores each one the player or camera reaches |
| [`hud_draw_reward_panel.c`](../../../src/levels/15_gorn/hud_draw_reward_panel.c) | The shape of scaled_screen_coord in src/game/ui/menus/old_options_page_draw.c, with this level's display scale; label_y, the HUD label idiom for text and sprite label y coordinates (accepted 7 November 2026; one shared definition, `active` the literal 1 at every call); Draws the Gorn reward panel: counter line, description text and the coin reward, plus two button labels |
| [`gorn_ship_update_flight.c`](../../../src/levels/15_gorn/gorn_ship_update_flight.c) | Updates the Gorn enemy ship while it flies its route: fires shots, reacts to hits and shows damage as it loses parts |
| [`lock_on_tether_update.c`](../../../src/levels/15_gorn/lock_on_tether_update.c) | Updates the lock-on tether: picks the best one or two targets in front of the player, swings a 20-point rope from the hand to them, and spawns the glow and sparks |
| [`moby_apply_hit_damage.c`](../../../src/levels/15_gorn/moby_apply_hit_damage.c) | The moby's death timer: it ticks the stored time down and, once it reaches zero, fires the object's effect and takes the moby down, which it reports |
| [`part_spawn_exhaust.c`](../../../src/levels/15_gorn/part_spawn_exhaust.c) | Spawns three jittered particles at each of four transformed exhaust points |
| [`path_start_following.c`](../../../src/levels/15_gorn/path_start_following.c) | Starts the entity the object's record names: places the object at the record's pose, builds the entity's matrix from it and sets its timer |
| [`rebuild_expired_channel_curves.c`](../../../src/levels/15_gorn/rebuild_expired_channel_curves.c) | For each of four channels whose timer expired: rearms it and rebuilds its jittered ten-point curves |
| [`reset_gorn_stage_counters.c`](../../../src/levels/15_gorn/reset_gorn_stage_counters.c) | Resets the Gorn stage counters and restores the selected record's value |
| [`reset_group_to_path_start.c`](../../../src/levels/15_gorn/reset_group_to_path_start.c) | The grouped 16-byte transfer; Clears the arena's 128 records of 0x60 bytes, then walks the entry's two-byte id list and puts every object back at its saved position, on the first point of its path |
| [`spawn_linked_part.c`](../../../src/levels/15_gorn/spawn_linked_part.c) | Copies one 16-byte quadword from src to dst; Spawns a class 0x1211 part at the record that the object's table links to from slot idx, unless the link byte is the empty value 0xFF |
| [`update_gorn_stage_effects.c`](../../../src/levels/15_gorn/update_gorn_stage_effects.c) | Updates the stage objects and emits effects at the scripted frame counts |
