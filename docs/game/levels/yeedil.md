# Yeedil: Protopet Factory (level 20)

The last planet: the headquarters of Megacorp, with the best versions of most enemies, and the mutated protopet as the last boss.

The code is in [`src/levels/20_yeedil/`](../../../src/levels/20_yeedil) (99 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Missions

| Mission | In the list when | Done when |
|---|---|---|
| Fly through Megacorp's Space Defenses | never by itself | never by itself |
| Break into Megacorp Headquarters | from the start | scene 157 has played |
| Defeat the mutated Protopet | scene 159 has played | never by itself |

## Enemies in the Monsterpedia

| Name | Class | Placed |
|---|---|---|
| Megacorp Trooper | 3342, 3343 | 110 |
| Megacorp Hover Tank | 3260 | 9 |
| Protopet | 2921 | 72 |
| Receiver Bot v3.0 | 3809 | 20 |
| Mutant Protopet | 4576 | 1 |

## The mutated protopet (4576)

`yeedil_boss_update`.

| State | What it does | Goes on when |
|---|---|---|
| 1 | picks its next step | |
| 2 | walks and grabs | it has something: 3 |
| 3 | bounces around with an electric orb | the time is over and the hero is not hurt: 2, or it calls a small protopet |
| 4, 5 | goes to a small protopet and throws it | the throw is over (frame 60): 6 |
| 6 | turns to the hero | he is in range: the attack that it picked before |
| 7 | spits a shot | its time is over |
| 8 to 11 | other shots, one of them a group of shots | `blink_delay` is over |
| 12 | wakes the small protopets of its group | 21 are awake: 13 |
| 13, 14 | walks around while they fight | fewer than 3 are left: 1 |
| 15, 16 | hits near the hero (up to 9 metres) or far (12 to 30 metres) | two hits, or the hero is hurt: 3 |
| 17 to 23 | dead: all small ones go, then movies 30 and 31 and the end of the game | |
| 24, 25 | the same walk and attack for the scene mode | |

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 1271 | [`collectable_update`](../../../src/levels/20_yeedil/moby_set_scaled_speed_capped.c) | Once its conditions are met, marks this collectable as picked up in the level save tables and then removes it or moves it to its next state. | 2 |
| 1352 | [`scripted_pickup_update`](../../../src/levels/20_yeedil/scripted_pickup_update.c) | Updates moby class 1352: a scripted pickup. It waits for a linked moby to reach a state, records it in the save data, plays a sound, and finishes after two seconds. | 1 |
| 3126 | [`UpdateLinkedPlatformController`](../../../src/levels/20_yeedil/update_linked_platform_controller.c) | The platform controller records switch edges and raises its linked platform. | 1 |
| 3882 | [`spark_l20_burst_update`](../../../src/levels/20_yeedil/spark_burst_update.c) | Updates a spark-spraying effect (moby class 3882) during a Yeedil scene. At a set moment it fires a burst, then it keeps shooting sparks from a scene object while the scene runs. | 1 |
| 3950 | [`message_l20_trigger_update`](../../../src/levels/20_yeedil/message_trigger_update.c) | Updates a trigger object (moby class 3950). It waits for the player, starts a message when conditions are met, hands out an item when the message ends, and then removes itself. | 2 |
| 3976 | [`tethered_body_update`](../../../src/levels/20_yeedil/tethered_body_update.c) | Updates moby class 3976: sets itself up, then keeps moving as a tethered body and drags its attached part along by the distance it moved. | 1 |
| 4464 | [`rotating_object_update`](../../../src/levels/20_yeedil/rotating_object_update.c) | Updates moby class 4464: a rotating object that turns for a set time, plays a sound while turning, and keeps a copy of itself and any riders moving with it. | 3 |
| 4509 | [`orbiting_shard_update`](../../../src/levels/20_yeedil/orbiting_shard_update.c) | Updates moby class 4509: a glowing shard that circles in place, then flies at the player, and breaks with sparks when it hits something. | made by code |
| 4510 | [`yeedil_small_enemy_update`](../../../src/levels/20_yeedil/yeedil_small_enemy_update.c) | Runs the small Yeedil enemy each frame (moby class 4510). It circles the hero, chases, shoots when lined up, and falls over when it is hurt. | 20 |
| 4525 | [`falling_l20_debris_update`](../../../src/levels/20_yeedil/group_count_active_members.c) | Moves the debris, applies gravity and damping, then sweeps for collisions. Marks the moby as spawned when its timer expires. | made by code |
| 4576 | [`yeedil_boss_update`](../../../src/levels/20_yeedil/yeedil_boss_update.c) | **Mutant Protopet**. Runs the main Yeedil enemy each frame (moby class 4576). It walks, throws things and shoots at the hero, calls in helpers, and plays the scripted end of the fight. | 1 |
| 4584 | [`swinging_l20_arm_update`](../../../src/levels/20_yeedil/swinging_arm_update.c) | Runs the swinging arm (moby class 4584). It goes through its raise, drop and settle steps and keeps its linked object attached to it. | 1 |
| 4588 | [`launch_platform_update`](../../../src/levels/20_yeedil/launch_platform_update.c) | Runs the launch platform (moby class 4588). It shakes and bounces while the hero is on it, then fires out its cargo and blows up. | 11 |
| 4591 | [`switch_platform_update`](../../../src/levels/20_yeedil/group_count_active_members.c) | Updates a platform that rises when a switch is pressed and plays a sound as it starts moving. | 2 |
| 4617 | [`floor_l20_switch_update`](../../../src/levels/20_yeedil/floor_switch_update.c) | Runs the glowing floor switch (moby class 4617). When the hero stands on it, it switches on its linked objects and sets off its event. | 1 |
| 4662 | [`switch_platform_quiet_update`](../../../src/levels/20_yeedil/group_count_active_members.c) | Updates a platform that rises when a switch is pressed, like the one above but silent. | 2 |
| 4675 | [`elevator_l20_update`](../../../src/levels/20_yeedil/group_count_active_members.c) | Updates an elevator that slides between two heights with a sound, and carries anything standing on it. | 1 |
| 4678 | [`cycling_platform_update`](../../../src/levels/20_yeedil/group_count_active_members.c) | Updates a platform that rises, waits, drops and waits again in a repeating cycle. | 3 |
| 4685 | [`water_patch_update`](../../../src/levels/20_yeedil/water_patch_update.c) | Runs a patch of water (moby class 4685). It builds and draws the water tiles and turns on the objects linked to it. | 6 |
| 4687 | [`eased_platform_update`](../../../src/levels/20_yeedil/eased_platform_update.c) | Moves a platform (moby class 4687) smoothly from its start to the end of a path once it is triggered, then removes it. | 14 |
| 4698 | [`debris_l20_update`](../../../src/levels/20_yeedil/group_count_active_members.c) | Moves, spins and bounces a piece of debris off walls, then fades it out and removes it. | made by code |
| 4713 | [`triggered_l20_burst_update_2`](../../../src/levels/20_yeedil/triggered_burst_update_2.c) | Update handler for moby class 4713: it arms itself, waits for a trigger, then plays a burst effect and removes itself. | 12 |
| 4739 | [`rising_l20_platform_update`](../../../src/levels/20_yeedil/rising_platform_update.c) | Update handler for moby class 4739: lifts the object upward when it is triggered, then holds it at the top. | 1 |
| 4802 | [`UpdateYeedilParticleEmitter`](../../../src/levels/20_yeedil/update_yeedil_particle_emitter.c) | Updates the glowing particle effect (moby class 4802). It fades the effect in while its owner is close, spawns drifting sparks every frame, and removes itself once it has faded out. | made by code |
| 4819 | [`pop_target_update`](../../../src/levels/20_yeedil/pop_target_update.c) | Update handler for moby class 4819: it sets itself up, waits quietly, and pops with an effect when the player targets it or comes close. | 1 |
| 4846 | [`yeedil_projectile_update`](../../../src/levels/20_yeedil/yeedil_projectile_update.c) | Update handler for moby class 4846, a flying projectile: it moves, bounces off walls, falls and spins, and is removed when it hits something or its time runs out. | made by code |
| 4847 | [`UpdateTargetedProjectileBursts`](../../../src/levels/20_yeedil/update_targeted_projectile_bursts.c) | Alternates between target selection and directed projectile bursts. | 8 |
| 4850 | [`projectile_l20_update`](../../../src/levels/20_yeedil/projectile_update.c) | Flies a shot forward each frame, checks what it hits, and on a hit makes sparks and removes the shot. | made by code |
| 4851 | [`trooper_update`](../../../src/levels/20_yeedil/trooper_update.c) | Per-frame update of the Megacorp trooper: it picks a target, walks, turns and shoots, and breaks apart when it is hit. | 8 |
| 4855 | [`homing_l20_shot_update`](../../../src/levels/20_yeedil/homing_shot_update.c) | Update handler for moby class 4855, a homing shot: it steers and moves each frame, leaves a particle trail, and explodes when it hits something. | made by code |
| 4856 | [`yeedil_enemy_update`](../../../src/levels/20_yeedil/moby_set_scaled_speed_capped.c) | Runs the per-frame states of this enemy: it picks its animation by state, spreads a trail effect while it walks, and removes itself when it dies. | 2 |
| 4870 | [`bobbing_l20_platform_update`](../../../src/levels/20_yeedil/bobbing_platform_update.c) | Moves a platform up and down in a repeating wave and passes its movement on to what rides on it. | 2 |
| 4886 | [`electric_orb_update`](../../../src/levels/20_yeedil/moby_set_scaled_speed_capped.c) | Makes a glowing orb pulse: it spins the angle, blends two colours with a wave and fades the colour, then queues the orb to be drawn. | made by code |
| 4890 | [`triggered_l20_burst_update`](../../../src/levels/20_yeedil/triggered_burst_update.c) | Updates moby class 4890: waits for its trigger, puts out a burst of effects and a sound, then removes itself after a short timer. | 2 |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 11 | [`megacorp_vendor_update`](../../../src/levels/shared/gameplay/objects/megacorp_vendor_update.c) | **Megacorp Vendor** \*. Updates the Megacorp Vendor: pulses its glow, and when the hero stands close and presses the button, starts the vendor menu. | 4 |
| 500, 511, 512 | [`CrateUpdate`](../../../src/game/gameplay/crate_update.c) | **Crate** \*. Updates a crate each frame. It handles hits, breaking, detonating, and coming back after a while. | 112 |
| 737 | [`UpdateCameraPoseTrigger`](../../../src/levels/shared/camera/update_camera_pose_trigger.c) | Updates a camera trigger object: when the hero enters its zone it switches to a set camera for a while, then gives control back. | 2 |
| 758, 803 | [`swingshot_node_update`](../../../src/levels/shared/gameplay/objects/swingshot_node_update.c) | **Swingshot Node** \*. Updates a Swingshot node moby: sets it up, aims it at the hero, shoots sparks, and re-arms it when its trigger turns on. | 6 |
| 805 | [`checkpoint_trigger_update`](../../../src/levels/shared/gameplay/level/checkpoint_trigger_update.c) | **Spawn Point** \*. Applies a regional activation trigger and records its checkpoint flags. | 5 |
| 832 | [`visibomb_missile_watcher_update`](../../../src/levels/shared/weapons/visibomb_missile_watcher_update.c) | Marks the object not drawable, finds the first object of the global list with id 0xAC and counts one more frame in the object's state; checks the sixteen-byte regions of the state against the target's position and releases the count as soon as one holds. | 1 |
| 1039 | [`trigger_list_check_hero`](../../../src/levels/shared/gameplay/level/level_list_add_key.c) | Checks the listed objects each frame and sends the hero into a new state when the hero reaches one of them. | 1 |
| 1134 | [`platinum_bolt_update`](../../../src/levels/shared/gameplay/objects/platinum_bolt_update.c) | **Platinum Bolt** \*. Updates the Platinum Bolt: it floats and spins, throws off sparkles, and is collected when the hero touches it. | 2 |
| 2163 | [`rotating_piece_update`](../../../src/levels/shared/gameplay/objects/rotating_piece_update.c) | Update for the moby class 2163 rotating piece. | 13 |
| 2198 | [`challenge_controller_update`](../../../src/levels/shared/system/challenge_controller_update.c) | Update for the moby class 2198 challenge controller. | 1 |
| 2461 | [`blue_swingshot_target_update`](../../../src/levels/shared/moby/moby_place_held_object.c) | **Blue Swingshot Target** \*. Updates the Blue Swingshot Target. Once active, it turns two of its rotation values toward their goals. | 1 |
| 2480, 2487 | [`lamp_controller_update`](../../../src/levels/shared/math/math_random_curved_scale.c) | **Scenery Ship** \*. State machine of the controller object that owns a group id list. | 30 |
| 2596 | [`table_positioned_update`](../../../src/levels/shared/gameplay/objects/table_positioned_update.c) | when the object is idle, retargets it at its state's table entry: takes the slot's limit and the entry's position, restarts the timer and switches to state 1 | 13 |
| 2645 | [`table_positioned_b_update`](../../../src/levels/shared/gameplay/objects/table_positioned_b_update.c) | when the object is idle, retargets it at its state's table entry: takes the entry's position, restarts the timer and switches to state 1 | 6 |
| 2812 | [`moby_handler_empty`](../../../src/levels/shared/moby/moby_pulse_axis_scale.c) | Does nothing. | 4 |
| 2857 | [`infiltrator_lock_update`](../../../src/levels/shared/gameplay/objects/infiltrator_lock_update.c) | **Infiltrator Lock** \*. Runs the Infiltrator lock (moby class 2857): waits for the player to press the button, plays the camera move, starts the puzzle and marks the lock as opened when it is solved. | 1 |
| 2921 | [`protopet_update`](../../../src/levels/shared/gameplay/objects/protopet_update.c) | **Protopet**. Per-frame update for the Protopet: sets it up on the first frame, then runs its checks and behavior. | 72 |
| 3168 | [`teleporter_l02_update`](../../../src/levels/shared/gameplay/objects/teleporter_update_2.c) | **Teleporter** \*. Run the control's activation, orbit and captured-object transition states. | 7 |
| 3253 | [`flashing_ring_update`](../../../src/levels/shared/gameplay/objects/megacorp_vendor_logo_update.c) | Updates a ring moby: it lifts out of the ground, flashes between two colors while active, then resets. | 3 |
| 3260 | [`hover_tank_update`](../../../src/levels/shared/vehicles/hover_tank_update.c) | **Megacorp Hover Tank**. Per-frame update of this enemy: handles its state changes, starts its animations and keeps its position in sync. | 9 |
| 3343 | [`trooper_legs_update`](../../../src/levels/shared/enemies/trooper_legs_update.c) | **Megacorp Trooper**. Update for the Megacorp Trooper Legs (moby class 3343). It picks what the trooper does next: walk, aim, shoot or die. | 110 |
| 3792 | [`rotating_trigger_update`](../../../src/levels/shared/gameplay/level/rotating_trigger_update.c) | Per-frame update for moby class 3792 (a rotating trigger): it turns, glows, and switches on its linked objects when touched. | 10 |
| 3809 | [`receiver_bot_update`](../../../src/levels/shared/enemies/receiver_bot_update.c) | **Receiver Bot v3.0**. Runs every frame for the Receiver Bot style enemy. | 20 |
| 4507 | [`level_marker_update_fading`](../../../src/levels/shared/gameplay/level/level_marker_update_fading.c) | Shows a glowing level marker that fades out when its linked object is activated, then removes itself. | 11 |
| 4589 | [`cam_mode_noop_c`](../../../src/levels/shared/camera/cam_follow_run_frame.c) | Camera hook that does nothing. | 3 |
| 4626 | [`banner_update`](../../../src/levels/shared/gameplay/objects/banner_update.c) | Starts the banner object: on its first frame seeds the phase and copies its position, then every frame while it is live turns the frame counter into a phase over 60 frames, eases the rise and the two path samples from it, and queues the three updaters; finally hands the state's two coordinates to the shared mover. | 11 |
| 4695 | [`UpdateTriggeredTiltingPlatform`](../../../src/levels/shared/gameplay/objects/update_triggered_tilting_platform.c) | Moves a platform to its destination when triggered, bobs it up and down, and tilts it as the hero stands on it. | 2 |
| 4755 | [`triggered_effect_update`](../../../src/levels/shared/moby/moby_apply_fade_color_to_linked.c) | Waits for a trigger, then plays a short effect sequence once it has fired. | 9 |
| 4789 | [`water_sheet_update`](../../../src/levels/shared/effects/water_sheet_update.c) | Per-frame update of the water sheet object: scrolls the water textures with the hero movement, bobs the water height with a wave, and queues the water draw. | 1 |
| 4853 | [`moby_update_via_shared_handler`](../../../src/levels/shared/gameplay/objects/stub_nop_3.c) | Update handler that just calls the shared update. | 1 |

## Other files

| File | What is in it |
|---|---|
| [`activate_group_member_at.c`](../../../src/levels/20_yeedil/activate_group_member_at.c) | Finds the first unused object in a group, puts it at the given position and launches it with the given velocity |
| [`bouncing_projectile_update.c`](../../../src/levels/20_yeedil/bouncing_projectile_update.c) | Moves a falling, bouncing object each frame and reacts when it hits something; Moves a bouncing object each frame, counts how many times it has moved, and bounces or breaks apart when it hits something |
| [`debris_spawn_piece.c`](../../../src/levels/20_yeedil/debris_spawn_piece.c) | Creates a small piece of debris (moby class 4698) at the given place with a random size and spin |
| [`electric_orb_draw_arms.c`](../../../src/levels/20_yeedil/electric_orb_draw_arms.c) | Draws the ten fading arms of the electric orb, each one following behind the orb |
| [`electric_orb_draw_ball.c`](../../../src/levels/20_yeedil/electric_orb_draw_ball.c) | Draws the glowing ball of the electric orb and the small flares around it |
| [`electric_orb_set_position_mode.c`](../../../src/levels/20_yeedil/electric_orb_set_position_mode.c) | Places the electric orb at a position and sets its mode |
| [`electric_orb_spawn.c`](../../../src/levels/20_yeedil/electric_orb_spawn.c) | Creates the electric orb at a position and sets up the directions of its eight arms |
| [`electric_orb_update_trails.c`](../../../src/levels/20_yeedil/electric_orb_update_trails.c) | Updates and draws the eight lightning trails of the electric orb, adding sparks at their tips |
| [`emit_jittered_particle_trail.c`](../../../src/levels/20_yeedil/emit_jittered_particle_trail.c) | Throws glowing particles around the object and a few small ones along a line toward its target |
| [`find_last_group_member_in_range.c`](../../../src/levels/20_yeedil/find_last_group_member_in_range.c) | Looks through the groups linked to the given object and returns the last enabled member that is close to this enemy, or 0 if none is |
| [`gfx_draw_projectile_trail.c`](../../../src/levels/20_yeedil/gfx_draw_projectile_trail.c) | Draws the glowing trail behind a shot as a scrolling ribbon with a brighter core |
| [`gfx_draw_ribbon_along_points.c`](../../../src/levels/20_yeedil/gfx_draw_ribbon_along_points.c) | Draws a ribbon along a loop of points, with a second narrower bevel strip drawn on the inside edge |
| [`group_count_live_members.c`](../../../src/levels/20_yeedil/group_count_live_members.c) | Counts how many objects of a group are still alive (not in state 6) |
| [`hero_decide_state_transition.c`](../../../src/levels/20_yeedil/hero_decide_state_transition.c) | Runs every frame for the player on the Yeedil level |
| [`hero_exit_vehicle_mode.c`](../../../src/levels/20_yeedil/hero_exit_vehicle_mode.c) | Takes the hero out of vehicle or ride mode and puts it back on foot |
| [`hero_find_aim_target.c`](../../../src/levels/20_yeedil/hero_find_aim_target.c) | Target selection: the nearest visible candidate in front of the player within the aim cone |
| [`hero_handle_hazard_contact.c`](../../../src/levels/20_yeedil/hero_handle_hazard_contact.c) | Handles the hero touching a hurting object and, when asked, pushes the hero away and plays the hurt animation |
| [`hero_load_state_by_mode.c`](../../../src/levels/20_yeedil/hero_load_state_by_game_mode.c) | Picks the variant of the shared loader the current game state selects |
| [`hero_set_move_state.c`](../../../src/levels/20_yeedil/hero_set_move_state.c) | Changes the player's action, initializes its movement parameters and selects animation |
| [`hero_update_frame.c`](../../../src/levels/20_yeedil/hero_update_frame.c) | Runs the hero once per frame: checks for damage, updates timers and hands the hero over to the game |
| [`hero_update_state_machine.c`](../../../src/levels/20_yeedil/hero_update_state_machine.c) | Runs the hero's current state for one frame, switching on the state id at 0x2294: reads the pad, steers, sets speed and velocity, picks animations and spawns effects and hits |
| [`hero_update_timers.c`](../../../src/levels/20_yeedil/hero_update_timers.c) | Counts up the hero frame timers each frame, ticks down cooldowns and updates the hero reach distance |
| [`homing_shot_spawn.c`](../../../src/levels/20_yeedil/homing_shot_spawn.c) | Creates a homing shot (moby class 4855) at a position, aimed at a target, and returns it |
| [`level_interpolate_by_counter.c`](../../../src/levels/20_yeedil/level_interpolate_by_counter.c) | Gives a value that slides from one number to another as a level counter moves between a start and an end count |
| [`lock_on_tether_update.c`](../../../src/levels/20_yeedil/lock_on_tether_update.c) | Updates the lock-on tether |
| [`menu_build_entry_list.c`](../../../src/levels/20_yeedil/menu_build_entry_list.c) | Fills the menu entry list from a table of ids, then finds which entry is currently picked and stores its position in the menu |
| [`moby_get_targeted_flag.c`](../../../src/levels/20_yeedil/moby_get_targeted_flag.c) | Returns the flag that says whether this object has been marked as targeted; Puts the object back into its quiet idle state and clears its visibility flags; Blows up the projectile with a burst of sparks, adds an impact mark if it hit something, and removes it; and 1 more functions |
| [`moby_set_motion_limits.c`](../../../src/levels/20_yeedil/moby_set_motion_limits.c) | Sets the motion limits of a moby from four stored settings, converting them to game units; Sets the motion limits of a moby like the function above, and also stores an extra range value; Turns a point from the moby's own space into world space by rotating it and adding the moby position; and 3 more functions |
| [`moby_start_path_movement.c`](../../../src/levels/20_yeedil/moby_start_path_movement.c) | Starts the object moving along a path from a given start position |
| [`object_life_timer_update.c`](../../../src/levels/20_yeedil/object_life_timer_update.c) | A countdown object: set up once, then it drains its timer by the animation's step and changes state at the end of the count or on a long step |
| [`object_swing_along_arc.c`](../../../src/levels/20_yeedil/object_swing_along_arc.c) | Swings the object back and forth along an arc around its anchor, reversing at each end |
| [`part_spawn_spark_burst.c`](../../../src/levels/20_yeedil/part_spawn_spark_burst.c) | Throws 20 bursts of sparks and smoke out from a point |
| [`path_follow_pop_on_touch.c`](../../../src/levels/20_yeedil/path_follow_pop_on_touch.c) | Pulls the object along its path, and pops it if an object of moby class 4576 is touching it |
| [`projectile_spawn.c`](../../../src/levels/20_yeedil/projectile_spawn.c) | Creates a Yeedil shot at a position with a direction and a size, owned by another object |
| [`select_hero_state_animation.c`](../../../src/levels/20_yeedil/select_hero_state_animation.c) | Picks which animation the hero should use for its current state: standing, weapon pose, or a ride pose |
| [`set_yeedil_hero_vehicle_mode.c`](../../../src/levels/20_yeedil/set_yeedil_hero_vehicle_mode.c) | Puts the hero into a new mode (on foot or riding) and attaches it to the given object; Grows or shrinks the hero collision capsule toward the size its current pose needs; Checks for a wall in front of the hero and slides the hero along it instead of into it |
| [`spawn_health_threshold_effects.c`](../../../src/levels/20_yeedil/spawn_health_threshold_effects.c) | Drops pieces off the trooper as its health falls, and removes its parts when it is out of health |
| [`trooper_aim_at_target.c`](../../../src/levels/20_yeedil/trooper_aim_at_target.c) | Turns the trooper toward its target, tilts it up or down to aim, then runs the move step |
| [`trooper_choose_target.c`](../../../src/levels/20_yeedil/trooper_choose_target.c) | Chooses what the trooper aims at: the nearest valid target, or its owner if there is none |
| [`trooper_count_closer_mates.c`](../../../src/levels/20_yeedil/trooper_count_closer_mates.c) | Checks how many trooper friends are closer to the player than this one and records whether it is among the closest two |
| [`trooper_init_spawned.c`](../../../src/levels/20_yeedil/trooper_init_spawned.c) | Sets up a spawned object at pos/rot; if it finds its slot it passes the three link words on |
| [`trooper_legs_destroy_group.c`](../../../src/levels/20_yeedil/trooper_legs_destroy_group.c) | Destroys every Megacorp Trooper Legs object in the given group |
| [`trooper_setup_stats_target.c`](../../../src/levels/20_yeedil/trooper_setup_stats_target.c) | Sets up the trooper stats and hit settings on its first frame, then handles damage and picks where to aim |
| [`trooper_spawn_from_free_slot.c`](../../../src/levels/20_yeedil/trooper_spawn_from_free_slot.c) | Finds the first object of the group whose state is 6, makes parent its parent and sets it up at pos; returns it, or 0 if there is none or the setup fails |
| [`trooper_update_body.c`](../../../src/levels/20_yeedil/trooper_update_body.c) | Updates the trooper every frame: its body parts, its aim at the player, and its age counter; Plays one animation on the trooper and on its torso part; Takes the trooper apart: resets it and deletes its torso and leg parts; and 6 more functions |
| [`turret_move_toward_target.c`](../../../src/levels/20_yeedil/turret_move_toward_target.c) | Moves the turret toward its target spot, works out how far it must turn, and returns the distance still to go |
| [`turret_spawn_from_group.c`](../../../src/levels/20_yeedil/turret_spawn_from_group.c) | Wakes an idle turret from a group of objects, places it at a position facing a direction, and returns it (or null if none is free) |
| [`turret_turn_toward_target.c`](../../../src/levels/20_yeedil/turret_turn_toward_target.c) | Turns the turret to face its target and eases its yaw and pitch toward the aimed angles; Makes the object vanish with an impact effect and puts it back into its resting state; Creates a new projectile (moby class 4846) at a position, with a direction, speed and lifetime, and returns it |
| [`turret_update_bob_aim.c`](../../../src/levels/20_yeedil/turret_update_bob_aim.c) | Ends each turret frame: counts the frame, bobs the turret up and down, and turns its aim |
| [`turret_update_health_aim.c`](../../../src/levels/20_yeedil/turret_update_health_aim.c) | Handles the turret's health and aim target: sets it up on the first frame, takes damage from hits, and blows up when its health reaches zero |
| [`update_bouncing_moby.c`](../../../src/levels/20_yeedil/update_bouncing_moby.c) | Makes the enemy fall and bounce on the ground while it turns toward the hero or its target |
| [`yeedil_boss_choose_attack.c`](../../../src/levels/20_yeedil/yeedil_boss_choose_attack.c) | Picks which attack the enemy does next. It avoids repeating the same attack until all of them have been used |
| [`yeedil_boss_compute_shot_launch.c`](../../../src/levels/20_yeedil/yeedil_boss_compute_shot_launch.c) | Works out where the enemy fires from and how fast and in which direction the shot flies, with a bit of randomness |
| [`yeedil_boss_compute_side_step.c`](../../../src/levels/20_yeedil/yeedil_boss_compute_side_step.c) | Works out a spot beside a path point, to the side of the direction toward the hero, for the enemy to walk to |
| [`yeedil_boss_disable_hazards.c`](../../../src/levels/20_yeedil/yeedil_boss_disable_hazards.c) | Walks through every object in the level and turns off the ones from four particular classes |
| [`yeedil_boss_explode_death.c`](../../../src/levels/20_yeedil/yeedil_boss_explode_death.c) | Runs the big enemy death |
| [`yeedil_boss_find_group_target.c`](../../../src/levels/20_yeedil/yeedil_boss_find_group_target.c) | Chooses a target for the enemy |
| [`yeedil_boss_fire_lobbed_projectile.c`](../../../src/levels/20_yeedil/yeedil_boss_fire_lobbed_projectile.c) | Throws a projectile at the hero. The throw angle is kept inside a fixed range and a little randomness is added |
| [`yeedil_boss_frame_upkeep.c`](../../../src/levels/20_yeedil/yeedil_boss_frame_upkeep.c) | Does the upkeep shared by every state of the big enemy |
| [`yeedil_boss_init_damage.c`](../../../src/levels/20_yeedil/yeedil_boss_init_damage.c) | Sets up the big enemy when it first appears and handles its health |
| [`yeedil_boss_init_group.c`](../../../src/levels/20_yeedil/yeedil_boss_init_group.c) | Gets every object in this enemy group ready for the fight by setting a value on it and starting its setup |
| [`yeedil_boss_launch_group_shot.c`](../../../src/levels/20_yeedil/yeedil_boss_launch_group_shot.c) | Launches the group shot from the enemy muzzle toward the hero; Launches a damaging shot from the enemy muzzle, scaled by its speed and damage settings |
| [`yeedil_boss_place_group_member.c`](../../../src/levels/20_yeedil/yeedil_boss_place_group_member.c) | Takes the first usable object of the enemy group, moves it to the given place and starts it with a small effect |
| [`yeedil_boss_spawn_lobbed_object.c`](../../../src/levels/20_yeedil/yeedil_boss_spawn_lobbed_object.c) | Creates an object of the given class at the owner and throws it in an arc toward the target |
| [`yeedil_boss_spawn_minion_at_point.c`](../../../src/levels/20_yeedil/yeedil_boss_spawn_minion_at_point.c) | Picks a spawn point on the arena edge that is in front of the camera and not too close to the hero or the enemy, then launches a helper there |
| [`yeedil_boss_spawn_minions_edge.c`](../../../src/levels/20_yeedil/yeedil_boss_spawn_minions_edge.c) | Every so often tries to place new helper enemies at random spots along the edge of the arena, four at a time or six when the boss is angry |
| [`yeedil_boss_start_jump.c`](../../../src/levels/20_yeedil/yeedil_boss_start_jump.c) | Gets the enemy ready to jump |
| [`yeedil_boss_update_camera.c`](../../../src/levels/20_yeedil/yeedil_boss_update_camera.c) | Turns the fight camera a little each frame so it keeps the enemy in view relative to the hero |
| [`yeedil_boss_update_grab.c`](../../../src/levels/20_yeedil/yeedil_boss_update_grab.c) | Runs one step of the enemy grab move |
| [`yeedil_destroy_group_protopets.c`](../../../src/levels/20_yeedil/yeedil_destroy_group_protopets.c) | For every entity of the object's group (the id list g_group_l20_id_lists[self[0x21]], ids masked with 0x7FFF, 0x100-byte records at g_group_l20_member_table) of class 0xB69 whose state byte is neither 0xFE nor 0xFD, calls SetDeathBits_pal(e, 0, 1) and protopet_end_action(e, 0) |
| [`yeedil_enemy_spawn_shot.c`](../../../src/levels/20_yeedil/yeedil_enemy_spawn_shot.c) | Spawns a projectile next to its owner and points it at the hero |
| [`yeedil_wake_group_troopers.c`](../../../src/levels/20_yeedil/yeedil_wake_group_troopers.c) | Wakes up the troopers of this group that were waiting, switching them to their next state |
