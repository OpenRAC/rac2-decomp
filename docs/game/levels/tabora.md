# Tabora: Mining Area (level 8)

A desert planet. The hero starts in tunnels under the ground and has to find a way out. In the open desert he collects crystals for a mystic, who pays for them.

The code is in [`src/levels/08_tabora/`](../../../src/levels/08_tabora) (58 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Missions

| Mission | In the list when | Done when |
|---|---|---|
| Meet with Mr. Fizzwidget | from the start | progress flag `FIZZWIDGET_MET` is set (by `tabora_progress_update`) |
| Find a way out of the underground tunnels | from the start | the player has the coordinates of Dobbo (level 9) |
| Find a ship | the player has the coordinates of Dobbo (level 9) | progress flag `TABORA_SHIP_FOUND` is set (by `UpdateItemTraderNpc`) |
| Return crystals to mystic | map marker 46 is found | progress flag `CRYSTALS_RETURNED` is set (by `UpdateItemTraderNpc`) |
| Explore the area | the player has the coordinates of Dobbo (level 9) | the hero has the Glider |

## Enemies in the Monsterpedia

| Name | Class | Placed |
|---|---|---|
| Mutant Sandfly | 4095 | 296 |
| Desert Dune Monster | 4098 | 35 |
| Spitting Dune Crawler | 2502 | 244 |

## Desert Dune Monster (4098)

`dune_monster_update`.

| State | What it does | Goes on when |
|---|---|---|
| 1 | hides under the sand; a dead one stays away (it is counted in the save) | its mood says so and the hero can see the place |
| 2 | comes out of the sand with dust | the animation is over: 4 |
| 4, step 0 and 1 | goes to random points and waits there | it wants the hero: step 2; after 60 ticks: step 4 |
| 4, step 2 and 3 | hunts the hero, then bites | the hero is gone: step 0 |
| 4, step 4 | goes back to its home | it is there: 3 |
| 3 | goes under the sand | it is 1.4 metres deep: 1 |

## Spitting Dune Crawler (2502)

`UpdateTaboraChaseEnemyAI`. For this enemy `behavior` is the step inside the state.

| State | What it does | Goes on when |
|---|---|---|
| 0, 1 | is hidden and waits for its trigger; `attack_kind` says which one | the trigger fires: 2 or, after a random wait, 3 |
| 3 | waits that random time | the time is over: 2 |
| 2, 4, 5 | comes out with dust | the animation is over: 6 |
| 6 | stands (step 0) or walks to random points (step 1), step 2 brings it back to its start | it finds a target: 7, or straight to 8 after an alarm |
| 7 | walks around near the target | the goal is less than 12 metres away: 8; the target is lost: 6 |
| 8, step 0 | runs at the target | it is less than 4.2 metres away and in front: step 1 |
| 8, step 1 to 3 | gets ready, spits, recovers | the animation is over: 7 |
| 9 | was hit | no health left: 11 |
| 10 | is in the air | it lands: 7 |
| 11 | bursts and is counted in the save | |

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 2244 | [`orb_update`](../../../src/levels/08_tabora/orb_update.c) | Collectible that waits until the hero is close, then flies to the hero, shrinks, and is collected with a sound and a saved flag. | made by code |
| 2294, 2295, 2296, 2297 | [`UpdateWaterfall`](../../../src/levels/08_tabora/update_waterfall.c) | **Waterfall** \*. Waterfall: opens and closes with its linked switch, spins its texture, and sprays mist and drops while flowing. | 2 |
| 2312 | [`water_update`](../../../src/levels/08_tabora/moby_get_height.c) | **Water** \*. Water object: runs the shared spawn routines that make the water splash and ripple effects. | 3 |
| 2317 | [`UpdateLinkedObjectTilt`](../../../src/levels/08_tabora/update_linked_object_tilt.c) | **Seesaw Beam** \*. Seesaw beam: tilts when the hero stands on either end and rocks back toward level, playing a creak sound as it moves. | 1 |
| 2318 | [`trail_follow_update`](../../../src/levels/08_tabora/trail_follow_update.c) | Keeps a trail effect attached to the object by feeding it how far the object moved since last frame. | 2 |
| 2410 | [`crystal_shell_update_damage`](../../../src/levels/08_tabora/crystal_shell_update_damage.c) | **Desert Crystal Shell** \*. Applies damage, updates hit effects, and spawns debris when health reaches zero. | 65 |
| 2439 | [`puff_update`](../../../src/levels/08_tabora/puff_update.c) | Waits for a trigger and then keeps puffing out a small burst of effect particles until the object is removed. | made by code |
| 2502 | [`UpdateTaboraChaseEnemyAI`](../../../src/levels/08_tabora/update_tabora_chase_enemy_ai.c) | **Spitting Dune Crawler**. Per-frame state machine of the Spitting Dune Crawler (moby class 2502): waits for its trigger, pops up, walks and chases the hero, spits, gets hurt and dies. | 244 |
| 3114 | [`tabora_progress_update`](../../../src/levels/08_tabora/tabora_progress_update.c) | Per-frame update of the level's progress controller moby (class 3114): checks which goals are done, plays the talk lines, moves between states and retires its helper mobys. | 1 |
| 3675 | [`glider_update`](../../../src/levels/08_tabora/crawler_release_sounds.c) | **Glider** \*. Updates the Glider moby (class 3675): it rises into place, turns slowly, and when the hero is near it plays a sound and removes itself. | 1 |
| 3704 | [`thrown_object_update_l08`](../../../src/levels/08_tabora/crawler_release_sounds.c) | Moves a thrown object by its speed, bounces it off walls, carries its mount along, and removes it when it stops or leaves the level. | made by code |
| 4095 | [`sandfly_update`](../../../src/levels/08_tabora/sandfly_update.c) | **Mutant Sandfly**. Updates the Mutant Sandfly moby (class 4095) each frame. | 296 |
| 4098 | [`dune_monster_update`](../../../src/levels/08_tabora/dune_monster_update.c) | **Desert Dune Monster**. Updates the Desert Dune Monster moby (class 4098) each frame. | 35 |
| 4102 | [`UpdateTaboraSlotStates`](../../../src/levels/08_tabora/update_tabora_slot_states.c) | The spawner's three slots: the first byte of the record says whether the slot is empty (0), in use (1) or a finished one (4); a slot whose record is gone is freed. | 1 |
| 4764 | [`emitter_update`](../../../src/levels/08_tabora/emitter_update.c) | Waits for the player, then fires its burst of particles and counts itself in the level counter until its timer runs out. | 22 |
| 4766 | [`emitter_burst_update`](../../../src/levels/08_tabora/emitter_burst_update.c) | Waits for the player, then fires its burst of particles and counts itself in the level counter until its timer runs out. | 18 |
| 4767 | [`burst_update`](../../../src/levels/08_tabora/burst_update.c) | a moby's three states: idle, waiting for its model, and burst | 6 |
| 4778 | [`emitter_alt_update`](../../../src/levels/08_tabora/emitter_alt_update.c) | Waits for the player, then fires its burst of particles and counts itself in the level counter until its timer runs out. | 25 |
| 4816 | [`breakable_update_l08`](../../../src/levels/08_tabora/breakable_update.c) | A breakable object with a few hit points: flashes when hit, and when destroyed it bursts into effects. | 8 |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 11 | [`megacorp_vendor_update`](../../../src/levels/shared/gameplay/objects/megacorp_vendor_update.c) | **Megacorp Vendor** \*. Updates the Megacorp Vendor: pulses its glow, and when the hero stands close and presses the button, starts the vendor menu. | 3 |
| 500, 501, 511, 512 | [`CrateUpdate`](../../../src/game/gameplay/crate_update.c) | **Crate** \*. Updates a crate each frame. It handles hits, breaking, detonating, and coming back after a while. | 145 |
| 803 | [`swingshot_node_update`](../../../src/levels/shared/gameplay/objects/swingshot_node_update.c) | **Swingshot Node** \*. Updates a Swingshot node moby: sets it up, aims it at the hero, shoots sparks, and re-arms it when its trigger turns on. | 2 |
| 805 | [`checkpoint_trigger_update`](../../../src/levels/shared/gameplay/level/checkpoint_trigger_update.c) | **Spawn Point** \*. Applies a regional activation trigger and records its checkpoint flags. | 5 |
| 832 | [`visibomb_missile_watcher_update`](../../../src/levels/shared/weapons/visibomb_missile_watcher_update.c) | Marks the object not drawable, finds the first object of the global list with id 0xAC and counts one more frame in the object's state; checks the sixteen-byte regions of the state against the target's position and releases the count as soon as one holds. | 1 |
| 1134 | [`platinum_bolt_update`](../../../src/levels/shared/gameplay/objects/platinum_bolt_update.c) | **Platinum Bolt** \*. Updates the Platinum Bolt: it floats and spins, throws off sparkles, and is collected when the hero touches it. | 3 |
| 1135 | [`teleporter_update_l01`](../../../src/levels/shared/gameplay/objects/teleporter_update.c) | **Teleporter** \*. Updates the Teleporter: spawns three spinning child objects, waits for the hero to press the button at the pad, then moves the hero to the linked teleporter. | 3 |
| 2309 | [`glider_flight_update`](../../../src/levels/shared/gameplay/objects/glider_flight_update.c) | **Glider** \*. Updates a Glider (moby class 2309): it waits at its pad, lets the hero hop on, launches, then steers and glides with the stick, leaves a smoke trail, and lands or lets go at a target. | 1 |
| 2366 | [`UpdateOceanWaterSheet`](../../../src/levels/shared/effects/update_ocean_water_sheet.c) | Per-frame update of a water sheet moby: sets up its layer offsets on the first call, tells the hero state whether the sheet's water applies to him, scrolls the two texture layers with camera motion and time, bobs the surface on a 360-frame sine and registers the draw callback. | 1 |
| 2416 | [`lock_on_target_tracker_update`](../../../src/levels/shared/gameplay/level/level_get_saved_count.c) | Per-frame target tracker: a vehicle mode places a marker ahead of the vehicle; on foot record [1] replaces record [0] once it has been nearest for long enough, a marker follows record [0]'s owner, and [1] is shifted into [2] and cleared for the next frame. | 1 |
| 2440 | [`glider_pad_update`](../../../src/levels/shared/gameplay/movement/update_nearest_target.c) | **Glider Pad** \*. Updates a Glider Pad (moby class 2440): draws its glow effect once it has its data. | 1 |
| 2458 | [`raritanium_pickup_update`](../../../src/levels/shared/gameplay/objects/raritanium_pickup_update.c) | **Raritanium** \*. Updates a pickup (moby class 2458, Raritanium): it waits to be grabbed, is pulled towards the mining vehicle, then follows the hero while its amount drains, and disappears when used up. | 30 |
| 2547 | [`counter_meter_update`](../../../src/levels/shared/ui/display/counter_meter_update.c) | Follows the hero; every tenth frame steps the shown count towards the live count, and hands the meter its update routine while there is anything to show. | 1 |
| 2730 | [`moving_platform_update`](../../../src/levels/shared/gameplay/objects/moving_platform_update.c) | **Elevator** \*. Moves a platform back and forth between two spots when the hero stands on it, playing a sound while it moves. | 2 |
| 2800 | [`camera_trigger_update`](../../../src/levels/shared/gameplay/level/camera_trigger_update.c) | Watches a trigger area: while the player is inside and its conditions hold, it creates an effect and can take over the camera. | 1 |
| 3098 | [`spawner_update_l08`](../../../src/levels/shared/gameplay/objects/spawner_update.c) | **Spawner** \*. Updates a Spawner (moby class 3098): it fires off child objects (each aimed at a target or random spot) while it has some left, and removes itself when destroyed. | 10 |
| 3171 | [`collectible_pickup_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Updates a collectible pickup: when the player touches it, it is marked as collected and the counters go up. | 3 |
| 3174 | [`rotating_parts_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Updates an object made of several parts that spin, and keeps its parts turning. | 2 |
| 3548 | [`slim_cognito_button_update`](../../../src/levels/shared/ui/menus/slim_cognito_button_update.c) | **Slim Cognito Button** \*. Runs the Slim Cognito button that opens a door: it watches the player, plays the camera when pressed, and opens the linked door. | 2 |
| 3597 | [`slim_cognito_ship_update`](../../../src/levels/shared/vehicles/slim_cognito_ship_update.c) | **Slim Cognito Ship** \*. Moves the Slim Cognito ship up and down: it rises to a set height, then slowly settles back down. | 1 |
| 3640 | [`activation_trigger_update`](../../../src/levels/shared/moby/moby_increment_saved_switch_counter.c) | a trigger moby: reports bad setup, waits to be activated, plays its effects and removes itself | 1 |
| 3646 | [`UpdateItemTraderNpc`](../../../src/levels/shared/gameplay/movement/update_nearest_target.c) | **The Mystic** \*. An interaction state machine at byte 0x20: offers an item for its price while the quantity at g_player_stats+0x1A covers it, then buys the remaining quantity back at 1000 (10000 with the flag at g_player_stats+0xA) each; afterwards aims the head at the hero. | 1 |
| 3823 | [`mining_vehicle_update`](../../../src/levels/shared/vehicles/mining_vehicle_update.c) | **Mining Vehicle** \*. Updates the Mining Vehicle (moby class 3823): it lets the hero board and drive it, handles steering, boost, effects and sounds, and drops the hero off when the ride ends. | 1 |
| 4000 | [`tv_screens_update_l07`](../../../src/levels/shared/gameplay/objects/tv_screens_update.c) | **TV Screens** \*. Updates a TV Screens moby: sets it up in state 0, then keeps its screen picture running in state 1. | 2 |
| 4548 | [`nanotech_upgrade_update`](../../../src/levels/shared/gameplay/objects/nanotech_upgrade_update.c) | **Nanotech Upgrade** \*. Updates the Nanotech Upgrade pickup (moby class 4548). | 1 |
| 4606 | [`door_update_vertical`](../../../src/levels/shared/gameplay/objects/door_update_vertical.c) | Updates a door: sets up the drawing data at the start, opens it when triggered, moves it up and down, and registers it for drawing. | 2 |
| 4853 | [`moby_update_via_shared_handler`](../../../src/levels/shared/gameplay/objects/stub_nop_3.c) | Update handler that just calls the shared update. | 1 |

## Other files

| File | What is in it |
|---|---|
| [`beam_slot_release.c`](../../../src/levels/08_tabora/beam_slot_release.c) | clears slot a0's two state words and releases its two handles (-1 = none) |
| [`beam_slots_draw.c`](../../../src/levels/08_tabora/beam_slots_draw.c) | The spawner's per-frame draw callback: each live slot past state 1 scrolls its phase (wrapping at -8) and has its two 0x140-byte strips drawn |
| [`claim_tabora_slot.c`](../../../src/levels/08_tabora/claim_tabora_slot.c) | Reserves a free beam slot for the given key and sets it up. Returns 0 if all slots are taken |
| [`coll_find_ground_height_between.c`](../../../src/levels/08_tabora/coll_find_ground_height_between.c) | Checks for ground between two heights above a point and returns a fixed height value if it hits, otherwise 0 |
| [`crawler_choose_goal.c`](../../../src/levels/08_tabora/crawler_choose_goal.c) | Picks a new walking goal for the Spitting Dune Crawler, steers it away from nearby creatures and its mount, then refines the goal |
| [`crawler_pick_walk_target.c`](../../../src/levels/08_tabora/crawler_pick_walk_target.c) | Picks the next point the Spitting Dune Crawler wants to walk to, following its path or wandering around the hero |
| [`draw_glow_billboard_pair.c`](../../../src/levels/08_tabora/draw_glow_billboard_pair.c) | Draws a glowing sparkle at each end of a beam slot |
| [`draw_level_status_hud_l08.c`](../../../src/levels/08_tabora/draw_level_status_hud_l08.c) | Returns flags with value ORed in at bit position shift; used to assemble the GS register words for the status bar; A screen coordinate scaled for the display, offset in display mode `active`; The status bar's height (a float) scaled for the display and rounded. scaled_coord's display-mode test, on the display mode its caller has already read (as scaled_screen_size(mode, ...) in src/game/ui/menus/old_options_page_draw.c takes it), compared with the 1 its caller's own test uses; and 5 more functions |
| [`draw_ribbon_strips.c`](../../../src/levels/08_tabora/draw_ribbon_strips.c) | Draws a pair of ribbon strips between the supplied endpoints, with occasional particles at the requested segment |
| [`dune_monster_sweep_attack.c`](../../../src/levels/08_tabora/dune_monster_sweep_attack.c) | Aims the Desert Dune Monster's sweeping attack at its target and hurts whatever it hits on the way |
| [`group_advance_turn.c`](../../../src/levels/08_tabora/group_advance_turn.c) | Passes the turn to the next member of the creature's group; Stops the sounds this creature is playing and marks it as finished; Returns 1 when the moby with this handle is missing or gone, otherwise 0; and 5 more functions |
| [`group_remove_member.c`](../../../src/levels/08_tabora/group_remove_member.c) | Removes this creature from its group: the others behind it move up one place and the group gets one smaller |
| [`herd_animal_init.c`](../../../src/levels/08_tabora/herd_animal_init.c) | Sets up a sheep or herd animal when it loads: picks its starting pose and speeds, and removes it if its save flags say it has already been dealt with |
| [`hero_refresh_action_triggers.c`](../../../src/levels/08_tabora/hero_refresh_action_triggers.c) | Clears the hero's 16-byte trigger block at +0x1490 but keeps the current action code and the byte at +0x149D, sets the flags that action calls for, then switches the hero to the matching move state (0x7C, 0x78, 0x65 or 0x74) when the height and speed tests pass |
| [`hero_set_move_state.c`](../../../src/levels/08_tabora/hero_set_move_state.c) | Changes the hero's move state: records the previous one, sets the new state's movement parameters and, if animate is set, starts its animation |
| [`hero_update_state_machine.c`](../../../src/levels/08_tabora/hero_update_state_machine.c) | Runs the hero's state handler each frame: walking, jumping, gliding and the other player actions |
| [`hero_update_state_transitions.c`](../../../src/levels/08_tabora/hero_update_state_transitions.c) | Decides what the hero does next on this level: it looks at the current hero state and the buttons pressed, and switches to the matching new state |
| [`hover_init_defaults.c`](../../../src/levels/08_tabora/hover_init_defaults.c) | Fills the 0x68 context with its timing and animation defaults, sets the record's height from the sweep below it when the context has none, and updates the shared counters at +0x1F8..+0x200 |
| [`hover_update_follow_counters.c`](../../../src/levels/08_tabora/hover_update_follow_counters.c) | Updates the object each frame: counts how long it has been alive and follows a base height |
| [`moby_is_linked_running.c`](../../../src/levels/08_tabora/moby_is_linked_running.c) | Tells whether the linked object is running (or when there is no link, says yes); Tells whether the linked object is running (or when there is no link, says yes); Tells whether the linked object is gone (or when there is no link, says yes); and 6 more functions |
| [`moby_move_to_target_braking.c`](../../../src/levels/08_tabora/moby_move_to_target_braking.c) | Moves the object toward its target point, speeding up and then slowing down to stop there |
| [`moby_replace_tracked.c`](../../../src/levels/08_tabora/moby_replace_tracked.c) | Replaces a tracked object with a fresh one of another kind that copies its position, rotation and size, then removes the old one |
| [`moby_set_ease_target_height.c`](../../../src/levels/08_tabora/moby_set_ease_target_height.c) | Sets the object to ease toward a target height and resets its blend to 0.2; Measures how far a point is from one corner of a box and keeps the larger of that and the running minimum; Checks a point against all 27 corner, edge and face samples of a box and keeps the largest result; and 8 more functions |
| [`moby_set_far_target_point.c`](../../../src/levels/08_tabora/moby_set_far_target_point.c) | Puts the object's target point at a fixed spot far away and clears a level flag |
| [`moby_store_ground_height.c`](../../../src/levels/08_tabora/moby_store_ground_height.c) | Finds the ground height below the object and stores it in its private data |
| [`moby_update_ground_probe.c`](../../../src/levels/08_tabora/moby_update_ground_probe.c) | Works out the ground heights under the object and keeps a floor height at least a little above a minimum |
| [`part_spawn_dust_burst_motion.c`](../../../src/levels/08_tabora/part_spawn_dust_burst_motion.c) | Clears all four floats of a vector with one quadword store; Sprays a ring of dust puffs around a point, carrying some of the creature's own motion |
| [`part_spawn_spark_shower.c`](../../../src/levels/08_tabora/part_spawn_spark_shower.c) | Shoots a shower of small yellow sparks out of a point, moving along with the given speed |
| [`part_spawn_yellow_spark_burst.c`](../../../src/levels/08_tabora/part_spawn_yellow_spark_burst.c) | Shoots out a burst of 200 yellow sparks from the object that inherit its movement |
| [`puff_spawn_linked_child.c`](../../../src/levels/08_tabora/puff_spawn_linked_child.c) | Creates a new object of class 2439 at the parent's position and links it back to the parent |
| [`sandfly_init.c`](../../../src/levels/08_tabora/sandfly_init.c) | Sets up a new Mutant Sandfly: its health, sizes, timers and start position, and its first state |
| [`sandfly_move_toward_target.c`](../../../src/levels/08_tabora/sandfly_move_toward_target.c) | Moves the sandfly toward its target: it turns, speeds up and slows down, follows the ground height and reports if it arrived |
| [`sandfly_tick_timers.c`](../../../src/levels/08_tabora/sandfly_tick_timers.c) | Counts down the creature's timers and ages it by one frame |
| [`select_nearest_listed_moby.c`](../../../src/levels/08_tabora/select_nearest_listed_moby.c) | Finds the closest decoy or sheep target near a point so the hero can lock on to it, and fills in the target data |
| [`tabora_cutscene_update_effects.c`](../../../src/levels/08_tabora/tabora_cutscene_update_effects.c) | Runs the scripted effects of the Tabora cutscene: sparks, screen shake, and glowing rings that change with each phase of the scene |
| [`transition_tabora_slot.c`](../../../src/levels/08_tabora/transition_tabora_slot.c) | Transitions the slot matching the key (1 -> 2, 4 -> 3), copying the caller's transform and target vector into its per-slot storage |
| [`update_slot_panes_and_effects.c`](../../../src/levels/08_tabora/update_slot_panes_and_effects.c) | Per-frame update of one beam slot: lays out the two 20-point strips between the slot's ends (a sine wave and a noisy one on top of it), spawns sparks at both ends and keeps the two lights at the ends |
| [`update_tabora_swing_target.c`](../../../src/levels/08_tabora/update_tabora_swing_target.c) | A swinging camera target: unless it is still easing in, it either holds its rest point, follows the hero, or jumps to a random point on its anchor's ring |
| [`waterfall_spawn_piece.c`](../../../src/levels/08_tabora/waterfall_spawn_piece.c) | Creates one waterfall piece of the given class at the parent waterfall's position and copies the parent's settings into it |
