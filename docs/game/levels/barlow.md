# Barlow: Vukovar Canyon (level 4)

A canyon with an old Gadgetron factory, and the first hoverbike race. The race has its own code (bike, riders, track) in the shared folder [`vehicles`](../../../src/levels/shared/vehicles).

The code is in [`src/levels/04_barlow/`](../../../src/levels/04_barlow) (43 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Missions

| Mission | In the list when | Done when |
|---|---|---|
| Find the Desert Riders | from the start | scene 55 has played |
| Repair the broken hoverbike | scene 55 has played | progress flag `HOVERBIKE_REPAIRED` is set |
| Win the hoverbike race | progress flag `HOVERBIKE_REPAIRED` is set | the player has the coordinates of Feltzin System (level 5) |
| Scout the ruined machinery | from the start | progress flag `MACHINERY_SCOUTED` is set |
| Free figure in ice | progress flag `MACHINERY_SCOUTED` is set | scene 59 has played |
| Purchase the Thermanator | scene 59 has played | the hero has the Thermanator |
| Battle the native tribesmen | progress flag `TRIBESMEN_SEEN` is set | scene 61 has played |

## Enemies in the Monsterpedia

| Name | Class | Placed |
|---|---|---|
| Vukovar Tribesmen | 4088 | 49 |
| Barlowian Saur-Beast | 2234 | 19 |
| Gadgetron Hound of Cuddly Death | 4022 | 118 |

## Barlowian Saur-Beast (2234)

`barlow_creature_update`. It is the older brother of the [Jobian Saur-Beast](joba.md#jobian-saur-beast-3335) and works the same way.

| Behaviour | What it wants |
|---|---|
| 0 | is calm |
| 1 | looks for the hero |
| 2 | attacks |
| 3 | was hit |

| State | What it does |
|---|---|
| 1, 8 | walks around its home, or stands and looks around |
| 2, 3 | follows its path to the end, then 4 |
| 5, 6, 7 | waits at home, goes to the next point, goes back after a hit |
| 10 | decides what to do about its target |
| 11 | goes after the target: from less than 20 metres it can jump (14), from less than 2.7 metres it bites (17) |
| 15, 16 | goes to a place and guards it |
| 23 | waits for 2 seconds, then goes on with the attack |

## Gadgetron Hound of Cuddly Death (4022)

`gadgetron_hound_update`. One that is more than 10 metres above the hero is removed, and so is one that fell too deep.

| Behaviour | What it wants |
|---|---|
| 0 | is calm, or waits inside the object that holds it |
| 1 | was hit and looks for the hero until `bark_delay` is over |
| 2 | attacks; when the hero is gone it goes back to 1 after a random time |
| 3 | was hit |

| State | What it does | Goes on when |
|---|---|---|
| 1, 2 | walks around its home and stops for an idle animation, 2 is the alert one | |
| 3 | sees the hero and barks | the animation is over: 4 |
| 4 | runs at its target | it is close: 5 |
| 5 | jumps and bites | the animation is over: 4 |
| 7 | leaves the object that held it | the hero is more than 6 metres away: 4 |

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 2234 | [`barlow_creature_update`](../../../src/levels/04_barlow/barlow_creature_update.c) | **Barlowian Saur-Beast**. Updates the main creature on this level. It picks its next action (idle, walk, chase, attack) based on the player and plays the matching animations and sounds. | 19 |
| 2400 | [`grouped_object_update_by_state`](../../../src/levels/04_barlow/grouped_object_update_by_state.c) | Runs the shared per-frame code for an object that belongs to a group, calling a different routine for each of its states. | 9 |
| 2408 | [`UpdateRotatingObjectGroup`](../../../src/levels/04_barlow/update_rotating_object_group.c) | Turns a ring of four linked objects a quarter turn at a time, pausing between turns and playing a sound while they turn. | 4 |
| 2493 | [`flying_vehicle_update`](../../../src/levels/04_barlow/flying_vehicle_update.c) | Moves a flying vehicle back and forth between two stops, turning to face each one, with sparks trailing behind and a linked rider carried along. | 3 |
| 2539 | [`triggered_mover_update_l04`](../../../src/levels/04_barlow/triggered_mover_update.c) | Moves the object to a target point when triggered, plays a sound while it moves, then moves it back to where it started. | 4 |
| 2544 | [`linked_sequence_controller_update`](../../../src/levels/04_barlow/linked_sequence_controller_update.c) | Controls a sequence of linked objects: waits for them to finish, plays a camera move, then puts the player at a saved spot. | 2 |
| 2871 | [`barlow_water_register_update`](../../../src/levels/04_barlow/barlow_water_register_update.c) | Sets up the object on its first frame, then keeps registering its update routine and clearing its flags. | 1 |
| 2900 | [`trigger_wait_update`](../../../src/levels/04_barlow/trigger_wait_update.c) | Sets up the object on its first frame, then keeps registering its update routine until the linked trigger fires. | 1 |
| 3095 | [`barlow_hit_countdown_update`](../../../src/levels/04_barlow/barlow_water_register_update.c) | Checks if the object is hit and starts a 60 frame countdown, while it runs the countdown it keeps the effect going. | 1 |
| 3110 | [`barlow_hint_triggers_update`](../../../src/levels/04_barlow/barlow_hint_triggers_update.c) | Watches the player's progress on this level and shows the right hint messages, and also checks on the vendor. | 1 |
| 3128 | [`UpdateBarlowConversationNpc`](../../../src/levels/04_barlow/update_barlow_conversation_npc.c) | Advances the conversation states and turns the two manipulators toward the hero or a periodically chosen idle target. | 1 |
| 3302 | [`barlow_lift_update`](../../../src/levels/04_barlow/gfx_draw_lens_flare.c) | Counts the object's state up, easing its timer down while it is over the limit, and hands the level's recorder the object's channel when it runs out. | 2 |
| 3390 | [`UpdateBarlowItemVendor`](../../../src/levels/04_barlow/update_barlow_item_vendor.c) | Offers the item in slot 0x27 of g_item_slot_to_record for sale: compares the currency with its cost, and on purchase plays a cutscene, charges the cost and clears the linked object's flags. g_weapon_wheel_slot_seven_l04[1] is set while the cutscene runs. | 1 |
| 3425 | [`barlow_linked_fade_out_update`](../../../src/levels/04_barlow/barlow_linked_fade_out_update.c) | A pickup's states: 0 takes the hero's flags, 1 waits until none of its four links is alive (or the zone byte says go), 2 fades it out, 4 is done. | 3 |
| 3471 | [`linked_groups_toggle`](../../../src/levels/04_barlow/gfx_draw_lens_flare.c) | Waits for a trigger, then switches on the linked groups of objects, and switches them back off when the trigger ends. | 1 |
| 3496 | [`barlow_hint_npc_update`](../../../src/levels/04_barlow/barlow_hint_npc_update.c) | Runs a talking character: waits for the hero to come close, plays the dialogue, then shows a message and sets a game flag, while the head follows the hero. | 1 |
| 3723 | [`barlow_proximity_trigger_update`](../../../src/levels/04_barlow/barlow_proximity_trigger_update.c) | On its first update waits until the hero is at the linked spot, then sets a level flag and moves to the next state. | 1 |
| 3725 | [`barlow_start_trigger_update`](../../../src/levels/04_barlow/gfx_draw_lens_flare.c) | On its first update waits for a go signal, then sets a level flag and moves to the next state. | 1 |
| 3937 | [`barlow_effect_burst_update`](../../../src/levels/04_barlow/gadgetron_hound_flag_group.c) | State 0 arms the object and moves it to state 1; state 1 moves to state 2 once moby_get_hit finds a match while the state word is clear; state 2 makes the three SpawnExplosionEffects calls, sets bit 2 of byte +0x1E of every entity of the group at +4 and calls DeleteMoby. | 4 |
| 3953 | [`barlow_effect_emitter_update`](../../../src/levels/04_barlow/barlow_effect_emitter_update.c) | Launches a burst of effects from the object: it spawns a stream, waits, then fires the main burst and removes itself. | 33 |
| 3996 | [`barlow_puff_update`](../../../src/levels/04_barlow/barlow_puff_update.c) | Throws two puffs of the effect at the object's position, lifted by 0.75, then flags the object and updates it twice. | 1 |
| 4022 | [`gadgetron_hound_update`](../../../src/levels/04_barlow/gadgetron_hound_update.c) | **Gadgetron Hound of Cuddly Death**. Per-frame update for the Gadgetron Hound of Cuddly Death (moby class 4022): picks between idling, wandering, turning and attacking, falls back if it drops too low, and runs the shared enemy helpers. | 118 |
| 4088 | [`tribesman_update_l04`](../../../src/levels/04_barlow/tribesman_update.c) | **Vukovar Tribesmen**. Per-frame update for the Tribesman (moby class 4088). | 49 |
| 4439 | [`barlow_encounter_trigger_update`](../../../src/levels/04_barlow/gfx_draw_lens_flare.c) | Starts the object's encounter state and, once it is running, hands the level's camera table the object's slot and asks the frame helpers to update it. | 1 |
| 4671 | [`barlow_item_pickup_trigger_update`](../../../src/levels/04_barlow/gfx_draw_lens_flare.c) | On the first update: with inventory item 0x1F owned, the byte at D_001395B8+0x12 clear and the level counter D_L04_001B2008 below 5, passes the +0x30/+0x70 vectors of the level record the object names to hero_reset_position_and_direction (RAC1's Hero_ResetToPosition call shape); with the item owned and that byte set, hands the object to DeleteMoby. | 1 |
| 4962 | [`proximity_loop_sound_update`](../../../src/levels/04_barlow/object_draw_linked_beam.c) | Keeps a sound playing for the object while the player is close, and stops it when the player moves away or the object ends. | 1 |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 11 | [`megacorp_vendor_update`](../../../src/levels/shared/gameplay/objects/megacorp_vendor_update.c) | **Megacorp Vendor** \*. Updates the Megacorp Vendor: pulses its glow, and when the hero stands close and presses the button, starts the vendor menu. | 2 |
| 258 | [`UpdateSpatialTrigger`](../../../src/levels/shared/hero/hero_update_subsystems.c) | Updates an area trigger: tests the hero's position (or another point, if a switch is set) against a radius, a flat polygon and up to six cuboids, unless the moby forces the result. | 2 |
| 500, 501, 511 | [`CrateUpdate`](../../../src/game/gameplay/crate_update.c) | **Crate** \*. Updates a crate each frame. It handles hits, breaking, detonating, and coming back after a while. | 131 |
| 758, 803 | [`swingshot_node_update`](../../../src/levels/shared/gameplay/objects/swingshot_node_update.c) | **Swingshot Node** \*. Updates a Swingshot node moby: sets it up, aims it at the hero, shoots sparks, and re-arms it when its trigger turns on. | 17 |
| 760 | [`particle_emitter_update_l04`](../../../src/levels/shared/particles/particle_emitter_update.c) | Updates an emitter (moby class 760) that fills a box of the level: first it sets up its particles, then it draws them and throws up sparks while it is in view. | 1 |
| 805 | [`checkpoint_trigger_update`](../../../src/levels/shared/gameplay/level/checkpoint_trigger_update.c) | **Spawn Point** \*. Applies a regional activation trigger and records its checkpoint flags. | 7 |
| 809 | [`water_timer_update`](../../../src/levels/shared/effects/water_timer_update.c) | Update for a water timer object: starts a 60-frame countdown, then keeps scrolling the water texture. | 1 |
| 832 | [`visibomb_missile_watcher_update`](../../../src/levels/shared/weapons/visibomb_missile_watcher_update.c) | Marks the object not drawable, finds the first object of the global list with id 0xAC and counts one more frame in the object's state; checks the sixteen-byte regions of the state against the target's position and releases the count as soon as one holds. | 1 |
| 1134 | [`platinum_bolt_update`](../../../src/levels/shared/gameplay/objects/platinum_bolt_update.c) | **Platinum Bolt** \*. Updates the Platinum Bolt: it floats and spins, throws off sparkles, and is collected when the hero touches it. | 2 |
| 1140, 3311 | [`UpdateChildMobyStream`](../../../src/levels/shared/moby/groups/update_child_moby_stream.c) | Keeps five child mobies (class 0xF10 for an owner of class 0xCEF, 0xF0F otherwise) streaming along the owner's forward axis, spawning them on the first call: each call moves every child 1/12 unit on, wrapping from the end back to the start, and as a child travels it shrinks, fades in over the first quarter of the way and out over the last, and turns from yellow (252 + 2g, 224g, 6g with g = (1 - t)^4) to red. | 4 |
| 2163 | [`rotating_piece_update`](../../../src/levels/shared/gameplay/objects/rotating_piece_update.c) | Update for the moby class 2163 rotating piece. | 9 |
| 2198 | [`challenge_controller_update`](../../../src/levels/shared/system/challenge_controller_update.c) | Update for the moby class 2198 challenge controller. | 1 |
| 2329 | [`cam_override_moby_update`](../../../src/levels/shared/gameplay/objects/cam_override_moby_update.c) | Starts the settings override when the player gets close and its condition is met, and undoes it again when the condition stops being true. | 7 |
| 2409 | [`moby_update_empty_alt`](../../../src/levels/shared/effects/light/flare_spawn.c) | Does nothing. Several object classes use it as an empty update. | 16 |
| 2461 | [`blue_swingshot_target_update`](../../../src/levels/shared/moby/moby_place_held_object.c) | **Blue Swingshot Target** \*. Updates the Blue Swingshot Target. Once active, it turns two of its rotation values toward their goals. | 3 |
| 2503 | [`target_follower_update_l00`](../../../src/levels/shared/moby/target_follower_update.c) | Per-frame update of the moby class 2503 object: it waits for its group, spawns a helper moby, then follows the target and blows up when hit. | 3 |
| 2538 | [`lift_platform_update`](../../../src/levels/shared/gameplay/objects/lift_platform_update.c) | Updates a lift platform: waits for the player, then rides up or down between two heights with sound. | 3 |
| 2596 | [`table_positioned_update`](../../../src/levels/shared/gameplay/objects/table_positioned_update.c) | when the object is idle, retargets it at its state's table entry: takes the slot's limit and the entry's position, restarts the timer and switches to state 1 | 9 |
| 2645 | [`table_positioned_b_update`](../../../src/levels/shared/gameplay/objects/table_positioned_b_update.c) | when the object is idle, retargets it at its state's table entry: takes the entry's position, restarts the timer and switches to state 1 | 3 |
| 2648 | [`LaunchSpawnerMobyUpdate`](../../../src/levels/shared/vehicles/hoverbike_race_item_box_update.c) | Update for a launcher: picks a target point near a record or the player and fires a shot at it, until it runs out of shots. | 2 |
| 2713 | [`rotating_effect_update`](../../../src/levels/shared/effects/rotating_effect_update.c) | Updates a three-part rotating effect and cycles its highlighted part. | 13 |
| 2744 | [`hoverbike_race_item_box_update`](../../../src/levels/shared/vehicles/hoverbike_race_item_box_update.c) | **Hoverbike Race Item Box** \*. Update for the hoverbike race item box: waits for its owner slot to be active, then shows or hides itself. | 6 |
| 2812 | [`cam_mode_noop`](../../../src/levels/shared/camera/cam_follow_run_frame.c) | Camera mode hook that does nothing. | 8 |
| 2861 | [`enemy_hoverbike_update`](../../../src/levels/shared/enemies/enemy_hoverbike_update.c) | **Enemy Hoverbike** \*. Updates the enemy hoverbike that follows a race path behind its leader. | 19 |
| 3004 | [`UpdateHoverbikeRace`](../../../src/levels/shared/vehicles/update_hoverbike_race.c) | The hoverbike race controller of Barlow and Joba: spawns the bikes and the course, waits for the hero to mount, runs the countdown, the race and the finish, and puts everything back. | 1 |
| 3171 | [`collectible_pickup_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Updates a collectible pickup: when the player touches it, it is marked as collected and the counters go up. | 7 |
| 3305 | [`color_fade_update_l00`](../../../src/levels/shared/moby/moby_pulse_axis_scale.c) | Fades a group of lights or objects between two colors over time, and passes the new color to every object in the group. | 3 |
| 3325 | [`pulsing_glow_update`](../../../src/levels/shared/effects/light/pulsing_glow_update.c) | Pulsing glow marker: spins a phase stored in its record, derives a pulsing alpha from it and, while the distance test passes, spawns a 0xC0-tick light effect with that colour. | 4 |
| 3611 | [`cam_mode_noop_d`](../../../src/levels/shared/camera/cam_follow_run_frame.c) | Camera hook that does nothing. | 1 |
| 4407 | [`light_controller_update`](../../../src/levels/shared/effects/light/light_controller_update.c) | A light controller. | 1 |
| 4755 | [`triggered_effect_update`](../../../src/levels/shared/moby/moby_apply_fade_color_to_linked.c) | Waits for a trigger, then plays a short effect sequence once it has fired. | 12 |
| 4853 | [`moby_update_via_shared_handler`](../../../src/levels/shared/gameplay/objects/stub_nop_3.c) | Update handler that just calls the shared update. | 1 |

## Other files

| File | What is in it |
|---|---|
| [`barlow_enable_mode_flag.c`](../../../src/levels/04_barlow/barlow_enable_mode_flag.c) | Arms the mode flag the level reads from its small-data word |
| [`barlow_enemy_update_common.c`](../../../src/levels/04_barlow/barlow_enemy_update_common.c) | Sets the state record up on the first update (ground height, spawn-point height, tuning block, timer, home position), then runs its distance, collision and moby_apply_damage_to_object checks on every update |
| [`barlow_enemy_update_core.c`](../../../src/levels/04_barlow/barlow_enemy_update_core.c) | Updates a walking enemy: sets up its stats on the first frame, then handles damage, hits on the player and switching between its states |
| [`barlow_enemy_update_movement.c`](../../../src/levels/04_barlow/barlow_enemy_update_movement.c) | Turns the enemy toward its target while it walks and keeps it on the ground each frame, riding moving ground if there is any |
| [`find_point_across_line.c`](../../../src/levels/04_barlow/find_point_across_line.c) | Finds a point 6.5 units to one side of the object, across a fixed line on the ground, depending on which side the object is on |
| [`get_animation_path_point.c`](../../../src/levels/04_barlow/get_animation_path_point.c) | Finds where on the screen the Barlow walk path is for the current animation and frame, and remembers which path piece it is on |
| [`hero_decide_state_transition.c`](../../../src/levels/04_barlow/hero_decide_state_transition.c) | Decides which state the player moves to next |
| [`hero_probe_ground.c`](../../../src/levels/04_barlow/hero_probe_ground.c) | Looks for the ground under the hero each frame, records its slope and type, and sets the gravity direction |
| [`hero_set_move_state.c`](../../../src/levels/04_barlow/hero_set_move_state.c) | Switches the hero to move state `action`, resets that state's movement parameters and, if `animate` is nonzero, starts its animation |
| [`hero_update_state_machine.c`](../../../src/levels/04_barlow/hero_update_state_machine.c) | Runs the hero's current state for one frame, switching on the state id at 0x2294: reads the pad, steers, sets speed and velocity, picks animations and spawns effects and hits |
| [`hovering_object_update_motion.c`](../../../src/levels/04_barlow/hovering_object_update_motion.c) | Moves a hovering object |
| [`lens_flare_reset_light_position.c`](../../../src/levels/04_barlow/lens_flare_reset_light_position.c) | Puts the lens flare's light source at a far-away point in the sky |
| [`object_move_along_anim_sparks.c`](../../../src/levels/04_barlow/object_move_along_anim_sparks.c) | Moves the object along its animation toward a target point and turns it to face that point |
| [`object_pull_toward_hero.c`](../../../src/levels/04_barlow/object_pull_toward_hero.c) | Pulls the object toward the hero while it shrinks |
| [`screen_query_point_value.c`](../../../src/levels/04_barlow/screen_query_point_value.c) | Projects the object's position onto the screen and, if it lands inside the view, looks up a value for that spot; returns -1 when it does not |
| [`snd_update_ambient_volume.c`](../../../src/levels/04_barlow/snd_update_ambient_volume.c) | Updates an ambient sound inside a transformed volume, including its voice position |
| [`lock_on_tether_update.c`](../../../src/levels/04_barlow/lock_on_tether_update.c) | Updates the lock-on tether, a chain of twenty points from the player's hand to up to two locked targets |
| [`tribesman_update_common.c`](../../../src/levels/04_barlow/tribesman_update_common.c) | Shared enemy update for the Tribesman: sets up its stats and linked parts on the first frame, then handles hits, targeting and falling |
| [`update_hero_ground_material_flags.c`](../../../src/levels/04_barlow/update_hero_ground_material_flags.c) | Checks what kind of ground the hero stands on (ice, water, slippery) and sets the matching flags |
| [`water_draw_ripple_surface.c`](../../../src/levels/04_barlow/water_draw_ripple_surface.c) | Draws the rippling water surface around the object, with waves that move up and down and a texture that scrolls |
| [`water_draw_ripple_surface_second.c`](../../../src/levels/04_barlow/water_draw_ripple_surface_second.c) | Draws a second rippling water surface around the object, with waves that move up and down and a texture that scrolls |
