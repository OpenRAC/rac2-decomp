# Endako: Megapolis (level 3)

The city Megapolis. The thief has Clank here. The hero plays a part of the level as Clank alone, who has to open the way for Ratchet. The level ends with the fight against the leader of Thugs-4-Less in his helicopter.

The code is in [`src/levels/03_endako/`](../../../src/levels/03_endako) (71 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Missions

| Mission | In the list when | Done when |
|---|---|---|
| Rescue Clank from the thief | from the start | progress flag `CLANK_RESCUED` is set |
| Repair Clank | progress flag `CLANK_RESCUED` is set | progress flag `CLANK_REPAIRED` is set |
| Free Ratchet | progress flag `CLANK_REPAIRED` is set | progress flag `RATCHET_FREED` is set |
| Visit Clank's apartment | from the start | `menu_are_all_status_bytes_set` says so |
| Shoot down the Thugs-4-Less ship | progress flag `THUG_SHIP_SEEN` is set | progress flag `THUG_SHIP_SHOT_DOWN` is set |

## Enemies in the Monsterpedia

| Name | Class | Placed |
|---|---|---|
| Megacorp Sweeper Bot | 4083 | 87 |
| Megacorp Laser Bot | 4093 | 28 |
| Megacorp Rivet Bot | 4092 | 5 |
| Thugs-4-Less Leader (Helicopter) | 3210 | 1 |

## The Thugs-4-Less leader in his helicopter (3210)

`endako_boss_update`. The helicopter flies between points of its paths and attacks when it is at one.

| State | What it does | Goes on when |
|---|---|---|
| 1 to 5 | waits for the hero in its areas, plays scene 54 | the scene is over |
| 6 | flies to the next point | it is there and its timer is over: `boss_choose_next_behaviour` picks an attack |
| 7, 8 | turns one or both guns out, then swings them back and fires a spark shot every 8 frames | the guns are at the other side |
| 10, 11 | opens its front and shoots straight ahead, 2 to 6 times | the count is over |
| 12 | lobs shots from the left and the right side in turn | its timer is over |
| 13 | gets ready for state 10 | the animation is over |
| 14, 15 | dead: explosions, sinks, plays the last scene | it is gone |

How often it shoots in state 11 depends on the lane it is in: 2 or 3 times in the first, 3 to 5 in the second, 4 to 6 in
the third.

## The robots

- **Sweeper Bot (4083)**: walks between points, and comes to the hero when it finds him. When it breaks and `respawns` is set,
  it hides, waits until nothing stands at its place, comes back whole and walks along its path again.
- **Laser Bot (4093)**: follows a path with its beam on the floor. One kind waits (state 4) until the hero is Clank, and then
  goes after him, swinging a little from side to side (state 5). It explodes when a hit kills it or when it leans too far.
- **Rivet Bot (4092)**: waits 60 ticks, then shoots a rivet from one hand and then the other. Each shot goes farther away, up to
  12 metres, then it stops and starts again. A hero right in front of it is hit too.

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 2372 | [`rotor_update`](../../../src/levels/03_endako/rotor_update.c) | Updates the spinning, wobbling rotor object. It keeps turning, fades out when its trigger is on, and looks after its looping sound. | 5 |
| 2377 | [`camera_console_update`](../../../src/levels/03_endako/camera_console_update.c) | Updates a camera console. When the player stands in front of it and presses the button, the view switches to a remote camera, and it switches back on the next press. | 2 |
| 2378 | [`spring_holder_update`](../../../src/levels/03_endako/spring_holder_update.c) | Per-frame update of moby class 2378: a platform that holds an object, bobs up and down on a spring and lowers it onto the ground or another moby. | 2 |
| 2380, 2949, 3324 | [`explosive_crate_update`](../../../src/levels/03_endako/explosive_crate_update.c) | **Explosive Crate** \*. Per-frame update of moby class 2380 (Explosive Crate) and the two classes that share its code (2949 and 3324): they sit, get knocked up, fall, flash, then blow up and respawn. | 3 |
| 2425 | [`fan_update_l03`](../../../src/levels/03_endako/fan_update.c) | **Fan**. Gives a spinning object a random turn speed and direction when it starts, then keeps turning it at that rate. | 8 |
| 2427 | [`UpdateThreeScrollOffsets`](../../../src/levels/03_endako/fan_update.c) | Slowly scrolls the texture of an object so it looks like moving water or energy. | 1 |
| 2437 | [`tube_start_update`](../../../src/levels/03_endako/tube_start_update.c) | **Tube Start**. Per-frame update of moby class 2437 (Tube Start): lets the player step in, shoots them along the tube and lights up its glow while it is active. | 5 |
| 2452 | [`ant_ring_update`](../../../src/levels/03_endako/console_start_remote_view.c) | **Ant Ring**. Turns a spinning object toward a random heading and keeps its sound playing while it is active. | 12 |
| 2453 | [`ant_bridge_update`](../../../src/levels/03_endako/fan_update.c) | **Ant Bridge**. Swings an object around a pivot until it reaches an end stop, bounces back with less force each time, and plays a sound on each hit. | 8 |
| 2481 | [`UpdateCollisionTriggeredSpawner`](../../../src/levels/03_endako/update_collision_triggered_spawner.c) | **Trash Can** \*. Per-frame update of moby class 2481 (Trash Can). | 6 |
| 2482 | [`trigger_phase_update`](../../../src/levels/03_endako/trigger_phase_update.c) | Per-frame update of moby class 2482. | 12 |
| 2486 | [`attached_effect_update`](../../../src/levels/03_endako/console_start_remote_view.c) | Sets up an object on its first frame and then keeps updating its attached effect. | 4 |
| 2516 | [`trash_can_debris_update`](../../../src/levels/03_endako/trash_can_debris_update.c) | Per-frame update of moby class 2516, a piece of debris thrown from a trash can: it flies, breaks when it hits a Megacorp bot or the hero, then fades away. | made by code |
| 2559 | [`break_on_hit_update`](../../../src/levels/03_endako/console_start_remote_view.c) | Waits until the object is hit or triggered, then runs its break routine and releases it. | 5 |
| 2562 | [`trail_projectile_update_l03`](../../../src/levels/03_endako/trail_projectile_update.c) | Advances the trail, resolves a collision, then settles and fades the object. | made by code |
| 2568 | [`clank_scene_switch_update`](../../../src/levels/03_endako/clank_scene_switch_update.c) | Per-frame update of moby class 2568: a switch that plays a Clank scene, spawns Clank and tracks which scene stage the hero has seen. | 1 |
| 2570 | [`shared_record_reset_update`](../../../src/levels/03_endako/fan_update.c) | Sets up the level's shared record when it starts and later resets all its values to unused. | 1 |
| 2571 | [`camera_trigger_area_update`](../../../src/levels/03_endako/fan_update.c) | Takes over the camera while the hero is inside a trigger area, easing it toward a set view, and gives it back when the hero leaves. | 2 |
| 2851 | [`swaying_floater_update`](../../../src/levels/03_endako/swaying_floater_update.c) | Updates a floating object that sways in the air, drifts toward something that touches it, then flies off, plays an effect and disappears. | 19 |
| 3109 | [`endako_help_voice_update`](../../../src/levels/03_endako/endako_help_voice_update.c) | Per-frame update of moby class 3109: at Endako it watches where the hero is and starts the right help voice-over lines. | 1 |
| 3210 | [`endako_boss_update`](../../../src/levels/03_endako/endako_boss_update.c) | **Thugs-4-Less Leader (Helicopter)**. Runs one frame of the Endako boss: waits for the hero, flies along its paths, picks attacks (fire shots, throw bombs, spin up) and plays its death. | 1 |
| 3862 | [`scripted_light_update`](../../../src/levels/03_endako/boss_choose_next_behaviour.c) | Per-frame update of a scripted light moby: when the level is in mode 2 it flashes a colour and follows a timed cutscene step. | 1 |
| 3895 | [`endako_breakable_update`](../../../src/levels/03_endako/endako_breakable_update.c) | Waits for a hit, then blows up with sparks and flying bits. | 50 |
| 3896 | [`wall_arc_effect_update`](../../../src/levels/03_endako/wall_arc_effect_update.c) | Per-frame update of a wall arc effect moby: lays down light beams, then smoke and sparks, then waits to be removed. | 13 |
| 3902 | [`UpdateDestructibleObjectEffects`](../../../src/levels/03_endako/update_destructible_object_effects.c) | Waits for a hit, then explodes with a burst of sparks and debris. | 49 |
| 4083 | [`UpdateEndakoRespawningEnemy`](../../../src/levels/03_endako/update_endako_respawning_enemy.c) | **Megacorp Sweeper Bot**. Updates the actor's combat and movement states, including hiding and respawning. | 87 |
| 4092 | [`UpdateEndakoPathActor`](../../../src/levels/03_endako/update_endako_path_actor.c) | **Megacorp Rivet Bot**. Advance the path actor's behaviour, movement, animation and attack effects. | 5 |
| 4093 | [`laser_bot_update`](../../../src/levels/03_endako/laser_bot_update.c) | **Megacorp Laser Bot**. Runs the laser bot: it follows its path, fires a laser beam and blows up when hit. | 28 |
| 4342 | [`endako_exploding_barrier_update`](../../../src/levels/03_endako/draw_beam_quads_and_ring_trail.c) | A four-state object. | 3 |
| 4583 | [`object_group_pulse_colors`](../../../src/levels/03_endako/object_group_pulse_colors.c) | Fades a group of objects between two colours in a pulsing wave. | 1 |
| 4842 | [`hit_spark_update`](../../../src/levels/03_endako/hit_spark_update.c) | Updates a hit-reactive object. It waits to be struck, bursts into sparks, and when the Dynamo hits it, it drops a pickup item and shows a message. | 1 |
| 4868 | [`linked_effect_group_update`](../../../src/levels/03_endako/linked_effect_group_update.c) | Updates a group of linked effect objects. At start it fills in each entry from two values, then it switches between two states depending on a timed check. | 4 |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 11 | [`megacorp_vendor_update`](../../../src/levels/shared/gameplay/objects/megacorp_vendor_update.c) | **Megacorp Vendor** \*. Updates the Megacorp Vendor: pulses its glow, and when the hero stands close and presses the button, starts the vendor menu. | 1 |
| 13 | [`UpdateBoltPickupMoby`](../../../src/game/gameplay/update_bolt_pickup_moby.c) | **Bolt** \*. Update a bolt pickup through initialization, falling, hopping, idle and collection. | 7 |
| 87 | [`moby_trigger_when_hero_near`](../../../src/levels/shared/hero/hero_copy_value_to_held_object.c) | **Clank** \*. Fires a trigger on the object when the hero is standing close to it. | 1 |
| 258 | [`UpdateSpatialTrigger`](../../../src/levels/shared/hero/hero_update_subsystems.c) | Updates an area trigger: tests the hero's position (or another point, if a switch is set) against a radius, a flat polygon and up to six cuboids, unless the moby forces the result. | 7 |
| 500, 501, 505, 511 | [`CrateUpdate`](../../../src/game/gameplay/crate_update.c) | **Crate** \*. Updates a crate each frame. It handles hits, breaking, detonating, and coming back after a while. | 169 |
| 758, 803 | [`swingshot_node_update`](../../../src/levels/shared/gameplay/objects/swingshot_node_update.c) | **Swingshot Node** \*. Updates a Swingshot node moby: sets it up, aims it at the hero, shoots sparks, and re-arms it when its trigger turns on. | 6 |
| 805 | [`checkpoint_trigger_update`](../../../src/levels/shared/gameplay/level/checkpoint_trigger_update.c) | **Spawn Point** \*. Applies a regional activation trigger and records its checkpoint flags. | 10 |
| 832 | [`visibomb_missile_watcher_update`](../../../src/levels/shared/weapons/visibomb_missile_watcher_update.c) | Marks the object not drawable, finds the first object of the global list with id 0xAC and counts one more frame in the object's state; checks the sixteen-byte regions of the state against the target's position and releases the count as soon as one holds. | 1 |
| 1134 | [`platinum_bolt_update`](../../../src/levels/shared/gameplay/objects/platinum_bolt_update.c) | **Platinum Bolt** \*. Updates the Platinum Bolt: it floats and spins, throws off sparkles, and is collected when the hero touches it. | 2 |
| 2163 | [`rotating_piece_update`](../../../src/levels/shared/gameplay/objects/rotating_piece_update.c) | Update for the moby class 2163 rotating piece. | 36 |
| 2198 | [`challenge_controller_update`](../../../src/levels/shared/system/challenge_controller_update.c) | Update for the moby class 2198 challenge controller. | 4 |
| 2364, 2368, 2404 | [`bot_update`](../../../src/levels/shared/enemies/bot_update.c) | **Bridgebot** \*. Per-frame update for the robot enemies: sets speeds by kind, then runs its state machine (walk, turn, hunt, jump, fall). | 6 |
| 2382 | [`blast_hook_empty`](../../../src/levels/shared/particles/spawn/part_spawn_spark_burst_3.c) | Does nothing. | 1 |
| 2418 | [`breakable_moby_update`](../../../src/levels/shared/moby/breakable_moby_update.c) | Updates a breakable object (moby class 2418). It waits to be hit, then bursts into effects and sound and switches to its broken state. | 3 |
| 2426 | [`toggling_moby_update`](../../../src/levels/shared/moby/moby_place_held_object.c) | Updates a toggling object (moby class 2426). It switches between two states as its animation finishes, and sets a flag value while in the second one. | 2 |
| 2434, 2435 | [`elevator_update_l02`](../../../src/levels/shared/gameplay/objects/elevator_update.c) | **Elevator Factory**. Runs an elevator. It moves between its stops, changes direction when the player stands on it or calls it, and plays a sound while moving. | 4 |
| 2461 | [`blue_swingshot_target_update`](../../../src/levels/shared/moby/moby_place_held_object.c) | **Blue Swingshot Target** \*. Updates the Blue Swingshot Target. Once active, it turns two of its rotation values toward their goals. | 1 |
| 2467, 2468, 2470 | [`factory_door_update`](../../../src/levels/shared/gameplay/objects/factory_door_update.c) | **Factory Door**. Updates a door (Factory Door and similar, moby class 4933 too). It opens and closes with animations and throws out small pieces of itself each time. | 24 |
| 2480, 2835, 2837, 4733, 4752, 4939 | [`lamp_controller_update`](../../../src/levels/shared/math/math_random_curved_scale.c) | State machine of the controller object that owns a group id list. | 86 |
| 2596 | [`table_positioned_update`](../../../src/levels/shared/gameplay/objects/table_positioned_update.c) | when the object is idle, retargets it at its state's table entry: takes the slot's limit and the entry's position, restarts the timer and switches to state 1 | 36 |
| 2645 | [`table_positioned_b_update`](../../../src/levels/shared/gameplay/objects/table_positioned_b_update.c) | when the object is idle, retargets it at its state's table entry: takes the entry's position, restarts the timer and switches to state 1 | 16 |
| 2812 | [`moby_handler_empty`](../../../src/levels/shared/moby/moby_pulse_axis_scale.c) | Does nothing. | 32 |
| 2857 | [`infiltrator_lock_update`](../../../src/levels/shared/gameplay/objects/infiltrator_lock_update.c) | **Infiltrator Lock** \*. Runs the Infiltrator lock (moby class 2857): waits for the player to press the button, plays the camera move, starts the puzzle and marks the lock as opened when it is solved. | 1 |
| 3171 | [`collectible_pickup_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Updates a collectible pickup: when the player touches it, it is marked as collected and the counters go up. | 10 |
| 3305 | [`color_fade_update_l00`](../../../src/levels/shared/moby/moby_pulse_axis_scale.c) | Fades a group of lights or objects between two colors over time, and passes the new color to every object in the group. | 8 |
| 3392 | [`moby_update_empty_alt`](../../../src/levels/shared/effects/light/flare_spawn.c) | Does nothing. Several object classes use it as an empty update. | 15 |
| 3548 | [`slim_cognito_button_update`](../../../src/levels/shared/ui/menus/slim_cognito_button_update.c) | **Slim Cognito Button** \*. Runs the Slim Cognito button that opens a door: it watches the player, plays the camera when pressed, and opens the linked door. | 2 |
| 3551 | [`trigger_linked_records_update`](../../../src/levels/shared/weapons/thief_weapon_update.c) | Turns a group of linked records on and off depending on whether one of two triggers is active. | 1 |
| 3597 | [`slim_cognito_ship_update`](../../../src/levels/shared/vehicles/slim_cognito_ship_update.c) | **Slim Cognito Ship** \*. Moves the Slim Cognito ship up and down: it rises to a set height, then slowly settles back down. | 1 |
| 3719 | [`rising_moby_update`](../../../src/levels/shared/moby/rising_moby_update.c) | Updates a rising object (moby class 2401 or 3719). It grows in, plays an animation, then floats up to its top height and marks itself finished. | 1 |
| 3833 | [`linked_door_update_l03`](../../../src/levels/shared/gameplay/objects/linked_door_update.c) | Waits until the objects linked to this one are gone, then frees its helpers, records progress for the level and finishes. | 1 |
| 3885 | [`route_init_pool_record`](../../../src/levels/shared/moby/moby_place_held_object.c) | On the first state, frees the object if it has no data. Otherwise it sets up its route table and moves to state 1. | 1 |
| 4548 | [`nanotech_upgrade_update`](../../../src/levels/shared/gameplay/objects/nanotech_upgrade_update.c) | **Nanotech Upgrade** \*. Updates the Nanotech Upgrade pickup (moby class 4548). | 1 |
| 4697 | [`hovering_object_update`](../../../src/levels/shared/moby/hovering_object_update.c) | Advance the hovering object's idle, launch and impact states. | 5 |
| 4815 | [`enemy_count_trigger_update`](../../../src/levels/shared/enemies/enemy_count_trigger_update.c) | Update for the moby class 4815 trigger. It counts certain enemies in the level, then fires a one-time event when the count drops low enough. | 1 |
| 4853 | [`moby_update_via_shared_handler`](../../../src/levels/shared/gameplay/objects/stub_nop_3.c) | Update handler that just calls the shared update. | 1 |

## Other files

| File | What is in it |
|---|---|
| [`aim_find_target_in_cone.c`](../../../src/levels/03_endako/aim_find_target_in_cone.c) | Target selection: the nearest visible candidate in front of the player within the aim cone |
| [`cam_compute_aim_and_angles.c`](../../../src/levels/03_endako/cam_compute_aim_and_angles.c) | Works out where the moby should aim and which angles it needs to face a target seen through the camera |
| [`camera_select_remote_view.c`](../../../src/levels/03_endako/camera_select_remote_view.c) | Picks which camera anchor to use and outputs its position and a rotation that looks at the target |
| [`clank_scene_finish.c`](../../../src/levels/03_endako/clank_scene_finish.c) | The actor's per-frame update: the entry's flags are cleared, its record is copied and rotated by pi/3, and the resident block's float is turned the other way |
| [`draw_scrolling_quad_mesh.c`](../../../src/levels/03_endako/draw_scrolling_quad_mesh.c) | Flattens the 36 vertices, scrolls the uv offset at state+0x74 and draws the 25 quads through the entity's matrix |
| [`endako_boss_draw_target_markers.c`](../../../src/levels/03_endako/endako_boss_draw_target_markers.c) | Removes inactive targets and draws a textured quad at each remaining target |
| [`endako_boss_ease_view_angle.c`](../../../src/levels/03_endako/endako_boss_ease_view_angle.c) | Eases a view angle toward the boss relative to the hero while the boss is awake |
| [`endako_boss_move_along_path.c`](../../../src/levels/03_endako/endako_boss_move_along_path.c) | Moves the boss along its path, bobs it up and down, and turns it to face the hero |
| [`endako_boss_play_voice_lines.c`](../../../src/levels/03_endako/endako_boss_play_voice_lines.c) | Picks boss voice lines to play based on its health, its state and what the hero is doing |
| [`endako_boss_start_area_objects.c`](../../../src/levels/03_endako/endako_boss_start_area_objects.c) | Raises the two flags, sets the entity up from the state's words 0x58 and 0x5C, runs the two boot steps with 13 (moby_handle_request_slot_state returns a value that the caller drops; declaring it that way is what fixes the register choice of the table address), then hands every entity of the state's group (word 0x80) to DeleteMoby and ends with MemcardSave(0, -1); ticks the entity's sub-states, feeds the 0x95 counter to the engine and re-arms its 200-second timer; draws a value distinct from the state's current one and stores the table word it names; and 10 more functions |
| [`endako_boss_update_attachment.c`](../../../src/levels/03_endako/endako_boss_update_attachment.c) | Keeps a helper object attached to the boss and points it at the hero |
| [`endako_boss_update_damage.c`](../../../src/levels/03_endako/endako_boss_update_damage.c) | Sets up the boss on its first frame, then handles the damage it takes each frame: it hurts, loses armor pieces at set health levels, and dies at zero health |
| [`endako_wake_objects_low_counters.c`](../../../src/levels/03_endako/endako_wake_objects_low_counters.c) | Every 64th tick: when one of the 56 tracked entries is below a tenth of its limit, wakes the objects listed for the state that are in range |
| [`fading_effect_update.c`](../../../src/levels/03_endako/fading_effect_update.c) |  |
| [`gfx_draw_beam_quad_packets.c`](../../../src/levels/03_endako/gfx_draw_beam_quad_packets.c) | Four complete144-byte draw packets, two48-byte rotation bases, the actual 64-byte object basis and one initialized16-byte Euler vector |
| [`gfx_draw_beam_segment_pairs.c`](../../../src/levels/03_endako/gfx_draw_beam_segment_pairs.c) | Draws four pairs of beam or ray segments for an object, one pair per step, using values from its private data |
| [`held_platform_move_by_input.c`](../../../src/levels/03_endako/held_platform_move_by_input.c) | Moves the held platform for one frame: reads the player input, pushes the platform around and checks the ground below it |
| [`hero_apply_contact_push.c`](../../../src/levels/03_endako/hero_apply_contact_push.c) | Lets the hero be pushed by a touched object. Returns 1 if the push was applied, 0 if ignored |
| [`hero_decide_state.c`](../../../src/levels/03_endako/hero_decide_state.c) | Decides what the hero does next each frame in Endako |
| [`hero_handle_action_input.c`](../../../src/levels/03_endako/hero_handle_action_input.c) | Reads the hero's button action this frame and switches the hero to the matching state (jump, glide, swing and so on) |
| [`hero_push_out_of_collision.c`](../../../src/levels/03_endako/hero_push_out_of_collision.c) | Pushes the hero out of walls and objects it overlaps, and returns -1 if it was moved a long way |
| [`hero_set_move_state.c`](../../../src/levels/03_endako/hero_set_move_state.c) | Changes the player's action, initializes its movement parameters and selects animation |
| [`hero_solve_motion_collision_time.c`](../../../src/levels/03_endako/hero_solve_motion_collision_time.c) | Solve the forward collision time for each of the resident movement modes; Runs every frame in the Endako level; Counts the entries in the level list that are type 1 and not yet switched off. Returns 1 when there is no list; and 3 more functions |
| [`hero_update_state_machine.c`](../../../src/levels/03_endako/hero_update_state_machine.c) | Runs one frame of the hero's current state (0x2294): steers the heading, sets speed and velocity and drives the animation and effects that state needs |
| [`laser_bot_emit_beam_particles.c`](../../../src/levels/03_endako/laser_bot_emit_beam_particles.c) | Emits two particle families along the visible segment between from and to |
| [`laser_bot_init_check_hit.c`](../../../src/levels/03_endako/laser_bot_init_check_hit.c) | Sets up the laser bot on its first frame and handles its death |
| [`laser_bot_set_state_copy_vector.c`](../../../src/levels/03_endako/laser_bot_set_state_copy_vector.c) | Same body as path_enemy_start_fall, with this function's own callees |
| [`laser_bot_trace_beam.c`](../../../src/levels/03_endako/laser_bot_trace_beam.c) | Traces the entity's beam, applies hit damage and records its endpoints |
| [`linked_effect_spawn_particles.c`](../../../src/levels/03_endako/linked_effect_spawn_particles.c) | Spawns drifting particles around each of up to 16 linked effect entries |
| [`lock_on_tether_update.c`](../../../src/levels/03_endako/lock_on_tether_update.c) | Updates the lock-on tether from the hero's hand |
| [`menu_draw_two_line_panel.c`](../../../src/levels/03_endako/menu_draw_two_line_panel.c) | Returns base_y times scale plus half, truncated to an integer; Returns value * scale + half truncated to an integer, like label_y; its tests on the handle and the screen mode also leave the result unchanged; Scales a coordinate by the screen scale, rounds it, and adds the offset only when the screen mode equals the value passed as `one`; and 1 more functions |
| [`moby_build_effect_packet.c`](../../../src/levels/03_endako/moby_build_effect_packet.c) | Builds the actor's effect track: the aim, the four corners of the level's tables, and the two packed words the level keeps |
| [`moby_copy_position_and_height.c`](../../../src/levels/03_endako/moby_copy_position_and_height.c) | Copies the moby's position and a stored height value into a 3-float output |
| [`moby_init_effect_track.c`](../../../src/levels/03_endako/moby_init_effect_track.c) | Seeds the actor's effect: the state, the aim, the effect track and then the four corners of the level's table |
| [`moby_start_fall_state.c`](../../../src/levels/03_endako/moby_start_fall_state.c) | Clears two fields of the moby's private data, stores a vector there and switches the moby to state 3 |
| [`part_emit_debris_burst.c`](../../../src/levels/03_endako/part_emit_debris_burst.c) | Emits twelve objects followed by the configured randomized particle burst |
| [`rivet_bot_init_check_hit.c`](../../../src/levels/03_endako/rivet_bot_init_check_hit.c) | Sets up the path robot on its first frame and checks if it was hit |
| [`rotor_draw.c`](../../../src/levels/03_endako/rotor_draw.c) | Draws the spinning rotor obj as stacked flat rings, using its spin, wobble and fade values |
| [`sky_update_scroll.c`](../../../src/levels/03_endako/sky_update_scroll.c) | Sets up the Endako sky effect each frame and slowly scrolls a texture offset that wraps around at 1.0 |
| [`sweeper_bot_update_core.c`](../../../src/levels/03_endako/sweeper_bot_update_core.c) | Sets up the sweeper bot on its first frame and handles its death when it is hit |
| [`sweeper_bot_update_warning_light.c`](../../../src/levels/03_endako/sweeper_bot_update_warning_light.c) | Advance the warning light and emit its attached effect while it is visible |
| [`trail_projectile_spawn.c`](../../../src/levels/03_endako/trail_projectile_spawn.c) | Creates a moby of class 2562 at the given spot, pointing along the given direction, and returns it (or 0 if none was made) |
| [`tube_start_draw_effect.c`](../../../src/levels/03_endako/tube_start_draw_effect.c) | Builds the actor's effect object: the track the level keeps, the two vectors the aim is folded into, and the level's own tables |
| [`update_endako_hero_ground_contacts.c`](../../../src/levels/03_endako/update_endako_hero_ground_contacts.c) | Checks the ground under the hero each frame and records its height, slope, tilt and type |
