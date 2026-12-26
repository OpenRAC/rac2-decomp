# Oozla: Megacorp Outlet (level 1)

A swamp with ruins and a closed Megacorp store. Two paths start at the ship: the ruins with the vendor of the Tractor Beam, and the way to the store. The Swamp Monster waits in both: the arm and the eye (Swamp Monster I) and the whole animal (Swamp Monster II).

The code is in [`src/levels/01_oozla/`](../../../src/levels/01_oozla) (102 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Missions

| Mission | In the list when | Done when |
|---|---|---|
| Explore the swamp ruins | from the start | map marker 3 is found |
| Purchase the Tractor Beam | map marker 3 is found | the hero has the Tractor Beam |
| Find the store entrance | from the start | the hero has the Dynamo |
| Investigate the Megacorp store | the hero has the Dynamo | the player has the coordinates of Maktar Nebula (level 2) |

## Enemies in the Monsterpedia

| Name | Class | Placed |
|---|---|---|
| Mutant Muckdweller | 2859 | 41 |
| Mutant Swamp Beast | 2466 | 41 |
| Mutant Fireflies | 2633 | 35 |
| Swamp Monster I | 2701, 2702 | 4 |
| Swamp Monster II | 2644 | 1 |

## Swamp Monster II (2644)

`swamp_monster_update`. It swims around its arena and changes its plan (`substate`, 0 to 9) when it has lost health.

| State | What it does | Goes on when |
|---|---|---|
| 0 | sets up; is deleted if it was beaten before | at once |
| 1 | waits | it sees the hero: a scene and its camera start |
| 2 | moves around the arena and picks an attack | see below; back to 1 when the hero has left |
| 3 | attacks | the animation is over: 2, or 4 if it holds the hero |
| 4 | throws the hero away | he let go at frame 33, and the animation is over |
| 5 | plays one animation between two plans | it is over: 2 |
| 6 | a hit threw it back | over: 2, or 7 when it is dead |
| 7, 8 | dead: a bolt (4688) flies to the hero, then the hero is put at a new place | the hero has the bolt |

The attacks of state 3:

| Attack | What it does | Hits at frames |
|---|---|---|
| 1 | claw, left or right by chance | 44 to 68 |
| 2 | throws an object at the hero | 16 |
| 3 | bites with its head | 34 to 41 |
| 4 | tries to grab the hero | 12 to 17: grabs; 17 to 19: hits |

Plans: 0 to 2 with more than two thirds of its health, 3 to 6 with more than one third, 7 to 9 at the end. Plans 2, 5 and
8 are for a hero who is far away: the monster goes under water, where shots do not touch it, and comes up near the hero.

While it is awake, a hero who falls 1.8 metres under the water dies.

## Muckdweller (2859), Swamp Beast (2466) and Firefly (2633)

- **Muckdweller**: `behavior` 1 waits, 2 jumps, 3 walks and spits, 4 comes near and bites. It takes the nearest hero or other
  target of its group. It spits or bites when the target is not farther than 3 metres.
- **Swamp Beast**: `behavior` 1 swims at home, 2 is in the air, 3 hunts, 4 attacks. It jumps over the ground with a launch
  speed that it computes for the place where it wants to land, never faster than 8 metres a second. Only some of a group
  attack at once: each needs a free place (`swamp_beast_claim_group_slot`).
- **Firefly**: state 1 sits, 3 and 2 take off, 5 sways through the air, 6 attacks, 4 falls when it is dead and ends when it
  touches something or after 240 ticks.

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 1564 | [`path_flying_target_update`](../../../src/levels/01_oozla/level_get_water_height.c) | Flies a target along its path. When it is shot it falls into the water, makes a splash and disappears. | 22 |
| 1632 | [`hit_relay_update`](../../../src/levels/01_oozla/hit_relay_helper_update.c) | Small helper object that follows its parent. If something hits it, it passes the hit on to the parent. It removes itself when the parent is gone. | made by code |
| 1951 | [`UpdateSteeredMoby`](../../../src/levels/01_oozla/update_steered_moby.c) | Runs a vehicle that the player steers with the stick. Pressing the fire button blows it up and hurts things nearby, then it disappears. | made by code |
| 2298, 2358, 2560 | [`UpdateEasedMoverMoby`](../../../src/levels/01_oozla/update_eased_mover_moby.c) | Moves a platform between its home spot and a target spot. It waits, glides there, waits again and glides back, with a sound while it moves. | 8 |
| 2299 | [`moby_set_flag_bits`](../../../src/levels/01_oozla/muckdweller_fire_spit_shot.c) | Sets two flag bits on the object. | 8 |
| 2466 | [`mutant_swamp_beast_update`](../../../src/levels/01_oozla/mutant_swamp_beast_update.c) | **Mutant Swamp Beast**. Updates this creature's idle, pursuit, airborne, attack and recovery phases. | 41 |
| 2556 | [`path_ferry_update`](../../../src/levels/01_oozla/path_ferry_update.c) | Runs a boat-like creature that carries the player along an outward path and a return path. It waits to be used, goes along the path with bubbles trailing, turns around and comes back. | 15 |
| 2583 | [`UpdateWaterSheet`](../../../src/levels/01_oozla/update_water_sheet.c) | Updates the Oozla water sheet. It scrolls the wave layers, sets the water height and queues the water to be drawn. | 1 |
| 2590 | [`hero_grabber_update`](../../../src/levels/01_oozla/hero_grabber_update.c) | Updates a creature that waits for the player, grabs and holds him while it plays its animation, then lets go. The player is dragged towards it while he is held. | 9 |
| 2598 | [`breakable_l01_debris_update`](../../../src/levels/01_oozla/breakable_debris_update.c) | Updates the breakable Oozla object. When it is hit it bursts into spinning debris pieces, plays a sound, removes itself and records that it was destroyed. | 29 |
| 2599, 2600 | [`debris_l01_piece_update`](../../../src/levels/01_oozla/swamp_monster_start_attack_b.c) | Updates a falling debris piece. It drifts, tilts, bounces off walls, fades out near the end of its life and is then removed. | made by code |
| 2633 | [`mutant_firefly_update`](../../../src/levels/01_oozla/mutant_firefly_update.c) | **Mutant Fireflies**. Updates the Mutant Firefly. It wanders, chases and attacks the player, and is removed when it dies or leaves the level. | 35 |
| 2643 | [`UpdateOozlaTiltingLift`](../../../src/levels/01_oozla/muckdweller_alert_group.c) | Tilting lift: initializes its height range, moves while the hero rides it, and tilts toward the hero's offset projected on the object's axes. | 4 |
| 2644 | [`swamp_monster_update`](../../../src/levels/01_oozla/swamp_monster_update.c) | **Swamp Monster II**. Updates the Swamp Monster II. It chases and attacks the player, can grab him and throw him, and is removed when it is defeated. | 1 |
| 2646 | [`water_surface_update`](../../../src/levels/01_oozla/water_surface_update.c) | Updates an object that sits on the water: it waits until water is present, then bobs along and reacts when the camera gets close. | 8 |
| 2683 | [`scrolling_ribbon_update`](../../../src/levels/01_oozla/scrolling_ribbon_update.c) | Updates the scrolling ribbon moby. It fades in, stays for a while, fades out, and lights up its surroundings while it is visible. | 3 |
| 2701 | [`swamp_monster_arm_update`](../../../src/levels/01_oozla/swamp_monster_arm_update.c) | **Swamp Monster I**. Updates the swamp monster arm. It reaches for the hero, swings and sparks on a hit, then goes back to rest. | 3 |
| 2702 | [`swamp_monster_eye_update`](../../../src/levels/01_oozla/swamp_monster_eye_update.c) | **Swamp Monster I**. Updates the Swamp Monster I eye. It moves, plays its animations and is removed when it is finished. | 1 |
| 2706, 2707 | [`water_floater_update`](../../../src/levels/01_oozla/water_floater_update.c) | Drifts on the water, bobbing with the waves. It is nudged aside when the hero gets close. | 28 |
| 2709 | [`cutscene_trigger_update`](../../../src/levels/01_oozla/swamp_monster_release_attack_slot.c) | Cutscene trigger. When the hero walks into its zone it plays a movie, runs the level event and removes itself. | 1 |
| 2717, 2727 | [`UpdateTriggeredTransformMover`](../../../src/levels/01_oozla/update_triggered_transform_mover.c) | Slides a platform to its second spot when triggered, then slides it back. | 3 |
| 2718, 2719 | [`launched_projectile_update`](../../../src/levels/01_oozla/launched_projectile_update.c) | Moves a launched object along its path and removes it at the end. | made by code |
| 2734 | [`oozla_launcher_update`](../../../src/levels/01_oozla/oozla_launcher_update.c) | Launcher that waits for a trigger, then fires shots along its path points on a timer. It shows a glow while the hero is nearby. | 1 |
| 2739 | [`triggered_removal_update`](../../../src/levels/01_oozla/triggered_removal_update.c) | Keeps the object around until it is triggered or the level is over, then removes it. | 1 |
| 2766 | [`UpdateItemVendorMoby`](../../../src/levels/01_oozla/update_item_vendor_moby.c) | An item vendor: offers the current item table entry, compares its cost with g_player_bolts, takes the cost on purchase and removes itself. | 1 |
| 2807 | [`breakable_l01_object_update`](../../../src/levels/01_oozla/breakable_object_update.c) | Breakable object. When something hits it, it breaks into pieces, hides, and removes itself after a short wait. | 4 |
| 2823 | [`water_raft_update`](../../../src/levels/01_oozla/water_raft_update.c) | Raft on the water. It bobs up and down, and tilts when the hero stands on it. | 2 |
| 2842 | [`bursting_pod_update`](../../../src/levels/01_oozla/moby_spawn_child.c) | Updates a moby that bursts open, with several modes. It makes sparkles, bursts into particles when it is hit and is removed after it is counted. | 5 |
| 2849 | [`UpdateFloatingPlatform`](../../../src/levels/01_oozla/update_floating_platform.c) | Floating platform. It bobs on the water, tilts under the hero and is pushed away from nearby platforms. | 59 |
| 2852 | [`falling_l01_object_update`](../../../src/levels/01_oozla/falling_object_update.c) | Moves a falling object each frame and removes it when it lands or leaves the level. | made by code |
| 2859 | [`muckdweller_update`](../../../src/levels/01_oozla/muckdweller_update.c) | **Mutant Muckdweller**. Update handler for the Mutant Muckdweller moby. | 41 |
| 3107 | [`hint_message_controller_update`](../../../src/levels/01_oozla/hint_message_controller_update.c) | Each frame: tests the hero's position against the cuboids listed in the moby's pvars (IsPointInCuboid) and, from those and the saved counters, starts the numbered messages and scene dialogues. | 1 |
| 3160 | [`pose_ease_update`](../../../src/levels/01_oozla/muckdweller_fire_spit_shot.c) | Waits for its command byte, then starts its sound 0 with flag 4 (the slot kept in `sound`) and eases into its table pose; at the end stops that sound if the slot still belongs to it and plays its sound 1. | 1 |
| 3232 | [`collectible_marker_update`](../../../src/levels/01_oozla/muckdweller_fire_spit_shot.c) | Pulses the object's grey colour until the player touches it (save nibble counter at g_moby_nibble_table) or its id is already collected; then marks it and its linked record active and plays sound 0x8A1 once. | 1 |
| 3721 | [`move_to_pose_update`](../../../src/levels/01_oozla/move_to_pose_update.c) | Moves the object smoothly to a set position and angle when triggered, then keeps it there. | 1 |
| 3842 | [`breakable_object_update_timed`](../../../src/levels/01_oozla/breakable_object_update_timed.c) | Update for a breakable object: counts itself, waits to be hit, bursts with a sound and retires after a timer. | 2 |
| 3848 | [`breakable_object_update_basic`](../../../src/levels/01_oozla/breakable_object_update_basic.c) | Updates a breakable object. It adds itself to a counter on the first tick; once hit it takes itself off, throws debris and bolts with a sound, and is retired about 120 frames later. | 4 |
| 3860 | [`moby_wake_on_first_update`](../../../src/levels/01_oozla/muckdweller_fire_spit_shot.c) | Wakes the object on its first update by making it fully visible and switching state. | 1 |
| 3886 | [`breakable_object_update_burst`](../../../src/levels/01_oozla/breakable_object_update_burst.c) | Update for a breakable object: counts itself, waits to be hit, bursts with a sound and retires after a timer. | 22 |
| 3890 | [`breakable_l01_debris_update_2`](../../../src/levels/01_oozla/breakable_debris_update_2.c) | Update for a breakable object that throws debris with a sound when hit, then retires after a timer. | 4 |
| 3891 | [`breakable_l01_object_update_2`](../../../src/levels/01_oozla/breakable_object_update_2.c) | Breakable object. When something hits it, it breaks into pieces, hides, and removes itself after a short wait. | 28 |
| 3950 | [`message_l01_trigger_update`](../../../src/levels/01_oozla/message_trigger_update.c) | Trigger that waits for the hero, then shows a message, gives an item or opens its group, and removes itself. | 1 |
| 4335 | [`triggered_flash_update`](../../../src/levels/01_oozla/triggered_flash_update.c) | Counts itself, waits for the player to trigger it and then flashes an effect. | 2 |
| 4346 | [`spark_l01_burst_update`](../../../src/levels/01_oozla/spark_burst_update.c) | Waits for a hit, then bursts into sparks and sound and removes itself or stays in a final state. | 18 |
| 4688 | [`GoldBoltUpdate`](../../../src/levels/01_oozla/gold_bolt_update.c) | Gold bolt update: idle spin, hero pickup check, pickup animation and camera, removal. Adapted from RAC1's gold_bolt_update (GPL-3.0). | made by code |
| 4828 | [`oozla_intro_sequence_trigger`](../../../src/levels/01_oozla/oozla_intro_sequence_trigger.c) | Once the level's mode word reaches 6 and the timer at g_oozla_intro_timer has run out, raises the one-shot flag and starts the sequence (mode 2 first rearms the timer to 0x42). A fresh object (state 0) clears its byte at +0x30. | 1 |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 11 | [`megacorp_vendor_update`](../../../src/levels/shared/gameplay/objects/megacorp_vendor_update.c) | **Megacorp Vendor** \*. Updates the Megacorp Vendor: pulses its glow, and when the hero stands close and presses the button, starts the vendor menu. | 3 |
| 13 | [`UpdateBoltPickupMoby`](../../../src/game/gameplay/update_bolt_pickup_moby.c) | **Bolt** \*. Update a bolt pickup through initialization, falling, hopping, idle and collection. | 12 |
| 258 | [`UpdateSpatialTrigger`](../../../src/levels/shared/hero/hero_update_subsystems.c) | Updates an area trigger: tests the hero's position (or another point, if a switch is set) against a radius, a flat polygon and up to six cuboids, unless the moby forces the result. | 13 |
| 500, 501, 511 | [`CrateUpdate`](../../../src/game/gameplay/crate_update.c) | **Crate** \*. Updates a crate each frame. It handles hits, breaking, detonating, and coming back after a while. | 229 |
| 679 | [`hero_steer_along_rail_paths`](../../../src/levels/shared/hero/hero_steer_along_rail_paths.c) | Measures the rail paths once, then pulls the hero along the nearest path while the hero is riding it. | 1 |
| 737 | [`UpdateCameraPoseTrigger`](../../../src/levels/shared/camera/update_camera_pose_trigger.c) | Updates a camera trigger object: when the hero enters its zone it switches to a set camera for a while, then gives control back. | 3 |
| 805 | [`checkpoint_trigger_update`](../../../src/levels/shared/gameplay/level/checkpoint_trigger_update.c) | **Spawn Point** \*. Applies a regional activation trigger and records its checkpoint flags. | 8 |
| 832 | [`visibomb_missile_watcher_update`](../../../src/levels/shared/weapons/visibomb_missile_watcher_update.c) | Marks the object not drawable, finds the first object of the global list with id 0xAC and counts one more frame in the object's state; checks the sixteen-byte regions of the state against the target's position and releases the count as soon as one holds. | 1 |
| 1134 | [`platinum_bolt_update`](../../../src/levels/shared/gameplay/objects/platinum_bolt_update.c) | **Platinum Bolt** \*. Updates the Platinum Bolt: it floats and spins, throws off sparkles, and is collected when the hero touches it. | 2 |
| 1135 | [`teleporter_l01_update`](../../../src/levels/shared/gameplay/objects/teleporter_update.c) | **Teleporter** \*. Updates the Teleporter: spawns three spinning child objects, waits for the hero to press the button at the pad, then moves the hero to the linked teleporter. | 2 |
| 1400 | [`UpdateWeatherParticles`](../../../src/levels/shared/particles/update_weather_particles.c) | Makes the drops of rain or snow that fall around the camera in each frame, and splashes on the ground for rain. | 1 |
| 2666, 2667, 2720, 2721 | [`UpdateCuboidTriggeredMoby`](../../../src/levels/shared/moby/update_cuboid_triggered_moby.c) | Moves and rotates a moby between two poses while a cuboid trigger is occupied. | 6 |
| 2763, 2764 | [`path_platform_update`](../../../src/levels/shared/gameplay/movement/path_platform_update.c) | Moves a path-following moby along its route and carries anything riding on it. | 2 |
| 2800 | [`trigger_area_effect_update`](../../../src/levels/shared/gameplay/level/trigger_area_effect_update.c) | Watches a trigger area: while the player is inside and its conditions hold, it creates an effect and can take over the camera. | 2 |
| 3171 | [`collectible_pickup_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Updates a collectible pickup: when the player touches it, it is marked as collected and the counters go up. | 13 |
| 3253 | [`flashing_ring_update`](../../../src/levels/shared/gameplay/objects/megacorp_vendor_logo_update.c) | Updates a ring moby: it lifts out of the ground, flashes between two colors while active, then resets. | 12 |
| 3305 | [`color_l00_fade_update`](../../../src/levels/shared/moby/moby_pulse_axis_scale.c) | Fades a group of lights or objects between two colors over time, and passes the new color to every object in the group. | 11 |
| 3640 | [`activation_trigger_update`](../../../src/levels/shared/moby/moby_increment_saved_switch_counter.c) | a trigger moby: reports bad setup, waits to be activated, plays its effects and removes itself | 1 |
| 4000 | [`tv_l01_screens_update`](../../../src/levels/shared/moby/moby_increment_saved_switch_counter.c) | **TV Screens** \*. Updates a TV Screens moby: starts it, then keeps its screen effect running. | 1 |
| 4853 | [`moby_update_via_shared_handler`](../../../src/levels/shared/gameplay/objects/stub_nop_3.c) | Update handler that just calls the shared update. | 1 |

## Other files

| File | What is in it |
|---|---|
| [`activate_spline_path_camera.c`](../../../src/levels/01_oozla/activate_spline_path_camera.c) | Starts a camera path: resets its motion and mark records, measures both paths' segment lengths, primes both springs and copies the template transform |
| [`apply_hero_movement_and_resolve_displacement.c`](../../../src/levels/01_oozla/apply_hero_movement_and_resolve_displacement.c) | Apply the hero's velocity, resolve contacts, then measure the movement that resulted |
| [`bouncing_debris_update.c`](../../../src/levels/01_oozla/bouncing_debris_update.c) | Moves a bouncing piece of debris through the air |
| [`breakable_spawn_copy.c`](../../../src/levels/01_oozla/breakable_spawn_copy.c) | Creates a copy of the breakable object at the given position, using the colour and owner of the original |
| [`build_wave_grid_packet.c`](../../../src/levels/01_oozla/build_wave_grid_packet.c) | Builds the animated water wave grid |
| [`debris_spawn_piece.c`](../../../src/levels/01_oozla/debris_spawn_piece.c) | Creates one debris piece with a random speed, spin and size, and launches it from the given position |
| [`draw_five_layer_scrolling_ribbons.c`](../../../src/levels/01_oozla/draw_five_layer_scrolling_ribbons.c) | Draws the glowing scrolling ribbon strips of the moby in five layers |
| [`draw_water_sheet.c`](../../../src/levels/01_oozla/draw_water_sheet.c) | Draws the ocean: a fading strip at the shore, a far-away sheet of water, and two moving layers of water tiles around the camera |
| [`firefly_update_collision_and_light.c`](../../../src/levels/01_oozla/firefly_update_collision_and_light.c) | Per-frame upkeep for the Mutant Firefly: handles hits, its glow light, glow effect and the timers that change its speed |
| [`gfx_draw_animated_water_background.c`](../../../src/levels/01_oozla/gfx_draw_animated_water_background.c) | Builds the draw commands for the animated background water: it blends between two animation frames and adds the camera matrix |
| [`gfx_draw_glow_rings.c`](../../../src/levels/01_oozla/gfx_draw_glow_rings.c) | Draws four pulsing glow rings between the moby and camera, fading with distance |
| [`gfx_draw_scrolling_ribbon.c`](../../../src/levels/01_oozla/gfx_draw_scrolling_ribbon.c) | Draws a scrolling, fading ribbon of quads along the platform path |
| [`gfx_draw_vehicle_beam.c`](../../../src/levels/01_oozla/gfx_draw_vehicle_beam.c) | Works out a point in front of the object and a second point, then draws a line or beam between them |
| [`gfx_finish_wave_grid_packet.c`](../../../src/levels/01_oozla/gfx_finish_wave_grid_packet.c) | Finishes the water wave drawing: appends the tail quadword, puts back the four render settings saved before the water was drawn, and appends a packet that sets the GS fog color |
| [`gold_bolt_cam_update.c`](../../../src/levels/01_oozla/gold_bolt_cam_update.c) | Blend the configured cameras, or orbit the player when either endpoint is absent |
| [`gold_bolt_glow_init.c`](../../../src/levels/01_oozla/gold_bolt_glow_init.c) | Sets up the gold bolt glow values and brightness steps |
| [`hero_find_aim_target.c`](../../../src/levels/01_oozla/hero_find_aim_target.c) | Picks the target the player is aiming at: the closest visible object in front of him inside the aiming cone |
| [`hero_lock_on_tether_update.c`](../../../src/levels/01_oozla/hero_lock_on_tether_update.c) | Runs the lock-on beam from the player to the targets they have locked |
| [`hero_read_input_command_flags.c`](../../../src/levels/01_oozla/hero_read_input_command_flags.c) | Reads the latest player input and turns it into button flags |
| [`hero_update_state_machine.c`](../../../src/levels/01_oozla/hero_update_state_machine.c) | Runs the hero's per-frame logic for whichever action the hero is in (idle, run, jump, swing and so on) |
| [`hero_update_state_transitions.c`](../../../src/levels/01_oozla/hero_update_state_transitions.c) | Decides what the player does next each frame |
| [`math_step_damped_spring.c`](../../../src/levels/01_oozla/math_step_damped_spring.c) | Moves a value toward a target with a springy pull that slows over time |
| [`moby_follow_attached_target.c`](../../../src/levels/01_oozla/moby_follow_attached_target.c) | Keeps the object near the thing it is attached to, easing it toward a spot beside that target each frame |
| [`moby_pick_random_home_target.c`](../../../src/levels/01_oozla/moby_pick_random_home_target.c) | Picks a random spot near the moby's home position as its next move target; Spawns five small splash particles near the water surface under the moby; Switches on the linked trigger groups of the moby and flags it as triggered; and 5 more functions |
| [`moby_spawn_linked_helper.c`](../../../src/levels/01_oozla/moby_spawn_linked_helper.c) | Spawns a helper object linked to a parent object and puts it at the given position |
| [`moby_spawn_thrown_object.c`](../../../src/levels/01_oozla/moby_spawn_thrown_object.c) | Creates a thrown object, sets up its state and copies the start position and target into it |
| [`moby_steer_toward_target.c`](../../../src/levels/01_oozla/moby_steer_toward_target.c) | Scalar view of g_hero.motion.pos[2] (its z): retail addresses it on its own; Steers a flying moby towards the target point kept in its pvars, speeding up and braking with distance, turning with a damped spring and following the ground height |
| [`moby_update_floor_and_ceiling_heights.c`](../../../src/levels/01_oozla/moby_update_floor_and_ceiling_heights.c) | Works out the floor height under the moby and the ceiling height used to keep it above the player |
| [`muckdweller_update_targeting.c`](../../../src/levels/01_oozla/muckdweller_update_targeting.c) | Refresh linked targets and choose the nearest live member of the object's group |
| [`mutant_firefly_init.c`](../../../src/levels/01_oozla/mutant_firefly_init.c) | Sets up a Mutant Firefly when it first appears: size, starting height, random spin, timers and its first animation |
| [`oozla_intro_scene_update.c`](../../../src/levels/01_oozla/oozla_intro_scene_update.c) | Per-frame level script for the Oozla intro scene |
| [`oozla_spawn_splash_particles.c`](../../../src/levels/01_oozla/oozla_spawn_splash_particles.c) | Makes a water splash at the object: a few big ripples and many small droplets that fly up |
| [`part_spawn_burst.c`](../../../src/levels/01_oozla/part_spawn_burst.c) | Shoots out a burst of coloured particles from the moby |
| [`part_spawn_debris_burst.c`](../../../src/levels/01_oozla/part_spawn_debris_burst.c) | Sprays two bursts of trail particles along the direction stored at the start of the moby's pvars: a tight, rising burst and then a wider, more scattered one |
| [`part_spawn_explosion_particles.c`](../../../src/levels/01_oozla/part_spawn_explosion_particles.c) | Sprays random trails of particles, then starts the explosion effect |
| [`part_spawn_moving_bubbles.c`](../../../src/levels/01_oozla/part_spawn_moving_bubbles.c) | Makes bubbles while the object moves and spawns a splash when it is fast enough |
| [`part_spawn_water_splash.c`](../../../src/levels/01_oozla/part_spawn_water_splash.c) | Makes a small water splash with bubbles and drops. It will not repeat for a few frames |
| [`part_spawn_water_splash_bubbles.c`](../../../src/levels/01_oozla/part_spawn_water_splash_bubbles.c) | Spawns a water splash, bubbles and drops at the object, at most once every few frames |
| [`part_spawn_water_splash_effects.c`](../../../src/levels/01_oozla/part_spawn_water_splash_effects.c) | Throws splash effects at the object when it hits water: a big splash ring, rising bubbles and flying drops |
| [`platform_sink_when_hit.c`](../../../src/levels/01_oozla/platform_sink_when_hit.c) | Checks whether a swamp monster has touched the platform, and if so starts the platform sinking |
| [`process_hero_item_action_input.c`](../../../src/levels/01_oozla/process_hero_item_action_input.c) | Equipped-item input for the current hero state, as in RAC1's process_hero_item_action_input: starts the matching move and returns 1 when the state timer was reset |
| [`set_hero_move_state.c`](../../../src/levels/01_oozla/set_hero_move_state.c) | Changes the player's action, initializes its movement parameters and selects animation |
| [`ship_build_trail_mesh.c`](../../../src/levels/01_oozla/ship_build_trail_mesh.c) | Builds the four-slice trail mesh for the ship's current colour; Spawns a small effect object tied to a parent object and places it at the parent or at one of its joints |
| [`ship_build_trail_slices.c`](../../../src/levels/01_oozla/ship_build_trail_slices.c) | Builds the ship's four trail slices for the level's current colour |
| [`spawn_gold_bolt.c`](../../../src/levels/01_oozla/spawn_gold_bolt.c) | Spawns a gold bolt moby at a position, already in its idle state, with random spin angles |
| [`swamp_beast_init_state.c`](../../../src/levels/01_oozla/swamp_beast_init_state.c) | Sets up a swimming creature when it appears: fixes its water height, speeds, turn rates and starting animation |
| [`swamp_beast_move.c`](../../../src/levels/01_oozla/swamp_beast_move.c) | Moves a swimming creature for one frame; Same as the function above but uses a different move helper and returns its result |
| [`swamp_beast_spawn_bubbles.c`](../../../src/levels/01_oozla/swamp_beast_spawn_bubbles.c) | Makes bubbles rise from the object when the game is in the right mode, and a splash when the object is moving fast |
| [`swamp_monster_arm_init.c`](../../../src/levels/01_oozla/swamp_monster_arm_init.c) | Sets up the swamp monster arm when it appears, then starts its idle or attack animation |
| [`swamp_monster_hold_hero.c`](../../../src/levels/01_oozla/swamp_monster_hold_hero.c) | Holds the player in the monster's grip, pulling him to the monster's hand and stopping him moving |
| [`swamp_monster_init.c`](../../../src/levels/01_oozla/swamp_monster_init.c) | Sets up a Swamp Monster II when it first appears: its speeds, health and sizes, and its starting animation |
| [`swamp_monster_move_around_arena.c`](../../../src/levels/01_oozla/swamp_monster_move_around_arena.c) | Moves the Swamp Monster II around the arena centre towards its target, and returns its distance to the target |
| [`swamp_monster_spawn_splash.c`](../../../src/levels/01_oozla/swamp_monster_spawn_splash.c) | Makes a water splash with bubbles and drops where the swamp monster hits the water |
| [`swamp_monster_update_hit_reaction.c`](../../../src/levels/01_oozla/swamp_monster_update_hit_reaction.c) | Handles damage taken by the Swamp Monster II and moves its linked parts with it |
| [`tossed_debris_update.c`](../../../src/levels/01_oozla/tossed_debris_update.c) | Moves a tossed bit of debris through the air, bounces it off the ground or walls, and makes a splash and sparks when it lands in water |
| [`update_hero_velocity_for_state.c`](../../../src/levels/01_oozla/update_hero_velocity_for_state.c) | Update directional movement for the active player locomotion state |
| [`update_oozla_hero_ground_contacts.c`](../../../src/levels/01_oozla/update_oozla_hero_ground_contacts.c) | Probe the ground under the hero: surface type and height, slope, gravity direction and side tilts |
| [`update_oozla_linked_group_damage.c`](../../../src/levels/01_oozla/update_oozla_linked_group_damage.c) | Handles damage to the swamp monster parts and reacts with hit animations, pushes and bubbles |
| [`update_spline_path_camera.c`](../../../src/levels/01_oozla/update_spline_path_camera.c) | Moves a scripted camera along its spline path, looking at a target moby or at a point that advances along a second spline, with an angle (probably roll) blended between keyed segments |
