# Damosel Orbit (level 23)

The moon of Damosel. The hero is Clank as a giant and fights the boss that is called Mothership Boss in the data.

The code is in [`src/levels/23_damosel_orbit/`](../../../src/levels/23_damosel_orbit) (78 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## The mothership (3967)

`mothership_boss_part_update`. The mothership flies around the small moon and drops robots on it. It keeps off the ground by
steps of height (`mothership_relatch_second_measure`).

| State | What it does | Goes on when |
|---|---|---|
| 1, 3 | the start: flies to its first point | it is nearer than 10 metres: 7 |
| 7 | flies around the moon, at another distance from the hero every 480 ticks | few robots are left and its wait is over: 8; its hatch is gone: 6 |
| 8 | goes to the right distance to land | it is within 6 metres of that: 9 |
| 9 | goes down, opens, and puts 4 robots under its joints 30 to 33 | its timer is over: 10 |
| 10 | goes up again | it is high enough: 11 |
| 11 | fires its guns 4 times | done: 13 if the hero can be hit, else 7 |
| 13 to 15 | a longer attack with its own sound | 40 ticks each: 7 |
| 6 | without its hatch: flies to its last place | it is there: 16 |
| 16, 12 | stays there, fires 4 times, and has an energy barrier around it when the hero is near | |
| 20 | dead; the hero stops his jump and his charged shot | |

The robots are 25 mobys that are used again and again (`g_mothership_crowd_mobys`).

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 1523 | [`UpdateChargedBlast`](../../../src/levels/23_damosel_orbit/update_charged_blast.c) | Updates a charged blast: while charging it gathers sparks and a glow, then it flies forward, leaves trails, and ends on hitting something or leaving the map. | made by code |
| 2021 | [`enemy_update_state_machine`](../../../src/levels/23_damosel_orbit/enemy_update_state_machine.c) | Per-frame update of the boss-like enemy: checks the hero distance and facing, then runs its state machine (idle, chase, attack, charge, hurt) and finishes with the shared timers. | 25 |
| 3950 | [`item_give_trigger_update_l23`](../../../src/levels/23_damosel_orbit/item_give_trigger_update.c) | Updates a trigger that waits for the hero, checks its requirements, then gives out its item, message or event and removes itself. | 1 |
| 3967 | [`mothership_boss_part_update`](../../../src/levels/23_damosel_orbit/mothership_boss_part_update.c) | **Mothership Boss Part** \*. Per-frame update of the Mothership Boss Part (moby class 3967): reads the hero, runs the state machine and keeps its attached parts in place. | 1 |
| 4495 | [`homing_shot_update_l23`](../../../src/levels/23_damosel_orbit/homing_shot_update.c) | Per-frame update of a homing shot. It steers toward its target, leaves a spark trail, and blows up when it hits something or flies out of the level. | made by code |
| 4496 | [`UpdateChargedProjectileEffects`](../../../src/levels/23_damosel_orbit/update_charged_projectile_effects.c) | Per-frame update of a charged shot. While charging it gathers sparks and light, then it flies forward, hurts what it touches, and disappears at the edge of the level. | made by code |
| 4524 | [`ribbon_trail_update`](../../../src/levels/23_damosel_orbit/ribbon_trail_update.c) | Per-frame update of a ribbon trail. It follows its start point, redraws the ribbon, and removes itself when it leaves the level or runs out of time. | made by code |
| 4575 | [`slot_effect_update`](../../../src/levels/23_damosel_orbit/slot_effect_update.c) | Per-frame update of an effect object. It picks its strength from the distance to the camera and removes itself when it is done. | made by code |
| 4623 | [`boss_part_update`](../../../src/levels/23_damosel_orbit/directed_shot_create.c) | Per-frame update of the boss part object: runs its main update, then counts a frame. | 1 |
| 4656 | [`flying_shot_update_l23`](../../../src/levels/23_damosel_orbit/flying_shot_update.c) | Per-frame update of a flying shot. It checks what the shot hits, plays hit effects and removes it, or moves it on and turns it. | made by code |
| 4663 | [`fast_shot_update`](../../../src/levels/23_damosel_orbit/fast_shot_update.c) | Per-frame update of a fast flying shot. It moves, hits things, plays hit effects and removes itself after a short time. | made by code |
| 4689 | [`effect_controller_update`](../../../src/levels/23_damosel_orbit/boss_is_fight_state_four.c) | Per-frame update of the effect controller object. It sets up on the first frame, runs the active effect, and stops the looping sounds when they are no longer needed. | 1 |
| 4690 | [`counter_effect_update`](../../../src/levels/23_damosel_orbit/boss_is_fight_state_four.c) | Per-frame update of a small effect object. It runs the effect while the boss fight is active and counts frames. | 1 |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 637 | [`proximity_effect_update`](../../../src/levels/shared/gameplay/objects/mask_is_single_bit_set_and_valid.c) | Per-frame update for moby class 637: when the player is close, it starts an effect on this object. | 1 |
| 3389 | [`barrier_pieces_update`](../../../src/levels/shared/gameplay/objects/barrier_pieces_update.c) | Per-frame update for moby class 3389: finds the nearby group of level pieces, spawns layered copies of it, swaps pieces for solid objects when they are hit, and cleans up at the end. | 120 |
| 3966 | [`cam_update_swingshot`](../../../src/levels/shared/camera/cam_follow_run_frame.c) | Runs the two camera setup steps on the same camera. | 10 |
| 4627 | [`moby_trigger_explosion`](../../../src/levels/shared/gameplay/objects/mask_is_single_bit_set_and_valid.c) | Runs the explosion routine for the object and makes it fully visible. | 196 |

## Other files

| File | What is in it |
|---|---|
| [`boss_drift_along_path.c`](../../../src/levels/23_damosel_orbit/boss_drift_along_path.c) | Moves the boss along its path toward the next point, reverses or picks a new path at the ends, and eases it back toward the middle |
| [`boss_find_nearest_path_point.c`](../../../src/levels/23_damosel_orbit/boss_find_nearest_path_point.c) | copies the entry nearest to arg1 among the objects the measured slots name into arg0 |
| [`boss_part_handle_hit.c`](../../../src/levels/23_damosel_orbit/boss_part_handle_hit.c) | Handles hits on the boss part |
| [`boss_pick_random_spawn_point.c`](../../../src/levels/23_damosel_orbit/boss_pick_random_spawn_point.c) | Picks a random path point that is far enough from the hero and stores it as a spawn position |
| [`boss_pick_strongest_generator.c`](../../../src/levels/23_damosel_orbit/boss_pick_strongest_generator.c) | Stores the index of the live slot with the greatest measure above the threshold (or -1) |
| [`boss_raise_stat_by_step.c`](../../../src/levels/23_damosel_orbit/boss_raise_stat_by_step.c) | Raises one of three level values by its step and clamps it to its limit |
| [`boss_turn_gun_toward_target.c`](../../../src/levels/23_damosel_orbit/boss_turn_gun_toward_target.c) | Turns the gun joint toward its target, or keeps it turning while a shot is active |
| [`boss_update_damage_phases.c`](../../../src/levels/23_damosel_orbit/boss_update_damage_phases.c) | Move through the encounter's damage phases, detaching pieces and spawning debris |
| [`boss_update_effect_pools.c`](../../../src/levels/23_damosel_orbit/boss_update_effect_pools.c) | Refresh the active effect pools, then choose a new free spawn position |
| [`cam_play_effect_on_target.c`](../../../src/levels/23_damosel_orbit/cam_play_effect_on_target.c) | Plays a camera or hero effect on a target, either with extra settings or without |
| [`cam_update_control_zone.c`](../../../src/levels/23_damosel_orbit/cam_update_control_zone.c) | Controls the camera while the player is in this zone: it blends the camera distance and angles by how far the player has moved, and hands the camera back when the player leaves |
| [`child_update_orientation.c`](../../../src/levels/23_damosel_orbit/child_update_orientation.c) | Turns the helper object to face the right way each frame, twisting it by a timed amount |
| [`counter_effect_init_position.c`](../../../src/levels/23_damosel_orbit/counter_effect_init_position.c) | Sets up the object the first time it runs: places it at a fixed spot and starts its first state |
| [`draw_colored_ribbon_with_halo.c`](../../../src/levels/23_damosel_orbit/draw_colored_ribbon_with_halo.c) | Draws the narrow ribbon and its camera-facing halo along the point chain |
| [`draw_encounter_hud.c`](../../../src/levels/23_damosel_orbit/draw_encounter_hud.c) | Screen-space y coordinates take an extra offset in display mode 1; Rounds a screen y coordinate to a pixel, first adding `unit` when the display mode equals `one`; Scales a y coordinate for the display, rounds it to a pixel and adds offset in display mode 1; and 3 more functions |
| [`effect_controller_init_link_table.c`](../../../src/levels/23_damosel_orbit/effect_controller_init_link_table.c) | Sets up the controller object the first time it runs |
| [`enemy_handle_hit_sparks.c`](../../../src/levels/23_damosel_orbit/enemy_handle_hit_sparks.c) | Handles hits on this object: loses health, plays hit effects, and throws out sparks as it gets more damaged |
| [`enemy_probe_ahead_point.c`](../../../src/levels/23_damosel_orbit/enemy_probe_ahead_point.c) | Fires a ray ahead of the enemy; on a hit it picks a new point to move toward next to the wall and returns 1 |
| [`enemy_relocate_near_hero.c`](../../../src/levels/23_damosel_orbit/enemy_relocate_near_hero.c) | Moves the enemy to a random spot near the hero and restarts its attack. The spawn counters go up by one |
| [`enemy_reset_calm.c`](../../../src/levels/23_damosel_orbit/enemy_reset_calm.c) | Puts the enemy and its helper object back to their calm starting state and resets its health timer |
| [`enemy_snap_to_ground.c`](../../../src/levels/23_damosel_orbit/enemy_snap_to_ground.c) | Starts the walking animation when needed, and optionally drops the enemy onto the ground below it |
| [`energy_effect_update_scrolling.c`](../../../src/levels/23_damosel_orbit/energy_effect_update_scrolling.c) | Per-frame update of a scrolling energy effect |
| [`fast_shot_create_child.c`](../../../src/levels/23_damosel_orbit/fast_shot_create_child.c) | Creates a second kind of child shot with a particle trail, launched from a parent object in a given direction |
| [`flying_enemy_init_and_update.c`](../../../src/levels/23_damosel_orbit/flying_enemy_init_and_update.c) | Sets up this flying enemy on its first frame (stats, speeds, a helper object), then each frame scales it, keeps its helper object in step and checks if it should die near the boss spot |
| [`flying_shot_create_child.c`](../../../src/levels/23_damosel_orbit/flying_shot_create_child.c) | Creates a child shot with a particle trail, launched from a parent object in a given direction |
| [`follow_waypoint_path.c`](../../../src/levels/23_damosel_orbit/follow_waypoint_path.c) | Advance the selected path segment and send its displacement to the object |
| [`gadget_update_lock_on_tether.c`](../../../src/levels/23_damosel_orbit/gadget_update_lock_on_tether.c) | Updates the lock-on tether: picks up to two targets near the aim direction, then hangs and animates the chain of points, glow spots and sparks between the hand and the targets |
| [`gfx_draw_fading_glowing_beam.c`](../../../src/levels/23_damosel_orbit/gfx_draw_fading_glowing_beam.c) | Draws a fading glowing beam with scrolling texture and a bright spot at its end |
| [`gfx_draw_glowing_beam.c`](../../../src/levels/23_damosel_orbit/gfx_draw_glowing_beam.c) | Draws a glowing beam with scrolling texture and a bright spot at its end |
| [`gfx_draw_pulsing_beam.c`](../../../src/levels/23_damosel_orbit/gfx_draw_pulsing_beam.c) | Makes the beam strength swing up and down, then draws a glowing beam strip between the enemy and its helper object |
| [`gfx_draw_spinning_quad_table.c`](../../../src/levels/23_damosel_orbit/gfx_draw_spinning_quad_table.c) | Advances the spin angle and pulsing alpha, then draws the 40 quads of the level's quad table, oriented with the boss moby and lifted along its up axis |
| [`gfx_draw_spinning_star_quads.c`](../../../src/levels/23_damosel_orbit/gfx_draw_spinning_star_quads.c) | updates the spin state at +0x68 and draws 72 quads of four corners each (corner positions from one table, uv from another; the colour and two GS words sit in the packet), the packet's matrix being the object's rotation rows turned about the spin angle |
| [`hero_apply_contact_push.c`](../../../src/levels/23_damosel_orbit/hero_apply_contact_push.c) | Checks whether the hero touched a hit object and, if asked, pushes the hero away and plays the hit reaction |
| [`hero_draw_trail_ribbons.c`](../../../src/levels/23_damosel_orbit/hero_draw_trail_ribbons.c) | releases the held handle, spawns a new one from jittered values, updates the globals, then draws one quad for every live entry of the 72-entry table, tilted by the spin state |
| [`hero_launch_hit_effect.c`](../../../src/levels/23_damosel_orbit/hero_launch_hit_effect.c) | Works out a push direction from the hero's position and facing, then launches a hit effect that way and plays its sound |
| [`hero_spawn_trail_effect.c`](../../../src/levels/23_damosel_orbit/hero_spawn_trail_effect.c) | Refreshes the sound handle, builds a rotation from the state's matrix rows and the roll angle, picks the next slot of the 15-entry ring, rewrites the slot's two edge vectors from the edge table and starts the effect object with them |
| [`hero_update_state_machine.c`](../../../src/levels/23_damosel_orbit/hero_update_state_machine.c) | Counts one more event for progress statistic `index` (the count stops at 0xFFFF), records the latest frame time it happened, and marks the current level in its level mask (the top bit is always set); Runs the hero's whole per-frame behaviour: picks the code for the current hero state (walking, jumping, swinging, hurt, and so on) and moves the hero |
| [`is_path_clear.c`](../../../src/levels/23_damosel_orbit/is_path_clear.c) | Checks that nothing solid blocks the straight route from the enemy to its target, stepping along it |
| [`mothership_advance_scan_slot.c`](../../../src/levels/23_damosel_orbit/mothership_advance_scan_slot.c) | Reading the slot through an accessor matters: its inlined block stays at the top of the rotated while loop, so cse1 does not merge the loop's table base with the pre-test's and retail's separate loop copy is kept; Advances the current slot round-robin to the next one not yet spent (-1), giving up after a full turn |
| [`mothership_check_clear_path.c`](../../../src/levels/23_damosel_orbit/mothership_check_clear_path.c) | Walks from one point to another over the planet surface in small steps and says whether nothing blocks the way |
| [`mothership_fire_gun_at_target.c`](../../../src/levels/23_damosel_orbit/mothership_fire_gun_at_target.c) | Fires a shot from the gun joint at the next target in the ring, starts the beam effect and plays its sound |
| [`mothership_fire_weapon.c`](../../../src/levels/23_damosel_orbit/mothership_fire_weapon.c) | Fires the encounter weapon when it is ready: spawns the burst or the explosion shot and plays its sound |
| [`mothership_is_held.c`](../../../src/levels/23_damosel_orbit/mothership_is_held.c) | Says whether the boss has its "held" flag set; Turns two boss joints a little each frame, starting their effects first if needed; Spawns hit sparks on the thing that was hit (more if it is the hero) and plays a sound unless it is a shield; and 17 more functions |
| [`mothership_link_touching_path_ends.c`](../../../src/levels/23_damosel_orbit/mothership_link_touching_path_ends.c) | For each pair of distinct lists among the 47 slots, measures the four distances between their first and last points |
| [`mothership_pick_nearest_path_point.c`](../../../src/levels/23_damosel_orbit/mothership_pick_nearest_path_point.c) | Finds the point, over the 47 listed path pieces, nearest to a probe point 4 units from the moby on its far side from the hero |
| [`mothership_project_point_onto_surface.c`](../../../src/levels/23_damosel_orbit/mothership_project_point_onto_surface.c) | Moves a point onto the round planet surface, at the given height above it |
| [`mothership_spawn_field_beam_segments.c`](../../../src/levels/23_damosel_orbit/mothership_spawn_field_beam_segments.c) | Lays three beam segments between two points around the planet, creating each beam effect only once |
| [`mothership_tick_timers.c`](../../../src/levels/23_damosel_orbit/mothership_tick_timers.c) | Refreshes two measured state pairs and advances the two counters under their limits; Collects the set bits of the mask whose index the shared predicate accepts; Returns 0 when bit arg of the slot's first mask is set; otherwise tests the second mask and returns the slot's count minus one; and 11 more functions |
| [`mothership_update.c`](../../../src/levels/23_damosel_orbit/mothership_update.c) | Initialize the encounter objects and refresh their shared presentation state |
| [`mothership_update_energy_barrier.c`](../../../src/levels/23_damosel_orbit/mothership_update_energy_barrier.c) | Update the radial field, its linked effects and player contact response |
| [`mothership_update_gun_pick_target.c`](../../../src/levels/23_damosel_orbit/mothership_update_gun_pick_target.c) | Updates the gun: follows its joint, ends the shot when the timer runs out, and picks the nearest visible target to fire at |
| [`mothership_update_shield_fade.c`](../../../src/levels/23_damosel_orbit/mothership_update_shield_fade.c) | Advances the three-phase transition and updates its state vectors |
| [`part_spawn_random_path_effects.c`](../../../src/levels/23_damosel_orbit/part_spawn_random_path_effects.c) | Picks seven random points along the paths and spawns an effect at each of them |
| [`projectile_update_bouncing.c`](../../../src/levels/23_damosel_orbit/projectile_update_bouncing.c) | Moves a flying projectile one step, checks what it hits, and on impact bounces it or bursts it into sparks |
| [`ribbon_trail_create.c`](../../../src/levels/23_damosel_orbit/ribbon_trail_create.c) | Creates a ribbon trail object that follows a start point and aims at a target point |
| [`select_masked_encounter_target.c`](../../../src/levels/23_damosel_orbit/select_masked_encounter_target.c) | Picks one of the targets whose bits are set in the mask: at random, or the one nearest, farthest or best aligned, and latches its side and result in the state |
| [`shell_update_thrown.c`](../../../src/levels/23_damosel_orbit/shell_update_thrown.c) | Moves a thrown shell one step, checks what it hits, and on impact makes it bounce or burst; Updates two timers of an object and counts its frame age up (stopping at the limit); Plays animation anim_id on the moby (bit 0 of target_bits) and/or on the linked moby held at pvars+0x2A0 (bit 1). arg2, arg3 and arg5 are ignored; and 10 more functions |
| [`shot_update_hit_check.c`](../../../src/levels/23_damosel_orbit/shot_update_hit_check.c) | Checks if a shot has hit something |
| [`slot_effect_create.c`](../../../src/levels/23_damosel_orbit/slot_effect_create.c) | Creates an effect object in one of five free slots, if any is free |
| [`spawn_tracking_effect.c`](../../../src/levels/23_damosel_orbit/spawn_tracking_effect.c) | Creates a homing shot |
| [`tether_update_glow.c`](../../../src/levels/23_damosel_orbit/tether_update_glow.c) | Updates the tether glow of an object: starts its effect once, then advances the glow angle each frame; Starts an object: sets its look and size according to its initial state, then runs the shared setup; in state 8, with the flag at 0x001B36B0 clear, the object drawn and the half-word at +0x324 of its state set: compares the normalised offset from g_hero_position with the vector at +0xC0 of the object g_hero_position holds at +0x2210, and within the threshold hands back the float at +0x27C |
| [`trail_build_curve_points.c`](../../../src/levels/23_damosel_orbit/trail_build_curve_points.c) | Builds the curved path a trail follows from the object to its target, stored as five points |
| [`update_aim_turn.c`](../../../src/levels/23_damosel_orbit/update_aim_turn.c) | Update the aiming direction and its signed turn rate |
| [`update_path_following.c`](../../../src/levels/23_damosel_orbit/update_path_following.c) | Steers the enemy along its path nodes toward its target, dodging sideways when blocked and stopping to wait when it must |
| [`update_shield_hits_and_strength.c`](../../../src/levels/23_damosel_orbit/update_shield_hits_and_strength.c) | the boss shield: while it is down, takes the hits of the shots that reach it; while it is up, sums the strength of the live generators into the shield measure |
| [`weapon_find_best_aim_target.c`](../../../src/levels/23_damosel_orbit/weapon_find_best_aim_target.c) | Target selection: the nearest visible candidate in front of the player within the aim cone |
