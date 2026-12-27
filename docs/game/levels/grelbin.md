# Grelbin: Tundor Wastes (level 19)

An ice field with caves. The hero collects moonstones for a mystic, who has a part of the Hypnomatic.

The code is in [`src/levels/19_grelbin/`](../../../src/levels/19_grelbin) (36 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Missions

| Mission | In the list when | Done when |
|---|---|---|
| Find Angela | from the start | scene 150 has played |
| Traverse the ice field | from the start | scene 152 has played |
| Bring Moonstones to Mystic | scene 152 has played | scene 154 has played |
| Trade moonstones for Hypnomatic Part | scene 154 has played | progress flag `MOONSTONES_TRADED` is set (by `UpdateTwoItemTraderNpc`) |
| Explore the caves | scene 154 has played | a flag of the save file is set |

## Enemies in the Monsterpedia

| Name | Class | Placed |
|---|---|---|
| Protopet | 2921 | 32 |
| Arctic Leviathan | 3927 | 33 |
| Y.E.T.I. | 4304 | 700 |
| Receiver Bot v1.0 | 3776 | 13 |
| Receiver Bot v3.0 | 3809 | 51 |

## Arctic Leviathan (3927)

`leviathan_update`. It lives under the ice, and its head comes out. `behavior` 0 waits, 1 looks for the hero, 2 fights,
4 is dead.

How deep it is depends on the hero: 10 metres under the ice when he is nearer than 12 metres, 7 metres under 26 metres,
else 4 metres. Its camera helps the player to see it, but not while the hero rides on something. When it dies the first time
it leaves a collectible (4710, a moonstone (assumed)), and the game remembers that; the next times it leaves nothing.

## Y.E.T.I. (4304)

`yeti_update`. It waits in a hiding place and gets no hits there. It comes out when it sees or hears the hero, but only while
fewer than `g_max_active_yetis` are out. Then it runs to him, and hits with its arm when he is nearer than 3 metres.

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 1577 | [`linked_object_watcher_update`](../../../src/levels/19_grelbin/update_cutscene_effects.c) | Keeps track of up to eight linked objects and removes itself when too few of them are still alive. | 18 |
| 2856 | [`infiltrator_ball_update`](../../../src/levels/19_grelbin/infiltrator_ball_update.c) | **Infiltrator Ball** \*. Per-frame update for the Infiltrator Ball moby. It steps through its states, tracks its charge level and sounds, and removes itself when the sequence ends. | made by code |
| 3125 | [`linked_object_mover_update`](../../../src/levels/19_grelbin/linked_object_mover_update.c) | Per-frame update for a moby of class 3125. It moves a linked object along a smooth arc between two other objects until it arrives. | 1 |
| 3803, 4422 | [`triggered_move_to_target_update`](../../../src/levels/19_grelbin/triggered_move_to_target_update.c) | Waits for a trigger or a hit, then smoothly moves and turns the object to a target spot, and removes it or leaves it there. | 12 |
| 3804 | [`warp_pad_update`](../../../src/levels/19_grelbin/warp_pad_update.c) | Per-frame update for a warp pad (class 3804). It shows a prompt near the hero, and when the button is pressed it fades out, moves the hero to the target spot, and fades back in. | 8 |
| 3927 | [`leviathan_update`](../../../src/levels/19_grelbin/leviathan_update.c) | **Arctic Leviathan**. Updates the Arctic Leviathan every frame. It turns toward its target, walks, fires and bursts in turn, and blows apart when it is destroyed. | 33 |
| 4304 | [`yeti_update`](../../../src/levels/19_grelbin/yeti_update.c) | **Y.E.T.I.**. Updates a Y.E.T.I. every frame. It waits in hiding, runs toward the player, and attacks up close or with a leap. It runs away to a new spot when it is hurt. | 700 |
| 4308, 4309, 4310, 4311, 4312, 4313 and 9 more | [`spaceship_attachment_update`](../../../src/levels/19_grelbin/moby_tick_timers_age.c) | **Spaceship Attachment** \*. A separate no-op moby handler, entered by fifteen class records. | made by code |
| 4400 | [`moby_init_from_rotation`](../../../src/levels/19_grelbin/moby_init_from_rotation.c) | On its first frame, works out a value from the object's turn and stores it in the object's data, then moves to state 1. | 8 |
| 4429 | [`grelbin_lift_update`](../../../src/levels/19_grelbin/grelbin_lift_update.c) | Lowers and rotates the lift, waits for the linked object to leave, then resets it. | 8 |
| 4471 | [`yeti_group_spawner_update`](../../../src/levels/19_grelbin/yeti_group_spawner_update.c) | Controls a group of Y.E.T.I.s kept at this spot. It lets them out one at a time while fewer than the allowed number are active. | 32 |
| 4551 | [`UpdateBreakablePickupSpawner`](../../../src/levels/19_grelbin/update_breakable_pickup_spawner.c) | A breakable object. It flashes when hit, and when its health runs out it bursts and drops a pickup (moby class 4710). | 68 |
| 4592 | [`UpdateGrelbinTriggeredShuttle`](../../../src/levels/19_grelbin/moby_tick_timers_age.c) | Moves the object between two points. | 6 |
| 4596 | [`rotated_rig_update`](../../../src/levels/19_grelbin/moby_tick_timers_age.c) | Arms the rig object once its data arrives, then, when the level word matches the rig's tag, applies the stored rotations to the object and to every joint record. | 1 |
| 4607 | [`rise_slam_object_update`](../../../src/levels/19_grelbin/rise_slam_object_update.c) | Waits for the player to come near, rises up, then slams back down and shakes the screen. Dust puffs are made all the time. | 10 |
| 4613 | [`group_release_linked_when_triggered`](../../../src/levels/19_grelbin/moby_tick_timers_age.c) | Leaves at once when byte 0xBC is clear, moby_is_switched_on returns zero, the entity of state word 0 is in neither state 0xFE nor 0xFD and the table byte of the object lacks bit 7; otherwise hands every entity of the three groups to DeleteMoby, releases the four marks, counts one nibble of the table byte at 0xB2 up (saturating at 7) and releases the object. | 1 |
| 4692 | [`UpdateGrelbinCharacterLookAt`](../../../src/levels/19_grelbin/update_grelbin_character_look_at.c) | Runs a talking character. It shows a short scripted message, then turns its head and body to look at the player or at random spots. | 1 |
| 4710 | [`UpdateHomingCollectible`](../../../src/levels/19_grelbin/moby_update_timers_attachment.c) | A pickup that floats until the hero is close, then flies to the hero, shrinks, and adds a bolt when it arrives. | made by code |
| 4711 | [`warp_trigger_update`](../../../src/levels/19_grelbin/moby_update_timers_attachment.c) | Per-frame update for a warp trigger (class 4711). When triggered it fades the screen and moves the hero to a linked spot. | 1 |
| 4720 | [`UpdateRegionTriggeredObject`](../../../src/levels/19_grelbin/update_region_triggered_object.c) | Waits for the player to come near, then marks the object as used in the level's saved data and moves to its finished state. | 5 |
| 4721 | [`sinking_platform_update_l19`](../../../src/levels/19_grelbin/moby_tick_timers_age.c) | Moves the object down 6 units along a smooth curve once a linked object is done, and signals another object first. | 5 |
| 4883 | [`UpdateTwoItemTraderNpc`](../../../src/levels/19_grelbin/mystic_glow_all.c) | Runs a trader's talk. It offers two purchases, plays a short movie after each, then buys the player's leftover items for bolts. | 1 |
| 4913 | [`moby_toggle_active_by_level_mode`](../../../src/levels/19_grelbin/update_cutscene_effects.c) | Turns the object off while the level mode is 2 and turns it back on otherwise. | 1 |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 11 | [`megacorp_vendor_update`](../../../src/levels/shared/gameplay/objects/megacorp_vendor_update.c) | **Megacorp Vendor** \*. Updates the Megacorp Vendor: pulses its glow, and when the hero stands close and presses the button, starts the vendor menu. | 3 |
| 500, 511, 512 | [`CrateUpdate`](../../../src/game/gameplay/crate_update.c) | **Crate** \*. Updates a crate each frame. It handles hits, breaking, detonating, and coming back after a while. | 65 |
| 737 | [`UpdateCameraPoseTrigger`](../../../src/levels/shared/camera/update_camera_pose_trigger.c) | Updates a camera trigger object: when the hero enters its zone it switches to a set camera for a while, then gives control back. | 6 |
| 760 | [`particle_emitter_update_l04`](../../../src/levels/shared/particles/particle_emitter_update.c) | Updates an emitter (moby class 760) that fills a box of the level: first it sets up its particles, then it draws them and throws up sparks while it is in view. | 1 |
| 805 | [`checkpoint_trigger_update`](../../../src/levels/shared/gameplay/level/checkpoint_trigger_update.c) | **Spawn Point** \*. Applies a regional activation trigger and records its checkpoint flags. | 6 |
| 809 | [`water_timer_update`](../../../src/levels/shared/effects/water_timer_update.c) | Update for a water timer object: starts a 60-frame countdown, then keeps scrolling the water texture. | 1 |
| 832 | [`visibomb_missile_watcher_update`](../../../src/levels/shared/weapons/visibomb_missile_watcher_update.c) | Marks the object not drawable, finds the first object of the global list with id 0xAC and counts one more frame in the object's state; checks the sixteen-byte regions of the state against the target's position and releases the count as soon as one holds. | 1 |
| 1134 | [`platinum_bolt_update`](../../../src/levels/shared/gameplay/objects/platinum_bolt_update.c) | **Platinum Bolt** \*. Updates the Platinum Bolt: it floats and spins, throws off sparkles, and is collected when the hero touches it. | 3 |
| 1400 | [`UpdateWeatherParticles`](../../../src/levels/shared/particles/update_weather_particles.c) | Makes the drops of rain or snow that fall around the camera in each frame, and splashes on the ground for rain. | 1 |
| 2309 | [`glider_flight_update`](../../../src/levels/shared/gameplay/objects/glider_flight_update.c) | **Glider** \*. Updates a Glider (moby class 2309): it waits at its pad, lets the hero hop on, launches, then steers and glides with the stick, leaves a smoke trail, and lands or lets go at a target. | 1 |
| 2440 | [`glider_pad_update`](../../../src/levels/shared/gameplay/movement/update_nearest_target.c) | **Glider Pad** \*. Updates a Glider Pad (moby class 2440): draws its glow effect once it has its data. | 1 |
| 2458 | [`raritanium_pickup_update`](../../../src/levels/shared/gameplay/objects/raritanium_pickup_update.c) | **Raritanium** \*. Updates a pickup (moby class 2458, Raritanium): it waits to be grabbed, is pulled towards the mining vehicle, then follows the hero while its amount drains, and disappears when used up. | 30 |
| 2547 | [`counter_meter_update`](../../../src/levels/shared/ui/display/counter_meter_update.c) | Follows the hero; every tenth frame steps the shown count towards the live count, and hands the meter its update routine while there is anything to show. | 1 |
| 2857 | [`infiltrator_lock_update`](../../../src/levels/shared/gameplay/objects/infiltrator_lock_update.c) | **Infiltrator Lock** \*. Runs the Infiltrator lock (moby class 2857): waits for the player to press the button, plays the camera move, starts the puzzle and marks the lock as opened when it is solved. | 2 |
| 2921 | [`protopet_update`](../../../src/levels/shared/gameplay/objects/protopet_update.c) | **Protopet**. Per-frame update for the Protopet: sets it up on the first frame, then runs its checks and behavior. | 32 |
| 3174 | [`rotating_parts_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Updates an object made of several parts that spin, and keeps its parts turning. | 9 |
| 3546 | [`switch_update_l06`](../../../src/levels/shared/gameplay/objects/switch_update.c) | Updates a switch moby (class 3546): works out if it is on, and when that changes it tells the linked objects. | 7 |
| 3776, 3809 | [`receiver_bot_update`](../../../src/levels/shared/enemies/receiver_bot_update.c) | **Receiver Bot v1.0**. Runs every frame for the Receiver Bot style enemy. | 64 |
| 3792 | [`rotating_trigger_update`](../../../src/levels/shared/gameplay/level/rotating_trigger_update.c) | Per-frame update for moby class 3792 (a rotating trigger): it turns, glows, and switches on its linked objects when touched. | 5 |
| 3823 | [`mining_vehicle_update`](../../../src/levels/shared/vehicles/mining_vehicle_update.c) | **Mining Vehicle** \*. Updates the Mining Vehicle (moby class 3823): it lets the hero board and drive it, handles steering, boost, effects and sounds, and drops the hero off when the ride ends. | 1 |
| 3915 | [`UpdateTriggeredTiltingPlatform`](../../../src/levels/shared/gameplay/objects/update_triggered_tilting_platform.c) | Moves a platform to its destination when triggered, bobs it up and down, and tilts it as the hero stands on it. | 16 |
| 4470 | [`moving_platform_update`](../../../src/levels/shared/gameplay/objects/moving_platform_update.c) | Moves a platform back and forth between two spots when the hero stands on it, playing a sound while it moves. | 1 |
| 4606, 4788 | [`door_update_vertical`](../../../src/levels/shared/gameplay/objects/door_update_vertical.c) | Updates a door: sets up the drawing data at the start, opens it when triggered, moves it up and down, and registers it for drawing. | 16 |
| 4612 | [`level_marker_update_fading`](../../../src/levels/shared/gameplay/level/level_marker_update_fading.c) | Shows a glowing level marker that fades out when its linked object is activated, then removes itself. | 4 |
| 4696 | [`carried_marker_update`](../../../src/levels/shared/gameplay/objects/carried_marker_update.c) | Per-frame update of the carried-object marker: arms it, tracks markerOffset linked flag, and while the hero is in state 0x31 places and sizes the marker from the grabbed object's bounds. | 1 |
| 4853 | [`moby_update_via_shared_handler`](../../../src/levels/shared/gameplay/objects/stub_nop_3.c) | Update handler that just calls the shared update. | 1 |
| 4959 | [`rise_fall_moby_update`](../../../src/levels/shared/moby/rise_fall_moby_update.c) | Runs the five-step cycle that makes the object rise, hold, fall and rest, then redraws it. | 2 |

## Other files

| File | What is in it |
|---|---|
| [`draw_level_status_hud.c`](../../../src/levels/19_grelbin/draw_level_status_hud.c) | Returns flags with value ORed in at the given bit position, used to build the two register words sent before the status bar is drawn; A screen coordinate scaled for the display, offset in display mode `active`; The status bar's height (a float) scaled for the display and rounded. scaled_coord's display-mode test, on the display mode its caller has already read (as scaled_screen_size(mode, ...) in src/game/ui/menus/old_options_page_draw.c takes it), compared with the 1 its caller's own test uses; and 5 more functions |
| [`gfx_draw_beam_along_heading.c`](../../../src/levels/19_grelbin/gfx_draw_beam_along_heading.c) | Draws the object's 25-unit beam along its heading: a wide tinted quad, then a narrow white core |
| [`hero_apply_contact_push.c`](../../../src/levels/19_grelbin/hero_apply_contact_push.c) | Checks whether the hero touches a hit object and, if asked, shoves the hero away and changes the hero state |
| [`hero_decide_state_transition.c`](../../../src/levels/19_grelbin/hero_decide_state_transition.c) | Decides the hero's next action each frame, based on the hero's current state and the controller buttons |
| [`sheepinator_find_aim_target.c`](../../../src/levels/19_grelbin/sheepinator_find_aim_target.c) | Target selection: the nearest visible candidate in front of the player within the aim cone |
| [`hero_get_anim_id.c`](../../../src/levels/19_grelbin/hero_get_anim_id.c) | Chooses which animation the hero should play right now |
| [`hero_process_button_command.c`](../../../src/levels/19_grelbin/hero_process_button_command.c) | Reads the newest button command and sets the hero's jump, attack, hover and grab requests, starting an attack state when allowed |
| [`hero_set_move_state.c`](../../../src/levels/19_grelbin/hero_set_move_state.c) | Changes the player's action, initializes its movement parameters and selects animation |
| [`hero_update_speed_targets.c`](../../../src/levels/19_grelbin/hero_update_speed_targets.c) | Sets the hero's target speeds for walking and turning each frame and eases the speed values toward them |
| [`hero_update_state_machine.c`](../../../src/levels/19_grelbin/hero_update_state_machine.c) | Runs the hero's state machine once per frame in Grelbin: walking, jumping, gliding, swinging and the rest |
| [`leviathan_draw_charge_flash.c`](../../../src/levels/19_grelbin/leviathan_draw_charge_flash.c) | Draws the Leviathan's charge-up flash in front of it and shoots sparks outward while the flash grows |
| [`leviathan_update_helper.c`](../../../src/levels/19_grelbin/leviathan_update_helper.c) | Sets up the Leviathan's helper object on its first frame, takes hit damage, and watches for a Y.E.T.I. to grab |
| [`lock_on_tether_update.c`](../../../src/levels/19_grelbin/lock_on_tether_update.c) | Updates the lock-on tether: a rope of twenty points from the player's hand to up to two locked targets, with its sparks and glow spots |
| [`moby_pick_random_point_around.c`](../../../src/levels/19_grelbin/moby_pick_random_point_around.c) | Picks a random spot around the object. The farthest distance depends on the object's size |
| [`part_emit_beam_muzzle_glow.c`](../../../src/levels/19_grelbin/part_emit_beam_muzzle_glow.c) | Draws the glowing sprites at the tip of the beam and makes the glow grow a little each call |
| [`part_spawn_dust_puffs.c`](../../../src/levels/19_grelbin/part_spawn_dust_puffs.c) | Makes puffs of dust around the object as its dust counter fills up |
| [`text_sum_subtitle_lengths.c`](../../../src/levels/19_grelbin/text_sum_subtitle_lengths.c) | Sum of the three subtitles' lengths, kept for the next frame |
| [`update_grelbin_hero_ground_contacts.c`](../../../src/levels/19_grelbin/update_grelbin_hero_ground_contacts.c) | Probes the ground under the hero each frame and records the floor height, slope and surface it stands on |
| [`yeti_init_stats.c`](../../../src/levels/19_grelbin/yeti_init_stats.c) | Sets up a Y.E.T.I. on its first frame (speed, turning and size) |
