# Todano: Megacorp Armory (level 12)

The weapons facility of Megacorp. The way splits to the rocket silo and to the inside of the facility.

The code is in [`src/levels/12_todano/`](../../../src/levels/12_todano) (70 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Missions

| Mission | In the list when | Done when |
|---|---|---|
| Explore the Weapons Facility | from the start | `menu_test_both_status_flags` says so |
| Bring Qwark Collectible to Armory Employee | scene 117 has played | the hero has the Armor Magnetizer |
| Search the rocket silo | progress flag `ROCKET_SILO_SEEN` is set | the player has the coordinates of Boldan (level 13) |
| Investigate the facility interior | progress flag `TODANO_INTERIOR_SEEN` is set | the hero has the Sheepinator |

## Enemies in the Monsterpedia

| Name | Class | Placed |
|---|---|---|
| Megacorp Trooper | 3889 | 50 |
| Megacorp Chickenbot v2.0 | 4587 | 13 |
| Megacorp Robot Guard | 3007 | 5 |
| Mutant Test-Squirrels | 4020 | 53 |
| Thugs-4-Less Leader (Giant Mech) | 3690 | 1 |

## Megacorp Trooper (3889)

A trooper is four mobys: the legs (this class), the torso (4427) and two arms (3430). It works as the troopers of Dobbo and
Yeedil do: see [shared-enemies.md](../shared-enemies.md#megacorp-trooper). The numbers are in
[`trooper.h`](../../../include/pvars/trooper.h).

| Behaviour | What it wants | Goes on when |
|---|---|---|
| 1 | sleeps | it sees the hero or is hit: 2; at once 5 when another moby has to wake it |
| 2 | wakes | `wake_delay` is over: 3, along `entry_path` when it has one |
| 3 | comes along its path | it is at the end: 5 |
| 4 | goes home | it sees the hero: 3 |
| 5 | fights | it lost the hero and `alert_timer` is over: 6 |
| 6 | looks around | it sees the hero: 5; `look_timer` is over: 4 |
| 8 | is blind and turns round and round | |
| 9 | was hit | it dies, or fights on: 5, or 8 without its head |

| State | What the body does |
|---|---|
| 2, 3 | jumps, follows its path |
| 4, 5 | turns to its path, stands |
| 6 | picks its next step |
| 7, 8 | is at the end of its path, turns to the hero |
| 9 | waits until it may shoot (`max_shooters` of a group at the same time) |
| 10, 11 | aims, shoots |
| 12, 13 | reacts to a hit, shoots wildly |
| 15 | explodes |

## Mutant Test-Squirrel (4020)

| Behaviour | What it wants |
|---|---|
| 0 | walks around |
| 1 | goes after the hero for `call_delay` more frames, because it was hit or lost sight |
| 2 | attacks while it sees the hero |
| 3 | was hit |
| 4 | jumps out of its hiding place and throws a moby |
| 5 | is not there yet: it waits until the mission of its moby is on |

| State | What the body does | Goes on when |
|---|---|---|
| 1 | stands | `idle_frames` are over: 2 |
| 2 | walks to a random point 3 to 5 metres from its start | it is there, or 600 frames: 1 |
| 3 | looks around | |
| 5 | notices its target, and calls the others of its group in frame 20 | the animation is over: 6 |
| 6 | runs at it | it is there: 7 |
| 7 | bites; frames 12 to 14 hurt | the animation is over: 6 |
| 10 | jumps out and lands | the animation is over: 11 |
| 11 | runs to the moby that it wants to throw | it is close: 12 |
| 12 | picks it up and throws it in frame 14 | the animation is over: 13 |
| 13 | watches | the animation is over: 1 |

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 401 | [`mirrored_fragment_update`](../../../src/levels/12_todano/mirrored_fragment_update.c) | Mirrors its linked object, then moves and destroys the detached fragment. | made by code |
| 1060 | [`color_fade_update_l12`](../../../src/levels/12_todano/color_fade_update.c) | Moby class 1060 update. Fades the moby's color back and forth between two colors. | 1 |
| 2001 | [`UpdateTodanoItemTradeNpc`](../../../src/levels/12_todano/glow_resize_matching_mobys.c) | Updates the item trade NPC (moby class 2001). It spawns a partner object, talks to the hero, and keeps turning its head to follow the hero or look around. | 1 |
| 2154 | [`hero_tracking_head_update`](../../../src/levels/12_todano/hero_tracking_head_update.c) | Updates a moby of class 2154. It turns its head to follow the hero while the hero is close, plays a looping effect while it turns, and removes itself when hit. | 3 |
| 2175 | [`spinning_effect_update_todano`](../../../src/levels/12_todano/glow_resize_matching_mobys.c) | Opens the measured window and starts the sub-object. | 16 |
| 2731, 2732 | [`pulsing_sliding_block_update`](../../../src/levels/12_todano/pulsing_sliding_block_update.c) | Moby class 2731 and 2732 update: a glowing block that pulses, then slides out on a spring once the hero hits it. | 4 |
| 3000 | [`space_tourist_update_l12`](../../../src/levels/12_todano/space_tourist_update.c) | **Space Tourist** \*. Space Tourist (moby class 3000) update. Waypoint-following state machine for a level 12 object: walks a path of 0x80-byte waypoints, looks at targets, and counts hits in g_tourist_hit_count (50/100/150/200). | 10 |
| 3118 | [`UpdateTodanoSubtitleTriggers`](../../../src/levels/12_todano/space_tourist_all_idle.c) | Plays subtitle lines, each gated on its record in the subtitle history (the record index is the second argument of subtitle_request_voice_line). | 1 |
| 3690 | [`collectible_update_todano`](../../../src/levels/12_todano/collectible_update_todano.c) | **Thugs-4-Less Leader (Giant Mech)**. Sets the object's rotation and bob from the level's tuning floats. | 1 |
| 3816 | [`rising_object_update`](../../../src/levels/12_todano/glow_resize_matching_mobys.c) | Advances the measured state machine of the given object. | 1 |
| 3840 | [`UpdateLinkedMobyFade`](../../../src/levels/12_todano/update_linked_moby_fade.c) | Shows a looping effect until the object it is linked to has been used up, then fades itself out and removes itself. | 2 |
| 3871 | [`linked_chain_reset`](../../../src/levels/12_todano/linked_chain_reset.c) | Moby class 3871 update. Resets and re-flags every object in a linked chain, but only in the one level state where that is wanted. | 1 |
| 3889 | [`todano_guard_update`](../../../src/levels/12_todano/todano_guard_update.c) | **Megacorp Trooper**. The guard's per-frame driver: the zone gate, the alarm and release of its two bound helpers, then the behaviour switch (unk95) and the animation switch on its state. | 50 |
| 3945 | [`slow_spinning_update`](../../../src/levels/12_todano/helper_has_live_object.c) | Turns the object a little more each frame so it spins slowly. | 22 |
| 3946 | [`single_child_rise_controller_update`](../../../src/levels/12_todano/single_child_rise_controller_update.c) | Waits for its linked moby to finish, rises with it, then blows both up and counts the break as saved progress. | 1 |
| 3950 | [`requirement_trigger_update`](../../../src/levels/12_todano/requirement_trigger_update.c) | Updates a trigger moby. It waits for the hero, checks its list of requirements, then plays its message, hands out an item and removes itself. | 2 |
| 3999 | [`barrier_field_update`](../../../src/levels/12_todano/barrier_field_update.c) | Updates a barrier field. It checks how deep the hero has pushed into it, knocks the hero back, and counts progress when the end is reached. | 3 |
| 4005 | [`UpdateTodanoPathDriver`](../../../src/levels/12_todano/update_todano_path_driver.c) | Per-frame update of a hovering moby that drives along paths, with sounds and a bobbing, tilting motion on top. | 1 |
| 4011 | [`expanding_ring_blast_update`](../../../src/levels/12_todano/expanding_ring_blast_update.c) | Raises the object, emits particles, and expands a damaging ring before reset. | 23 |
| 4014 | [`sweeping_beam_update`](../../../src/levels/12_todano/sweeping_beam_update.c) | Runs a beam that sweeps through its volume. It hurts the hero and the buddy when they stand in it, and plays a humming sound while the way is clear. | 4 |
| 4020 | [`mutant_squirrel_update`](../../../src/levels/12_todano/mutant_squirrel_update.c) | **Mutant Test-Squirrels**. Updates a Mutant Test-Squirrel. It idles and wanders, walks to an object, picks it up and throws it. | 53 |
| 4024 | [`three_child_break_controller_update`](../../../src/levels/12_todano/three_child_break_controller_update.c) | Waits for three linked mobys to be ready, lifts them all, then blows them up together and counts the break as saved progress. | 1 |
| 4025 | [`UpdateThreeChildRiseController`](../../../src/levels/12_todano/update_three_child_rise_controller.c) | Waits for three linked mobys to be ready, lifts them, then blows up and leaves a burst of effects. | 1 |
| 4028 | [`UpdateTodanoRotatingLift`](../../../src/levels/12_todano/update_todano_rotating_lift.c) | Moves a lift up and down while turning it, when the hero stands on it and asks, or walks up to it. | 3 |
| 4036, 4037 | [`UpdateTodanoShuttlePlatform`](../../../src/levels/12_todano/update_todano_shuttle_platform.c) | Moves between the two node-relative endpoints and pauses before reversing. | 6 |
| 4038, 4039, 4040 | [`UpdateTodanoPathMover`](../../../src/levels/12_todano/update_todano_path_mover.c) | Moves a platform along its path towards a node, pulses its colour, and carries the hero with it. | 6 |
| 4056 | [`UpdateTodanoLift`](../../../src/levels/12_todano/update_todano_lift.c) | **Elevator Dam**. Moves a lift between two heights and plays a sound while it moves. It carries the hero standing on it. | 2 |
| 4057 | [`secret_door_update`](../../../src/levels/12_todano/secret_door_update.c) | **Secret Door**. Slides the door open while the hero or buddy is near its switch, and closes it again a moment after they leave. | 1 |
| 4361 | [`zone_color_pulse_update`](../../../src/levels/12_todano/hit_burst_update.c) | Pulses the colour of a linked moby. When the hero walks into its zone, it turns the linked moby off and wakes up a third one. | 1 |
| 4364 | [`hit_flash_update_l12`](../../../src/levels/12_todano/hit_flash_update.c) | Waits until the hero hits it, then plays a flash, a sound and an effect. | 71 |
| 4371 | [`UpdateWaveMesh`](../../../src/levels/12_todano/draw_scrolling_two_pass_quad_mesh.c) | Makes the mesh ripple in waves while the hero is close enough to see it. | 1 |
| 4372 | [`hit_burst_update_l12`](../../../src/levels/12_todano/hit_burst_update.c) | Waits until the hero hits it, then shows a flash, a burst of sparks and a sound before removing itself. | 26 |
| 4402 | [`big_burst_spark_emitter_update`](../../../src/levels/12_todano/big_burst_spark_emitter_update.c) | Plays a flash and a big burst, then keeps throwing out puffs of sparks for a while before it stops. | made by code |
| 4457 | [`path_wandering_enemy_update`](../../../src/levels/12_todano/path_wandering_enemy_update.c) | Updates an enemy that wanders between path points, walks or runs to a new point, and turns to face the hero when it is targeted. | 2 |
| 4475 | [`zone_event_trigger_update`](../../../src/levels/12_todano/linked_moby_is_finished.c) | Waits for the hero to enter its zone, then marks the level event and moves on. | 1 |
| 4785 | [`flying_boss_update`](../../../src/levels/12_todano/flying_boss_update.c) | Updates a boss-like flying object. It has health, takes hits, goes through a set of moves, drops down and finally breaks into pieces. | 4 |
| 4871 | [`hit_trigger_update`](../../../src/levels/12_todano/hit_trigger_update.c) | Moby class 4871 update. Waits for a hit, then plays its effect and sound. | 20 |
| 4944 | [`water_wave_update`](../../../src/levels/12_todano/water_wave_update.c) | Moby class 4944 update. Slowly shifts four wave offsets back and forth so the water surface drawing ripples, and drops the drawing when the hero gets close. | 1 |
| 4945 | [`homing_follower_update`](../../../src/levels/12_todano/todano_build_trail_slice_meshes.c) | Moby class 4945 update. Per-state step of a homing object: state 0 starts it, state 1 steers it by the thing it follows (or just turns it) and then spins a short delay loop. | 45 |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 11 | [`megacorp_vendor_update`](../../../src/levels/shared/gameplay/objects/megacorp_vendor_update.c) | **Megacorp Vendor** \*. Updates the Megacorp Vendor: pulses its glow, and when the hero stands close and presses the button, starts the vendor menu. | 2 |
| 13 | [`UpdateBoltPickupMoby`](../../../src/game/gameplay/update_bolt_pickup_moby.c) | **Bolt** \*. Update a bolt pickup through initialization, falling, hopping, idle and collection. | 45 |
| 258 | [`UpdateSpatialTrigger`](../../../src/levels/shared/hero/hero_update_subsystems.c) | Updates an area trigger: tests the hero's position (or another point, if a switch is set) against a radius, a flat polygon and up to six cuboids, unless the moby forces the result. | 4 |
| 500, 501, 511, 512 | [`CrateUpdate`](../../../src/game/gameplay/crate_update.c) | **Crate** \*. Updates a crate each frame. It handles hits, breaking, detonating, and coming back after a while. | 209 |
| 805 | [`checkpoint_trigger_update`](../../../src/levels/shared/gameplay/level/checkpoint_trigger_update.c) | **Spawn Point** \*. Applies a regional activation trigger and records its checkpoint flags. | 6 |
| 832 | [`visibomb_missile_watcher_update`](../../../src/levels/shared/weapons/visibomb_missile_watcher_update.c) | Marks the object not drawable, finds the first object of the global list with id 0xAC and counts one more frame in the object's state; checks the sixteen-byte regions of the state against the target's position and releases the count as soon as one holds. | 1 |
| 1134 | [`platinum_bolt_update`](../../../src/levels/shared/gameplay/objects/platinum_bolt_update.c) | **Platinum Bolt** \*. Updates the Platinum Bolt: it floats and spins, throws off sparkles, and is collected when the hero touches it. | 3 |
| 1135 | [`teleporter_update_l01`](../../../src/levels/shared/gameplay/objects/teleporter_update.c) | **Teleporter** \*. Updates the Teleporter: spawns three spinning child objects, waits for the hero to press the button at the pad, then moves the hero to the linked teleporter. | 3 |
| 2130, 2180 | [`death_sequence_update`](../../../src/levels/shared/gameplay/objects/death_sequence_update.c) | Per-frame update that plays a death sequence in three steps and then removes the object. | 8 |
| 2163 | [`rotating_piece_update`](../../../src/levels/shared/gameplay/objects/rotating_piece_update.c) | Update for the moby class 2163 rotating piece. | 15 |
| 2198 | [`challenge_controller_update`](../../../src/levels/shared/system/challenge_controller_update.c) | Update for the moby class 2198 challenge controller. | 1 |
| 2375 | [`hero_lift_update`](../../../src/levels/shared/hero/hero_lift_update.c) | Updates a moby (class 2375) that patrols a path, grabs the hero when he is in range, lifts him up and lets him go. | 4 |
| 2596 | [`table_positioned_update`](../../../src/levels/shared/gameplay/objects/table_positioned_update.c) | when the object is idle, retargets it at its state's table entry: takes the slot's limit and the entry's position, restarts the timer and switches to state 1 | 15 |
| 2645 | [`table_positioned_b_update`](../../../src/levels/shared/gameplay/objects/table_positioned_b_update.c) | when the object is idle, retargets it at its state's table entry: takes the entry's position, restarts the timer and switches to state 1 | 6 |
| 2657 | [`progress_pickup_update`](../../../src/levels/shared/gameplay/objects/progress_pickup_update.c) | Runs a collectible that glows, reacts when the player reaches it, shows a message and saves its progress when it is done. | 2 |
| 2812 | [`blast_hook_empty`](../../../src/levels/shared/particles/spawn/part_spawn_spark_burst_3.c) | Does nothing. | 6 |
| 2857 | [`infiltrator_lock_update`](../../../src/levels/shared/gameplay/objects/infiltrator_lock_update.c) | **Infiltrator Lock** \*. Runs the Infiltrator lock (moby class 2857): waits for the player to press the button, plays the camera move, starts the puzzle and marks the lock as opened when it is solved. | 3 |
| 3007 | [`robot_guard_update`](../../../src/levels/shared/enemies/robot_guard_update.c) | **Megacorp Robot Guard**.  | 5 |
| 3171 | [`collectible_pickup_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Updates a collectible pickup: when the player touches it, it is marked as collected and the counters go up. | 4 |
| 3325 | [`pulsing_glow_update`](../../../src/levels/shared/effects/light/pulsing_glow_update.c) | Pulsing glow marker: spins a phase stored in its record, derives a pulsing alpha from it and, while the distance test passes, spawns a 0xC0-tick light effect with that colour. | 7 |
| 3546 | [`switch_update_l06`](../../../src/levels/shared/gameplay/objects/switch_update.c) | Updates a switch moby (class 3546): works out if it is on, and when that changes it tells the linked objects. | 2 |
| 3709 | [`sheep_update`](../../../src/levels/shared/gameplay/objects/sheep_update.c) | **Sheep** \*. Updates a Sheep (moby class 3709): it wanders around, picks a new action now and then, and is removed if it falls into the wrong place. | 12 |
| 3716 | [`UpdateReturningWaypointMover`](../../../src/levels/shared/gameplay/movement/update_returning_waypoint_mover.c) | Update for moby class 3716, a moving platform. (Moves to the chosen waypoint while ridden and returns afterwards.) | 1 |
| 4000 | [`tv_screens_update_l01`](../../../src/levels/shared/moby/moby_increment_saved_switch_counter.c) | **TV Screens** \*. Updates a TV Screens moby: starts it, then keeps its screen effect running. | 1 |
| 4076 | [`path_shooter_update`](../../../src/levels/shared/gameplay/movement/path_shooter_update.c) | Updates a path-walking enemy (moby class 4076): it waits, shoots at the hero in bursts, walks its route and comes back to its start spot. | 1 |
| 4407 | [`light_controller_update`](../../../src/levels/shared/effects/light/light_controller_update.c) | A light controller. | 2 |
| 4447 | [`pulsing_light_group_update`](../../../src/levels/shared/effects/light/pulsing_light_group_update.c) | Makes a group of lights pulse between two colours once the group is switched on. | 2 |
| 4548 | [`nanotech_upgrade_update`](../../../src/levels/shared/gameplay/objects/nanotech_upgrade_update.c) | **Nanotech Upgrade** \*. Updates the Nanotech Upgrade pickup (moby class 4548). | 1 |
| 4587 | [`hopping_enemy_update`](../../../src/levels/shared/enemies/hopping_enemy_update.c) | **Megacorp Chickenbot v2.0**.  | 13 |
| 4948 | [`moby_update_empty_3_l00`](../../../src/levels/shared/effects/owner_effect_draw_active.c) | Does nothing. | 1 |

## Other files

| File | What is in it |
|---|---|
| [`beam_restore_child_collision.c`](../../../src/levels/12_todano/beam_restore_child_collision.c) | Gives the two beam helper objects back their normal collision |
| [`coll_push_out_of_rectangle.c`](../../../src/levels/12_todano/coll_push_out_of_rectangle.c) | Tests nearby objects against a rectangle in the object's local frame |
| [`draw_animated_rings.c`](../../../src/levels/12_todano/draw_animated_rings.c) | Draws the moby's blast ring: three thin bands, each a 30 degree segment repeated twelve times around the moby |
| [`gate_compute_sight_points.c`](../../../src/levels/12_todano/gate_compute_sight_points.c) | Works out two sight points in front of the object for the line-of-sight test |
| [`gfx_draw_barrier_field_strips.c`](../../../src/levels/12_todano/gfx_draw_barrier_field_strips.c) | Copies the 128-bit vector at src to dst; Draws the barrier field as a row of glowing strips. Strips near the hero are cut short or skipped |
| [`gfx_draw_beam_volume_panels.c`](../../../src/levels/12_todano/gfx_draw_beam_volume_panels.c) | Draws the beam volume as a stack of glowing panels with side walls |
| [`gfx_draw_sparkle_trail_to_hero.c`](../../../src/levels/12_todano/gfx_draw_sparkle_trail_to_hero.c) | Draws a trail of sparks and four fading glowing dots that lead toward the hero |
| [`gfx_draw_water_wave_strips.c`](../../../src/levels/12_todano/gfx_draw_water_wave_strips.c) | Draws the two water-wave strips using the wave offsets kept by the wave moby |
| [`guard_aim_hand_helper_at_target.c`](../../../src/levels/12_todano/guard_aim_hand_helper_at_target.c) | Fires the helper object held in the guard's hand toward the target, while limiting how steeply it can aim up or down |
| [`guard_alert_group.c`](../../../src/levels/12_todano/guard_alert_group.c) | Marks every guard in the given group as having been alerted |
| [`guard_is_line_of_sight_blocked.c`](../../../src/levels/12_todano/guard_is_line_of_sight_blocked.c) | Checks whether the guard's line of sight to its target is blocked. Returns 1 when something is in the way |
| [`guard_spray_flame_sprites.c`](../../../src/levels/12_todano/guard_spray_flame_sprites.c) | Sprays the flame sprites of the object's grabbed target: while the target is the live flame moby it draws two bursts at each of its two hand points |
| [`guard_switch_animation.c`](../../../src/levels/12_todano/guard_switch_animation.c) | Fires the object's emitter for the new state, doubles the object's rate, arms the two animation tables the state selects and hands the state to both owners |
| [`guard_update_aim_point.c`](../../../src/levels/12_todano/guard_update_aim_point.c) | Picks the point the guard aims at |
| [`guard_update_attack_sequence.c`](../../../src/levels/12_todano/guard_update_attack_sequence.c) | Runs the guard's attack animation sequence |
| [`hero_apply_contact_push.c`](../../../src/levels/12_todano/hero_apply_contact_push.c) | Checks whether the hero is touching something that pushes back and, if asked, shoves the hero away from it |
| [`hero_decide_todano_state.c`](../../../src/levels/12_todano/hero_decide_todano_state.c) | Picks the hero's next move each frame, based on the current move, the buttons and the surroundings |
| [`hero_find_aim_assist_target.c`](../../../src/levels/12_todano/hero_find_aim_assist_target.c) | Target selection: the nearest visible candidate in front of the player within the aim cone |
| [`hero_set_move_state.c`](../../../src/levels/12_todano/hero_set_move_state.c) | Changes the player's action, initializes its movement parameters and selects animation |
| [`hero_update_state_machine.c`](../../../src/levels/12_todano/hero_update_state_machine.c) | Runs the hero's state logic every frame: reads the stick and buttons and moves, jumps, swings and shoots accordingly |
| [`init_state_data_with_partner.c`](../../../src/levels/12_todano/init_state_data_with_partner.c) | Sets up a creature moby on creation: its stats and animations, then it spawns a helper moby (moby class 4427) with two small child mobies attached to it |
| [`lock_on_tether_update_todano.c`](../../../src/levels/12_todano/lock_on_tether_update_todano.c) | Updates the lock-on tether each frame: picks the best one or two targets in range and lets the chain of twenty points hang, swing and snap toward them from the hero's hand |
| [`menu_init_list_entries.c`](../../../src/levels/12_todano/menu_init_list_entries.c) | Fills the menu's list with one entry for each of up to 28 ids, ends the list with a zero id, and moves the cursor at menu+0x40 to the currently selected entry |
| [`moby_sync_level_setting.c`](../../../src/levels/12_todano/moby_sync_level_setting.c) | Checks a level-wide setting and, when it differs from the one this object remembers, saves the new one and calls a callback for the object |
| [`part_spawn_driver_spark_bursts.c`](../../../src/levels/12_todano/part_spawn_driver_spark_bursts.c) | Spawns small puffs of sparks from two points on the object, three per point |
| [`part_spawn_spark_spray.c`](../../../src/levels/12_todano/part_spawn_spark_spray.c) | Spawns a small spray of sparks below the object, going up or down |
| [`path_hand_state_to_nearest.c`](../../../src/levels/12_todano/path_hand_state_to_nearest.c) | Hands the object's path state to the nearest eligible entity of its group |
| [`path_pick_random_visible_point.c`](../../../src/levels/12_todano/path_pick_random_visible_point.c) | Picks a random point of the object's list other than the current one (+0x2B0), up to 30 tries |
| [`space_tourist_launch.c`](../../../src/levels/12_todano/space_tourist_launch.c) | Finds a waiting Space Tourist in the list, moves it to the given spot and sends it off toward the target |
| [`spark_timer_restart_sound.c`](../../../src/levels/12_todano/spark_timer_restart_sound.c) | Starts the sub-object's timer when it has finished, then tells the engine to advance to mode 1 |
| [`todano_creature_update.c`](../../../src/levels/12_todano/todano_creature_update.c) | Sets up a Todano creature on its first frame (health, speeds, animation) and then handles its hits and its death each frame |
| [`todano_refresh_scene_tuning.c`](../../../src/levels/12_todano/todano_refresh_scene_tuning.c) | Sets the two scene tuning factors from the trail slice state: 0.1 and 0.02 when its word at 0x58 is nonzero, both zero when the word at 0x30 is 3 or 4, and otherwise leaves them alone |
| [`todano_scene_update_events.c`](../../../src/levels/12_todano/todano_scene_update_events.c) | Todano cutscene scene update (runs every frame) |
