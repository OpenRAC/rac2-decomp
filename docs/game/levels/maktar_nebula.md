# Maktar Nebula: Maktar Resort (level 2)

A space resort with an arena, and the station of the jamming array next to it. The arena has its own menu, rounds and rules, and most of the files here belong to it. The [arena of Joba](joba.md) works the same way with its own copy of the code.

The code is in [`src/levels/02_maktar_nebula/`](../../../src/levels/02_maktar_nebula) (114 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Missions

| Mission | In the list when | Done when |
|---|---|---|
| Find a way to the Thugs-4-Less Jamming Array | from the start | progress flag `JAMMING_ARRAY_FOUND` is set (by `portal_update`) |
| Destroy the signal transponders | progress flag `JAMMING_ARRAY_FOUND` is set (by `portal_update`) | the player has the coordinates of Barlow (level 4) |
| Win the Arena Battle | from the start | scene 44 has played |
| Repair the energy bridges | progress flag `ENERGY_BRIDGES_SEEN` is set | progress flag `ENERGY_BRIDGES_REPAIRED` is set |

## Enemies in the Monsterpedia

| Name | Class | Placed |
|---|---|---|
| MSR I - Chainsaw Model | 2850 | 14 |
| MSR II - Flamethrower Model | 3131 | 20 |
| Blade Ball | 3134 | 20 |
| Thugs-4-Less Brute | 2501 | 25 |
| Megacorp Chickenbot | 2638 | 86 |
| Megacorp Gladiator | 2506 | 12 |
| Chainblade | 2552 | 1 |
| B2 Brawler | 2628 | 1 |

## Chainblade (2552)

`chainblade_update`. `behavior` is the phase: 1 on the ground, 2 in the air, 3 in the cage that it hangs from, 4 back to 2 or
1 after a hit.

| State | What it does | Goes on when |
|---|---|---|
| 1, 2 | the start: walks to the middle of the arena | it is 18 metres from the middle |
| 6 | walks to the hero | he is nearer than 9 metres and in front: 7 |
| 7 | swings its blade, twice or once | the animation is over |
| 8, 9 | a hit; a dead one falls, and gives its item in the story fight | |
| 11 | flies around the arena, left or right by chance | it throws when the hero is 5 to 40 metres away |
| 12 to 14 | throws the chain straight, and pulls it back | the chain is back |
| 15 to 17 | the same with a wide swing | the chain is back |
| 19, 20 | takes off, lands | |

It takes off or lands when `chainblade_should_take_off` and `chainblade_should_land` say so.

## B2 Brawler (2628 legs, 2635 head)

`brawler_legs_update` leads; the upper body copies it with animations of its own.

| State | What it does | Goes on when |
|---|---|---|
| 2 | drops into the arena | it has landed: 5 |
| 3 | jumps out to its place, because its health went under the next step | it is there: 4 |
| 4 | waits there for its helpers to be beaten | they are: 2 |
| 5 | walks to the hero; steps back under 10 metres, comes near over 20 | its timer is over: 6 |
| 6 | shoots from its body for a while | the timer is over, or its health is under the next step |
| 7 | the same after 180 ticks of getting ready | |
| 8, 9, 10 | takes a hit, shows sparks, dies | |

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 2492 | [`UpdatePathFollowerAI`](../../../src/levels/02_maktar_nebula/update_path_follower_ai.c) | Per-frame update of the path-following enemy (moby class 2492). | 1 |
| 2501 | [`ranged_enemy_update_l02`](../../../src/levels/02_maktar_nebula/ranged_enemy_update.c) | **Thugs-4-Less Brute**. Per-frame update of the ranged enemy (moby class 2501). | 25 |
| 2504 | [`UpdateCountdownExplosive`](../../../src/levels/02_maktar_nebula/update_countdown_explosive.c) | Drives the timed platform through activation, falling, detonation and respawn. | 3 |
| 2506 | [`armed_enemy_update_combat`](../../../src/levels/02_maktar_nebula/armed_enemy_update_combat.c) | **Megacorp Gladiator**. Runs the armed enemy's target selection and combat animation state machines. | 12 |
| 2552 | [`chainblade_update`](../../../src/levels/02_maktar_nebula/chainblade_update.c) | **Chainblade**. Per-frame update handler of the Chainblade moby (class 2552). | 1 |
| 2581 | [`sliding_platform_update_l02`](../../../src/levels/02_maktar_nebula/sliding_platform_update.c) | Per-frame update for moby class 2581. Updates a lift-like moby that slides along its direction while its animation plays, and keeps a child moby stuck to its joint. | 6 |
| 2628 | [`brawler_legs_update`](../../../src/levels/02_maktar_nebula/brawler_legs_update.c) | **B2 Brawler**. Per-frame update of the B2 Brawler Legs moby (class 2628): the walking legs of the boss. | 1 |
| 2635 | [`brawler_head_react_hero_near`](../../../src/levels/02_maktar_nebula/brawler_switch_off_actor.c) | **B2 Brawler Head** \*. Makes the actor react when the hero comes within 64 units of it. | 1 |
| 2647 | [`trigger_update_l02`](../../../src/levels/02_maktar_nebula/widget_submit_effects.c) | Per-frame update for moby class 2647. It sets itself up once, then keeps checking the hero for a special trigger. | 1 |
| 2716 | [`UpdateSlotMachine`](../../../src/levels/02_maktar_nebula/update_slot_machine.c) | **Slot Machine**. Updates the slot-machine actor. | 13 |
| 2724 | [`effect_spawner_update_l02`](../../../src/levels/02_maktar_nebula/widget_submit_effects.c) | Per-frame update for moby class 2724. One step of an actor, by its state byte (+0x20). State 0 marks the actor (+0x30), moves it to state 1 and lowers the counter g_hovering_object_count when its private word is set. | 12 |
| 2726 | [`tether_update`](../../../src/levels/02_maktar_nebula/tether_update.c) | Updates a tether actor's capture, release, turning and attached effect. | 2 |
| 2731, 2732 | [`tether_anchor_update`](../../../src/levels/02_maktar_nebula/tether_anchor_update.c) | Pulses the part's color, then springs it in and out along its axis until it settles. | 6 |
| 2735 | [`actor_prepare_first_frame`](../../../src/levels/02_maktar_nebula/brawler_switch_off_actor.c) | Re-arms the actor's sub-object and clears the low bits of its flags. | 32 |
| 2736 | [`swing_platform_update`](../../../src/levels/02_maktar_nebula/swing_platform_update.c) | Updates the platform's activation, swing, travel and scrolling surface. | 64 |
| 2783 | [`platform_rider_update`](../../../src/levels/02_maktar_nebula/platform_rider_update.c) | Attaches the actor to a moving surface, then makes it bob up and down on it and passes its movement on. | 6 |
| 2803 | [`path_follower_update_l02`](../../../src/levels/02_maktar_nebula/path_follower_update.c) | The actor's state machine (byte at +0x20): 0 prepares it, 1 waits for the target to come within range on its own frame of eight, 2 follows the pad until the state asks to restart. | 4 |
| 2850 | [`combat_actor_update`](../../../src/levels/02_maktar_nebula/combat_actor_update.c) | **MSR I - Chainsaw Model**. Update the combat actor's animation, steering and attack-state transitions. | 14 |
| 2853 | [`camera_point_actor_update`](../../../src/levels/02_maktar_nebula/camera_point_actor_update.c) | Updates this actor: sets up a fixed point and its camera on the first frame, then runs its per-frame checks. | 1 |
| 2905 | [`UpdateArenaController`](../../../src/levels/02_maktar_nebula/update_arena_controller.c) | Per-frame update of the Maktar arena controller (moby class 2905). It runs the challenge menu, starts each wave of enemies, and ends the challenge. | 1 |
| 2934 | [`sway_path_update`](../../../src/levels/02_maktar_nebula/sway_path_update.c) | Moves a swaying object along a preset path, drops a spawned item at the end, then lets the object fall apart and disappear. Update handler of moby class 2934. | 2 |
| 3099 | [`breakable_update_l02`](../../../src/levels/02_maktar_nebula/flamethrower_robot_update_common.c) | A breakable object. A player attack destroys it, and the game remembers how many times it has been broken. | 2 |
| 3108 | [`hint_trigger_update`](../../../src/levels/02_maktar_nebula/hint_trigger_update.c) | Watches how the player is doing and shows a help hint or message when the player seems stuck and has not seen it recently. Update handler of moby class 3108. | 1 |
| 3131 | [`flamethrower_robot_update_l02`](../../../src/levels/02_maktar_nebula/flamethrower_robot_update.c) | **MSR II - Flamethrower Model**. Update handler of the Megacorp Security Robot - Flamethrower (moby class 3131). | 20 |
| 3134 | [`blade_ball_update`](../../../src/levels/02_maktar_nebula/blade_ball_update.c) | **Blade Ball**. Update handler of the PX6 BladeBall (moby class 3134). | 20 |
| 3153 | [`message_sequence_update`](../../../src/levels/02_maktar_nebula/flamethrower_robot_update_common.c) | Waits for the player to reach a certain point, then plays a short series of messages once. | 1 |
| 3201 | [`energy_gate_update`](../../../src/levels/02_maktar_nebula/energy_gate_update.c) | Update handler of moby class 3201: it removes itself and its four partners once they are all gone. | 1 |
| 3202 | [`beam_emitter_update`](../../../src/levels/02_maktar_nebula/flamethrower_robot_update_common.c) | A floating object that bobs up and down and draws a wavy beam to another object. It stops when something of a certain kind touches it. | 4 |
| 3215 | [`lift_update_l02`](../../../src/levels/02_maktar_nebula/lift_update.c) | A lift that carries the player between two stops: it waits for the player to step on, rides to the other stop and lets the player off. Update handler of moby class 3215. | 2 |
| 3341 | [`breakable_piece_update`](../../../src/levels/02_maktar_nebula/breakable_piece_update.c) | A breakable object (moby class 3341). It waits to be hit, then flies apart into pieces with a puff of sparks, and goes away. | 26 |
| 3731 | [`spark_pod_update`](../../../src/levels/02_maktar_nebula/flamethrower_robot_update_common.c) | A small object that waits to be hit. When it is hit it bursts with a flash and sparks, and then goes away. | 55 |
| 3734 | [`wandering_creature_update_l02`](../../../src/levels/02_maktar_nebula/wandering_creature_update.c) | Picks a moby's animation and state (1, 2 or 3) from the score at +0x6C of the arena controller its pvars name, probably how excited a spectator is. | 60 |
| 3861 | [`stage_controller_update`](../../../src/levels/02_maktar_nebula/flamethrower_robot_update_common.c) | Controller that switches a moving object and a nearby effect on or off depending on the current stage of the level. | 1 |
| 3950 | [`item_trigger_update_l02`](../../../src/levels/02_maktar_nebula/item_trigger_update.c) | A trigger zone that fires when the player touches it. It checks the player is ready, shows its message or gives its item once, opens a linked object if it has one, then removes itself. | 2 |
| 4409 | [`debris_burst_update`](../../../src/levels/02_maktar_nebula/debris_burst_update.c) | Runs a short timed effect: it starts with a big burst, then a smaller one, then keeps throwing out debris at random times. | made by code |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 11 | [`megacorp_vendor_update`](../../../src/levels/shared/gameplay/objects/megacorp_vendor_update.c) | **Megacorp Vendor** \*. Updates the Megacorp Vendor: pulses its glow, and when the hero stands close and presses the button, starts the vendor menu. | 2 |
| 500, 501, 505, 511 | [`CrateUpdate`](../../../src/game/gameplay/crate_update.c) | **Crate** \*. Updates a crate each frame. It handles hits, breaking, detonating, and coming back after a while. | 280 |
| 805 | [`checkpoint_trigger_update`](../../../src/levels/shared/gameplay/level/checkpoint_trigger_update.c) | **Spawn Point** \*. Applies a regional activation trigger and records its checkpoint flags. | 6 |
| 832 | [`visibomb_missile_watcher_update`](../../../src/levels/shared/weapons/visibomb_missile_watcher_update.c) | Marks the object not drawable, finds the first object of the global list with id 0xAC and counts one more frame in the object's state; checks the sixteen-byte regions of the state against the target's position and releases the count as soon as one holds. | 1 |
| 1134 | [`platinum_bolt_update`](../../../src/levels/shared/gameplay/objects/platinum_bolt_update.c) | **Platinum Bolt** \*. Updates the Platinum Bolt: it floats and spins, throws off sparkles, and is collected when the hero touches it. | 1 |
| 2163 | [`rotating_piece_update`](../../../src/levels/shared/gameplay/objects/rotating_piece_update.c) | Update for the moby class 2163 rotating piece. | 16 |
| 2198 | [`challenge_controller_update`](../../../src/levels/shared/system/challenge_controller_update.c) | Update for the moby class 2198 challenge controller. | 2 |
| 2480, 4733, 4747, 4928 | [`lamp_controller_update`](../../../src/levels/shared/math/math_random_curved_scale.c) | State machine of the controller object that owns a group id list. | 30 |
| 2503 | [`target_follower_update_l00`](../../../src/levels/shared/moby/target_follower_update.c) | Per-frame update of the moby class 2503 object: it waits for its group, spawns a helper moby, then follows the target and blows up when hit. | 20 |
| 2563 | [`snd_emitter_update`](../../../src/levels/shared/moby/moby_flip_element_turn_directions.c) | The level's own sound-emitter update: the kind byte at +0x20 of the object picks the work, the shared emitter table at g_sound_state holds the listeners. | 12 |
| 2596 | [`table_positioned_update`](../../../src/levels/shared/gameplay/objects/table_positioned_update.c) | when the object is idle, retargets it at its state's table entry: takes the slot's limit and the entry's position, restarts the timer and switches to state 1 | 16 |
| 2638 | [`chickenbot_state_machine_update`](../../../src/levels/shared/gameplay/objects/chickenbot_state_machine_update.c) | **Megacorp Chickenbot**. Per-frame update of a creature with a state machine. | 86 |
| 2645 | [`table_positioned_b_update`](../../../src/levels/shared/gameplay/objects/table_positioned_b_update.c) | when the object is idle, retargets it at its state's table entry: takes the entry's position, restarts the timer and switches to state 1 | 4 |
| 2657 | [`progress_pickup_update`](../../../src/levels/shared/gameplay/objects/progress_pickup_update.c) | Runs a collectible that glows, reacts when the player reaches it, shows a message and saves its progress when it is done. | 2 |
| 2812 | [`blast_hook_empty`](../../../src/levels/shared/particles/spawn/part_spawn_spark_burst_3.c) | Does nothing. | 22 |
| 2953 | [`beam_hazard_update`](../../../src/levels/shared/effects/beam_hazard_update.c) | Runs a timed hazard that waits, warns, then fires a harmful beam at the player when close, with sound and sparks. | 6 |
| 3062 | [`portal_update`](../../../src/levels/shared/moby/moby_place_by_state.c) | Update for a portal moby. On the first frame it sets up its look and level link; later it sends the hero to the linked level when they step into it. | 1 |
| 3168 | [`teleporter_update_l02`](../../../src/levels/shared/gameplay/objects/teleporter_update_2.c) | **Teleporter** \*. Run the control's activation, orbit and captured-object transition states. | 1 |
| 3171 | [`collectible_pickup_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Updates a collectible pickup: when the player touches it, it is marked as collected and the counters go up. | 6 |
| 3276 | [`capture_lift_update`](../../../src/levels/shared/moby/moby_is_state_two.c) | Advance the captured child's rising and settling states. | 12 |
| 3305 | [`color_fade_update_l00`](../../../src/levels/shared/moby/moby_pulse_axis_scale.c) | Fades a group of lights or objects between two colors over time, and passes the new color to every object in the group. | 10 |
| 3551 | [`trigger_linked_records_update`](../../../src/levels/shared/weapons/thief_weapon_update.c) | Turns a group of linked records on and off depending on whether one of two triggers is active. | 1 |
| 3626 | [`path_platform_update`](../../../src/levels/shared/gameplay/movement/path_platform_update.c) | Moves a path-following moby along its route and carries anything riding on it. | 1 |
| 3740 | [`spinning_parts_group_update`](../../../src/levels/shared/moby/groups/spinning_parts_group_update.c) | Sets up a linked group of parts once, then turns them a little every frame and advances a shared 0 to 1 timer. | 1 |
| 4697 | [`hovering_object_update`](../../../src/levels/shared/moby/hovering_object_update.c) | Advance the hovering object's idle, launch and impact states. | 21 |
| 4815 | [`enemy_count_trigger_update`](../../../src/levels/shared/enemies/enemy_count_trigger_update.c) | Update for the moby class 4815 trigger. It counts certain enemies in the level, then fires a one-time event when the count drops low enough. | 1 |
| 4853 | [`moby_update_via_shared_handler`](../../../src/levels/shared/gameplay/objects/stub_nop_3.c) | Update handler that just calls the shared update. | 1 |

## Other files

| File | What is in it |
|---|---|
| [`actor_advance_cycle_timer.c`](../../../src/levels/02_maktar_nebula/actor_advance_cycle_timer.c) | Advances a repeating 0 to 1 timer in the actor data each frame; Checks whether the hero is above or below a set height and turns the actor area flags on or off; Sets up the camera for a short scene; and 8 more functions |
| [`actor_pick_approach_point.c`](../../../src/levels/02_maktar_nebula/actor_pick_approach_point.c) | Picks a random spot near the target for the actor to walk to, about 8 units away |
| [`actor_record_position_history.c`](../../../src/levels/02_maktar_nebula/actor_record_position_history.c) | Advance the four-slot history and capture the attached object position |
| [`actor_reset_pose_register_child.c`](../../../src/levels/02_maktar_nebula/actor_reset_pose_register_child.c) | Resets the actor pose, restores its child and registers both together |
| [`aim_at_group_entity_in_cone.c`](../../../src/levels/02_maktar_nebula/aim_at_group_entity_in_cone.c) | Looks for a group member in front of the enemy and turns the enemy toward it. Returns 1 if one was found |
| [`arena_check_hero_at_console.c`](../../../src/levels/02_maktar_nebula/arena_check_hero_at_console.c) | Checks whether the hero has reached the arena's control spot and, if so, opens the challenge menu |
| [`arena_draw_info_panel.c`](../../../src/levels/02_maktar_nebula/arena_draw_info_panel.c) | A coordinate scaled for the display and rounded to a whole pixel; Draws the info panel for the selected challenge: a title, a box and a line with the best result so far |
| [`arena_draw_menu_help_prompts.c`](../../../src/levels/02_maktar_nebula/arena_draw_menu_help_prompts.c) | label_y: dead-test HUD helper allowed by owner ruling (7 November 2026; precedent src/levels/15_gorn/gorn_hud_draw_sprites.c); `one` as active per the hud_draw_overlay ruling; Draws the button help lines at the bottom of the challenge menu |
| [`arena_draw_menu_panel.c`](../../../src/levels/02_maktar_nebula/arena_draw_menu_panel.c) | Dead-test HUD coordinate helper (owner ruling 8 November 2026, as in hud_draw_object_markers.c); Scales an integer layout coordinate by the HUD scale, adds the rounding half and returns it as an int; Draws the challenge selection menu for the challenge at +0x118 of the arena's pvars: its name, a score line, the value stored for it in the game flags, button hints and, when a later challenge is available, one more hint |
| [`arena_is_wave_complete.c`](../../../src/levels/02_maktar_nebula/arena_is_wave_complete.c) | Checks whether the current wave is finished so the next one can begin |
| [`arena_start_enemy_tally.c`](../../../src/levels/02_maktar_nebula/arena_start_enemy_tally.c) | Starts a fresh enemy tally for the arena: counts the enemies in the group and remembers their health total |
| [`arena_update_challenge_menu.c`](../../../src/levels/02_maktar_nebula/arena_update_challenge_menu.c) | Handles the challenge menu: moving up and down the list, picking a challenge, and cancelling |
| [`arena_update_enemy_tally.c`](../../../src/levels/02_maktar_nebula/arena_update_enemy_tally.c) | Keeps score of the arena's enemies and how much they and the hero have lost recently |
| [`armed_enemy_is_holding_in_attack.c`](../../../src/levels/02_maktar_nebula/armed_enemy_is_holding_in_attack.c) | Tells whether the enemy is holding its extra object and is in one of its attack states; Walks the enemy along its path toward a point and turns it to face the way it is going; Sends the enemy back to its idle pose, with or without its held object; and 13 more functions |
| [`armed_enemy_update.c`](../../../src/levels/02_maktar_nebula/armed_enemy_update.c) | Sets up the armed enemy on its first frame, then each frame checks for hits, plays the death animation when its health runs out and runs its partner logic |
| [`blade_ball_update_common.c`](../../../src/levels/02_maktar_nebula/blade_ball_update_common.c) | Common work for the PX6 BladeBall each frame: sets it up on the first frame, keeps its sound going and hurts it when the player hits it |
| [`boss_draw_joint_four_glow.c`](../../../src/levels/02_maktar_nebula/boss_draw_joint_four_glow.c) | Draws a glow at joint 4, moved by a fixed offset in the joint's own direction |
| [`boss_draw_joint_four_glow_facing_cam.c`](../../../src/levels/02_maktar_nebula/boss_draw_joint_four_glow_facing_cam.c) | Draws a glow at joint 4 of the boss, brighter when it faces the camera |
| [`boss_draw_joint_glow.c`](../../../src/levels/02_maktar_nebula/boss_draw_joint_glow.c) | Draws a glow at a joint of the boss, moved by a fixed offset in the joint's own direction |
| [`boss_draw_joint_glow_facing_cam.c`](../../../src/levels/02_maktar_nebula/boss_draw_joint_glow_facing_cam.c) | Draws a glow at a joint of the boss, brighter when it faces the camera |
| [`boss_spawn_joint_sparks.c`](../../../src/levels/02_maktar_nebula/boss_spawn_joint_sparks.c) | Spawns a spray of sparks at joint 4 of the boss's part, pushed away from the hero |
| [`chainblade_draw_joint_flare.c`](../../../src/levels/02_maktar_nebula/chainblade_draw_joint_flare.c) | Draws one glow flare at a joint, fading it out when the joint faces away from the camera |
| [`chainblade_draw_joint_flares.c`](../../../src/levels/02_maktar_nebula/chainblade_draw_joint_flares.c) | Draws the glow flares at one joint, two offset spots, and fades them out when the joint faces away from the camera |
| [`chainblade_handle_hits.c`](../../../src/levels/02_maktar_nebula/chainblade_handle_hits.c) | Sets up the Chainblade's starting values on its first frame, then handles the hits it takes and the hurt animations |
| [`chainblade_move_to_throw_position.c`](../../../src/levels/02_maktar_nebula/chainblade_move_to_throw_position.c) | Moves the Chainblade into throwing position above the hero |
| [`chainblade_pick_idle_anim.c`](../../../src/levels/02_maktar_nebula/chainblade_pick_idle_anim.c) | Picks a random idle animation for the current phase, avoiding the one already playing, and records the state |
| [`chainblade_pick_wander_goal.c`](../../../src/levels/02_maktar_nebula/chainblade_pick_wander_goal.c) | Moves the Chainblade's wander goal to a random spot near the target, and back to the arena centre if it strays too far |
| [`chainblade_record_trail_sample.c`](../../../src/levels/02_maktar_nebula/chainblade_record_trail_sample.c) | Records the blade's end and base positions each frame into a trail history of up to 50 samples, smoothing towards the new positions |
| [`chainblade_reset_to_start.c`](../../../src/levels/02_maktar_nebula/chainblade_reset_to_start.c) | Puts the Chainblade back at its start spot facing the hero and resets its timers and phase |
| [`chainblade_reset_trail.c`](../../../src/levels/02_maktar_nebula/chainblade_reset_trail.c) | Resets the blade trail counter and clears the two stored trail positions; Decides if the boss should land: only near the arena centre, after a long enough wait, with rising odds; Spawns the particle bursts of one joint (chainblade_update_effects_timers calls it for joints 2 and 3, the second mirrored): the joint's position and matrix give the origin and the emission axis, the length of the state's vector at +0x1B0 sets a 0..1 strength, and two offset points (the first pulled horizontally towards g_camera_eye_l02) emit g_chainblade_burst_particle_count particles and a strength-scaled number of particle pairs |
| [`chainblade_spawn_effect_trail.c`](../../../src/levels/02_maktar_nebula/chainblade_spawn_effect_trail.c) | Lays a line of effect nodes from a start point to an end point, one every step, and returns the first node |
| [`chainblade_start_swing_hit.c`](../../../src/levels/02_maktar_nebula/chainblade_start_swing_hit.c) | Starts a blade swing hit along a joint towards the hero, stronger the closer the hero is |
| [`chainblade_step_follow_point.c`](../../../src/levels/02_maktar_nebula/chainblade_step_follow_point.c) | Moves the Chainblade's follow point towards its goal point, snapping to it when close and curving the path otherwise |
| [`chainblade_update_chain_throw.c`](../../../src/levels/02_maktar_nebula/chainblade_update_chain_throw.c) | Plays the chain throw: five links fly out along the joint and back, and a hit effect fires at the impact point |
| [`chainblade_update_effects_timers.c`](../../../src/levels/02_maktar_nebula/chainblade_update_effects_timers.c) | Per-frame upkeep for the Chainblade: jet puffs while flying, glow drawing, timers, and a timer reset when it is the target; Puts the Chainblade back to its idle pose: frees its chain links, plays the idle animation and clears the hit flags; Remembers which helper unit the Chainblade is working with; and 19 more functions |
| [`cutscene_draw_intro_overlays.c`](../../../src/levels/02_maktar_nebula/cutscene_draw_intro_overlays.c) | During the intro cutscene, shows the timed picture overlays and fades them into each other |
| [`draw_maktar_challenge_hud.c`](../../../src/levels/02_maktar_nebula/draw_maktar_challenge_hud.c) | Returns a label's vertical position, value * scale + half rounded down to an int; the handle and mode checks do not change the result; label_y4: label_y with the mode test before the rounding and dead stores to value; Scales a layout coordinate by the HUD scale, adds the rounding half and returns it as an int; the mode check does not change the result; and 1 more functions |
| [`draw_mirrored_ribbons.c`](../../../src/levels/02_maktar_nebula/draw_mirrored_ribbons.c) | Draws the two strips, mirrors their points across the actor's local Y axis, and draws them again |
| [`draw_radial_quad_effect.c`](../../../src/levels/02_maktar_nebula/draw_radial_quad_effect.c) | Draws the spinning rays of light shown after a challenge is won |
| [`draw_rotating_object_group_effects.c`](../../../src/levels/02_maktar_nebula/draw_rotating_object_group_effects.c) | Draws the actor's object group as rotating quads, then a mirrored quad and three effects per visible object |
| [`draw_scrolling_tile_bands.c`](../../../src/levels/02_maktar_nebula/draw_scrolling_tile_bands.c) | Draws the three scrolling bands of pictures on the face of the slot machine |
| [`draw_wavy_beam_to_target.c`](../../../src/levels/02_maktar_nebula/draw_wavy_beam_to_target.c) | Draws a wavy glowing beam from the object to a target object and throws off sparks along it |
| [`enemy_release_effect_record.c`](../../../src/levels/02_maktar_nebula/enemy_release_effect_record.c) | Rebuilds the actor's shared effect record after the sub-object has gone |
| [`energy_gate_draw_effect.c`](../../../src/levels/02_maktar_nebula/energy_gate_draw_effect.c) | Render seven related quads with scrolling UVs and two expanding wave pairs |
| [`gfx_draw_curved_path_segments.c`](../../../src/levels/02_maktar_nebula/gfx_draw_curved_path_segments.c) | Draws a curved path as a chain of short segments, using the saved point and tangent tables |
| [`gfx_draw_energy_sheet.c`](../../../src/levels/02_maktar_nebula/gfx_draw_energy_sheet.c) | Draws a glowing energy sheet made of thin slices, with its colors blending between two tints |
| [`gfx_draw_screen_wipe.c`](../../../src/levels/02_maktar_nebula/gfx_draw_screen_wipe.c) | Draws a screen-wipe transition that fades the screen and slides a band down it |
| [`sheepinator_find_aim_target.c`](../../../src/levels/02_maktar_nebula/sheepinator_find_aim_target.c) | Target selection: the nearest visible candidate in front of the player within the aim cone |
| [`level_update_background.c`](../../../src/levels/02_maktar_nebula/level_update_background.c) | Runs the level's background update each frame: the sky when the game state is 2, the normal backdrop otherwise; Flags the actor's target when its record is on screen, and refreshes it afterwards; Answers 1 when the object's group holds an armed 0x9CA entity (class byte 6, state word +0x2F6 == 1) that is not being freed (state byte 0xFE or 0xFD); and 1 more functions |
| [`lift_apply_wobble.c`](../../../src/levels/02_maktar_nebula/lift_apply_wobble.c) | Restore the base pose, then advance its three independent oscillations |
| [`lock_on_tether_update.c`](../../../src/levels/02_maktar_nebula/lock_on_tether_update.c) | Updates the lock-on tether: picks up to two targets, swings the twenty-point rope toward them, bends it around obstacles and adds the glow spots and sparks |
| [`menu_build_level_rows.c`](../../../src/levels/02_maktar_nebula/menu_build_level_rows.c) | Fills the level menu rows in order and selects the row of the current level |
| [`moby_turn_toward_nearby_enemy.c`](../../../src/levels/02_maktar_nebula/moby_turn_toward_nearby_enemy.c) | Looks for a nearby enemy in front of the moby, and turns toward it, offset by a small angle |
| [`part_spawn_chain_link.c`](../../../src/levels/02_maktar_nebula/part_spawn_chain_link.c) | Creates one link of the glowing chain, joins it to the previous link and returns it |
| [`part_spawn_green_glitter.c`](../../../src/levels/02_maktar_nebula/part_spawn_green_glitter.c) | Throws bursts of green glitter particles out from a part of the actor, drifting outward and upward |
| [`part_spawn_rising.c`](../../../src/levels/02_maktar_nebula/part_spawn_rising.c) | Spawns arg1 particles at the point arg0 raised by g_rising_particle_height_offset and pushed along the vector from g_camera_eye_l02, each with a random upward speed (a sixtieth of the range g_rising_particle_speed_min .. g_rising_particle_speed_max) and the particle kind that math_random_int_below picks for 2 |
| [`part_spawn_slot_machine_debris.c`](../../../src/levels/02_maktar_nebula/part_spawn_slot_machine_debris.c) | Spawns five particles at the actor (the ids 0xCA5 to 0xCA9, each with a random velocity in a 0.0167-scaled box rotated by the matrix at +0xC0), then, while g_slot_machine_debris_budget stays above 0, up to five more (-5 each) through moby_spawn_bolt_pickup around a point near the actor |
| [`part_throw_spark_fan.c`](../../../src/levels/02_maktar_nebula/part_throw_spark_fan.c) | Throws a fan of thirty sparks out in front of the object, each with its own speed, size and colour |
| [`path_draw_nearest_record_quad.c`](../../../src/levels/02_maktar_nebula/path_draw_nearest_record_quad.c) | Draws a glowing quad on the nearest path record while two timed windows are active, using a fixed target point for each window |
| [`path_enemy_pick_patrol_point.c`](../../../src/levels/02_maktar_nebula/path_enemy_pick_patrol_point.c) | Picks a new spot for the enemy to walk to, near the middle of its path, and avoids spots where it would run into something |
| [`path_enemy_refresh_timer.c`](../../../src/levels/02_maktar_nebula/path_enemy_refresh_timer.c) | When a timer on the enemy runs out, picks a new timer value and sends a notice |
| [`path_enemy_start_fall.c`](../../../src/levels/02_maktar_nebula/path_enemy_start_fall.c) | Makes the enemy start falling, pushed with the given speed |
| [`path_init_bounds.c`](../../../src/levels/02_maktar_nebula/path_init_bounds.c) | Works out the middle and size of a path of points, plus two timing counts, when the actor is set up |
| [`place_point_with_polar_jitter.c`](../../../src/levels/02_maktar_nebula/place_point_with_polar_jitter.c) | Places the output point at a given distance from a source point, with a small random change in direction, distance and height |
| [`platform_respawn_timed.c`](../../../src/levels/02_maktar_nebula/platform_respawn_timed.c) | Puts the timed platform back in its starting place, ready to be used again |
| [`platform_start_fall.c`](../../../src/levels/02_maktar_nebula/platform_start_fall.c) | Makes the platform piece start falling, pushed with the given speed |
| [`projectile_spawn.c`](../../../src/levels/02_maktar_nebula/projectile_spawn.c) | Creates a new moving object (moby class 3336) at the given position, aimed along the given direction, and starts it |
| [`reinitialize_actor_and_child.c`](../../../src/levels/02_maktar_nebula/reinitialize_actor_and_child.c) | Reinitializes an actor and its child, attaching the three active effect slots |
| [`robot_pick_random_walk_target.c`](../../../src/levels/02_maktar_nebula/robot_pick_random_walk_target.c) | Picks a random spot near the target, a few steps away from the object, and stores it as the place the robot should walk to |
| [`robot_turn_toward_target.c`](../../../src/levels/02_maktar_nebula/robot_turn_toward_target.c) | Looks for a nearby target in front of the robot and turns it toward that target |
| [`set_camera5_mode.c`](../../../src/levels/02_maktar_nebula/set_camera5_mode.c) | The levels' short form of the camera mode change SetCamera5Pose (src/game/animation/set_camera5_pose.c): mode 3 restarts the transition from g_hero_position, modes 2 and 3 set its duration |
| [`sky_update_effects.c`](../../../src/levels/02_maktar_nebula/sky_update_effects.c) | Updates and draws the background sky effects |
| [`sway_apply_wobble.c`](../../../src/levels/02_maktar_nebula/sway_apply_wobble.c) | Makes the object wobble and sway a little each frame, and keeps its looping sound playing |
| [`sway_update_piece_mask.c`](../../../src/levels/02_maktar_nebula/sway_update_piece_mask.c) | Checks each entity in the object's list and records, as bits in a mask, which ones passed the check; Makes a group of pieces sway back and forth by a small random angle each time a timer runs out; Maps the values 0, 1, 3, 5, 6, 7, 8, 10, 11 and 13 to 0..9 (in no regular order) and any other value to -1; and 25 more functions |
| [`swing_platform_init_group.c`](../../../src/levels/02_maktar_nebula/swing_platform_init_group.c) | Sets up the group of swing platforms that share the actor's group number, giving each a start position and state |
| [`swing_platform_is_leading.c`](../../../src/levels/02_maktar_nebula/swing_platform_is_leading.c) | Checks that no other waiting platform of the group sits farther along its swing than this one |
| [`tether_animate_strands.c`](../../../src/levels/02_maktar_nebula/tether_animate_strands.c) | Relaxes and animates a pair of twenty-point tether strands, then emits sparks |
| [`gfx_draw_ribbon_with_halo.c`](../../../src/levels/02_maktar_nebula/gfx_draw_ribbon_with_halo.c) | Draws the narrow ribbon and its camera-facing halo along the point chain |
| [`tether_pull_entity.c`](../../../src/levels/02_maktar_nebula/tether_pull_entity.c) | Steers the entity named by the state's first word toward the actor's position (lifted by g_tether_pull_height): when it is the entity the player holds, the offset is first eased through ApproachValue; the entity's position then gets a spring term (distance times 1/3600 times g_tether_spring_stiffness) and a damping term (the speed over g_tether_pull_damping) added to the velocity at state+0x10, and the velocity added to the position |
| [`tether_reset_strands.c`](../../../src/levels/02_maktar_nebula/tether_reset_strands.c) | Sets up the tether strand points the first time it runs, laying them out in a straight line and clearing their motion |
| [`tether_swing_entity.c`](../../../src/levels/02_maktar_nebula/tether_swing_entity.c) | Steers the point at +0x10 of the actor's private data |
| [`twin_muzzle_turret_update.c`](../../../src/levels/02_maktar_nebula/twin_muzzle_turret_update.c) | Update the attached object's colour, aim joints and muzzle emissions |
| [`update_chain_particle.c`](../../../src/levels/02_maktar_nebula/update_chain_particle.c) | Integrates a linked particle chain with collision response and projected facing |
| [`walker_boss_update_damage.c`](../../../src/levels/02_maktar_nebula/walker_boss_update_damage.c) | Sets up a Maktar walker boss on its first frame, then handles damage taken, its health, and hit reactions every frame |
| [`walker_boss_update_movement_shake.c`](../../../src/levels/02_maktar_nebula/walker_boss_update_movement_shake.c) | Makes the walker move and shake the camera with its footsteps and impacts, based on its current walking mode |
