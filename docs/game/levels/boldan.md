# Boldan: Silver City (level 13)

A city, Silver City. The hero opens the main entrance, crosses the city and rides on power lines.

The code is in [`src/levels/13_boldan/`](../../../src/levels/13_boldan) (21 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Missions

| Mission | In the list when | Done when |
|---|---|---|
| Find Mr. Fizzwidget | from the start | scene 119 has played |
| Open the main entrance | progress flag `MAIN_ENTRANCE_SEEN` is set (by `boldan_set_progress_flags_from_triggers`) | progress flag `MAIN_ENTRANCE_OPENED` is set (by `boldan_set_progress_flags_from_triggers`) |
| Explore Silver City | from the start | progress flag `SILVER_CITY_EXPLORED` is set (by `boldan_set_progress_flags_from_triggers`) |
| Ride the power lines | progress flag `SILVER_CITY_EXPLORED` is set (by `boldan_set_progress_flags_from_triggers`) | progress flag `POWER_LINES_RIDDEN` is set (by `boldan_set_progress_flags_from_triggers`) |

## Enemies in the Monsterpedia

| Name | Class | Placed |
|---|---|---|
| Megacorp Chickenbot v2.0 | 4587 | 29 |
| Thugs-4-Less Elite Henchman | 3747 | 43 |
| Thugs-4-Less Brute, Class II | 3748 | 33 |

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 2907 | [`moby_spin_yaw`](../../../src/levels/13_boldan/boldan_init_level_objects.c) | Spins the object a small step around its vertical axis each frame. | 1 |
| 2908 | [`moby_spin_yaw_alt`](../../../src/levels/13_boldan/boldan_init_level_objects.c) | Spins the object a small step around its vertical axis each frame. | 4 |
| 2913 | [`moby_spin_yaw_fast`](../../../src/levels/13_boldan/boldan_init_level_objects.c) | Spins the object around its vertical axis each frame, a little faster. | 1 |
| 2919 | [`moby_spin_yaw_slow`](../../../src/levels/13_boldan/boldan_init_level_objects.c) | Spins the object a small step around its vertical axis each frame. | 2 |
| 2920 | [`moby_spin_yaw_small`](../../../src/levels/13_boldan/boldan_init_level_objects.c) | Spins the object a small step around its vertical axis each frame. | 1 |
| 3119 | [`trigger_hint_update`](../../../src/levels/13_boldan/trigger_hint_update.c) | Watches the player entering two trigger boxes and, on the second, unlocks a story event with a sound. Also plays a one-time hint when the player enters the main box. | 1 |
| 3288 | [`swinging_update`](../../../src/levels/13_boldan/swinging_update.c) | Turns the object back and forth between two angles, pausing at each end for a couple of seconds, with a turning sound. | 6 |
| 3429 | [`gate_update_l13`](../../../src/levels/13_boldan/gate_update.c) | Gate that swings open when the player triggers it, stays open while the player is near, and closes again when the player leaves. | 32 |
| 3477 | [`lift_arm_tilt_down_update`](../../../src/levels/13_boldan/boldan_init_level_objects.c) | Lift arm that tilts down when the player is near or presses the control, then slides back after a short wait. | 32 |
| 3479 | [`lift_arm_tilt_up_update`](../../../src/levels/13_boldan/boldan_init_level_objects.c) | Lift arm that tilts up when the player is near or presses the control, then slides back after a short wait. | 32 |
| 3489 | [`moby_init_flag_once`](../../../src/levels/13_boldan/moby_init_flag_once.c) | Sets a flag on the object the first time it runs, then does nothing. | 1 |
| 3741 | [`UpdateBoldanClock`](../../../src/levels/13_boldan/update_boldan_clock.c) | Initialize the clock from the console RTC, then advance its hands and hourly sound. The GP view and ordinary view refer to the same moby-array pointer. | 1 |
| 3815 | [`lightning_beam_machine_update`](../../../src/levels/13_boldan/lightning_beam_machine_update.c) | Runs the beam machine: while on screen it makes a new lightning beam, ticks it, and plays its sound. | 80 |
| 3826 | [`rising_platform_update_l13`](../../../src/levels/13_boldan/boldan_init_level_objects.c) | Waits for another object to reach its active state, then lifts this object up to its top height. | 1 |
| 3834 | [`cam_set_value_from_trigger_boxes`](../../../src/levels/13_boldan/boldan_init_level_objects.c) | Sets a camera distance value depending on which of two trigger boxes the player is in. | 3 |
| 3872 | [`flag_nodes_effect_update`](../../../src/levels/13_boldan/flag_nodes_effect_update.c) | Starts an effect, then in state 1 marks every live object of four kinds with a flag while the level is in a special mode. | 1 |
| 3925 | [`push_zone_update`](../../../src/levels/13_boldan/push_zone_update.c) | Checks up to eight trigger boxes. When the player is inside one, it pushes the player along a set direction and sets a speed value. | 1 |
| 3950 | [`reward_switch_update`](../../../src/levels/13_boldan/reward_switch_update.c) | A switch that waits for the player, checks the needed items, then gives its reward (item, message or sound) and removes itself. | 2 |
| 4398 | [`targetable_marker_update`](../../../src/levels/13_boldan/targetable_marker_update.c) | Updates a floating marker the player can target. It spins, glows, and reacts when the player aims at it or touches it. | 5 |
| 4412 | [`rising_platform_sound_update`](../../../src/levels/13_boldan/boldan_init_level_objects.c) | Waits for another object to reach its active state, then lifts this object up to its top height and starts a sound. | 1 |
| 4432 | [`linked_door_update_l13`](../../../src/levels/13_boldan/boldan_init_level_objects.c) | Controls a door-like object: moves between its open and closed states and switches other objects on or off as it goes. | 20 |
| 4461 | [`UpdateBoldanVerticalPlatform`](../../../src/levels/13_boldan/update_boldan_vertical_platform.c) | Moves a platform between its starting height and a point one travel distance below, toward the player or when ridden, with a looping sound and an optional camera override. It also pulses the platform's tint on a one-second cycle. | 9 |
| 4528 | [`boldan_set_progress_flags_from_triggers`](../../../src/levels/13_boldan/boldan_init_level_objects.c) | Marks five progress flags when the player enters four trigger boxes or another object reaches a certain state. | 1 |
| 4645 | [`switch_setup_update`](../../../src/levels/13_boldan/switch_setup_update.c) | If this object's switch is set for the current level, it runs two setup steps for the object. | 1 |
| 4845 | [`toggle_switch_trigger_boxes_update`](../../../src/levels/13_boldan/boldan_init_level_objects.c) | Toggles between two states each time the player enters a trigger box, calling a switch action each time. | 1 |
| 4874 | [`spark_burst_update_l13`](../../../src/levels/13_boldan/spark_burst_update.c) | Waits for a trigger, then plays a burst of sparks and removes itself. | 28 |
| 4877 | [`spinning_sprite_burst_update`](../../../src/levels/13_boldan/spinning_sprite_burst_update.c) | Three-state effect object: arms its emitter, waits for the trigger, then spins a burst of four sprites and retires. | 11 |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 11 | [`megacorp_vendor_update`](../../../src/levels/shared/gameplay/objects/megacorp_vendor_update.c) | **Megacorp Vendor** \*. Updates the Megacorp Vendor: pulses its glow, and when the hero stands close and presses the button, starts the vendor menu. | 3 |
| 258 | [`UpdateSpatialTrigger`](../../../src/levels/shared/hero/hero_update_subsystems.c) | Updates an area trigger: tests the hero's position (or another point, if a switch is set) against a radius, a flat polygon and up to six cuboids, unless the moby forces the result. | 5 |
| 500, 501, 505, 511, 512 | [`CrateUpdate`](../../../src/game/gameplay/crate_update.c) | **Crate** \*. Updates a crate each frame. It handles hits, breaking, detonating, and coming back after a while. | 213 |
| 758, 803 | [`swingshot_node_update`](../../../src/levels/shared/gameplay/objects/swingshot_node_update.c) | **Swingshot Node** \*. Updates a Swingshot node moby: sets it up, aims it at the hero, shoots sparks, and re-arms it when its trigger turns on. | 2 |
| 794 | [`link_watcher_update`](../../../src/levels/shared/gameplay/objects/link_watcher_update.c) | Updates moby class 794. | 1 |
| 805 | [`checkpoint_trigger_update`](../../../src/levels/shared/gameplay/level/checkpoint_trigger_update.c) | **Spawn Point** \*. Applies a regional activation trigger and records its checkpoint flags. | 6 |
| 816 | [`UpdateRouteMoby`](../../../src/levels/shared/moby/update_route_moby.c) | **Taxi** \*. Updates the Taxi moby (class 816). It waits at a stop, flies along a path to the next stop when called, and flies back when it is done. | 2 |
| 832 | [`visibomb_missile_watcher_update`](../../../src/levels/shared/weapons/visibomb_missile_watcher_update.c) | Marks the object not drawable, finds the first object of the global list with id 0xAC and counts one more frame in the object's state; checks the sixteen-byte regions of the state against the target's position and releases the count as soon as one holds. | 1 |
| 1039 | [`trigger_list_check_hero`](../../../src/levels/shared/gameplay/level/level_list_add_key.c) | Checks the listed objects each frame and sends the hero into a new state when the hero reaches one of them. | 2 |
| 1073 | [`ripple_grid_update`](../../../src/levels/shared/ui/menus/ripple_grid_update.c) | Updates the ripple grid moby (class 1073): starts the waves in each column on a timer and moves the grid points. | 1 |
| 1134 | [`platinum_bolt_update`](../../../src/levels/shared/gameplay/objects/platinum_bolt_update.c) | **Platinum Bolt** \*. Updates the Platinum Bolt: it floats and spins, throws off sparkles, and is collected when the hero touches it. | 3 |
| 2208 | [`ribbon_effect_update_variant`](../../../src/levels/shared/effects/ribbon_effect_update.c) | Updates moby class 2208, another flowing ribbon of glowing strips. It works like the first one but uses its own settings and drawing. | 1 |
| 2209 | [`FloorButtonUpdate`](../../../src/levels/shared/collision/floor_button_update.c) | A floor button: sinks into place, then glows until the hero stands on it (or its mission is complete), then counts the press in the level's progress and unblocks its path. | 1 |
| 2274 | [`levitator_pad_update_l13`](../../../src/levels/shared/gameplay/level/level_list_add_key.c) | **Levitator Pad** \*. Updates a levitator pad that lifts the hero, and makes its glow pulse. | 3 |
| 2366 | [`UpdateOceanWaterSheet`](../../../src/levels/shared/effects/update_ocean_water_sheet.c) | Per-frame update of a water sheet moby: sets up its layer offsets on the first call, tells the hero state whether the sheet's water applies to him, scrolls the two texture layers with camera motion and time, bobs the surface on a 360-frame sine and registers the draw callback. | 1 |
| 2480, 2487, 2835, 2837, 3372 | [`lamp_controller_update`](../../../src/levels/shared/math/math_random_curved_scale.c) | **Scenery Ship** \*. State machine of the controller object that owns a group id list. | 135 |
| 3168 | [`teleporter_update_l02`](../../../src/levels/shared/gameplay/objects/teleporter_update_2.c) | **Teleporter** \*. Run the control's activation, orbit and captured-object transition states. | 3 |
| 3171 | [`collectible_pickup_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Updates a collectible pickup: when the player touches it, it is marked as collected and the counters go up. | 6 |
| 3206 | [`enemy_update_explode`](../../../src/levels/shared/gameplay/level/level_list_add_key.c) | Keeps an enemy object alive, and when its health runs out makes a small explosion and removes it. | 26 |
| 3207 | [`decaying_enemy_update`](../../../src/levels/shared/enemies/decaying_enemy_update.c) | Updates an enemy that loses health over time, and makes a small explosion and removes it when its health runs out. | 14 |
| 3305 | [`color_fade_update_l00`](../../../src/levels/shared/moby/moby_pulse_axis_scale.c) | Fades a group of lights or objects between two colors over time, and passes the new color to every object in the group. | 3 |
| 3325 | [`pulsing_glow_update`](../../../src/levels/shared/effects/light/pulsing_glow_update.c) | Pulsing glow marker: spins a phase stored in its record, derives a pulsing alpha from it and, while the distance test passes, spawns a 0xC0-tick light effect with that colour. | 29 |
| 3491 | [`moby_activate_once`](../../../src/levels/shared/render/gfx_init_large_sprite_packet.c) | Switches a moby on the first time it runs. | 1 |
| 3537 | [`effect_moby_start`](../../../src/levels/shared/gameplay/objects/wave_line_update.c) | Marks the object as started and raises the high bit of its flag word, once. | 1 |
| 3546 | [`switch_update_l06`](../../../src/levels/shared/gameplay/objects/switch_update.c) | Updates a switch moby (class 3546): works out if it is on, and when that changes it tells the linked objects. | 5 |
| 3548 | [`slim_cognito_button_update`](../../../src/levels/shared/ui/menus/slim_cognito_button_update.c) | **Slim Cognito Button** \*. Runs the Slim Cognito button that opens a door: it watches the player, plays the camera when pressed, and opens the linked door. | 2 |
| 3597 | [`slim_cognito_ship_update`](../../../src/levels/shared/vehicles/slim_cognito_ship_update.c) | **Slim Cognito Ship** \*. Moves the Slim Cognito ship up and down: it rises to a set height, then slowly settles back down. | 1 |
| 3747 | [`guard_update_l13`](../../../src/levels/shared/enemies/guard_update.c) | **Thugs-4-Less Elite Henchman**. The per-frame update of the level-13 guard: the action states (+0x95) first, then the animation states (+0x20), then the shared timer update. | 43 |
| 3748 | [`guard_alt_update`](../../../src/levels/shared/enemies/guard_alt_update.c) | **Thugs-4-Less Brute, Class II**. Updates the guard moby of class 3748 (see the comment above). | 33 |
| 3808 | [`UpdateRibbonTrailPoints`](../../../src/levels/shared/effects/update_ribbon_trail_points.c) | This is the per-frame update of moby class 3808. | 35 |
| 3836 | [`floor_switch_update_l09`](../../../src/levels/shared/gameplay/movement/parts_turn_to_target_angles.c) | Update for moby class 3836, a glowing floor switch. It pulses in colour and turns off once the hero steps on it. | 2 |
| 3921 | [`warp_ring_update`](../../../src/levels/shared/effects/warp_ring_update.c) | Updates the warp ring moby of class 3921: waits for the player to use it, plays the warp effect, then sends the player to the linked ring. | 3 |
| 4076 | [`path_shooter_update`](../../../src/levels/shared/gameplay/movement/path_shooter_update.c) | Updates a path-walking enemy (moby class 4076): it waits, shoots at the hero in bursts, walks its route and comes back to its start spot. | 1 |
| 4353 | [`cam_mode_noop`](../../../src/levels/shared/camera/cam_follow_run_frame.c) | Camera mode hook that does nothing. | 4 |
| 4407 | [`light_controller_update`](../../../src/levels/shared/effects/light/light_controller_update.c) | A light controller. | 9 |
| 4548 | [`nanotech_upgrade_update`](../../../src/levels/shared/gameplay/objects/nanotech_upgrade_update.c) | **Nanotech Upgrade** \*. Updates the Nanotech Upgrade pickup (moby class 4548). | 1 |
| 4587 | [`hopping_enemy_update`](../../../src/levels/shared/enemies/hopping_enemy_update.c) | **Megacorp Chickenbot v2.0**.  | 29 |
| 4666 | [`hero_check_state_repeat_helper`](../../../src/levels/shared/moby/moby_update_collision_controller.c) | Checks that the hero is in state 0x82 on this object, then repeats one hero helper call nine times. | 1 |
| 4853 | [`moby_update_via_shared_handler`](../../../src/levels/shared/gameplay/objects/stub_nop_3.c) | Update handler that just calls the shared update. | 1 |
| 4875 | [`fade_in_update`](../../../src/levels/shared/gameplay/objects/fade_in_update.c) | Updates a simple object that waits, then fades in and out while it is active. | 37 |
| 4879 | [`fade_in_spark_update`](../../../src/levels/shared/gameplay/objects/fade_in_update.c) | Updates a simple object like the one before it, and also throws sparks while it is active. | 13 |

## Other files

| File | What is in it |
|---|---|
| [`bouncing_shot_update.c`](../../../src/levels/13_boldan/bouncing_shot_update.c) | Moves a bouncing shot, checks what it hits, and on impact starts a bounce or a bigger burst after enough hits |
| [`flying_shot_update.c`](../../../src/levels/13_boldan/flying_shot_update.c) | Moves a flying shot, checks what it hits, and on impact bounces it or bursts it into sparks |
| [`hero_find_aim_target.c`](../../../src/levels/13_boldan/hero_find_aim_target.c) | Target selection: the nearest visible candidate in front of the player within the aim cone |
| [`hero_set_move_state.c`](../../../src/levels/13_boldan/hero_set_move_state.c) | Changes the hero's move state to `action`: saves the old one, sets up the new state's movement values and, when `animate` is set, starts its animation |
| [`lightning_beam_build.c`](../../../src/levels/13_boldan/lightning_beam_build.c) | Builds a new random lightning beam for the object, with its path points, branches and sparks |
| [`lock_on_tether_update_boldan.c`](../../../src/levels/13_boldan/lock_on_tether_update_boldan.c) | Draws and updates the lock-on chain that links the player to up to two targets, with glow spots and sparks |
