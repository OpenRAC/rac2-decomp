# Wupash Nebula (level 25)

A space level: the mission against the ships of Thugs-4-Less after Grelbin. It uses the shared code for ships with one controller of its own.

The code is in [`src/levels/25_wupash_nebula/`](../../../src/levels/25_wupash_nebula) (6 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Missions

| Mission | In the list when | Done when |
|---|---|---|
| Defeat the Thug Ships | scene 154 has played | progress flag `THUG_SHIPS_DEFEATED` is set |

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 3822 | [`mission_timer_update`](../../../src/levels/25_wupash_nebula/mission_timer_update.c) | Updates the mission object: sets up the level, runs the timer and moves on when the mission is done. | 1 |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 2374 | [`space_pickup_home_and_heal`](../../../src/levels/shared/vehicles/space_pickup_home_and_heal.c) | Flies the pickup toward the player, shrinking as it nears, and heals the player when it is collected. | 1 |
| 2391 | [`space_enemy_move_and_fire`](../../../src/levels/shared/vehicles/space_enemy_move_and_fire.c) | Update of a space enemy. State 0 initializes it; states 1 and 2 move it, handle hits, fire at the target and keep its looping sound playing. | 17 |
| 2399 | [`space_spawn_enemy_wave`](../../../src/levels/shared/vehicles/space_spawn_enemy_wave.c) | On its first frame, spawns a wave of small enemies of three kinds around the spawner. | 1 |
| 2428 | [`space_enemy_aim_and_fire`](../../../src/levels/shared/vehicles/space_enemy_aim_and_fire.c) | Runs the object each frame, aiming at its target, firing and keeping its looping sound alive. | 3 |
| 2784 | [`AmmoPickupUpdate`](../../../src/levels/shared/weapons/ammo_pickup_update.c) | Per-frame update of a dropped pickup (ammo and similar). | 1 |
| 3174 | [`rotating_parts_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Updates an object made of several parts that spin, and keeps its parts turning. | 7 |
| 4031 | [`equipment_holder_update`](../../../src/levels/shared/gameplay/objects/equipment_holder_update.c) | Updates the equipment holder object (moby class 4031). | 1 |

## Other files

| File | What is in it |
|---|---|
| [`draw_wupash_combat_hud.c`](../../../src/levels/25_wupash_nebula/draw_wupash_combat_hud.c) | A label's y coordinate (a text line or a sprite) scaled for the display and rounded to a whole pixel; A screen coordinate scaled for the display; mode 1 also takes an offset in unscaled pixels (the same shape as scaled_screen_coord in src/game/ui/menus/old_options_page_draw.c); Draws the whole HUD: counters, health and ammo bars, the selected item icons and the corner sprites |
| [`hero_update_lock_on_tether.c`](../../../src/levels/25_wupash_nebula/hero_update_lock_on_tether.c) | Updates the lock-on tether: picks up to two targets, swings the chain of points toward them and spawns sparks |
| [`hud_draw_fading_icon_pairs.c`](../../../src/levels/25_wupash_nebula/hud_draw_fading_icon_pairs.c) | The shape of scaled_screen_coord in src/game/ui/menus/old_options_page_draw.c, with this level's display scale; label_y, the HUD label idiom for text and sprite label y coordinates (accepted 7 November 2026; one shared definition, `active` the literal 1 at every call); Draws the HUD icon pairs for this level |
| [`level_offer_entries_ptr.c`](../../../src/levels/25_wupash_nebula/level_offer_entries_ptr.c) | Offers every live entry to the handler that takes one pointer through the loop; Offers every live entry to the handler that carries one float through the loop; Offers every live entry to the handler that carries one float through the loop |
| [`moby_tick_death_timer.c`](../../../src/levels/25_wupash_nebula/moby_tick_death_timer.c) | The moby's death timer: it ticks the stored time down and, once it reaches zero, fires the object's effect and takes the moby down, which it reports |
