# Smolg: Distribution Facility (level 17)

The distribution facility that sends out the protopets: a warehouse, and ships at the docks.

The code is in [`src/levels/17_smolg/`](../../../src/levels/17_smolg) (42 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Missions

| Mission | In the list when | Done when |
|---|---|---|
| Search the Distribution Facility | from the start | progress flag `DISTRIBUTION_FACILITY_SEARCHED` is set |
| Traverse the Warehouse | progress flag `WAREHOUSE_SEEN` is set (by `message_flag_switch_update`) | the player has the coordinates of Grelbin (level 19) |
| Explore the docked ships | from the start | the player has the coordinates of Damosel (level 18) |

## Enemies in the Monsterpedia

| Name | Class | Placed |
|---|---|---|
| Megacorp Robot Guard | 3007 | 5 |
| Two-Headed Smolgian Snapper | 3019 | 50 |
| Grulch | 2952 | 88 |

## Grulch (2952)

`grulch_update`. Small animals that live in groups.

| State | What it does |
| --- | --- |
| 1 | graze: walk round the home point, stop to eat |
| 2 | restless: the same, with a bark now and then |
| 10 | turn to the player; the animation ends in state 4 |
| 4 | go to the target, at an angle that changes every few seconds |
| 5 | bite; the hit counts at frame 10 |
| 6 | back away 10 units after a miss |
| 11 | short wait, then state 4 again |
| 8 | pushed along its own direction until 6 units from the player |
| 9 | pulled toward another object while it shrinks and turns; removed at the end |

A hit wakes the whole group (`grulch_activate_group_members`). One that falls far under the player is removed.

## Two-Headed Smolgian Snapper (3019)

`snapper_update`.

| State | What it does |
| --- | --- |
| 0 | waits until something starts it, often on a ride platform |
| 3 | idle, one of two animations |
| 8 | walk to a random point; it gives up after five blocked tries |
| 5, 6 | on the way with a ride platform |
| 11 | go to the player; bite or find a new place when it is near |
| 12 | bite; the hit is tested at a bone of the head that bites |
| 13 | step back to a point behind, but stay in its area |
| 15 | wake up, then state 11 |
| 7 | alert, but too many others attack already; it waits for a place |
| 9 | sink; removed under height 70 |

## Megacorp Robot Guard (3007)

`robot_guard_update`. The names of the states are in [robot_guard.h](../../../include/pvars/robot_guard.h).

A group of guards takes turns: one that has no turn stands ready, and one that has a turn comes nearer and shoots until its
time is over (`group_try_claim_attack_slot`, `group_release_attack_slot`). A hit gives a guard a turn at once. Some of them stay dead:
the save file counts them.

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 702 | [`part_burst_update`](../../../src/levels/17_smolg/part_burst_update.c) | Updates the moby that sprays a burst of randomly scattered particles: it waits, sprays for a while, then stops its sound and starts over. | 5 |
| 2167, 2222, 2224 | [`flashing_update`](../../../src/levels/17_smolg/platform_update_bob_sway.c) | Scales the level's shared word by the object's own signed halfword, takes it modulo sixty and paints the object with 0x80FFFFFF when the remainder is under fifteen and with 0x80404040 otherwise; then it sets the sub-object's two flag words. | 12 |
| 2168, 2221, 2264 | [`UpdatePathHazard`](../../../src/levels/17_smolg/update_path_hazard.c) | Updates a path-linked hazard, its movement sound and its destruction effects. | 61 |
| 2215 | [`UpdateSmolgPathLift`](../../../src/levels/17_smolg/update_smolg_path_lift.c) | Moves a lift between the first and the last point of its path: triangle starts it while the hero stands on it, it eases to the other end with its travel sound, and while idle it jumps to the hero's end when the hero is more than 10 units above or below it. | 2 |
| 2220, 2365 | [`UpdateTriggeredAnchorMover`](../../../src/levels/17_smolg/update_triggered_anchor_mover.c) | Moves the object between two anchors when their source mobys are cleared, waiting at the far anchor, and stops while a forward or backward probe is blocked. | 2 |
| 2223 | [`UpdateBobbingSpinningObject`](../../../src/levels/17_smolg/update_bobbing_spinning_object.c) | Rests at a low and a high height in turn, easing each move along a cosine, while bobbing, swaying and spinning; plays its sound while the hero is near and is destroyed when hit. | 18 |
| 2225 | [`UpdateCarrierPlatform`](../../../src/levels/17_smolg/update_carrier_platform.c) | -ffast-math: combine folds K - (-x) to K + x with K first, retail's add.s order. It would also re-associate a literal 0.5f factor, so that value is held in a local. | 11 |
| 2336, 2337 | [`falling_breakable_update`](../../../src/levels/17_smolg/falling_breakable_update.c) | Updates an object that falls to the ground. When it is hit it turns into its next form and later disappears. | 11 |
| 2338 | [`UpdateRidePlatform`](../../../src/levels/17_smolg/update_ride_platform.c) | Updates a ride platform. | 1 |
| 2345 | [`falling_object_update_l17`](../../../src/levels/17_smolg/falling_object_update.c) | Updates the falling object: it drops to the ground, hurts the player if it lands on them, and wakes up when the player stays close for a while. | 13 |
| 2357 | [`UpdateTwoTriggerPathPlatform`](../../../src/levels/17_smolg/update_two_trigger_path_platform.c) | Pulses the colour, then runs the two controllers: timed travel along each path, and for the second one a hold, a fall and a landing. | 2 |
| 2359 | [`tilting_platform_update`](../../../src/levels/17_smolg/tilting_platform_update.c) | Moves a tilting platform: it waits for a trigger, wobbles, tips over along an arc, then swings back up to where it started (moby class 2359). | 25 |
| 2363 | [`color_pulse_update`](../../../src/levels/17_smolg/color_pulse_update.c) | Slowly pulses the object between two colours (moby class 2363). | 3 |
| 2477 | [`effect_spawner_update_l17`](../../../src/levels/17_smolg/effect_spawner_update.c) | Every so often creates a small light effect with its own colour and size, then waits and does it again (moby class 2477). | 12 |
| 2478 | [`fan_update_l17`](../../../src/levels/17_smolg/color_pulse_update.c) | Blows the player along the direction it faces, like a fan, while the player stands in front of it (moby class 2478). | 4 |
| 2952 | [`grulch_update`](../../../src/levels/17_smolg/grulch_update.c) | **Grulch**. Updates a Grulch (moby class 2952): it wanders, notices the player, walks up, attacks and is removed when it dies or falls out of the level. | 88 |
| 3019 | [`snapper_update`](../../../src/levels/17_smolg/snapper_update.c) | **Two-Headed Smolgian Snapper**. Updates the two-headed Smolgian snapper (moby class 3019): it sets itself up, walks along its path, chases the player, bites when close, and is removed if it falls out of the level. | 50 |
| 3879 | [`cutscene_update_spark_effects`](../../../src/levels/17_smolg/coll_find_clear_side_point.c) | Activates the scene's effect mobys during phase 6 and emits paired sparks from the scene actor during two frame windows of phases 4 and 5. | 1 |
| 3950 | [`trigger_update_l17`](../../../src/levels/17_smolg/trigger_update.c) | Updates a trigger object: it waits for the player, checks that the needed item or message is ready, runs a short scene, then gives the reward and removes itself. | 2 |
| 4029 | [`follower_update_l17`](../../../src/levels/17_smolg/follower_update.c) | Steers toward the linked object and maintains its movement sound. | 43 |
| 4055 | [`hit_burst_update_l17`](../../../src/levels/17_smolg/effect_spawner_update.c) | Waits until something hits it, then bursts into an effect and removes itself. | 12 |
| 4518 | [`UpdateBoltPurchaseMoby`](../../../src/levels/17_smolg/update_bolt_purchase_moby.c) | Runs a machine that sells something for bolts: it checks the price, takes the bolts and gives the item, while its head follows the player. | 1 |
| 4621 | [`target_pad_update`](../../../src/levels/17_smolg/effect_spawner_update.c) | A glowing pad that pulses its colour and reacts when the player targets it. | 2 |
| 4681 | [`UpdateProximityPickup`](../../../src/levels/17_smolg/color_pulse_update.c) | Spins and sparkles an uncollected pickup; when the player comes within 1.5 units it bumps the pickup's saved count and triggers its linked entity, and when inactive it removes itself once that entity dies. | 1 |
| 4694 | [`UpdateLinkedMobyController`](../../../src/levels/17_smolg/update_linked_moby_controller.c) | Tracks up to five linked entities, syncs the target's position/rotation, and steps the target's timed state. | 2 |
| 4722 | [`message_flag_switch_update`](../../../src/levels/17_smolg/message_flag_switch_update.c) | Switches between two settings depending on a player message flag and sets two level values while it is on. | 1 |
| 4869 | [`linked_moby_group_update`](../../../src/levels/17_smolg/linked_moby_group_update.c) | Counts the linked objects that are still alive, copies position and turn from its target, and removes itself when it is finished (moby class 4869). | 4 |
| 4902 | [`switch_update_l17`](../../../src/levels/17_smolg/effect_spawner_update.c) | A glowing switch that pulses until the player targets it, then lights up and opens its path. | 2 |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 11 | [`megacorp_vendor_update`](../../../src/levels/shared/gameplay/objects/megacorp_vendor_update.c) | **Megacorp Vendor** \*. Updates the Megacorp Vendor: pulses its glow, and when the hero stands close and presses the button, starts the vendor menu. | 4 |
| 258 | [`UpdateSpatialTrigger`](../../../src/levels/shared/hero/hero_update_subsystems.c) | Updates an area trigger: tests the hero's position (or another point, if a switch is set) against a radius, a flat polygon and up to six cuboids, unless the moby forces the result. | 2 |
| 500, 505, 511, 512 | [`CrateUpdate`](../../../src/game/gameplay/crate_update.c) | **Crate** \*. Updates a crate each frame. It handles hits, breaking, detonating, and coming back after a while. | 247 |
| 794 | [`link_watcher_update`](../../../src/levels/shared/gameplay/objects/link_watcher_update.c) | Updates moby class 794. | 6 |
| 803 | [`swingshot_node_update`](../../../src/levels/shared/gameplay/objects/swingshot_node_update.c) | **Swingshot Node** \*. Updates a Swingshot node moby: sets it up, aims it at the hero, shoots sparks, and re-arms it when its trigger turns on. | 2 |
| 805 | [`checkpoint_trigger_update`](../../../src/levels/shared/gameplay/level/checkpoint_trigger_update.c) | **Spawn Point** \*. Applies a regional activation trigger and records its checkpoint flags. | 6 |
| 809 | [`water_timer_update`](../../../src/levels/shared/effects/water_timer_update.c) | Update for a water timer object: starts a 60-frame countdown, then keeps scrolling the water texture. | 1 |
| 832 | [`visibomb_missile_watcher_update`](../../../src/levels/shared/weapons/visibomb_missile_watcher_update.c) | Marks the object not drawable, finds the first object of the global list with id 0xAC and counts one more frame in the object's state; checks the sixteen-byte regions of the state against the target's position and releases the count as soon as one holds. | 1 |
| 1073 | [`ripple_grid_update`](../../../src/levels/shared/ui/menus/ripple_grid_update.c) | Updates the ripple grid moby (class 1073): starts the waves in each column on a timer and moves the grid points. | 1 |
| 1134 | [`platinum_bolt_update`](../../../src/levels/shared/gameplay/objects/platinum_bolt_update.c) | **Platinum Bolt** \*. Updates the Platinum Bolt: it floats and spins, throws off sparkles, and is collected when the hero touches it. | 2 |
| 1135 | [`teleporter_update_l01`](../../../src/levels/shared/gameplay/objects/teleporter_update.c) | **Teleporter** \*. Updates the Teleporter: spawns three spinning child objects, waits for the hero to press the button at the pad, then moves the hero to the linked teleporter. | 2 |
| 2163 | [`rotating_piece_update`](../../../src/levels/shared/gameplay/objects/rotating_piece_update.c) | Update for the moby class 2163 rotating piece. | 12 |
| 2198 | [`challenge_controller_update`](../../../src/levels/shared/system/challenge_controller_update.c) | Update for the moby class 2198 challenge controller. | 1 |
| 2208 | [`ribbon_effect_update_variant`](../../../src/levels/shared/effects/ribbon_effect_update.c) | Updates moby class 2208, another flowing ribbon of glowing strips. It works like the first one but uses its own settings and drawing. | 12 |
| 2209 | [`FloorButtonUpdate`](../../../src/levels/shared/collision/floor_button_update.c) | A floor button: sinks into place, then glows until the hero stands on it (or its mission is complete), then counts the press in the level's progress and unblocks its path. | 1 |
| 2274 | [`levitator_pad_update_l11`](../../../src/levels/shared/system/levitator_pad_update.c) | **Levitator Pad** \*. State 0 opens the trigger; state 1 reacts to the hero being on the object, or being in state 0x82 inside its cuboid. | 6 |
| 2503 | [`target_follower_update_l00`](../../../src/levels/shared/moby/target_follower_update.c) | Per-frame update of the moby class 2503 object: it waits for its group, spawns a helper moby, then follows the target and blows up when hit. | 1 |
| 2596 | [`table_positioned_update`](../../../src/levels/shared/gameplay/objects/table_positioned_update.c) | when the object is idle, retargets it at its state's table entry: takes the slot's limit and the entry's position, restarts the timer and switches to state 1 | 12 |
| 2645 | [`table_positioned_b_update`](../../../src/levels/shared/gameplay/objects/table_positioned_b_update.c) | when the object is idle, retargets it at its state's table entry: takes the entry's position, restarts the timer and switches to state 1 | 8 |
| 2812 | [`blast_hook_empty`](../../../src/levels/shared/particles/spawn/part_spawn_spark_burst_3.c) | Does nothing. | 5 |
| 2857 | [`infiltrator_lock_update`](../../../src/levels/shared/gameplay/objects/infiltrator_lock_update.c) | **Infiltrator Lock** \*. Runs the Infiltrator lock (moby class 2857): waits for the player to press the button, plays the camera move, starts the puzzle and marks the lock as opened when it is solved. | 1 |
| 3007 | [`robot_guard_update`](../../../src/levels/shared/enemies/robot_guard_update.c) | **Megacorp Robot Guard**.  | 5 |
| 3098 | [`spawner_update_l08`](../../../src/levels/shared/gameplay/objects/spawner_update.c) | **Spawner** \*. Updates a Spawner (moby class 3098): it fires off child objects (each aimed at a target or random spot) while it has some left, and removes itself when destroyed. | 4 |
| 3253 | [`flashing_ring_update`](../../../src/levels/shared/gameplay/objects/megacorp_vendor_logo_update.c) | Updates a ring moby: it lifts out of the ground, flashes between two colors while active, then resets. | 5 |
| 3546 | [`switch_update_l06`](../../../src/levels/shared/gameplay/objects/switch_update.c) | Updates a switch moby (class 3546): works out if it is on, and when that changes it tells the linked objects. | 1 |
| 3845 | [`UpdateTargetedHeroLauncher`](../../../src/levels/shared/hero/update_targeted_hero_launcher.c) | Updates a launch pad (moby class 3845): it picks up the player, flings them toward a target, fades, and plays its looping sound. | 2 |
| 4332 | [`spray_effect_update`](../../../src/levels/shared/effects/spray_effect_update.c) | Runs a three-step effect: starts a glow, waits for it to finish, then sprays a burst and removes the object. | 8 |
| 4407 | [`light_controller_update`](../../../src/levels/shared/effects/light/light_controller_update.c) | A light controller. | 2 |
| 4853 | [`moby_update_via_shared_handler`](../../../src/levels/shared/gameplay/objects/stub_nop_3.c) | Update handler that just calls the shared update. | 1 |

## Other files

| File | What is in it |
|---|---|
| [`coll_hit_mobys_inside_box.c`](../../../src/levels/17_smolg/coll_hit_mobys_inside_box.c) | Finds objects touching its box and hits each one (collision test for the box); Finds objects touching its box and hits each one (collision test for the box) |
| [`draw_indexed_ribbon_segments.c`](../../../src/levels/17_smolg/draw_indexed_ribbon_segments.c) | Draws successive textured ribbon segments from the indexed anchor |
| [`falling_object_wake_up.c`](../../../src/levels/17_smolg/falling_object_wake_up.c) | Wakes up the object when it is still idle: starts its effect and sound, turns off its collision and moves it to state 1 |
| [`gadget_update_lock_on_tether.c`](../../../src/levels/17_smolg/gadget_update_lock_on_tether.c) | Updates the lock-on tether |
| [`gfx_draw_fading_tile_grid.c`](../../../src/levels/17_smolg/gfx_draw_fading_tile_grid.c) | Draws a grid of small square tiles over the whole screen |
| [`grulch_turn_and_fall.c`](../../../src/levels/17_smolg/grulch_turn_and_fall.c) | Turns the creature toward its target and lets gravity pull it down onto the ground (or onto a moving object it lands on) |
| [`grulch_update_pulled_in.c`](../../../src/levels/17_smolg/grulch_update_pulled_in.c) | Pulls the creature toward a nearby object while it shrinks and turns |
| [`hero_find_best_aim_target.c`](../../../src/levels/17_smolg/hero_find_best_aim_target.c) | Target selection: the nearest visible candidate in front of the player within the aim cone |
| [`menu_build_level_rows.c`](../../../src/levels/17_smolg/menu_build_level_rows.c) | Fills the menu with one row for each id in the menu entry list (up to 28), ends the rows with a zero id and puts the cursor on the currently selected entry |
| [`part_spawn_fading.c`](../../../src/levels/17_smolg/part_spawn_fading.c) | Creates a small glowing particle on an object that fades out over its lifetime |
| [`place_path_follower_chain_at_start.c`](../../../src/levels/17_smolg/place_path_follower_chain_at_start.c) | Puts the leading link at the start of its path, facing along the first segment, and lines the following links up behind it; Samples the leader's path, then positions and turns each linked follower relative to the preceding object's transformed attachment point |
| [`platform_is_point_below.c`](../../../src/levels/17_smolg/platform_is_point_below.c) | Checks whether a point is just under an object and inside its footprint. Returns 1 if so |
| [`platform_move_along_path_by_timer.c`](../../../src/levels/17_smolg/platform_move_along_path_by_timer.c) | Puts a platform on its path at the spot that matches its travel timer, easing in and out |
| [`platform_move_along_path_with_sound.c`](../../../src/levels/17_smolg/platform_move_along_path_with_sound.c) | Moves along the selected path, turns smoothly, and manages its movement sound |
| [`platform_place_on_path_by_timer.c`](../../../src/levels/17_smolg/platform_place_on_path_by_timer.c) | Scales the sub-object's angle by pi, takes the frame it names and measures the object's own height against the frame's, writing the difference into the sub-object |
| [`ride_platform_can_start.c`](../../../src/levels/17_smolg/ride_platform_can_start.c) | Tells whether a ride platform can start moving now |
| [`ride_platform_move_along_path.c`](../../../src/levels/17_smolg/ride_platform_move_along_path.c) | Moves along the selected path, turns smoothly, and manages its movement sound |
| [`ride_platform_select_entry.c`](../../../src/levels/17_smolg/ride_platform_select_entry.c) | Checks the five entry slots of a ride platform |
| [`snapper_init_state_check_hits.c`](../../../src/levels/17_smolg/snapper_init_state_check_hits.c) | Sets up the snapper's pvars and starting state on its first run |
