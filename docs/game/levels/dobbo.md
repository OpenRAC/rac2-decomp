# Dobbo: Testing Facility (level 9)

A testing facility. The hero needs the terminal at its end, which wants bolts for the information. The missions here also check where the player goes by functions of the menu (see the table).

The code is in [`src/levels/09_dobbo/`](../../../src/levels/09_dobbo) (50 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Missions

| Mission | In the list when | Done when |
|---|---|---|
| Explore the testing facility | from the start | `menu_test_negative_subtitle_pending` says so |
| Repair the power generator | scene 95 has played | progress flag `POWER_GENERATOR_REPAIRED` is set |
| Purchase information from terminal | scene 96 has played | the player has the coordinates of Hrugis Cloud (level 10) |
| Defeat the Thug Leader | progress flag `THUG_LEADER_SEEN` is set (by `giant_clank_pad_update`) | progress flag `THUG_LEADER_DEFEATED` is set |

## Enemies in the Monsterpedia

| Name | Class | Placed |
|---|---|---|
| Megacorp Trooper | 3342, 3343 | 43 |
| Megacorp Sentinel | 3376 | 8 |
| Megacorp Hover Tank | 3260 | 3 |
| Megacorp Security Turret | 3306, 3337 | 4 |
| Blade Ball v2.0 | 3415 | 12 |
| Megacorp Chickenbot v2.0 | 3472 | 18 |

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 658 | [`pulsing_light_update_l09`](../../../src/levels/09_dobbo/pulsing_light_update.c) | Runs a pulsing point light: steps through color and radius keyframes, blending from one to the next, and places the light at its saved spot or attached moby plus an optional offset. | 1 |
| 2381 | [`target_mover_update`](../../../src/levels/09_dobbo/target_mover_update.c) | A moby that glides to a target point once another moby arms it, and stays there afterwards. | 1 |
| 2580 | [`turn_record_update`](../../../src/levels/09_dobbo/mob_list_update_flags.c) | Two-state gate on the record's byte 0x20. | 1 |
| 3060 | [`random_offset_anim_start_l09`](../../../src/levels/09_dobbo/mob_list_update_flags.c) | Two-state step of a scripted record: while the state byte is clear a random duration in 150..200 is drawn and the record is marked active; in the active state the stored duration becomes a signed angle (0.000290888245f is 2*pi/21600) which the resident step body folds into the record's angle. | 27 |
| 3063 | [`random_offset_anim_start_2_l09`](../../../src/levels/09_dobbo/mob_list_update_flags.c) | Same measured body as random_offset_anim_start_l09, at its own place in the level. | 6 |
| 3105 | [`random_turn_update`](../../../src/levels/09_dobbo/mob_list_update_flags.c) | The record's state byte is a small switch, not an if/else chain: the retail compares it against 0 and 1 in turn and falls straight out for anything else. | 30 |
| 3115 | [`region_scan_objects`](../../../src/levels/09_dobbo/track_find_farthest_entry.c) | Scans the nearby objects of this region and reacts to the ones it finds. | 1 |
| 3306 | [`UpdateBeamLinkEmitter`](../../../src/levels/09_dobbo/mob_list_update_flags.c) | **Megacorp Security Turret**. Updates the beam-link emitter; outside the region limits it does nothing. | 4 |
| 3337 | [`UpdateBeamLink`](../../../src/levels/09_dobbo/update_beam_link.c) | **Megacorp Security Turret**. Steps a beam link (class 0xD09) once per frame: spins it, runs its state (ramp up, hold, fade out and destroy once its owner is gone, too far or past the level limits), damages what the beam touches near the player and passes the link's basis to UpdateBeamLinkRecord. | made by code |
| 3346 | [`UpdateBeamLinkSlots`](../../../src/levels/09_dobbo/mob_list_update_flags.c) | Steps the beam-link slot table once per frame. State 0 clears all sixteen slots. | 1 |
| 3376 | [`patrol_drone_update`](../../../src/levels/09_dobbo/patrol_drone_update.c) | **Megacorp Sentinel**. Per-frame update for the patrolling drone (moby class 3376). | 8 |
| 3415 | [`dobbo_path_enemy_update`](../../../src/levels/09_dobbo/dobbo_path_enemy_update.c) | **Blade Ball v2.0**. Per-frame update of the Dobbo path enemy (moby class 3415): it waits, follows its path, walks up to the hero, and blows up when hit. | 12 |
| 3472 | [`dobbo_wandering_update`](../../../src/levels/09_dobbo/dobbo_wandering_update.c) | **Megacorp Chickenbot v2.0**. Per-frame update of the wandering Dobbo creature (moby class 3472): it walks about, turns to the hero, spits and bursts when hit. | 18 |
| 3485 | [`switch_controller_update`](../../../src/levels/09_dobbo/switch_controller_update.c) | Per-frame update of the Dobbo switch controller (moby class 3485): it turns linked lights, doors and lifts on and off as the hero uses it. | 1 |
| 3552 | [`trigger_switch_update`](../../../src/levels/09_dobbo/trigger_switch_update.c) | Decides whether the object is on (state 0: any of its four ids passes coll_point_inside_region against one of two positions; state 1: always) and, when that changed or +0x20 is still clear, records it and passes it to the ids of both of its lists. | 3 |
| 3600 | [`UpdateDobboPaidOfferNpc`](../../../src/levels/09_dobbo/part_spawn_joint_sparkles.c) | Per-frame update of the bolt-trading character (moby class 3600): it talks to the hero, offers a deal for bolts, and takes the payment when he accepts. | 1 |
| 3610 | [`path_guide_update`](../../../src/levels/09_dobbo/path_guide_update.c) | Per-frame update of a guide creature (moby class 3610): it rides along a path once the hero gets on a glider, looks at the hero and watches where he aims. | 1 |
| 3678 | [`talking_npc_update`](../../../src/levels/09_dobbo/talking_npc_update.c) | Per-frame update of the talking character (moby class 3678): it offers dialogue and rewards, then watches the hero with its head and eyes. | 1 |
| 3680 | [`sliding_door_update_l09`](../../../src/levels/09_dobbo/sliding_door_update.c) | Per-frame update of the sliding double door (moby class 3680): it opens, stays open for a while and closes again. | 12 |
| 4327 | [`breakable_object_update_l09`](../../../src/levels/09_dobbo/breakable_object_update.c) | Breakable object: waits to be hit, then bursts into smoke, sparks and pieces and removes itself. | 25 |
| 4760 | [`three_state_effect_update`](../../../src/levels/09_dobbo/three_state_effect_update.c) | Three-state effect object: spawns its first effect, waits for the hit, then fires the closing effects and retires itself. | 109 |
| 4761 | [`part_update_periodic_emitter`](../../../src/levels/09_dobbo/part_spawn_joint_sparkles.c) | Every so often puffs out a burst of particles, using a random timer between bursts. | made by code |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 11 | [`megacorp_vendor_update`](../../../src/levels/shared/gameplay/objects/megacorp_vendor_update.c) | **Megacorp Vendor** \*. Updates the Megacorp Vendor: pulses its glow, and when the hero stands close and presses the button, starts the vendor menu. | 2 |
| 500, 501, 505, 511, 512 | [`CrateUpdate`](../../../src/game/gameplay/crate_update.c) | **Crate** \*. Updates a crate each frame. It handles hits, breaking, detonating, and coming back after a while. | 97 |
| 758, 803 | [`swingshot_node_update`](../../../src/levels/shared/gameplay/objects/swingshot_node_update.c) | **Swingshot Node** \*. Updates a Swingshot node moby: sets it up, aims it at the hero, shoots sparks, and re-arms it when its trigger turns on. | 10 |
| 805 | [`checkpoint_trigger_update`](../../../src/levels/shared/gameplay/level/checkpoint_trigger_update.c) | **Spawn Point** \*. Applies a regional activation trigger and records its checkpoint flags. | 5 |
| 816 | [`UpdateRouteMoby`](../../../src/levels/shared/moby/update_route_moby.c) | **Taxi** \*. Updates the Taxi moby (class 816). It waits at a stop, flies along a path to the next stop when called, and flies back when it is done. | 1 |
| 832 | [`visibomb_missile_watcher_update`](../../../src/levels/shared/weapons/visibomb_missile_watcher_update.c) | Marks the object not drawable, finds the first object of the global list with id 0xAC and counts one more frame in the object's state; checks the sixteen-byte regions of the state against the target's position and releases the count as soon as one holds. | 1 |
| 1134 | [`platinum_bolt_update`](../../../src/levels/shared/gameplay/objects/platinum_bolt_update.c) | **Platinum Bolt** \*. Updates the Platinum Bolt: it floats and spins, throws off sparkles, and is collected when the hero touches it. | 2 |
| 1135 | [`teleporter_update_l01`](../../../src/levels/shared/gameplay/objects/teleporter_update.c) | **Teleporter** \*. Updates the Teleporter: spawns three spinning child objects, waits for the hero to press the button at the pad, then moves the hero to the linked teleporter. | 4 |
| 2130 | [`death_sequence_update`](../../../src/levels/shared/gameplay/objects/death_sequence_update.c) | Per-frame update that plays a death sequence in three steps and then removes the object. | 5 |
| 2163 | [`rotating_piece_update`](../../../src/levels/shared/gameplay/objects/rotating_piece_update.c) | Update for the moby class 2163 rotating piece. | 11 |
| 2198 | [`challenge_controller_update`](../../../src/levels/shared/system/challenge_controller_update.c) | Update for the moby class 2198 challenge controller. | 1 |
| 2309 | [`glider_flight_update`](../../../src/levels/shared/gameplay/objects/glider_flight_update.c) | **Glider** \*. Updates a Glider (moby class 2309): it waits at its pad, lets the hero hop on, launches, then steers and glides with the stick, leaves a smoke trail, and lands or lets go at a target. | 1 |
| 2375 | [`hero_lift_update`](../../../src/levels/shared/hero/hero_lift_update.c) | Updates a moby (class 2375) that patrols a path, grabs the hero when he is in range, lifts him up and lets him go. | 4 |
| 2440 | [`glider_pad_update`](../../../src/levels/shared/gameplay/movement/update_nearest_target.c) | **Glider Pad** \*. Updates a Glider Pad (moby class 2440): draws its glow effect once it has its data. | 1 |
| 2480 | [`lamp_controller_update`](../../../src/levels/shared/math/math_random_curved_scale.c) | State machine of the controller object that owns a group id list. | 9 |
| 2596 | [`table_positioned_update`](../../../src/levels/shared/gameplay/objects/table_positioned_update.c) | when the object is idle, retargets it at its state's table entry: takes the slot's limit and the entry's position, restarts the timer and switches to state 1 | 11 |
| 2616 | [`tracked_state_update`](../../../src/levels/shared/gameplay/objects/hypnomatic_update.c) | State 0: unless the first two words of pvars are both -1, sets byte +0x30 to 0xFF, starts the track at pvars+0x30 and goes to state 1. | 1 |
| 2645 | [`table_positioned_b_update`](../../../src/levels/shared/gameplay/objects/table_positioned_b_update.c) | when the object is idle, retargets it at its state's table entry: takes the entry's position, restarts the timer and switches to state 1 | 4 |
| 2800 | [`camera_trigger_update`](../../../src/levels/shared/gameplay/level/camera_trigger_update.c) | Watches a trigger area: while the player is inside and its conditions hold, it creates an effect and can take over the camera. | 2 |
| 2812 | [`moby_update_empty_4_l00`](../../../src/levels/shared/weapons/thief_weapon_update.c) | Does nothing (an empty handler). | 6 |
| 3171 | [`collectible_pickup_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Updates a collectible pickup: when the player touches it, it is marked as collected and the counters go up. | 4 |
| 3174 | [`rotating_parts_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Updates an object made of several parts that spin, and keeps its parts turning. | 2 |
| 3253 | [`flashing_ring_update`](../../../src/levels/shared/gameplay/objects/megacorp_vendor_logo_update.c) | Updates a ring moby: it lifts out of the ground, flashes between two colors while active, then resets. | 10 |
| 3260 | [`hover_tank_update`](../../../src/levels/shared/vehicles/hover_tank_update.c) | **Megacorp Hover Tank**. Per-frame update of this enemy: handles its state changes, starts its animations and keeps its position in sync. | 3 |
| 3275 | [`cam_mode_noop_b`](../../../src/levels/shared/camera/cam_follow_run_frame.c) | Camera hook that does nothing. | 3 |
| 3305 | [`color_fade_update_l00`](../../../src/levels/shared/moby/moby_pulse_axis_scale.c) | Fades a group of lights or objects between two colors over time, and passes the new color to every object in the group. | 7 |
| 3334 | [`scrolling_texture_update_l09`](../../../src/levels/shared/render/scrolling_texture_update.c) | Update for moby class 3334. Slowly scrolls the texture offsets of its table entry so the surface appears to move. | 1 |
| 3343 | [`trooper_legs_update`](../../../src/levels/shared/enemies/trooper_legs_update.c) | **Megacorp Trooper**. Update for the Megacorp Trooper Legs (moby class 3343). It picks what the trooper does next: walk, aim, shoot or die. | 43 |
| 3401 | [`moving_platform_update`](../../../src/levels/shared/gameplay/objects/moving_platform_update.c) | Moves a platform back and forth between two spots when the hero stands on it, playing a sound while it moves. | 2 |
| 3712 | [`giant_clank_pad_update`](../../../src/levels/shared/hero/giant_clank_pad_update.c) | **Giant Clank Pad** \*. Update for the Giant Clank Pad (moby class 3712). It throws dust puffs while it waits and works as a pad you step on. | 1 |
| 3716 | [`UpdateReturningWaypointMover`](../../../src/levels/shared/gameplay/movement/update_returning_waypoint_mover.c) | Update for moby class 3716, a moving platform. (Moves to the chosen waypoint while ridden and returns afterwards.) | 3 |
| 3836 | [`floor_switch_update_l09`](../../../src/levels/shared/gameplay/movement/parts_turn_to_target_angles.c) | Update for moby class 3836, a glowing floor switch. It pulses in colour and turns off once the hero steps on it. | 1 |
| 4407 | [`light_controller_update`](../../../src/levels/shared/effects/light/light_controller_update.c) | A light controller. | 2 |
| 4548 | [`nanotech_upgrade_update`](../../../src/levels/shared/gameplay/objects/nanotech_upgrade_update.c) | **Nanotech Upgrade** \*. Updates the Nanotech Upgrade pickup (moby class 4548). | 1 |
| 4783, 4788 | [`door_update_vertical`](../../../src/levels/shared/gameplay/objects/door_update_vertical.c) | Updates a door: sets up the drawing data at the start, opens it when triggered, moves it up and down, and registers it for drawing. | 18 |
| 4789 | [`water_sheet_update`](../../../src/levels/shared/effects/water_sheet_update.c) | Per-frame update of the water sheet object: scrolls the water textures with the hero movement, bobs the water height with a wave, and queues the water draw. | 1 |
| 4853 | [`moby_update_via_shared_handler`](../../../src/levels/shared/gameplay/objects/stub_nop_3.c) | Update handler that just calls the shared update. | 1 |

## Other files

| File | What is in it |
|---|---|
| [`aim_update_at_target.c`](../../../src/levels/09_dobbo/aim_update_at_target.c) | Unit of its own for -fno-gcse: with gcse, cprop carries the copy's destination into the ray call's argument and keeps it in a saved register (548 bytes) |
| [`beam_slot_clear_by_index.c`](../../../src/levels/09_dobbo/beam_slot_clear_by_index.c) | Clears one beam link slot by index and stops its two sounds |
| [`child_objects_draw.c`](../../../src/levels/09_dobbo/child_objects_draw.c) | Unit of its own for -fno-gcse: with gcse, PRE keeps the table's high half in a saved register across the clear loop (324 bytes) |
| [`dobbo_check_hero_trigger.c`](../../../src/levels/09_dobbo/dobbo_check_hero_trigger.c) | Checks whether the hero has hit the given trigger, records the result for a slot, and returns 1 if it was hit |
| [`dobbo_destroy_with_debris.c`](../../../src/levels/09_dobbo/dobbo_destroy_with_debris.c) | Blows the object up: plays a sound, throws pieces away from the hero and removes the object |
| [`dobbo_fire_shots_at_hero.c`](../../../src/levels/09_dobbo/dobbo_fire_shots_at_hero.c) | Shoots at the hero when he is close: picks a muzzle, fires a shot, plays a sound and then waits to reload |
| [`dobbo_handle_damage.c`](../../../src/levels/09_dobbo/dobbo_handle_damage.c) | Handles damage to a Dobbo moby: when hit it loses health, flashes and reacts, or dies when health runs out |
| [`dobbo_init_enemy_vars.c`](../../../src/levels/09_dobbo/dobbo_init_enemy_vars.c) | Runs on the object's first update: fills in its record's defaults, resolves the angles from degrees and, when the record names a path node, moves the object to it |
| [`dobbo_set_mode_flags.c`](../../../src/levels/09_dobbo/dobbo_set_mode_flags.c) | Switches parts of an object on or off by setting its flag bits and model: each of the three modes turns something on if positive, off if negative |
| [`dobbo_start_fast_move_anim.c`](../../../src/levels/09_dobbo/dobbo_start_fast_move_anim.c) | Switches the creature to its fast-moving animation and sets its turn speed; Switches the creature to its slow-moving animation and sets its turn speed; Ticks the object's two timers and its age counter, refilling the timers when needed; and 8 more functions |
| [`dobbo_update_height_separation.c`](../../../src/levels/09_dobbo/dobbo_update_height_separation.c) | Keeps the object at a smooth height above the ground and pushes it away from others in its group |
| [`dobbo_wandering_init_vars.c`](../../../src/levels/09_dobbo/dobbo_wandering_init_vars.c) | Runs on the object's first update: copies its position into the record, rolls its size and timings and fills in the record's defaults |
| [`draw_beam_link_strip.c`](../../../src/levels/09_dobbo/draw_beam_link_strip.c) | Draws one glowing beam link between two points, with a bright core and a soft glow, and sometimes throws sparks |
| [`draw_dobbo_paired_glow_quads.c`](../../../src/levels/09_dobbo/draw_dobbo_paired_glow_quads.c) | Draws the flickering glow at both ends of a beam, each with a bright core and a larger soft halo |
| [`gfx_draw_spinning_layered_quads.c`](../../../src/levels/09_dobbo/gfx_draw_spinning_layered_quads.c) | Draws sixteen pairs of camera-facing quads offset along the object's spin direction, each pair larger and more transparent than the last, then advances the spin angle; Draws the camera-facing glow quad at the beam's tip, tinted red while the emitter is damaged (the RAC1 counterpart is draw_blarg_heavy_interceptor_camera_facing_glow) |
| [`gfx_draw_state_nine_pulsing_quad.c`](../../../src/levels/09_dobbo/gfx_draw_state_nine_pulsing_quad.c) | Draws the pulsing quad that marks the object while the level is src state 9: its corners are rotated about Z, moved to the object and queued with a sine-modulated alpha |
| [`glow_place_state_nine_corners.c`](../../../src/levels/09_dobbo/glow_place_state_nine_corners.c) | While the level is in state 9, places four glow corners around the object, spun about Z and nudged by the camera |
| [`hero_decide_state_transition.c`](../../../src/levels/09_dobbo/hero_decide_state_transition.c) | Decides which state the hero should switch to next, by checking the controls and the world around him |
| [`hero_find_nearest_aim_target.c`](../../../src/levels/09_dobbo/hero_find_nearest_aim_target.c) | Target selection: the nearest visible candidate in front of the player within the aim cone |
| [`hero_read_button_command.c`](../../../src/levels/09_dobbo/hero_read_button_command.c) | Reads the latest button command and starts the matching player action (attack, jump or glide) |
| [`hero_set_move_state.c`](../../../src/levels/09_dobbo/hero_set_move_state.c) | Switches the player into a new action, such as jumping or gliding, and starts the matching animation |
| [`hero_update_blend_channels.c`](../../../src/levels/09_dobbo/hero_update_blend_channels.c) | Slowly moves the player's three blend values toward targets that depend on the current action |
| [`hero_update_lock_on_tether.c`](../../../src/levels/09_dobbo/hero_update_lock_on_tether.c) | Updates the rope-like tether that hangs from the player and reaches out to the locked-on targets |
| [`hero_update_state_machine.c`](../../../src/levels/09_dobbo/hero_update_state_machine.c) | Runs every frame for the player and handles whatever the current action is (walking, jumping, swinging, gliding and so on) |
| [`light_ring_draw.c`](../../../src/levels/09_dobbo/light_ring_draw.c) | Draws the object's ring of lights facing the camera, once on each side |
| [`moby_rebuild_frame_if_visible.c`](../../../src/levels/09_dobbo/moby_rebuild_frame_if_visible.c) | If the object is on screen, rebuilds its camera-facing frame and asks for it to be drawn |
| [`moby_rescale_vector.c`](../../../src/levels/09_dobbo/moby_rescale_vector.c) | Rescales the object's vector: the sub-object's pair of points is differenced into a 16-byte frame local, that difference is scaled by the level's step coefficient, and the scaled vector is written back through both points; Advances the object's pulse timer by half a step (wrapping it to zero at 1.0) and adds its integer part (FloatToInt, so one step every other frame) to every live phase in the g_color_pulse_phases table; Flags the peers of the object: sets the byte at +0x440 of the private state of every entity of the object's group whose own word at +0x310 equals the object's; and 1 more functions |
| [`part_spawn_bone_sparks.c`](../../../src/levels/09_dobbo/part_spawn_bone_sparks.c) | Makes sparks come off four of the object while it is in state 7 |
| [`path_measure_start_followers.c`](../../../src/levels/09_dobbo/path_measure_start_followers.c) | Stores each segment's length in two paths and sums each total, without the closing segment |
| [`patrol_drone_init.c`](../../../src/levels/09_dobbo/patrol_drone_init.c) | Sets up the moby's starting values, then either prepares it as a parent object or starts it at the first point of its path |
| [`release_record_slot.c`](../../../src/levels/09_dobbo/release_record_slot.c) | Frees the beam link slot that holds this id and stops its two sounds. Returns 1 if a slot was freed, else 0 |
| [`target_marker_draw.c`](../../../src/levels/09_dobbo/target_marker_draw.c) | Draws a glowing flat marker on the ground at the object's target spot, plus a flash when it was just hit |
| [`update_beam_link_strips.c`](../../../src/levels/09_dobbo/update_beam_link_strips.c) | Updates one beam link slot: moves its two end points, draws its glow effect and fades it in and out |
