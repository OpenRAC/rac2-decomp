# Aranos: Flying Lab (level 14)

The flying base again, now as a prison. Ratchet and Clank start apart: first the hero plays Clank, who frees Ratchet, then both go to the hangar and turn off the forcefield.

The code is in [`src/levels/14_aranos_prison/`](../../../src/levels/14_aranos_prison) (43 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Missions

| Mission | In the list when | Done when |
|---|---|---|
| Free Ratchet from prison cell | from the start | progress flag `PRISON_CELL_LEFT` is set |
| Meet up in the hangar bay | progress flag `PRISON_CELL_LEFT` is set | scene 123 has played |
| Turn off the forcefield | scene 123 has played | progress flag `FORCEFIELD_OFF` is set |
| Explore the rest of the flying base | `menu_is_status_bit_set_flag_clear` says so | scene 126 has played |
| Purchase Qwark Action Figure | scene 126 has played | scene 127 has played |

## Enemies in the Monsterpedia

| Name | Class | Placed |
|---|---|---|
| MSR I - Chainsaw Model | 4396 | 5 |
| Megacorp Chickenbot | 4395 | 23 |
| MSR II - Flamethrower v3.0 | 2484 | 26 |

## MSR I - Chainsaw Model (4396)

`climbing_enemy_update`. It stands on a lift and follows the hero between two floors.

| Behaviour | What it wants |
|---|---|
| 0 | is calm |
| 1 | attacks |
| 2 | was hit |

| State | What it does | Goes on when |
|---|---|---|
| 7, 8 | waits until the hero is in its wake area, then gets up | the animation is over: 1 |
| 1 | stands and plays random idle animations | the hero is on the other floor: 2 or 3; he is to the side: 4 |
| 2 | is on top: walks to the lift and goes down | it is there: 1 |
| 3 | is at the bottom: walks to `goal` and goes up | it is there: 1 |
| 4 | turns to the hero | it faces him: 1 |
| 5 | swings its chainsaw, one hit each time | it no longer sees the target: 1 |

## Megacorp Chickenbot (4395)

`guard_update_l14`.

| Behaviour | What it wants |
|---|---|
| 0 | is calm |
| 1 | was hit and looks for the hero until `call_delay` is over |
| 2 | attacks |
| 3 | was hit just now |

| State | What it does | Goes on when |
|---|---|---|
| 1 | stands idle for `idle_frames` | the time is over: 2 |
| 2 | walks to a point of its path or around its home | it is there, or after 3 seconds: 1 |
| 3 | is alarmed and picks 5, 6 or 7 at random | the hero is close: 4 |
| 4 | goes back to its home | it is there: 6 or 7 |
| 5 | walks like 2, but alarmed | it is there: 3 |
| 6, 7 | looks around | the animation is over: 3 |
| 8 | sees the hero and calls out | the animation is over: 9 |
| 9 | runs at the target | it is 1.25 metres away: 10 |
| 10 | attacks | the target is further away: 9 |
| 14 | falls | it is on the ground: 8 or 2 |
| 12 | explodes | |

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 2788 | [`swinging_mover_update`](../../../src/levels/14_aranos_prison/level_init_scene.c) | A two-position mover. | 2 |
| 2789 | [`lift_update_l14`](../../../src/levels/14_aranos_prison/level_process_mob_list.c) | A lift that travels between its start height (0x68) and its target (0x64): state 0 sets it up, state 1 waits for the hero (or a trigger) and starts it with its travel sound, states 2 and 3 ease it up and down and stop the sound on arrival. | 1 |
| 2791 | [`swinging_glow_update`](../../../src/levels/14_aranos_prison/swinging_glow_update.c) | Updates a moby of class 2791: a glowing light that pulses, swings around to a half turn and then settles, carrying a linked object with it. | 6 |
| 2792, 2793 | [`elevator_platform_update`](../../../src/levels/14_aranos_prison/elevator_platform_update.c) | Updates moby classes 2792 and 2793: a platform that rises and lowers between two heights when the player calls it, and carries the player. | 6 |
| 2795, 4388 | [`flying_away_update`](../../../src/levels/14_aranos_prison/level_init_scene.c) | Moves and spins an object that flies off and is removed once it has gone far enough. | 5 |
| 2802 | [`bobbing_update`](../../../src/levels/14_aranos_prison/level_process_mob_list.c) | Makes the object bob up and down smoothly around its start height. | 5 |
| 2814 | [`UpdatePrisonEnergyField`](../../../src/levels/14_aranos_prison/update_prison_energy_field.c) | Updates the moby of class 2814: an energy field that switches on and off. | 19 |
| 2829 | [`smoke_emitter_update`](../../../src/levels/14_aranos_prison/smoke_emitter_update.c) | Updates the moby of class 2829: a smoke-like particle emitter that builds up, bursts, then trickles. | 72 |
| 2833 | [`group_steering_update`](../../../src/levels/14_aranos_prison/level_process_mob_list.c) | Rotates the object once its group is free: state 1 waits for func_00332310, then state 2 turns the angle at +0xF0 down by half a degree a tick toward -pi/2 while keeping a sound playing, and stops the sound when the turn is over. | 1 |
| 2841 | [`keyed_group_update`](../../../src/levels/14_aranos_prison/level_process_mob_list.c) | Steps the object by its state byte: 0 copies the six halfwords at +0x40 of its state into the state of every class-0xB19 entity of its group and calls moby_store_pos_lookup_links; 1 and 2 test flag_set_first_pending and call their handlers (the cases are in retail's block order, 0, 2, 1). | 25 |
| 3071 | [`scrolling_texture_update_l14`](../../../src/levels/14_aranos_prison/level_process_mob_list.c) | Scrolls two texture offsets that wrap at 8.0, and runs a draw call each frame while the effect is on. | 5 |
| 3120 | [`help_prompt_update`](../../../src/levels/14_aranos_prison/help_prompt_update.c) | Drives the prison's help prompts: links the target moby, plays the hints at the trigger zones and records which help messages were already shown. | 1 |
| 3424 | [`pulsing_tint_update`](../../../src/levels/14_aranos_prison/searchlight_draw_glow.c) | Pulses the moby's tint, gray while idle and amber once triggered. When the hero is on it in state 0 (probably standing on it), it sets a flag on the linked moby, if any, and switches to state 1. | 2 |
| 3917 | [`swing_update`](../../../src/levels/14_aranos_prison/swing_update.c) | Updates a swinging object: state 0 sets it up and spawns a moby of class 3917, state 1 waits to be triggered, and state 2 lets it swing down, bouncing with restitution between 0 and the maximum angle until it settles back into state 1. | 2 |
| 3950 | [`item_check_trigger_update`](../../../src/levels/14_aranos_prison/item_check_trigger_update.c) | Updates a trigger that checks the player has the needed item, then plays the result and removes itself. | 4 |
| 3968 | [`ribbon_update`](../../../src/levels/14_aranos_prison/ribbon_update.c) | Moves the ribbon's head to the object's position, eases its height and adds it to the head; when the state is dirty, refreshes the newest four points of the ribbon's row from the shape table and queues the draw callback. | 18 |
| 3985 | [`space_tourist_update_l14`](../../../src/levels/14_aranos_prison/help_prompt_update.c) | **Space Tourist** \*. Sets the actor up on its first frame, then updates it and its animations every frame. | 2 |
| 4339 | [`item_seller_update`](../../../src/levels/14_aranos_prison/item_seller_update.c) | Updates the prison item seller: offers an item for bolts, takes the payment, hands the item over and turns to look at the player. | 1 |
| 4351 | [`lift_scene_update`](../../../src/levels/14_aranos_prison/help_prompt_update.c) | Runs the prison lift scene: waits for the player, rides the lift, shows the guard and panel text, switches the music and opens the door. | 1 |
| 4352 | [`searchlight_update`](../../../src/levels/14_aranos_prison/searchlight_draw_glow.c) | Updates the prison searchlight: waits for the alarm, sweeps its beam, then fades out. | 1 |
| 4360 | [`beam_to_target_update`](../../../src/levels/14_aranos_prison/beam_to_target_update.c) | Finds a nearby object, fires a beam toward it with a sound, then removes itself. | 21 |
| 4395 | [`guard_update_l14`](../../../src/levels/14_aranos_prison/guard_update.c) | **Megacorp Chickenbot**. Prison guard update: a state machine that idles, wanders, chases and shoots at the hero, then turns and resets its place. | 23 |
| 4396 | [`climbing_enemy_update`](../../../src/levels/14_aranos_prison/climbing_enemy_update.c) | **MSR I - Chainsaw Model**. Updates the prison enemy that walks, climbs up and down to ledges and attacks the player, and is removed when destroyed. | 5 |
| 4400 | [`hud_init_display_width_value`](../../../src/levels/14_aranos_prison/help_prompt_update.c) | Fills the owner's screen slot with the width the display state reports. | 48 |
| 4411 | [`glow_marker_update`](../../../src/levels/14_aranos_prison/glow_marker_update.c) | Pulses a glowing marker with a looping sound. When the player reaches it, the sound stops and the linked objects are triggered. | 1 |
| 4414 | [`sliding_gate_update_l14`](../../../src/levels/14_aranos_prison/help_prompt_update.c) | Gate logic: opens when the player nears, is hit open by linked objects, and hands off to the next object when it slides clear. | 1 |
| 4452 | [`UpdatePrisonPulseEffect`](../../../src/levels/14_aranos_prison/update_prison_pulse_effect.c) | Initializes the pulse effect, maintains its sound and draw callback, and fades its scale. | 1 |
| 4563 | [`level_noop_handler_b`](../../../src/levels/14_aranos_prison/help_prompt_update.c) | Does nothing. A second empty handler, used by the moby table. | made by code |
| 4793 | [`ambient_sound_surface_update`](../../../src/levels/14_aranos_prison/help_prompt_update.c) | Plays a looping ambient sound with random pauses and draws the moby's surface every frame. | 2 |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 11 | [`megacorp_vendor_update`](../../../src/levels/shared/gameplay/objects/megacorp_vendor_update.c) | **Megacorp Vendor** \*. Updates the Megacorp Vendor: pulses its glow, and when the hero stands close and presses the button, starts the vendor menu. | 2 |
| 87 | [`moby_trigger_when_hero_near`](../../../src/levels/shared/hero/hero_copy_value_to_held_object.c) | **Clank** \*. Fires a trigger on the object when the hero is standing close to it. | 1 |
| 500, 505, 511, 512 | [`CrateUpdate`](../../../src/game/gameplay/crate_update.c) | **Crate** \*. Updates a crate each frame. It handles hits, breaking, detonating, and coming back after a while. | 130 |
| 805 | [`checkpoint_trigger_update`](../../../src/levels/shared/gameplay/level/checkpoint_trigger_update.c) | **Spawn Point** \*. Applies a regional activation trigger and records its checkpoint flags. | 7 |
| 832 | [`visibomb_missile_watcher_update`](../../../src/levels/shared/weapons/visibomb_missile_watcher_update.c) | Marks the object not drawable, finds the first object of the global list with id 0xAC and counts one more frame in the object's state; checks the sixteen-byte regions of the state against the target's position and releases the count as soon as one holds. | 1 |
| 1039 | [`trigger_list_check_hero`](../../../src/levels/shared/gameplay/level/level_list_add_key.c) | Checks the listed objects each frame and sends the hero into a new state when the hero reaches one of them. | 1 |
| 1134 | [`platinum_bolt_update`](../../../src/levels/shared/gameplay/objects/platinum_bolt_update.c) | **Platinum Bolt** \*. Updates the Platinum Bolt: it floats and spins, throws off sparkles, and is collected when the hero touches it. | 1 |
| 2274 | [`levitator_pad_update_l13`](../../../src/levels/shared/gameplay/level/level_list_add_key.c) | **Levitator Pad** \*. Updates a levitator pad that lifts the hero, and makes its glow pulse. | 6 |
| 2329 | [`cam_override_moby_update`](../../../src/levels/shared/gameplay/objects/cam_override_moby_update.c) | Starts the settings override when the player gets close and its condition is met, and undoes it again when the condition stops being true. | 3 |
| 2368, 2404, 2649 | [`bot_update`](../../../src/levels/shared/enemies/bot_update.c) | **Bridgebot** \*. Per-frame update for the robot enemies: sets speeds by kind, then runs its state machine (walk, turn, hunt, jump, fall). | 14 |
| 2426 | [`toggling_moby_update`](../../../src/levels/shared/moby/moby_place_held_object.c) | Updates a toggling object (moby class 2426). It switches between two states as its animation finishes, and sets a flag value while in the second one. | 4 |
| 2484 | [`shooting_enemy_update`](../../../src/levels/shared/enemies/shooting_enemy_update.c) | **MSR II - Flamethrower v3.0**. Per-frame update of the moby class 2484 enemy: it picks animations, turns toward the hero, walks, jumps and shoots depending on its state. | 26 |
| 2503 | [`target_follower_update_l00`](../../../src/levels/shared/moby/target_follower_update.c) | Per-frame update of the moby class 2503 object: it waits for its group, spawns a helper moby, then follows the target and blows up when hit. | 5 |
| 2616 | [`tracked_state_update`](../../../src/levels/shared/gameplay/objects/hypnomatic_update.c) | State 0: unless the first two words of pvars are both -1, sets byte +0x30 to 0xFF, starts the track at pvars+0x30 and goes to state 1. | 17 |
| 2755 | [`proximity_trigger_update`](../../../src/levels/shared/effects/owner_effect_draw_active.c) | Per-frame update of a trigger object. | 2 |
| 2756 | [`gate_update_l00`](../../../src/levels/shared/gameplay/objects/gate_update.c) | Updates a gate: opens when the player is near, closes again, and breaks if a linked object is destroyed. | 4 |
| 2832 | [`timed_state_effect_update`](../../../src/levels/shared/gameplay/objects/timed_state_effect_update.c) | Updates a moby (class 2832) that cycles through three timed states, draws its effect, and blows up with a sound when destroyed. | 6 |
| 2840 | [`moby_handler_empty`](../../../src/levels/shared/moby/moby_pulse_axis_scale.c) | Does nothing. | 10 |
| 2857 | [`infiltrator_lock_update`](../../../src/levels/shared/gameplay/objects/infiltrator_lock_update.c) | **Infiltrator Lock** \*. Runs the Infiltrator lock (moby class 2857): waits for the player to press the button, plays the camera move, starts the puzzle and marks the lock as opened when it is solved. | 1 |
| 3148 | [`sweeping_scale_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Slides an object back and forth along one axis and shrinks it near both ends. | 45 |
| 3174 | [`rotating_parts_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Updates an object made of several parts that spin, and keeps its parts turning. | 4 |
| 3207 | [`decaying_enemy_update`](../../../src/levels/shared/enemies/decaying_enemy_update.c) | Updates an enemy that loses health over time, and makes a small explosion and removes it when its health runs out. | 4 |
| 3305 | [`color_fade_update_l00`](../../../src/levels/shared/moby/moby_pulse_axis_scale.c) | Fades a group of lights or objects between two colors over time, and passes the new color to every object in the group. | 3 |
| 3358 | [`twin_trail_effect_update`](../../../src/levels/shared/effects/twin_trail_effect_update.c) | Grows the object with its parent and spawns two glowing trails each frame. | 39 |
| 3546 | [`switch_update_l06`](../../../src/levels/shared/gameplay/objects/switch_update.c) | Updates a switch moby (class 3546): works out if it is on, and when that changes it tells the linked objects. | 7 |
| 3833 | [`linked_door_update_l03`](../../../src/levels/shared/gameplay/objects/linked_door_update.c) | Waits until the objects linked to this one are gone, then frees its helpers, records progress for the level and finishes. | 3 |
| 3885 | [`route_init_pool_record`](../../../src/levels/shared/moby/moby_place_held_object.c) | On the first state, frees the object if it has no data. Otherwise it sets up its route table and moves to state 1. | 4 |
| 4000 | [`tv_screens_update_l01`](../../../src/levels/shared/moby/moby_increment_saved_switch_counter.c) | **TV Screens** \*. Updates a TV Screens moby: starts it, then keeps its screen effect running. | 1 |
| 4407 | [`light_controller_update`](../../../src/levels/shared/effects/light/light_controller_update.c) | A light controller. | 18 |
| 4853 | [`moby_update_via_shared_handler`](../../../src/levels/shared/gameplay/objects/stub_nop_3.c) | Update handler that just calls the shared update. | 1 |
| 4858 | [`lamp_update`](../../../src/levels/shared/gameplay/objects/lamp_update.c) | **Lamp** \*. Updates a Lamp: when it breaks it throws out a burst of sparks and then removes itself. | 44 |
| 4909 | [`lens_flare_update`](../../../src/levels/shared/moby/moby_place_part_from_direction.c) | Updates the lens flare object. | 1 |
| 4959 | [`rise_fall_moby_update`](../../../src/levels/shared/moby/rise_fall_moby_update.c) | Runs the five-step cycle that makes the object rise, hold, fall and rest, then redraws it. | 12 |

## Other files

| File | What is in it |
|---|---|
| [`actor_group_has_active_non_tourist.c`](../../../src/levels/14_aranos_prison/actor_group_has_active_non_tourist.c) | 1 when an entity of the object's group (the 0x7FFF-masked id list g_moby_group_lists_l14[group], last id flagged by bit 15) is active (state byte +0x20 not negative) and its class (+0xAA) is not 0xF91, else 0 |
| [`actor_init.c`](../../../src/levels/14_aranos_prison/actor_init.c) | Sets the actor's speeds, sizes and hit settings on its first frame, then starts its first animation state |
| [`draw_animated_prison_quads.c`](../../../src/levels/14_aranos_prison/draw_animated_prison_quads.c) | Draws the pulse effect: a glowing center quad, two fading rotating quads and the sparks; Draws 32 small spark quads that drift away from the object and fade out |
| [`draw_fading_field.c`](../../../src/levels/14_aranos_prison/draw_fading_field.c) | Draws the field: a quad of four corners scaled by the fade, then an 8 x 8 grid of cells |
| [`elevator_platform_move_to_target.c`](../../../src/levels/14_aranos_prison/elevator_platform_move_to_target.c) | Slides a platform toward its target height, moves whatever rides on it and keeps its motion sound playing |
| [`enemy_update_common.c`](../../../src/levels/14_aranos_prison/enemy_update_common.c) | Initializes the entity on its first frame, then handles the player coming close, damage and the state-2 update |
| [`entity_apply_corrected_pos.c`](../../../src/levels/14_aranos_prison/entity_apply_corrected_pos.c) | hands an active entity a corrected world position: when its state check passes, switches it to state 7 and copies the position into its state block |
| [`entity_start_launch_to_target.c`](../../../src/levels/14_aranos_prison/entity_start_launch_to_target.c) | Starts a launch toward a target: works out the aim direction and the speeds from the heights and ranges, and puts the object into state 0x16 |
| [`gfx_draw_flipbook_billboard.c`](../../../src/levels/14_aranos_prison/gfx_draw_flipbook_billboard.c) | Draws a four-corner billboard that shows one frame of a strip of pictures |
| [`gfx_draw_scrolling_surface_quad.c`](../../../src/levels/14_aranos_prison/gfx_draw_scrolling_surface_quad.c) | Draws a small textured quad at the object, picking a random texture scroll each frame |
| [`guard_is_defeated.c`](../../../src/levels/14_aranos_prison/guard_is_defeated.c) | Returns 1 when the moby is missing, dead, or has been flagged as finished, otherwise 0 |
| [`guard_update_common.c`](../../../src/levels/14_aranos_prison/guard_update_common.c) | Shared guard logic: sets up its stats on the first frame, then checks for the player getting close, damage and the path to the player |
| [`hero_find_aim_target_in_cone.c`](../../../src/levels/14_aranos_prison/hero_find_aim_target_in_cone.c) | Target selection: the nearest visible candidate in front of the player within the aim cone |
| [`hero_tether_beam_update.c`](../../../src/levels/14_aranos_prison/hero_tether_beam_update.c) | Updates the player's tether beam: picks up to two nearby targets and locks on, animates the two strands of the twenty-point rope, stops it where it hits something, applies hits to the locked targets and spawns sparks and glows at both ends |
| [`level_init_record_table.c`](../../../src/levels/14_aranos_prison/level_init_record_table.c) | Sets up the level's table of ten records from a template and refreshes each active entry; Builds four scaled and rotated rows and moves them by the given transform |
| [`mat_build_basis_from_vecs.c`](../../../src/levels/14_aranos_prison/mat_build_basis_from_vecs.c) | Builds a set of three axis vectors (a rotation basis) from two input vectors and a fixed direction |
| [`menu_fill_selection_entries.c`](../../../src/levels/14_aranos_prison/menu_fill_selection_entries.c) | Fills the menu entry list from the table of unlocked ids, then finds which entry is currently selected and stores its index |
| [`moby_clear_dead_linked.c`](../../../src/levels/14_aranos_prison/moby_clear_dead_linked.c) | Forgets any of the four linked mobys that have died or run out of health |
| [`moby_copy_pos_rot.c`](../../../src/levels/14_aranos_prison/moby_copy_pos_rot.c) | Copies the position and the rotation out of an object into two separate vectors |
| [`moby_get_or_create_linked.c`](../../../src/levels/14_aranos_prison/moby_get_or_create_linked.c) | Returns the helper moby linked to this one, creating a new one (class 4418) if it is missing or dead |
| [`moby_turn_by_damped_angle.c`](../../../src/levels/14_aranos_prison/moby_turn_by_damped_angle.c) | Turns the object by a damped amount toward its wanted angle and returns how much turn is left |
| [`moby_update_keyframe_span_blend.c`](../../../src/levels/14_aranos_prison/moby_update_keyframe_span_blend.c) | Blends two numbers on a linked object based on how far its position has moved between two key points |
| [`part_rebuild_lightning_bolt.c`](../../../src/levels/14_aranos_prison/part_rebuild_lightning_bolt.c) | Rebuilds a lightning bolt along its path: each point gets a random jitter (core), a copy of it is displaced by a travelling wave (wave), and every second segment spawns a spark effect |
| [`swing_apply_to_object.c`](../../../src/levels/14_aranos_prison/swing_apply_to_object.c) | Applies the swing angle to the object: turns its rotation, moves it around its pivot point and carries along anything riding on it |
| [`update_launch_volume.c`](../../../src/levels/14_aranos_prison/update_launch_volume.c) | Pushes group members and the player up through the launch volume when they step into it |
| [`update_prison_actor_state.c`](../../../src/levels/14_aranos_prison/update_prison_actor_state.c) | Updates the actor's animation, movement phases and hit response |
