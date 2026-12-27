# Damosel: Allgon City (level 18)

A city overrun by protopets, and a mothership over it. The hero collects parts for the Hypnotist and rides on train rails. The moon is a level of its own, [Damosel Orbit](damosel_orbit.md).

The code is in [`src/levels/18_damosel/`](../../../src/levels/18_damosel) (47 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Missions

| Mission | In the list when | Done when |
|---|---|---|
| Save the overrun planet | from the start | scene 144 has played |
| Bring Hypnomatic parts to Hypnotist | scene 144 has played | the hero has the Hypnomatic |
| Ride the train rails | from the start | progress flag `TRAIN_RAILS_RIDDEN` is set (by `ship_part_pickup_update`) |
| Explore the moon | from the start | the hero has the Mapper |
| Defeat the mothership | progress flag `MOTHERSHIP_SEEN` is set (by `giant_clank_pad_update`) | progress flag `MOTHERSHIP_DEFEATED` is set |

## Enemies in the Monsterpedia

| Name | Class | Placed |
|---|---|---|
| Protopet | 2921 | 229 |
| Extermibot | 3850 | 38 |
| Receiver Bot v1.0 | 3776 | 14 |
| Receiver Bot v3.0 | 3809 | 2 |

## Extermibot (3850)

`extermibot_update_states`. It fights the player and the protopets: with no player near it goes to the nearest protopet.

| State | What it does |
| --- | --- |
| 3 | jumps to its place |
| 4, 5 | stands; now and then another idle animation |
| 6 | picks a target: the player (8), or the nearest protopet (7) |
| 7 | protopet: walk to it (9), hit it when it is near (11), else shoot (10) |
| 8 | player: the same three choices |
| 9 | goes to the target. It runs from 7 metres on and walks from 4 metres |
| 10 | shoots |
| 11 | hits |

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 1481 | [`lava_gun_update_l18`](../../../src/levels/18_damosel/lava_gun_update.c) | **Lava Gun**. Updates the Lava Gun (moby class 1481): while the fire button is held it sprays lava, hurting targets in front and playing a sound, and updates the stream effects. | made by code |
| 3124 | [`two_step_hero_trigger_update`](../../../src/levels/18_damosel/part_create_orbiting_effect.c) | Watches the hero in two steps, first for one action and then for another, and then triggers an event with a sound. | 1 |
| 3420, 3483, 4556, 4559 | [`train_update_l18`](../../../src/levels/18_damosel/train_update.c) | **Train with Rail** \*. Updates the train: it rides its rail path or follows another object, speeds up and slows down, falls when released, and plays its sounds and effects. | 60 |
| 3806 | [`leader_update`](../../../src/levels/18_damosel/leader_update.c) | Updates the leader boss: it takes damage, follows its paths, drops pieces in stages, and explodes when its health runs out. | 7 |
| 3828 | [`robot_update_l18`](../../../src/levels/18_damosel/part_create_orbiting_effect.c) | Per-frame update of a small flying robot enemy: sets it up on the first frame, then runs its movement, attack and hit checks. | 11 |
| 3841 | [`UpdateDamoselGroupTriggerController`](../../../src/levels/18_damosel/update_damosel_group_trigger_controller.c) | Runs the level's main sequence: it tracks four groups of enemies, steps through its stages as triggers fire, and opens and closes the linked doors and gates. | 1 |
| 3846 | [`UpdateGroupLauncher`](../../../src/levels/18_damosel/update_group_launcher.c) | Updates the launcher: it bounces up and down, throws out pieces on a trigger, and finally wobbles until it settles. | 4 |
| 3850 | [`extermibot_update_subsystems`](../../../src/levels/18_damosel/enemy_update_body_parts.c) | **Extermibot**. Runs the boss each frame: sets it up in state 0, does nothing in state 1, and otherwise runs its four sub-updates. | 38 |
| 3924 | [`two_child_fade_update`](../../../src/levels/18_damosel/two_child_fade_update.c) | Updates a controller (moby class 3924) for two linked child objects: it fades its effect in while either child is active and fades it out again when one stops, with a sound while it changes. | 1 |
| 3929 | [`effect_ring_update`](../../../src/levels/18_damosel/effect_ring_update.c) | Updates a ring of linked effects (moby class 3929) by calling the shared effect code for the current state. It does nothing while the hero is in a special mode. | 22 |
| 3950 | [`message_trigger_update_l18`](../../../src/levels/18_damosel/message_trigger_update.c) | A trigger that waits for the player to step into its area, then plays a short scene or message, gives an item if one is set, and removes itself. | 1 |
| 3998 | [`fireball_update`](../../../src/levels/18_damosel/fireball_update.c) | Updates a bouncing fireball (moby class 3998): it flies and bounces off walls leaving sparks, then slows and fades, and finally explodes and hurts nearby targets. | made by code |
| 4333 | [`triggered_mover_update_l18`](../../../src/levels/18_damosel/fireball_spawn.c) | Updates a mover (moby class 4333): it waits for a trigger or a hit, then glides smoothly to its target spot and turn, and flags a linked object when done. | 1 |
| 4344 | [`spinning_target_update`](../../../src/levels/18_damosel/part_effect_callback.c) | A spinning target: it turns slowly, flashes and loses health when hit, and plays a sound while it is being hit. | 1 |
| 4433 | [`sliding_platform_update_l18`](../../../src/levels/18_damosel/sliding_platform_update.c) | Slides the object out and back by a fixed step each frame, moving a linked object with it, and sprays particles while it moves out. | 17 |
| 4440 | [`UpdateBouncingChildLauncher`](../../../src/levels/18_damosel/update_bouncing_child_launcher.c) | Updates a launcher (moby class 4440) that hops up and down and shoots out child objects when the player triggers it. It breaks when its health runs out. | 8 |
| 4484 | [`breakable_object_update_l18`](../../../src/levels/18_damosel/breakable_object_update.c) | Updates a breakable object (moby class 4484): it sets up its glow, waits to be hit, then releases a burst and an explosion and disappears. | 35 |
| 4486 | [`breakable_debris_update_l18`](../../../src/levels/18_damosel/breakable_debris_update.c) | Updates a breakable object (moby class 4486): when it is hit, it spawns a handful of debris pieces and disappears. | 17 |
| 4526, 4527, 4531, 4532 | [`sliding_door_update_l18`](../../../src/levels/18_damosel/sliding_door_update.c) | Slides the object along a straight line in one of two directions, switching direction when a trigger fires or the hero's presence changes. | 8 |
| 4682 | [`ship_part_pickup_update`](../../../src/levels/18_damosel/ship_part_pickup_update.c) | Updates the ship part pickup (moby class 4682): it spins and sparkles, is collected when the hero gets close, then shows a message and removes itself. | 1 |
| 4754 | [`UpdatePartsPurchaseNpc`](../../../src/levels/18_damosel/update_parts_purchase_npc.c) | Updates the ship parts shop character (moby class 4754): it checks which parts the player has, talks about the price, takes the bolts when the player buys, and turns its head toward the player. | 1 |
| 4773 | [`breakable_pickup_update`](../../../src/levels/18_damosel/breakable_pickup_update.c) | Breakable pickup: when its effect slot is hit, breaks into pieces and explodes, remembering the pickup in the game flags. | 8 |
| 4774 | [`breakable_item_update`](../../../src/levels/18_damosel/breakable_item_update.c) | A breakable object: it waits to be hit, then releases a burst of items and an explosion and disappears. | 5 |
| 4799 | [`destructible_object_update`](../../../src/levels/18_damosel/part_effect_callback.c) | A destructible object that takes damage from most hits, flashes, and explodes when its health runs out. Hits from a Protopet or a fireball are ignored. | 1 |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 11 | [`megacorp_vendor_update`](../../../src/levels/shared/gameplay/objects/megacorp_vendor_update.c) | **Megacorp Vendor** \*. Updates the Megacorp Vendor: pulses its glow, and when the hero stands close and presses the button, starts the vendor menu. | 2 |
| 500, 511, 512 | [`CrateUpdate`](../../../src/game/gameplay/crate_update.c) | **Crate** \*. Updates a crate each frame. It handles hits, breaking, detonating, and coming back after a while. | 97 |
| 737 | [`UpdateCameraPoseTrigger`](../../../src/levels/shared/camera/update_camera_pose_trigger.c) | Updates a camera trigger object: when the hero enters its zone it switches to a set camera for a while, then gives control back. | 3 |
| 803 | [`swingshot_node_update`](../../../src/levels/shared/gameplay/objects/swingshot_node_update.c) | **Swingshot Node** \*. Updates a Swingshot node moby: sets it up, aims it at the hero, shoots sparks, and re-arms it when its trigger turns on. | 2 |
| 805 | [`checkpoint_trigger_update`](../../../src/levels/shared/gameplay/level/checkpoint_trigger_update.c) | **Spawn Point** \*. Applies a regional activation trigger and records its checkpoint flags. | 7 |
| 816 | [`UpdateRouteMoby`](../../../src/levels/shared/moby/update_route_moby.c) | **Taxi** \*. Updates the Taxi moby (class 816). It waits at a stop, flies along a path to the next stop when called, and flies back when it is done. | 3 |
| 832 | [`visibomb_missile_watcher_update`](../../../src/levels/shared/weapons/visibomb_missile_watcher_update.c) | Marks the object not drawable, finds the first object of the global list with id 0xAC and counts one more frame in the object's state; checks the sixteen-byte regions of the state against the target's position and releases the count as soon as one holds. | 1 |
| 1134 | [`platinum_bolt_update`](../../../src/levels/shared/gameplay/objects/platinum_bolt_update.c) | **Platinum Bolt** \*. Updates the Platinum Bolt: it floats and spins, throws off sparkles, and is collected when the hero touches it. | 2 |
| 2366 | [`UpdateOceanWaterSheet`](../../../src/levels/shared/effects/update_ocean_water_sheet.c) | Per-frame update of a water sheet moby: sets up its layer offsets on the first call, tells the hero state whether the sheet's water applies to him, scrolls the two texture layers with camera motion and time, bobs the surface on a 360-frame sine and registers the draw callback. | 1 |
| 2487, 4752 | [`lamp_controller_update`](../../../src/levels/shared/math/math_random_curved_scale.c) | **Scenery Ship** \*. State machine of the controller object that owns a group id list. | 30 |
| 2730 | [`moving_platform_update`](../../../src/levels/shared/gameplay/objects/moving_platform_update.c) | **Elevator** \*. Moves a platform back and forth between two spots when the hero stands on it, playing a sound while it moves. | 1 |
| 2921 | [`protopet_update`](../../../src/levels/shared/gameplay/objects/protopet_update.c) | **Protopet**. Per-frame update for the Protopet: sets it up on the first frame, then runs its checks and behavior. | 229 |
| 3168 | [`teleporter_update_l02`](../../../src/levels/shared/gameplay/objects/teleporter_update_2.c) | **Teleporter** \*. Run the control's activation, orbit and captured-object transition states. | 2 |
| 3174 | [`rotating_parts_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Updates an object made of several parts that spin, and keeps its parts turning. | 1 |
| 3546 | [`switch_update_l06`](../../../src/levels/shared/gameplay/objects/switch_update.c) | Updates a switch moby (class 3546): works out if it is on, and when that changes it tells the linked objects. | 1 |
| 3712 | [`giant_clank_pad_update`](../../../src/levels/shared/hero/giant_clank_pad_update.c) | **Giant Clank Pad** \*. Update for the Giant Clank Pad (moby class 3712). It throws dust puffs while it waits and works as a pad you step on. | 1 |
| 3776, 3809 | [`receiver_bot_update`](../../../src/levels/shared/enemies/receiver_bot_update.c) | **Receiver Bot v1.0**. Runs every frame for the Receiver Bot style enemy. | 16 |
| 3792 | [`rotating_trigger_update`](../../../src/levels/shared/gameplay/level/rotating_trigger_update.c) | Per-frame update for moby class 3792 (a rotating trigger): it turns, glows, and switches on its linked objects when touched. | 1 |
| 4626 | [`banner_update`](../../../src/levels/shared/gameplay/objects/banner_update.c) | Starts the banner object: on its first frame seeds the phase and copies its position, then every frame while it is live turns the frame counter into a phase over 60 frames, eases the rise and the two path samples from it, and queues the three updaters; finally hands the state's two coordinates to the shared mover. | 12 |
| 4650, 4652, 4653 | [`breakable_debris_update_2_l18`](../../../src/levels/shared/gameplay/objects/breakable_debris_update_2.c) | Waits until it is hit, then bursts into a spray of debris, plays a sound and removes itself. | 204 |
| 4853 | [`moby_update_via_shared_handler`](../../../src/levels/shared/gameplay/objects/stub_nop_3.c) | Update handler that just calls the shared update. | 1 |

## Other files

| File | What is in it |
|---|---|
| [`draw_paired_branching_ribbon_effects.c`](../../../src/levels/18_damosel/extermibot_draw_beams.c) | Draws the crackling lightning on both sides of the Extermibot beam, with extra branches when the beam is strong, plus glows at both ends |
| [`enemy_update_movement.c`](../../../src/levels/18_damosel/enemy_update_movement.c) | Moves an enemy each frame: walks it along its path or toward its target, and drops it into state 3 when it takes a hit |
| [`extermibot_aim_torso.c`](../../../src/levels/18_damosel/extermibot_aim_torso.c) | Turns the Extermibot's body and torso part toward its target, depending on which animation it is playing |
| [`extermibot_init_parts.c`](../../../src/levels/18_damosel/extermibot_init_parts.c) | Sets up an Extermibot when it is created: it fills in the robot's health and speeds, then spawns its torso and arm parts and attaches them |
| [`extermibot_update_hits.c`](../../../src/levels/18_damosel/extermibot_update_hits.c) | Handles hits on an Extermibot: its damage reactions, its death, the extra part it spawns, and keeping its attached parts sized and placed |
| [`extermibot_update_parts.c`](../../../src/levels/18_damosel/extermibot_update_parts.c) | Updates the Extermibot every frame: counts time, keeps the torso and beam parts attached to the body, draws its electric beam, and puffs smoke when the torso is gone |
| [`extermibot_update_states.c`](../../../src/levels/18_damosel/extermibot_update_states.c) | Runs the Extermibot's main behaviour: it idles, picks a target, walks toward it, attacks and finally blows up |
| [`gadget_update_lock_on_tether.c`](../../../src/levels/18_damosel/gadget_update_lock_on_tether.c) | Updates the lock-on tether each frame: picks up to two targets in front of the player, swings a chain of points between the player and them, and spawns the glow and spark effects |
| [`hero_get_screen_id.c`](../../../src/levels/18_damosel/hero_get_screen_id.c) | Looks up which id to use for the current screen from the hero state |
| [`hero_handle_hit_object_contact.c`](../../../src/levels/18_damosel/hero_handle_hit_object_contact.c) | Handles the hero touching a hit object: checks if the touch counts, then pushes the hero and picks the reaction animation |
| [`hero_reset_mode_flags.c`](../../../src/levels/18_damosel/hero_reset_mode_flags.c) | Re-initialises the 16-byte block at 0x1490 and then, from the saved mode in it, raises the matching flags |
| [`hero_set_move_state.c`](../../../src/levels/18_damosel/hero_set_move_state.c) | Changes the hero's move state: records the previous one, sets the new state's movement parameters and, if animate is set, starts its animation |
| [`hero_update_speed_targets.c`](../../../src/levels/18_damosel/hero_update_speed_targets.c) | Sets the hero's movement speed targets for the current state and eases the current speeds toward them |
| [`hero_update_state_decider.c`](../../../src/levels/18_damosel/hero_update_state_decider.c) | Every frame, decides what the hero does next on Damosel: it checks the buttons and the hero's surroundings, and switches the hero to a new action (jump, swing, crouch, hurt, and so on) |
| [`hero_update_state_machine.c`](../../../src/levels/18_damosel/hero_update_state_machine.c) | Runs the hero's per-frame state machine, switching on the current state and updating movement, animation and effects; Clears a global flag and returns zero |
| [`leader_steer.c`](../../../src/levels/18_damosel/leader_steer.c) | Turns and tilts the leader toward its target spot, moves it there, places its attached pieces, and sprays exhaust particles |
| [`part_build_jittered_curve.c`](../../../src/levels/18_damosel/part_build_jittered_curve.c) | Builds a lightning-like curve of points along a smooth path, with small random wobble on the middle points |
| [`part_spawn_exhaust.c`](../../../src/levels/18_damosel/part_spawn_exhaust.c) | Sprays two kinds of exhaust particles from a spot on the object; the faster it moves, the more it makes |
| [`part_spawn_ring_of_sparks.c`](../../../src/levels/18_damosel/part_spawn_ring_of_sparks.c) | Spawns a ring of small sparks around a point, each flying outward at its own random speed |
| [`part_spawn_spark_first_bone.c`](../../../src/levels/18_damosel/part_spawn_spark_first_bone.c) | Spawns a spark effect at the first bone point of the object, using the first set of effect values; Spawns a spark effect at the first bone point of the object, using the second set of effect values; Spawns a spark effect at the chosen point of the second bone, using a third set of effect values; and 3 more functions |
| [`part_spawn_trail_particles.c`](../../../src/levels/18_damosel/part_spawn_trail_particles.c) | Spawns a random number of particles (one more than a draw bounded by g_trail_particle_count_max) around the object's position (+0x10): each from the position jittered by g_trail_position_jitter and a direction from the vector at +0xC0, scaled by minus a random value between g_trail_speed_min_l18 and g_trail_speed_max_l18 divided by 60, with two more draws |
| [`robot_update_behavior.c`](../../../src/levels/18_damosel/robot_update_behavior.c) | Per-frame behaviour of the robot enemy by state: idle, hovering, picking a target, flying toward it and crashing into it, and falling apart when hit |
| [`update_damosel_hero_ground_collision.c`](../../../src/levels/18_damosel/update_damosel_hero_ground_collision.c) | Probes the ground under the hero each frame and records floor height, slope and surface type |
| [`update_damosel_timed_explosions.c`](../../../src/levels/18_damosel/update_damosel_timed_explosions.c) | Per-frame update of the Damosel scene: tweaks a few kinds of objects, then in the final sequence sets off timed explosions with optional camera shake |
