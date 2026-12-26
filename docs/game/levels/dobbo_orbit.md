# Dobbo Orbit (level 22)

The moon of Dobbo. The hero is Clank as a giant and fights flying enemies.

The code is in [`src/levels/22_dobbo_orbit/`](../../../src/levels/22_dobbo_orbit) (20 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Enemies in the Monsterpedia

| Name | Class | Placed |
|---|---|---|
| Attack-Copter | 3805 | 25 |

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 1523 | [`charged_shot_update`](../../../src/levels/22_dobbo_orbit/charged_shot_update.c) | Per-frame update of a charged energy shot. | made by code |
| 2668 | [`moby_init_flags_advance_state`](../../../src/levels/22_dobbo_orbit/moby_init_flags_advance_state.c) | Sets two flag bits on the object when it first appears, then moves it to state 1. | 13 |
| 3254 | [`text_show_message_clear_flag`](../../../src/levels/22_dobbo_orbit/projectile_update_bouncing.c) | Shows the message effect for this object and clears one of its flags. | 12 |
| 3534 | [`text_show_message_sound_clear_flag`](../../../src/levels/22_dobbo_orbit/projectile_update_bouncing.c) | Shows the message effect with sound for this object and clears one of its flags. | 17 |
| 3805 | [`flying_l22_enemy_update`](../../../src/levels/22_dobbo_orbit/flying_enemy_update.c) | **Attack-Copter**. Per-frame update of a flying enemy. It chases and attacks the hero, dodges, and breaks off with a burst when it hits something. | 25 |
| 3950 | [`item_l22_give_trigger_update`](../../../src/levels/22_dobbo_orbit/item_give_trigger_update.c) | Update for a trigger object that waits for the hero, checks the needed items, then plays a message and hands out its item or event. | 1 |
| 4495 | [`homing_l22_shot_update`](../../../src/levels/22_dobbo_orbit/homing_shot_update.c) | Updates a homing shot: steers it toward its target moby or point and leaves a trail. It explodes and damages when it hits something, and is removed without that when its timer runs out or it goes below zero on any axis. | made by code |
| 4496 | [`UpdateChargedProjectile`](../../../src/levels/22_dobbo_orbit/update_charged_projectile.c) | Updates the charge-up shot: while charged it gathers sparks and a glow, then fires and flies forward, hitting things and spawning light and sparkles until it expires. | made by code |
| 4827 | [`moby_wait_no_active_trigger_event`](../../../src/levels/22_dobbo_orbit/moby_wait_no_active_trigger_event.c) | Starts in the idle state, then waits until no other object of class 3389 is still active before it fires the one-time event. | 1 |
| 4922 | [`timer_trigger_update`](../../../src/levels/22_dobbo_orbit/timer_trigger_update.c) | Sets up a timer on first run, then resets it to 0x708 (1800 frames) and calls a helper when a condition is met. | 1 |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 637 | [`proximity_effect_update`](../../../src/levels/shared/gameplay/objects/mask_is_single_bit_set_and_valid.c) | Per-frame update for moby class 637: when the player is close, it starts an effect on this object. | 1 |
| 2489 | [`spark_lane_update`](../../../src/levels/shared/gameplay/objects/mask_is_single_bit_set_and_valid.c) | Per-frame update for moby class 2489: sets up four flickering lanes, reacts to the player being near, throws sparks and pulses its colour. | 1 |
| 2729 | [`moby_trigger_explosion`](../../../src/levels/shared/gameplay/objects/mask_is_single_bit_set_and_valid.c) | Runs the explosion routine for the object and makes it fully visible. | 127 |
| 3174 | [`rotating_parts_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Updates an object made of several parts that spin, and keeps its parts turning. | 2 |
| 3389 | [`barrier_pieces_update`](../../../src/levels/shared/gameplay/objects/barrier_pieces_update.c) | Per-frame update for moby class 3389: finds the nearby group of level pieces, spawns layered copies of it, swaps pieces for solid objects when they are hit, and cleans up at the end. | 124 |
| 3595 | [`space_ship_update`](../../../src/levels/shared/vehicles/space_ship_update.c) | Updates the player's ship (moby class 3595) every frame in the space combat level. | 1 |
| 3712 | [`giant_clank_pad_update`](../../../src/levels/shared/hero/giant_clank_pad_update.c) | **Giant Clank Pad** \*. Update for the Giant Clank Pad (moby class 3712). It throws dust puffs while it waits and works as a pad you step on. | 1 |

## Other files

| File | What is in it |
|---|---|
| [`flying_enemy_update_states.c`](../../../src/levels/22_dobbo_orbit/flying_enemy_update_states.c) | State machine of a flying enemy |
| [`gadget_update_lock_on_tether.c`](../../../src/levels/22_dobbo_orbit/gadget_update_lock_on_tether.c) | Updates the lock-on tether every frame: it picks up to two targets, bends the chain of points toward them, and creates the glow and sparks |
| [`hero_apply_hazard_contact.c`](../../../src/levels/22_dobbo_orbit/hero_apply_hazard_contact.c) | Called when the hero touches a hazard object |
| [`hero_update_state_machine.c`](../../../src/levels/22_dobbo_orbit/hero_update_state_machine.c) | Counts one more occurrence of statistic `index`: adds 1 to its count (stopping at 0xFFFF), moves its time forward to the current frame counter, and sets the current map's bit, plus bit 31, in its level mask; Runs one frame of the hero's current state (the id at 0x2294 of the hero block): reads the pad, steers, sets speed and velocity, picks animations and spawns sounds, particles and hits |
| [`menu_init_level_select_rows.c`](../../../src/levels/22_dobbo_orbit/menu_init_level_select_rows.c) | Fills in the rows of a level-select menu in level order and sets the menu to the currently chosen entry |
| [`moby_call_with_zero_vector.c`](../../../src/levels/22_dobbo_orbit/moby_call_with_zero_vector.c) | Calls a helper on the object with a zeroed 16-byte vector |
| [`moby_is_counter_below_limit.c`](../../../src/levels/22_dobbo_orbit/moby_is_counter_below_limit.c) | Tells whether a stored counter is below a limit read from the owner object |
| [`part_update_scrolling_effect.c`](../../../src/levels/22_dobbo_orbit/part_update_scrolling_effect.c) | scrolls the effect's phase, spawns three particles around it, and once the phase passes the limit emits three more through the shared emitter with the local direction {0, 0, 0, 1} |
| [`ride_update_camera_control.c`](../../../src/levels/22_dobbo_orbit/ride_update_camera_control.c) | Camera control for a ride |
| [`text_show_message_at_moby.c`](../../../src/levels/22_dobbo_orbit/text_show_message_at_moby.c) | Shows a text message at the object and starts its effect. Does nothing if the object has no target |
| [`weapon_find_best_aim_target.c`](../../../src/levels/22_dobbo_orbit/weapon_find_best_aim_target.c) | Picks the best thing for the weapon to aim at: the closest visible target inside the aiming cone |
