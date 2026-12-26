# Insomniac Museum (level 30)

The museum of Insomniac, a level for players who have found enough platinum bolts (assumed). The stands show parts of the game that were cut or changed, and testers for shots, explosions and particles with a menu to change their values.

The code is in [`src/levels/30_insomniac_museum/`](../../../src/levels/30_insomniac_museum) (35 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Missions

| Mission | In the list when | Done when |
|---|---|---|
|  | -1:-375783424 | from the start |
|  | -1:-375783424 | never by itself |
|  | -1:-375783424 | never by itself |
|  | from the start | the hero has the 0 |
|  | map marker -375783424 is found | the hero has the 0 |
|  | 5:-375783424 | progress flag 0x840000 is set |

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 2131 | [`UpdateHoverVehicleMoby`](../../../src/levels/30_insomniac_museum/update_hover_vehicle_moby.c) | Per-frame update of a rideable hover vehicle: takes damage, offers the boarding prompt, drives it while ridden, keeps it above the ground with collision, handles leaving and exploding, then applies the hover bobbing. | 1 |
| 2263 | [`museum_info_stand_update`](../../../src/levels/30_insomniac_museum/museum_water_update.c) | Updates a museum info stand (moby class 2263). When the player stands at it, it shows a message and lets the player press a button to use it. | 4 |
| 3142 | [`museum_firing_gadget_update`](../../../src/levels/30_insomniac_museum/museum_firing_gadget_update.c) | Updates a museum gadget (moby class 3142). When triggered it fires an effect from a fixed spot, waits for it to end, then fades and returns to its home place. | 1 |
| 3146 | [`UpdateMuseumChargedWeapon`](../../../src/levels/30_insomniac_museum/update_museum_charged_weapon.c) | **Plasma Coil**. Updates the Plasma Coil weapon (moby class 3146, Plasma Coil): it draws the aiming reticle, charges and recovers, and fires a projectile at the target. | made by code |
| 3887 | [`MuseumVehicleUpdate`](../../../src/levels/30_insomniac_museum/museum_vehicle_update.c) | Updates the museum hover vehicle (moby class 3887): damage, health, steering, bobbing and its states. | 1 |
| 4490 | [`museum_tweak_menu_update`](../../../src/levels/30_insomniac_museum/museum_effect_object_release.c) | Updates the tuning menu: draws it, moves the cursor, and changes the chosen value with left and right. | made by code |
| 4504 | [`museum_water_update`](../../../src/levels/30_insomniac_museum/museum_water_update.c) | Updates the museum water pool (moby class 4504). It sets up the water surface, then ripples it, adds drops and draws it every frame. | 1 |
| 4564 | [`museum_projectile_tester_update`](../../../src/levels/30_insomniac_museum/museum_projectile_tester_update.c) | Updates the projectile tester: opens one of two tuning menus on a button press, then fires a test projectile when the camera check passes. | 2 |
| 4580 | [`UpdateMuseumExplosionTester`](../../../src/levels/30_insomniac_museum/museum_effect_object_release.c) | Updates the explosion tester: opens the tuning menu on a button press and spawns a test explosion every 45 frames. | 1 |
| 4586 | [`UpdateMuseumProjectile`](../../../src/levels/30_insomniac_museum/update_museum_projectile.c) | Moves the museum projectile each frame, explodes it on a hit or after 4 seconds, and spins its model. | made by code |
| 4839 | [`museum_trigger_update`](../../../src/levels/30_insomniac_museum/math_lerp_float.c) | Updates a museum trigger object (moby class 4839). It starts up, then watches a value and switches between its two waiting states as the value turns on and off. | 1 |
| 4878 | [`museum_exhibit_selector_update`](../../../src/levels/30_insomniac_museum/museum_exhibit_selector_update.c) | Updates the museum exhibit selector (moby class 4878). It finds an active entry, shows it, and steps through the show and wait states. | 1 |
| 4882 | [`museum_exhibit_update`](../../../src/levels/30_insomniac_museum/museum_exhibit_update.c) | Update for a museum exhibit: waits for the player to use it, walks the hero into place, plays the camera move and fade, runs the exhibit's effect tracks, then records it as completed. | 1 |
| 4887 | [`UpdateMuseumParticleTester`](../../../src/levels/30_insomniac_museum/museum_effect_object_release.c) | Updates the particle tester: opens the tuning menu on a button press and emits a test particle at random intervals. | 3 |
| 4942 | [`museum_random_look_update`](../../../src/levels/30_insomniac_museum/museum_water_update.c) | Updates a museum object (moby class 4942) that picks a random look out of thirteen, turns a little each frame and counts frames. | 29 |
| 5021 | [`museum_run_follow_up_step`](../../../src/levels/30_insomniac_museum/museum_effect_object_release.c) | Runs the next step once the first check passes, otherwise removes this object. | made by code |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 758 | [`swingshot_node_update`](../../../src/levels/shared/gameplay/objects/swingshot_node_update.c) | **Swingshot Node** \*. Updates a Swingshot node moby: sets it up, aims it at the hero, shoots sparks, and re-arms it when its trigger turns on. | 4 |
| 2140 | [`RideableMobyUpdate`](../../../src/levels/shared/moby/rideable_moby_update.c) | Updates a rideable moby (class 2140): lets the player get on, steers it while ridden, and handles getting off. | 1 |
| 2163 | [`rotating_piece_update`](../../../src/levels/shared/gameplay/objects/rotating_piece_update.c) | Update for the moby class 2163 rotating piece. | 17 |
| 2198 | [`challenge_controller_update`](../../../src/levels/shared/system/challenge_controller_update.c) | Update for the moby class 2198 challenge controller. | 1 |
| 2596 | [`table_positioned_update`](../../../src/levels/shared/gameplay/objects/table_positioned_update.c) | when the object is idle, retargets it at its state's table entry: takes the slot's limit and the entry's position, restarts the timer and switches to state 1 | 17 |
| 2645 | [`table_positioned_b_update`](../../../src/levels/shared/gameplay/objects/table_positioned_b_update.c) | when the object is idle, retargets it at its state's table entry: takes the entry's position, restarts the timer and switches to state 1 | 12 |
| 2948 | [`load_forward_resident_address`](../../../src/levels/shared/ui/menus/menu_update_two_part_flags_a.c) | Passes a fixed resident address, and the argument, on to the callee. | 1 |
| 3029 | [`sliding_object_update`](../../../src/levels/shared/moby/sliding_object_update.c) | Moves a sliding object between its rest position and its moved position when triggered, and puts it back when its animation ends. | 2 |
| 3546 | [`switch_l06_update`](../../../src/levels/shared/gameplay/objects/switch_update.c) | Updates a switch moby (class 3546): works out if it is on, and when that changes it tells the linked objects. | 1 |
| 3921 | [`warp_ring_update`](../../../src/levels/shared/effects/warp_ring_update.c) | Updates the warp ring moby of class 3921: waits for the player to use it, plays the warp effect, then sends the player to the linked ring. | 1 |
| 4447 | [`pulsing_light_group_update`](../../../src/levels/shared/effects/light/pulsing_light_group_update.c) | Makes a group of lights pulse between two colours once the group is switched on. | 2 |
| 4875 | [`fade_in_update`](../../../src/levels/shared/gameplay/objects/fade_in_update.c) | Updates a simple object that waits, then fades in and out while it is active. | 3 |
| 4879 | [`fade_in_spark_update`](../../../src/levels/shared/gameplay/objects/fade_in_update.c) | Updates a simple object like the one before it, and also throws sparks while it is active. | 8 |
| 4933 | [`factory_door_update`](../../../src/levels/shared/gameplay/objects/factory_door_update.c) | Updates a door (Factory Door and similar, moby class 4933 too). It opens and closes with animations and throws out small pieces of itself each time. | 2 |

## Other files

| File | What is in it |
|---|---|
| [`draw_museum_status_gauge.c`](../../../src/levels/30_insomniac_museum/draw_museum_status_gauge.c) | Returns flags with value ORed in at the given bit position; used to assemble graphics register values from separate bytes; Draws the museum hover vehicle's gauge: the dial art, two needles, and a health arc whose palette entries are lit up to the eased health value, plus a warning message that blinks below 10% health |
| [`draw_museum_water_grid.c`](../../../src/levels/30_insomniac_museum/draw_museum_water_grid.c) | Draw the 24-by-24 grid twice as quads: once with the coordinates in g_museum_water_refract_uv and once, raised by g_museum_water_height_raise and blended by the packed GS ALPHA value, with those in g_museum_water_reflect_uv |
| [`emit_museum_explosion_particles.c`](../../../src/levels/30_insomniac_museum/emit_museum_explosion_particles.c) | Spawns all the particles of a museum explosion: flash, sparks, smoke, debris and a shock ring |
| [`gfx_draw_facing_sprite.c`](../../../src/levels/30_insomniac_museum/gfx_draw_facing_sprite.c) | Draws a flat four-corner sprite that faces the camera, with a given size and sideways offset |
| [`gfx_draw_flicker_sprite.c`](../../../src/levels/30_insomniac_museum/gfx_draw_flicker_sprite.c) | Draws a flickering sprite at the object's position, with texture coordinates that change over time |
| [`gfx_draw_screen_quad.c`](../../../src/levels/30_insomniac_museum/gfx_draw_screen_quad.c) | Draws a camera-facing textured quad of the given size at a position, optionally rolled and moved along the camera direction, then redraws it with texture -1 and UVs projected to the screen (from points pulled 20% towards the quad's centre when mode is set), jittered and clamped to [0, 1] |
| [`hero_select_aim_target.c`](../../../src/levels/30_insomniac_museum/hero_select_aim_target.c) | Target selection: the nearest visible candidate in front of the player within the aim cone |
| [`hero_update_lock_on_tether.c`](../../../src/levels/30_insomniac_museum/hero_update_lock_on_tether.c) | Updates the lock-on tether each frame: picks up to two targets, rebuilds the two 20-point chains from the player's hand toward them, stops the chain where it collides, sends hit impacts to the locked targets and drives the spark arcs and glow effects |
| [`hud_draw_vehicle_gauges.c`](../../../src/levels/30_insomniac_museum/hud_draw_vehicle_gauges.c) | Draws the vehicle gauges at the bottom of the screen: two flat panels and two turning dials |
| [`menu_build_museum_rows.c`](../../../src/levels/30_insomniac_museum/menu_build_museum_rows.c) | Fills in the museum menu entries in order and selects the one that matches the current choice |
| [`museum_effect_holder_update.c`](../../../src/levels/30_insomniac_museum/museum_effect_holder_update.c) | Updates the helper effect object this object owns and runs the effect's own update callback if it has one |
| [`museum_explosion_spawn.c`](../../../src/levels/30_insomniac_museum/museum_explosion_spawn.c) | Spawns an explosion object at a position, aims it at the player, shakes the screen if close, then starts the particle burst |
| [`museum_projectile_draw_beam.c`](../../../src/levels/30_insomniac_museum/museum_projectile_draw_beam.c) | Draws the glowing scrolling beam of the museum projectile as layered textured strips, then adds two glow sprites |
| [`museum_projectile_spawn.c`](../../../src/levels/30_insomniac_museum/museum_projectile_spawn.c) | Spawns a museum projectile with a given velocity, points it along its flight direction and adds a trail of particles |
| [`museum_schedule_next_exhibit_entry.c`](../../../src/levels/30_insomniac_museum/museum_schedule_next_exhibit_entry.c) | Picks the next time value for the chosen entry and stores it in the game state; returns 1 if it did, 0 if not |
| [`museum_tweak_menu_add_item.c`](../../../src/levels/30_insomniac_museum/museum_tweak_menu_add_item.c) | Adds an entry to the tuning menu: the first free slot of the four parallel 32-entry tables gets the value pointer, label, type and value range, and the menu's entry count goes up |
| [`museum_tweak_menu_draw.c`](../../../src/levels/30_insomniac_museum/museum_tweak_menu_draw.c) | Draws the tuning menu: a box, the visible rows with their labels, the cursor, and each value as a number |
| [`museum_tweak_menu_spawn.c`](../../../src/levels/30_insomniac_museum/museum_tweak_menu_spawn.c) | spawns object 0x118A at the owner's position, binds it to the owner and clears the three 16-entry tables |
| [`part_spawn_dust_puff_pair_alt.c`](../../../src/levels/30_insomniac_museum/part_spawn_dust_puff_pair_alt.c) | Spawns two puffs of dust at the object's position, each with a random size |
| [`part_spawn_museum_dust_burst.c`](../../../src/levels/30_insomniac_museum/part_spawn_museum_dust_burst.c) | rac1-decomp's clobber-free quadword clear: cse forgets the vector addresses at it, so the spawn call builds its velocity and acceleration pointers again (addiu from $sp); Sprays a burst of dust particles outward from a point |
| [`raise_museum_height_field_dome.c`](../../../src/levels/30_insomniac_museum/raise_museum_height_field_dome.c) | Raises a round bump in the museum water surface around a point |
| [`step_museum_height_field.c`](../../../src/levels/30_insomniac_museum/step_museum_height_field.c) | Advance the interior of the 24-by-24 height field, then exchange its banks |
| [`update_hover_vehicle_motion.c`](../../../src/levels/30_insomniac_museum/update_hover_vehicle_motion.c) | Moves the hover vehicle for one frame from the player's steering, speed, height and what it bumps into |
| [`update_museum_water_grid_optics.c`](../../../src/levels/30_insomniac_museum/update_museum_water_grid_optics.c) | Recomputes the 24-by-24 water grid's per-point rendering data: a surface normal from neighboring heights, then refraction and reflection texture coordinates and a brightness byte (stored inverted) based on the direction to the camera. `origin` is added to each grid point to give its world position |
