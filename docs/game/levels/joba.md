# Joba: Megacorp Games (level 11)

The Megacorp Games: an arena with challenges and the second hoverbike race. It is the level with the most files, because the arena, its menus and its enemies have their own copy of the code of [Maktar](maktar_nebula.md).

The code is in [`src/levels/11_joba/`](../../../src/levels/11_joba) (137 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Missions

| Mission | In the list when | Done when |
|---|---|---|
| Enter the Megacorp Games | from the start | the hero has the Gravity Boots |
| Purchase Levitator | map marker 59 is found | the hero has the Levitator |
| Win the Infiltrator | the hero has the Gravity Boots | scene 111 has played |
| Win the Megacorp Hoverbike Race | from the start | the hero has the Charge Boots |

## Enemies in the Monsterpedia

| Name | Class | Placed |
|---|---|---|
| Blade Ball v2.0 | 3575 | 24 |
| Joba Tribesmen | 3317, 3318 | 43 |
| Jobian Saur-Beast | 3335, 3577 | 18 |
| MSR I - Chainsaw v3.0 | 3535 | 20 |
| MSR II - Flamethrower v3.0 | 3572 | 16 |
| Nidbot | 3383 | 24 |
| Elite Megacorp Gladiators | 3480 | 16 |
| Megapede | 3402 | 1 |
| Arachnoid | 2874 | 1 |

## Megapede (3402)

`UpdateRotorGroupState`. A chain of mobys that follow the first one. States 3, 4 and 5 are three ways to follow a path, and at its
end `chain_creature_pick_move_state` picks the next one. In state 6 it dies: every 10 ticks the next pieces explode.

## Nidbot (3383)

`flying_l11_enemy_update`. State 4 flies into the arena and 5 joins the fight. In 7 it looks at the hero, in 8 it hits with
its two arms, and in 9 it attacks when he is nearer than 3 metres and in front of it.

## The robots of the arena (3480, 3535, 3572)

The gladiators and both MSRs count alike.

| State | What the body does | Goes on when |
|---|---|---|
| 3 | waits, then walks into the arena | it is inside: 4 |
| 4 | patrols | it sees the hero: 5, 6 or 7 |
| 5 | notices him | the animation is over: 7 |
| 6 | MSR: turns around; gladiator: walks after him | |
| 7 | runs after him | MSR: he is nearer than 2.8 metres and in front: 8 |
| 8 | MSR: hits; frames 19 to 25 hurt | the animation is over: 7, or 9 when it hurt him |
| 9 | MSR: is glad | the animation is over: 7 |
| 10 | MSR: reacts to a hit | 7, or 11 when it dies |
| 11 | MSR: is thrown up and spins until it lands | |

The gladiator uses 8 to 11 to step around the hero: 8 and 9 step to a side when he moves out of its middle, 10 comes nearer and 11
steps back when he is nearer than 4 metres. In 12 it is glad, 13 and 14 are its two attacks, 15 and 16 react to a hit, and in 18 it
is thrown up.

## Blade Ball (3575)

| State | What the body does | Goes on when |
|---|---|---|
| 3 | waits, then flies into the arena | it is inside: 7 |
| 4 | backs off | 26 frames: 8 |
| 7 | flies along its path | the hero is near: 8 |
| 8 | flies to a place next to him at his height | it is there: 10 |
| 10 | waits 15 frames | 9 |
| 9 | opens its blades | the animation is over: 11 |
| 11 | rolls over him with the blades | it hurt him: 12; he is 4 metres away and 121 frames are over: 4 |
| 12 | is glad | the animation is over: 8 |
| 13 | falls after a hit | it lies: 8, or 14 when it is dead |
| 14 | is thrown up and spins until it lands | |

## Jobian Saur-Beast (3335)

| Behaviour | What it wants |
|---|---|
| 0 | is calm |
| 1 | looks for the hero for `call_delay` more frames |
| 2 | attacks |
| 3 | was hit |
| 4 | looks after a hero who rides away |
| 12 | was hit on its start path |

In state 1 or 11 it stands and looks around, in 2 and 3 it waits for `linked_moby`, in 5 to 7 it follows `start_path`. 14 decides
what to do about its target. In 15 it goes after him: it jumps at him from less than 20 metres (18) and bites from less than 2.7
metres (21). 17 follows `enter_path`, 19 and 20 guard a place.

## Arachnoid (2874)

The big enemy of the arena. It moves in a circle around the middle of the arena, either low (behaviour 1) or high (behaviour 2).

| State | What the body does | Goes on when |
|---|---|---|
| 1 | is not in the fight | |
| 2, 3 | was hit | the animation is over: back to what it did |
| 4 | walks around the middle, to the side where the hero is | he is at about its height: 5; he is in range: 6, 7 or 8 |
| 5 | goes to the other height, through the middle, and turns upside down | it is there: 4 |
| 6, 8 | attacks (8 also when it has few hits left) | the attack is over: back to 4 |
| 7 | sends fighters into the arena, one after another | the arena is full or the time is over: back to 4 |
| 9 | dead: it falls to the middle and explodes | |

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 428 | [`debris_update_falling_piece`](../../../src/levels/11_joba/debris_update_falling_piece.c) | Updates a falling, swinging piece of debris: it slows down, drops and spins. | made by code |
| 2591 | [`path_l11_follower_update`](../../../src/levels/11_joba/path_follower_update.c) | Moves the object along a stored path, waits at each end, then goes back the other way. | 1 |
| 2679 | [`hoverbike_bomb_update`](../../../src/levels/11_joba/hoverbike_bomb_update.c) | **Hoverbike Race Bomb** \*. Updates the Hoverbike Race Bomb (moby class 2679). It flies along its path, lands on a hit, and blows up when something touches it or after a short time. | made by code |
| 2874 | [`arachnoid_update`](../../../src/levels/11_joba/arachnoid_update.c) | **Arachnoid**. Per-frame update for the Joba enemy. On the first frame it sets itself up; after that it runs damage, its state machine, its movement and its effects. | 1 |
| 2923 | [`pulsing_platform_trigger_update`](../../../src/levels/11_joba/pulsing_platform_trigger_update.c) | Once the linked object is in state 2 and the shared step counter is in phase, moves the object through one cycle along its vector from its start position, keeping its sound playing; when its trigger value is set, flags the objects of the two listed groups (0xCF5, 0xCF6, 0xD07) and sets its own state to 4. | 13 |
| 2925 | [`UpdateMobyGroupTrigger`](../../../src/levels/11_joba/update_moby_group_trigger.c) | Updates a group controller: when the hero is near, it wakes up its tribesmen and saur-beasts, plays its sound, and fades out when hit. | 7 |
| 2927 | [`bobbing_l11_platform_update`](../../../src/levels/11_joba/bobbing_platform_update.c) | Makes the object bob out and back along its direction in a smooth wave, restarting its sound each cycle. | 5 |
| 2929, 2930, 2931, 2932, 3192 | [`joba_sliding_door_update`](../../../src/levels/11_joba/joba_sliding_door_update.c) | Slides the object one way while its trigger object is active, then back the other way when it stops, playing a sound while it moves. | 16 |
| 2940 | [`UpdateJobaDialogueActor`](../../../src/levels/11_joba/update_joba_dialogue_actor.c) | **Deser Rider (Joba)** \*. Updates the Joba Deser Rider who talks with the player. It waits until the player is near, plays two dialogue scenes, then leaves. While talking it turns its head to follow the player. | 1 |
| 3104 | [`TurretUpdate`](../../../src/levels/11_joba/turret_update.c) | **Turret** \*. Updates a turret the hero can climb into. While mounted it follows the hero's stick to turn and tilt the gun, fires shots with a beam, and lets the hero climb out again. | 4 |
| 3117 | [`UpdateJobaSubtitleTriggers`](../../../src/levels/11_joba/update_joba_subtitle_triggers.c) | Queues Joba subtitles when inventory and cuboid gates permit, with retry timers. | 1 |
| 3194 | [`UpdateJobaPathFollower`](../../../src/levels/11_joba/update_joba_path_follower.c) | Moves the entity along its path, managing its effect and sound during state changes. | 1 |
| 3195 | [`pulsing_platform_linked_update`](../../../src/levels/11_joba/pulsing_platform_linked_update.c) | Waits for its trigger object to become active, then bobs the object out and back in a smooth wave with a sound, and repeats. | 9 |
| 3196 | [`swinging_linked_moby_update`](../../../src/levels/11_joba/arachnoid_update.c) | Swings a part of the object between a few angles and keeps a linked object attached in front of it. | 2 |
| 3199 | [`sliding_l11_gate_update`](../../../src/levels/11_joba/sliding_gate_update.c) | Runs a sliding gate with a child part attached to it: it plays open and close animations, moves a little, and keeps the child part in place on it. | 8 |
| 3317 | [`tribesman_l11_update`](../../../src/levels/11_joba/tribesman_update.c) | **Joba Tribesmen**. Updates a Joba Tribesman. It follows its paths, turns to face the hero, picks fight or idle animations, reacts to its linked mount and group, and removes itself when its health object says it is done. | 34 |
| 3318 | [`tribe_fighter_update`](../../../src/levels/11_joba/tribe_fighter_update.c) | **Joba Tribesmen**. Updates one of the Joba tribe fighters (a sibling of the Tribesman). It picks animations from its mode, chases and faces the hero, throws spark shots, rides or follows a linked partner, and removes itself when it is done. | 9 |
| 3335 | [`saur_beast_update`](../../../src/levels/11_joba/saur_beast_update.c) | **Jobian Saur-Beast**. Updates the Jobian Saur-Beast each frame: picks its next action from its current state, walks toward or attacks the player, and puffs smoke and effects. | 10 |
| 3355 | [`thrown_l11_projectile_update`](../../../src/levels/11_joba/thrown_projectile_update.c) | Moves a thrown projectile each frame, spawns its trail, and bursts into pieces when it hits something or runs out of time. | made by code |
| 3378 | [`sliding_part_update`](../../../src/levels/11_joba/spawn_state_vector_moby.c) | Slides a part out and back along its own direction when the parent object changes state, with a sound while it moves. | 2 |
| 3383 | [`flying_l11_enemy_update`](../../../src/levels/11_joba/flying_enemy_update.c) | **Nidbot**. Runs the flying enemy: it hovers, chases and attacks the hero, and plays the matching animations in each state. | 24 |
| 3402 | [`UpdateRotorGroupState`](../../../src/levels/11_joba/update_rotor_group_state.c) | **Megapede**. Runs the chain creature through its states: following its path, firing at the hero, and bursting apart when it dies. | 1 |
| 3403 | [`UpdateTumbleAndFireStates`](../../../src/levels/11_joba/update_tumble_and_fire_states.c) | Updates the airborne tumble, approach, firing and reaction states. | 10 |
| 3466 | [`arena_controller_update`](../../../src/levels/11_joba/arena_controller_update.c) | Runs the arena challenge from start to finish: waiting for the player, spawning each wave of fighters, the boss fights, and the win or fail screens. | 1 |
| 3480 | [`security_robot_update`](../../../src/levels/11_joba/security_robot_update.c) | **Elite Megacorp Gladiators**. Per-frame update of the Joba security robot (moby class 3480): it patrols, walks to the hero, attacks, gets knocked out and gets thrown away when destroyed. | 16 |
| 3535 | [`smasher_robot_update`](../../../src/levels/11_joba/smasher_robot_update.c) | **MSR I - Chainsaw v3.0**. Per-frame update of the Joba smasher robot (moby class 3535): it patrols, chases the hero, smashes with its arms and flies off when destroyed. | 20 |
| 3572 | [`flamethrower_l11_robot_update`](../../../src/levels/11_joba/flamethrower_robot_update.c) | **MSR II - Flamethrower v3.0**. Update the Joba sentry's patrol, alert, attack and launch states. | 16 |
| 3575 | [`drone_update`](../../../src/levels/11_joba/drone_update.c) | **Blade Ball v2.0**. Per-frame update of the Joba drone (moby class 3575): it patrols its path, chases, grabs and releases the player, and falls when hit. | 24 |
| 3577 | [`UpdateJobaCombatActor`](../../../src/levels/11_joba/update_joba_combat_actor.c) | **Jobian Saur-Beast**. Per-frame update of the Joba fighter (moby class 3577): it walks toward its goal or the player, charges, and swings at close range. | 8 |
| 3581 | [`joba_ring_effect_update`](../../../src/levels/11_joba/drone_update_timer.c) | Keeps the ring's points inside the configured radial and angular limits. | 23 |
| 3616 | [`joba_shot_update`](../../../src/levels/11_joba/joba_shot_update.c) | Per-frame update of a flying shot (moby class 3616): it bounces off walls, fades its colour, explodes with damage when done, and drops out if it falls below the floor. | 11 |
| 3629 | [`beam_shot_update`](../../../src/levels/11_joba/beam_shot_update.c) | Per-frame update of a beam shot (moby class 3629): it flies on, hits things, and explodes into sparks. | made by code |
| 3657 | [`UpdateJobaPulseController`](../../../src/levels/11_joba/update_joba_pulse_controller.c) | Fades the object in and out by pulsing its colour value up and down, and counts its frames. It asks for a refresh whenever the level counter changes. | 1 |
| 3707 | [`thrown_l11_projectile_update_2`](../../../src/levels/11_joba/thrown_projectile_update_2.c) | Updates a thrown projectile moby: it flies forward leaving a particle trail, then explodes on hitting something, running out of range, or when the level changes. Moby class 3707. | made by code |
| 3718 | [`companion_carrier_update`](../../../src/levels/11_joba/companion_carrier_update.c) | Updates a floating enemy (moby class 3718) that carries a companion moby: it spawns the companion, bobs up and down, fires three shots at a time, and drops sparks. | 3 |
| 3733 | [`UpdateJobaPurchaseController`](../../../src/levels/11_joba/update_joba_purchase_controller.c) | **Shady Salesman** \*. Updates the Shady Salesman (moby class 3733): he waits for the hero, offers an item for bolts, takes payment, and turns his head to watch the hero. | 1 |
| 3950 | [`item_l11_trigger_update`](../../../src/levels/11_joba/item_trigger_update.c) | Updates a trigger moby: it waits for the hero to step in, checks the needed items, plays the message, gives the reward item and then removes itself. | 3 |
| 4330, 4492 | [`spark_orb_update`](../../../src/levels/11_joba/spark_orb_update.c) | Updates an orb with sparks circling it (moby classes 4330 and 4492): when it is hit it bursts, spawns a child moby (class 4331 or 4493) and the sparks drift away and fade. | 68 |
| 4357 | [`wandering_l11_creature_update`](../../../src/levels/11_joba/wandering_creature_update.c) | **Joba Bird** \*. Level-11 creature update, a state machine on object[0x20]: wanders between random points near its spawn, follows a path from g_path_l11_table, or turns away from the hero; when hit it bursts into 14 pieces (debris_l11_spawn_piece), counts towards g_creature_burst_count and deletes itself. | 38 |
| 4474 | [`moby_wake_from_idle`](../../../src/levels/11_joba/gfx_draw_orbiting_sparks.c) | Wakes a moby from its first state and makes it visible and active. | 2 |
| 4478 | [`collectible_spot_update`](../../../src/levels/11_joba/collectible_spot_update.c) | Updates a collectible spot (moby class 4478): when it is taken it frees its child mobys, counts it in the save data and removes itself. | 1 |
| 4718 | [`arena_crowd_update`](../../../src/levels/11_joba/arena_crowd_update.c) | **Arena Crowd** \*. Updates an arena crowd member (moby class 4718): it switches between idle, cheering and clapping as the crowd excitement rises and falls. | 60 |
| 4786 | [`part_update_grow_fade_glow`](../../../src/levels/11_joba/part_update_grow_fade_glow.c) | Makes a target object swell and glow, then fade back to normal, as a short effect. | made by code |
| 4807 | [`level_update_progress_flags`](../../../src/levels/11_joba/level_update_progress_flags.c) | Watches a few level counters and, once they pass their limits, switches on two one-time flags. | 1 |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 11 | [`megacorp_vendor_update`](../../../src/levels/shared/gameplay/objects/megacorp_vendor_update.c) | **Megacorp Vendor** \*. Updates the Megacorp Vendor: pulses its glow, and when the hero stands close and presses the button, starts the vendor menu. | 1 |
| 500, 511, 512 | [`CrateUpdate`](../../../src/game/gameplay/crate_update.c) | **Crate** \*. Updates a crate each frame. It handles hits, breaking, detonating, and coming back after a while. | 148 |
| 803 | [`swingshot_node_update`](../../../src/levels/shared/gameplay/objects/swingshot_node_update.c) | **Swingshot Node** \*. Updates a Swingshot node moby: sets it up, aims it at the hero, shoots sparks, and re-arms it when its trigger turns on. | 3 |
| 805 | [`checkpoint_trigger_update`](../../../src/levels/shared/gameplay/level/checkpoint_trigger_update.c) | **Spawn Point** \*. Applies a regional activation trigger and records its checkpoint flags. | 9 |
| 816 | [`UpdateRouteMoby`](../../../src/levels/shared/moby/update_route_moby.c) | **Taxi** \*. Updates the Taxi moby (class 816). It waits at a stop, flies along a path to the next stop when called, and flies back when it is done. | 2 |
| 832 | [`visibomb_missile_watcher_update`](../../../src/levels/shared/weapons/visibomb_missile_watcher_update.c) | Marks the object not drawable, finds the first object of the global list with id 0xAC and counts one more frame in the object's state; checks the sixteen-byte regions of the state against the target's position and releases the count as soon as one holds. | 1 |
| 1134 | [`platinum_bolt_update`](../../../src/levels/shared/gameplay/objects/platinum_bolt_update.c) | **Platinum Bolt** \*. Updates the Platinum Bolt: it floats and spins, throws off sparkles, and is collected when the hero touches it. | 2 |
| 1140, 3311 | [`UpdateChildMobyStream`](../../../src/levels/shared/moby/groups/update_child_moby_stream.c) | Keeps five child mobies (class 0xF10 for an owner of class 0xCEF, 0xF0F otherwise) streaming along the owner's forward axis, spawning them on the first call: each call moves every child 1/12 unit on, wrapping from the end back to the start, and as a child travels it shrinks, fades in over the first quarter of the way and out over the last, and turns from yellow (252 + 2g, 224g, 6g with g = (1 - t)^4) to red. | 6 |
| 2274 | [`levitator_l11_pad_update`](../../../src/levels/shared/system/levitator_pad_update.c) | **Levitator Pad** \*. State 0 opens the trigger; state 1 reacts to the hero being on the object, or being in state 0x82 inside its cuboid. | 1 |
| 2366 | [`UpdateOceanWaterSheet`](../../../src/levels/shared/effects/update_ocean_water_sheet.c) | Per-frame update of a water sheet moby: sets up its layer offsets on the first call, tells the hero state whether the sheet's water applies to him, scrolls the two texture layers with camera motion and time, bobs the surface on a 360-frame sine and registers the draw callback. | 2 |
| 2461 | [`blue_swingshot_target_update`](../../../src/levels/shared/moby/moby_place_held_object.c) | **Blue Swingshot Target** \*. Updates the Blue Swingshot Target. Once active, it turns two of its rotation values toward their goals. | 2 |
| 2563 | [`snd_emitter_update`](../../../src/levels/shared/moby/moby_flip_element_turn_directions.c) | The level's own sound-emitter update: the kind byte at +0x20 of the object picks the work, the shared emitter table at g_sound_state holds the listeners. | 24 |
| 2713 | [`rotating_effect_update`](../../../src/levels/shared/effects/rotating_effect_update.c) | Updates a three-part rotating effect and cycles its highlighted part. | 12 |
| 2744 | [`hoverbike_race_item_box_update`](../../../src/levels/shared/vehicles/hoverbike_race_item_box_update.c) | **Hoverbike Race Item Box** \*. Update for the hoverbike race item box: waits for its owner slot to be active, then shows or hides itself. | 8 |
| 2857 | [`infiltrator_lock_update`](../../../src/levels/shared/gameplay/objects/infiltrator_lock_update.c) | **Infiltrator Lock** \*. Runs the Infiltrator lock (moby class 2857): waits for the player to press the button, plays the camera move, starts the puzzle and marks the lock as opened when it is solved. | 1 |
| 2861 | [`enemy_hoverbike_update`](../../../src/levels/shared/enemies/enemy_hoverbike_update.c) | **Enemy Hoverbike** \*. Updates the enemy hoverbike that follows a race path behind its leader. | 19 |
| 2953 | [`beam_hazard_update`](../../../src/levels/shared/effects/beam_hazard_update.c) | Runs a timed hazard that waits, warns, then fires a harmful beam at the player when close, with sound and sparks. | 24 |
| 3004 | [`UpdateHoverbikeRace`](../../../src/levels/shared/vehicles/update_hoverbike_race.c) | The hoverbike race controller of Barlow and Joba: spawns the bikes and the course, waits for the hero to mount, runs the countdown, the race and the finish, and puts everything back. | 1 |
| 3171 | [`collectible_pickup_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Updates a collectible pickup: when the player touches it, it is marked as collected and the counters go up. | 3 |
| 3212 | [`object_group_toggle_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Switches a group of objects on and off in two steps, waiting for the level data each time. | 1 |
| 3253 | [`flashing_ring_update`](../../../src/levels/shared/gameplay/objects/megacorp_vendor_logo_update.c) | Updates a ring moby: it lifts out of the ground, flashes between two colors while active, then resets. | 4 |
| 3276 | [`capture_lift_update`](../../../src/levels/shared/moby/moby_is_state_two.c) | Advance the captured child's rising and settling states. | 8 |
| 3546 | [`switch_l06_update`](../../../src/levels/shared/gameplay/objects/switch_update.c) | Updates a switch moby (class 3546): works out if it is on, and when that changes it tells the linked objects. | 1 |
| 3551 | [`trigger_linked_records_update`](../../../src/levels/shared/weapons/thief_weapon_update.c) | Turns a group of linked records on and off depending on whether one of two triggers is active. | 2 |
| 3612 | [`cam_mode_noop_c`](../../../src/levels/shared/camera/cam_follow_run_frame.c) | Camera hook that does nothing. | 1 |
| 3808 | [`UpdateRibbonTrailPoints`](../../../src/levels/shared/effects/update_ribbon_trail_points.c) | This is the per-frame update of moby class 3808. | 3 |
| 4548 | [`nanotech_upgrade_update`](../../../src/levels/shared/gameplay/objects/nanotech_upgrade_update.c) | **Nanotech Upgrade** \*. Updates the Nanotech Upgrade pickup (moby class 4548). | 2 |
| 4666 | [`hero_check_state_repeat_helper`](../../../src/levels/shared/moby/moby_update_collision_controller.c) | Checks that the hero is in state 0x82 on this object, then repeats one hero helper call nine times. | 1 |
| 4853 | [`moby_update_via_shared_handler`](../../../src/levels/shared/gameplay/objects/stub_nop_3.c) | Update handler that just calls the shared update. | 1 |

## Other files

| File | What is in it |
|---|---|
| [`aim_at_group_entity_in_cone.c`](../../../src/levels/11_joba/aim_at_group_entity_in_cone.c) | Finds a nearby target in front of the object and aims at it; returns 1 if one was found |
| [`arena_count_fighters.c`](../../../src/levels/11_joba/arena_count_fighters.c) | Counts the arena fighters of the known kinds and adds up their health at the start of a wave; Wakes up the first sleeping fighter of the asked kind and sends it into the arena |
| [`arena_end_frame.c`](../../../src/levels/11_joba/arena_end_frame.c) | Counts one more frame for the arena and starts its timer; Clears the arena's counters and slots so a new challenge can start; Wakes up the boss of the asked kind and counts it; and 20 more functions |
| [`arena_get_challenge_display_id.c`](../../../src/levels/11_joba/arena_get_challenge_display_id.c) | Turns a challenge number into the id of its matching entry, or -1 when it has none |
| [`arena_get_challenge_flag_index.c`](../../../src/levels/11_joba/arena_get_challenge_flag_index.c) | Turns a challenge number into the index of its saved "done" flag, or -1 when it has none |
| [`arena_is_entity_far_in_direction.c`](../../../src/levels/11_joba/arena_is_entity_far_in_direction.c) | Tells whether a character is far enough away and on the right side of the arena |
| [`arena_is_target_outside.c`](../../../src/levels/11_joba/arena_is_target_outside.c) | Says whether a target should be ignored because it is outside the arena or too low |
| [`arena_is_wave_complete.c`](../../../src/levels/11_joba/arena_is_wave_complete.c) | Tells whether the current wave is finished: all fighters of the wave were used and none are left alive; Picks the next fighter that will lead the current squad; Starts the short intro script that moves the camera; and 4 more functions |
| [`arena_reset_encounter.c`](../../../src/levels/11_joba/arena_reset_encounter.c) | Puts the arena back to its starting state after a challenge ends |
| [`arena_start_challenge_result_scene.c`](../../../src/levels/11_joba/arena_start_challenge_result_scene.c) | Starts the scene that follows a finished challenge and records that the challenge was done |
| [`arena_update_loss_history.c`](../../../src/levels/11_joba/arena_update_loss_history.c) | Counts the fighters still alive and their health, and keeps a short history of how many were lost recently |
| [`chain_creature_draw_ribbon.c`](../../../src/levels/11_joba/chain_creature_draw_ribbon.c) | Draws the chain as a glowing ribbon between its points and scrolls its texture |
| [`chain_creature_solve_length.c`](../../../src/levels/11_joba/chain_creature_solve_length.c) | Pulls the chain points back to their set spacing in four passes, keeping them above the ground |
| [`chain_creature_update_damage.c`](../../../src/levels/11_joba/chain_creature_update_damage.c) | Sets up the chain creature, then handles damage to its head and body segments, losing segments, and its death burst |
| [`draw_dual_quad_strip.c`](../../../src/levels/11_joba/draw_dual_quad_strip.c) | Draws a glowing beam as two overlapping textured strips that follow a list of points |
| [`draw_point_loop_ribbon.c`](../../../src/levels/11_joba/draw_point_loop_ribbon.c) | Draws the ribbon along the stored points, with two scrolling texture layers |
| [`drone_aim_head_at_hero.c`](../../../src/levels/11_joba/drone_aim_head_at_hero.c) | Turns the drone's head to aim at the hero, with a small left-right sway while it fires |
| [`enemy_aim_at_group_entity_in_cone_b.c`](../../../src/levels/11_joba/enemy_aim_at_group_entity_in_cone_b.c) | Finds a nearby target in front of the object and aims at it; returns 1 if one was found |
| [`enemy_aim_at_group_entity_in_cone_c.c`](../../../src/levels/11_joba/enemy_aim_at_group_entity_in_cone_c.c) | Finds a nearby target in front of the object and aims at it; returns 1 if one was found |
| [`enemy_aim_at_group_entity_in_cone_short.c`](../../../src/levels/11_joba/enemy_aim_at_group_entity_in_cone_short.c) | Looks for an entity of the object's group that is in range and inside its view cone, and if found turns the object toward it and runs the follow-up call with a tiny turn rate |
| [`enemy_pick_random_home_spot.c`](../../../src/levels/11_joba/enemy_pick_random_home_spot.c) | Picks a random resting spot near a point, a short way from the object, and stores it as the object's home spot |
| [`fighter_choose_action.c`](../../../src/levels/11_joba/fighter_choose_action.c) | Chooses the next action from the distance to the target: action 4 without one, action 7 when close or the way ahead is blocked, action 9 when far or the random roll fails |
| [`flamethrower_robot_pick_wander_point.c`](../../../src/levels/11_joba/flamethrower_robot_pick_wander_point.c) | Picks a spot near a point for the flamethrower robot to walk to, a little off to one side of the line between them |
| [`flying_enemy_hit_and_init.c`](../../../src/levels/11_joba/flying_enemy_hit_and_init.c) | Initializes the object, adjusts hit velocity, and keeps active movement near its target |
| [`gadget_find_lock_on_target.c`](../../../src/levels/11_joba/gadget_find_lock_on_target.c) | Finds the best object to lock on to: the nearest one in front of the player, inside the aiming cone and not blocked by walls |
| [`gadget_update_lock_on_tether.c`](../../../src/levels/11_joba/gadget_update_lock_on_tether.c) | Updates the lock-on tether |
| [`gfx_draw_beam_strips.c`](../../../src/levels/11_joba/gfx_draw_beam_strips.c) | Draws the crackling energy strips between the two ends of a beam effect |
| [`gfx_draw_billboard_flare.c`](../../../src/levels/11_joba/gfx_draw_billboard_flare.c) | Draws a bright flare that always faces the camera |
| [`gfx_draw_facing_quad.c`](../../../src/levels/11_joba/gfx_draw_facing_quad.c) | Draws a flat glowing square that faces the player, using two textures |
| [`gfx_draw_spinning_glow_sprites.c`](../../../src/levels/11_joba/gfx_draw_spinning_glow_sprites.c) | Draws a spinning star-shaped glow made of two layered sprites |
| [`hero_decide_next_state.c`](../../../src/levels/11_joba/hero_decide_next_state.c) | Decides which state Ratchet moves into next on Joba, by checking the controller buttons, what he is standing on and what is around him |
| [`hero_handle_contact_hit.c`](../../../src/levels/11_joba/hero_handle_contact_hit.c) | Checks whether the hero is being hit or pushed by something |
| [`hero_process_input_command.c`](../../../src/levels/11_joba/hero_process_input_command.c) | Reads the newest button command and sets the hero's attack, jump, cancel and hover flags |
| [`hero_set_move_state.c`](../../../src/levels/11_joba/hero_set_move_state.c) | Changes the player's action, initializes its movement parameters and selects animation |
| [`hero_update_state_machine.c`](../../../src/levels/11_joba/hero_update_state_machine.c) | Runs every frame for the hero |
| [`hoverbike_bomb_spawn.c`](../../../src/levels/11_joba/hoverbike_bomb_spawn.c) | Creates a Hoverbike Race Bomb and sets its starting position and travel direction |
| [`hud_draw_fade_bar.c`](../../../src/levels/11_joba/hud_draw_fade_bar.c) | Draws a full-screen fade and a sweeping bar that follow a countdown timer |
| [`initialize_randomized_object_motion.c`](../../../src/levels/11_joba/initialize_randomized_object_motion.c) | Starts a falling, tumbling drone: gives it a random spin, a launch velocity and gravity, and picks its timing from a blend value |
| [`interpolate_segmented_path.c`](../../../src/levels/11_joba/interpolate_segmented_path.c) | Works out where something moving along a path made of curve pieces is at a given frame, and gives back its x and y |
| [`joba_beam_pick_target_point.c`](../../../src/levels/11_joba/joba_beam_pick_target_point.c) | Picks a new beam target point near the given point and pulls it toward the arena centre |
| [`joba_beams_draw.c`](../../../src/levels/11_joba/joba_beams_draw.c) | Draws the two Joba beams as glowing strips along their points, with extra branches and spark flashes at the ends |
| [`joba_beams_update.c`](../../../src/levels/11_joba/joba_beams_update.c) | Runs the two Joba beams, one per side |
| [`joba_boss_pick_action_by_target.c`](../../../src/levels/11_joba/joba_boss_pick_action_by_target.c) | Selects an available action from the class-specific counter table, then dispatches it |
| [`joba_boss_start_random_action.c`](../../../src/levels/11_joba/joba_boss_start_random_action.c) | Collects the actions the Joba boss may use now and starts a random one after a random cooldown |
| [`joba_enemy_apply_damage.c`](../../../src/levels/11_joba/joba_enemy_apply_damage.c) | Applies damage to the enemy, adds to a score counter, and removes the enemy when it runs out of health; Once the enemy has no pending counters, picks its next state (6 or 7) with a random roll; Puts three child objects in place and turns each one toward the player |
| [`joba_enemy_update_effects.c`](../../../src/levels/11_joba/joba_enemy_update_effects.c) | Runs the enemy's effect and sound helpers each frame, sets them up once, and counts up its small frame counters |
| [`joba_enemy_update_orbit.c`](../../../src/levels/11_joba/joba_enemy_update_orbit.c) | Spins the enemy around its anchor point, speeding up in one direction, and turns it to face along its orbit |
| [`joba_enemy_update_state_machine.c`](../../../src/levels/11_joba/joba_enemy_update_state_machine.c) | Blends the moby into the given animation unless it is already playing it; The two 16-bit counters at +0x278 and +0x27A, read as one value; Runs the enemy's main state machine: waiting, turning, attacking, taking a hit and dying, and switches its animations to match |
| [`joba_fighter_walk_dust.c`](../../../src/levels/11_joba/joba_fighter_walk_dust.c) | Steps along the vector at +0xC0, weighted by the walk table at the animation frame, and turns toward the target; on frames 5 and 15 it scatters ten dust particles at a joint (3, then 2) |
| [`joba_group_has_three_live_objects.c`](../../../src/levels/11_joba/joba_group_has_three_live_objects.c) | Returns 1 when the object's group (byte 0x21) holds at least three live Joba security robots whose byte at 0x95 is 6 and whose attack mark (pvars + 0x366) is set; hands the object's 0x270 and 0x370 tables, its 0x4B0/0x4B4/0x4B8 words and the level's own 0x1B1C50/0x1B1C54 state to the scene manager; Spawns the effect at a random point around the object's anchor when its timer runs out; and 2 more functions |
| [`joba_hud_draw_challenge.c`](../../../src/levels/11_joba/joba_hud_draw_challenge.c) | Returns value * scale + half truncated to a whole screen coordinate; label_y4: label_y with the mode test before the rounding and dead stores to value; Converts a layout value to a whole screen coordinate: value * scale + half, truncated toward zero; and 1 more functions |
| [`joba_menu_draw_header_count_box.c`](../../../src/levels/11_joba/joba_menu_draw_header_count_box.c) | A coordinate scaled for the display and rounded to a whole pixel; Draws the Joba menu header and the count box with its message |
| [`joba_menu_draw_help_prompts.c`](../../../src/levels/11_joba/joba_menu_draw_help_prompts.c) | label_y: dead-test HUD helper allowed by owner ruling (7 November 2026; precedent src/levels/15_gorn/gorn_hud_draw_sprites.c); `one` as active per the hud_draw_overlay ruling; Draws the help prompts of the Joba menu: the two button labels and the arrows for the previous and next entry |
| [`joba_menu_draw_selection_panel.c`](../../../src/levels/11_joba/joba_menu_draw_selection_panel.c) | Converts a layout value to a whole screen coordinate: value * scale + half, truncated toward zero; Draws the arena challenge selection panel for the menu moby: the selected challenge's title, a number line (hidden for the first two challenges until their flag is set), the flag's count, previous and next hints and three further button hints |
| [`joba_menu_select_next.c`](../../../src/levels/11_joba/joba_menu_select_next.c) | Same shape as menu_select_next_usable: the selection moves to the next usable table entry (this table has 13 entries and only the record of entry 8 is checked) |
| [`joba_rail_reset.c`](../../../src/levels/11_joba/joba_rail_reset.c) | Puts the Joba rail object back on its rail at angle zero and resets its state |
| [`joba_rider_update.c`](../../../src/levels/11_joba/joba_rider_update.c) | A group's ID list entry names an object; bit 15 only marks the list's last entry; Returns the moby at the given index in the level's moby table, whose entries are 0x100 bytes each; Returns a moby's state byte, read as signed so that values from 0x80 up come out negative; and 4 more functions |
| [`joba_ring_effect_draw_sprites.c`](../../../src/levels/11_joba/joba_ring_effect_draw_sprites.c) | Draws a pair of glowing sprites at each point of the ring effect, one large and one smaller |
| [`joba_shot_spawn_smoke.c`](../../../src/levels/11_joba/joba_shot_spawn_smoke.c) | Draws two puffs of smoke at the object, a bigger one and a smaller one with random sizes |
| [`joba_spark_create.c`](../../../src/levels/11_joba/joba_spark_create.c) | Same body as projectile_l02_spawn, minus the final call; this level's own data |
| [`joba_swirl_effect_create.c`](../../../src/levels/11_joba/joba_swirl_effect_create.c) | Creates the object-type 0xE7B effect for an owner: copies the start velocity and position, picks a random heading and turn rate, and registers it |
| [`joba_turn_toward_group_entity.c`](../../../src/levels/11_joba/joba_turn_toward_group_entity.c) | Looks for an entity of the object's group that is in range and inside its view cone, and if found turns the object toward it and runs the follow-up call with a tiny turn rate |
| [`joba_update_ribbon_scale.c`](../../../src/levels/11_joba/joba_update_ribbon_scale.c) | Opens, resizes and closes the ribbon effect by easing its scale over time |
| [`joba_walk_and_scatter_dust.c`](../../../src/levels/11_joba/joba_walk_and_scatter_dust.c) | Steps along the vector at +0xC0, weighted by the walk table at the animation frame, and turns toward the target; on frames 5 and 15 it scatters ten dust particles at a joint (3, then 2) |
| [`jobian_lieutenant_update.c`](../../../src/levels/11_joba/jobian_lieutenant_update.c) | Initializes linked objects, updates damage, and releases children on removal; Flags every record of the id list whose class halfword is 0xD07; The quad between the two end points at +0x230 and +0x240: each side is pulled a tenth of the way toward the level's anchor, then the four corners are crossed out from the span and submitted; and 1 more functions |
| [`level_start_progress_cue.c`](../../../src/levels/11_joba/level_start_progress_cue.c) | When the game is in state 11 and the level is in mode 2, picks one of three cues from a progress counter and starts it |
| [`mat_build_direction_roll.c`](../../../src/levels/11_joba/mat_build_direction_roll.c) | Builds a rotation matrix that points along a direction and then turns by a roll angle |
| [`menu_init_owned_item_rows.c`](../../../src/levels/11_joba/menu_init_owned_item_rows.c) | Fills in the menu rows for the entries the player has, then selects the entry that is currently chosen |
| [`moby_spawn_linked.c`](../../../src/levels/11_joba/moby_spawn_linked.c) | Creates a linked object that follows a parent and a target. It returns 1 if the object was made |
| [`moby_update_class_specials.c`](../../../src/levels/11_joba/moby_update_class_specials.c) | Goes through every game object in the world and calls the special update for its type (decoy, sheep, turrets, robots and so on) |
| [`moby_update_list_flags.c`](../../../src/levels/11_joba/moby_update_list_flags.c) | Goes through all the objects in the level every frame and flags or updates a few special kinds, such as the TV screens; Checks a movement from an object toward a point, using the vector between them; Moves a shot, checks what it hits, and when it hits something it bounces or explodes with sparks; and 1 more functions |
| [`part_emit_object_sparks.c`](../../../src/levels/11_joba/part_emit_object_sparks.c) | Emits count sparks at the object, then one more unless the chance roll says no |
| [`part_emit_robot_laser.c`](../../../src/levels/11_joba/part_emit_robot_laser.c) | Advances four animation phases and emits particles around the referenced object |
| [`part_spawn_beam_hit_sparks.c`](../../../src/levels/11_joba/part_spawn_beam_hit_sparks.c) | Sprays a burst of spark particles from a point, flying away from the object in random directions |
| [`part_spawn_blast_burst.c`](../../../src/levels/11_joba/part_spawn_blast_burst.c) | Called with a constant radius: each ring loads it afresh instead of sharing one register; Bursts at pos: twelve sparks, three coloured rings, a damage ring for an owner, then the blast sphere and its sound |
| [`part_spawn_channel_beam_effects.c`](../../../src/levels/11_joba/part_spawn_channel_beam_effects.c) | For each of the four channels: a vector (0, 0, level * scale) turned by the matrix at +0xC0 of the entity record and moved to its position (+0x10), then handed to gfx_draw_billboard_quad_with_uv with a count that ramps up over the first tenth of the level and down after it |
| [`part_spawn_particle_burst.c`](../../../src/levels/11_joba/part_spawn_particle_burst.c) | Throws out a small burst of random particles from the object's position |
| [`part_spray_smoke_and_sparks.c`](../../../src/levels/11_joba/part_spray_smoke_and_sparks.c) | Sprays smoke puffs and a few sparks out of a point, thrown toward the level's aim target; Rebuilds the state's offset block from its rotation and installs the next handler; Aims the object's stage at the level's aim vector and dispatches the resulting packet; and 2 more functions |
| [`rotor_reset_group.c`](../../../src/levels/11_joba/rotor_reset_group.c) | Resets the ten rotors: re-arms the object and the ten records its state lists (each re-aimed and given the object's colour), reloads the twelve default weights, refreshes the linked record and restores a pending colour |
| [`rotor_tick_timers.c`](../../../src/levels/11_joba/rotor_tick_timers.c) | Bleeds the ten rotation timers the level keeps beside its state: each armed entry loses a sixtieth of the shared rate and clamps at zero, disarming; Re-aims the object: resets the measured state, draws a random angle and clears the two rotation slots of the state; Aims the object at the entry its state names: crosses the entry with the record, jitters the result by a random sixtieth and hands it to the level's own helper; and 2 more functions |
| [`saur_beast_update_base.c`](../../../src/levels/11_joba/saur_beast_update_base.c) | Runs the Saur-Beast's basic setup and per-frame checks: sets its stats on the first frame, keeps it on the ground, and reacts when it is hit |
| [`saur_beast_walk_to_target.c`](../../../src/levels/11_joba/saur_beast_walk_to_target.c) | Walks the object toward a target point while turning to face it; Prepares the object for its next action and starts a short two-part animation; Finds the Joba Tribesman and the other group member in the object's id list and alerts them; the tribesman also counts a kill when this object's health is gone; and 4 more functions |
| [`security_robot_destroy_held_item.c`](../../../src/levels/11_joba/security_robot_destroy_held_item.c) | Removes the item the robot is holding, with a small burst of effect if the robot is visible |
| [`security_robot_finish_frame.c`](../../../src/levels/11_joba/security_robot_finish_frame.c) | Finishes the robot's frame: lets go of its held item, counts up the state timer and refreshes its shadow and light effects; Makes the robot stand still, using the idle pose that matches whether it holds an item; Tells whether the robot holds an item and is in one of its attack or throw states; and 18 more functions |
| [`security_robot_pick_wander_point.c`](../../../src/levels/11_joba/security_robot_pick_wander_point.c) | Picks a spot near a point for the robot to walk to, a little off to one side of the line between them |
| [`security_robot_try_start_attack.c`](../../../src/levels/11_joba/security_robot_try_start_attack.c) | Picks the attack variant the actor plays against its target: the aim vector comes from the state's target record, or the shared default, and a close and well aimed target starts one of three attacks |
| [`smasher_robot_advance_arm_history.c`](../../../src/levels/11_joba/smasher_robot_advance_arm_history.c) | Moves the robot's arm history forward one step and stores its current arm position and target |
| [`smasher_robot_pick_wander_point.c`](../../../src/levels/11_joba/smasher_robot_pick_wander_point.c) | Picks a spot near a point for the smasher robot to walk to, a little off to one side of the line between them |
| [`smasher_robot_update_aim_and_init.c`](../../../src/levels/11_joba/smasher_robot_update_aim_and_init.c) | Initializes the object and its child rig, then updates aim, damage and activation |
| [`tribesman_turn_toward_point.c`](../../../src/levels/11_joba/tribesman_turn_toward_point.c) | Turns the object toward the point the caller names: it measures the angle between the object's own direction and that point, keeps the two angles it stores in its state, and reports whether the state changed; re-arms the object's two guard nodes and restarts its measurement window; Walks the object's group list and, for every live member of class 0xCF5 (Joba Tribesman) or 0xCF6, marks it (0x266 = 1) and counts the visit at 0x560; class 0xCF5 members also count at 0x584 while the object's own state value at +0x20 is at most zero; and 1 more functions |
| [`update_joba_class_selection_menu.c`](../../../src/levels/11_joba/update_joba_class_selection_menu.c) | Runs the Joba selection menu each frame: moves the highlight, confirms, cancels and hands back to the drawing |
| [`update_joba_four_frame_poses.c`](../../../src/levels/11_joba/update_joba_four_frame_poses.c) | Poses the object's four frames from the level's four pose vectors and the level's four angle pairs |
| [`update_twin_record_angles_and_positions.c`](../../../src/levels/11_joba/update_twin_record_angles_and_positions.c) | Swings the points of each of the two beam arms around toward their target angles, around the object |
