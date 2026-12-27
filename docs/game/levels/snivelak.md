# Snivelak: Thug HQ (level 16)

The headquarters of Thugs-4-Less. The level ends with the fight against the leader in a giant robot.

The code is in [`src/levels/16_snivelak/`](../../../src/levels/16_snivelak) (73 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Missions

| Mission | In the list when | Done when |
|---|---|---|
| Rescue Angela | from the start | the player has the coordinates of Smolg (level 17) |

## Enemies in the Monsterpedia

| Name | Class | Placed |
|---|---|---|
| Thugs-4-Less Elite Henchman | 3747 | 34 |
| Thugs-4-Less Brute, Class II | 3748 | 13 |
| Megacorp Hover Tank v2.0 | 3893 | 4 |
| Attack-Copter | 3771 | 7 |

## The boss in the giant robot (3961)

`snivelak_update`. The robot has a body and two arms that are mobys of their own. Scene 132 starts the fight. If the player
dies, `g_game_flag_table[PROGRESS_SNIVELAK_SCENE_SEEN]` remembers that the scene was seen.

| State | What it does | Goes on when |
|---|---|---|
| 2 | walks to a point | it is nearer than 32 metres: 3 |
| 3 | stands and fires from its body | the hero jumps on a pad: 6; the point is far: 2; the hero is near: 5; it has to turn: 4; 900 ticks: 11 |
| 4 | turns | it looks at the hero |
| 5 | fires at a hero who stands at its feet (nearer than 12 metres) | he is more than 16 metres away |
| 6 | looks up at the hero in the air | the animation is over |
| 7, 8 | goes to a point and hits; stays there | 300 ticks: next point |
| 9 | gets up | 10 with more than 55% health, else 10 or 13 |
| 10 | walks to one of the things that can be broken | it is there: 12 breaks it, 11 shoots at it |
| 11 | aims and shoots | the target is broken or the time is over |
| 12 | hits it with an arm, at frames 40 to 42 | the animation is over |
| 13 | flies up; may take a rock with it | it is 20 metres up: 14 with a rock, 15 without |
| 14 | throws the rock | the animation is over |
| 15 | lobs shots from the air | 180 ticks |
| 16 | falls to the ground | it has landed |
| 17 to 19 | dead: explosions, the picture fades, then scene 133, movie 17 and scene 134 | |

The rock comes from the left and the right side; each side can be used once (`leftUsed`, `rightUsed`).

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 2024 | [`moby_restart_anim_when_ready`](../../../src/levels/16_snivelak/moby_restart_anim_when_ready.c) | Restarts the object's animation once it is in state 1 and its ready flag is set. | made by code |
| 2043 | [`lightning_beam_update_l16`](../../../src/levels/16_snivelak/lightning_beam_update.c) | Runs the timed states of the lightning beam object and keeps its sound effect linked. | 48 |
| 3122 | [`hero_pull_and_hurt_on_contact`](../../../src/levels/16_snivelak/hero_pull_and_hurt_on_contact.c) | Pulls the hero to this object and hurts him when he is in range. | 1 |
| 3322 | [`UpdateImpactProjectile`](../../../src/levels/16_snivelak/update_impact_projectile.c) | Moves a flying shot and removes it with a burst when it hits something or times out. | made by code |
| 3699 | [`sinking_platform_update_l16`](../../../src/levels/16_snivelak/sinking_platform_update.c) | After being triggered, slowly sinks the object for a short time and then stops. | 13 |
| 3711 | [`swinging_arm_update_l16`](../../../src/levels/16_snivelak/swinging_arm_update.c) | Swings a lever-like part up and down in steps and keeps its child object attached. | 1 |
| 3717 | [`spawner_update_l16`](../../../src/levels/16_snivelak/moby_restart_anim_when_ready.c) | Shuts the object down in state 0, or fires off its effects once it is ready in state 1. | 6 |
| 3771 | [`UpdateSnivelakAimingAndDebris`](../../../src/levels/16_snivelak/update_snivelak_aiming_and_debris.c) | **Attack-Copter**. Both destruction exits are written out. Sched2 still sees DeleteMoby in the debris block, and its extra dependence decides that block's order; jump2 then merges the exits, so the early-out branches into the debris tail. | 7 |
| 3893 | [`UpdateSnivelakActivationAndDebris`](../../../src/levels/16_snivelak/update_snivelak_activation_and_debris.c) | **Megacorp Hover Tank v2.0**. Updates the object's activation states, death debris and timed aiming sequence. | 4 |
| 3918 | [`snivelak_missile_update`](../../../src/levels/16_snivelak/snivelak_missile_update.c) | Updates the boss's homing missile: it flies along a curved path, then explodes when it hits something or is shot. | made by code |
| 3961 | [`snivelak_update`](../../../src/levels/16_snivelak/snivelak_update.c) | This is the per-frame update of the Snivelak boss (moby class 3961). | 1 |
| 4334 | [`snivelak_turret_update`](../../../src/levels/16_snivelak/snivelak_turret_update.c) | Updates the turret the player can climb into: waiting, being used, aiming, firing and being destroyed. This is the per-frame update of moby class 4334. | 14 |
| 4336 | [`destructible_burst_update`](../../../src/levels/16_snivelak/destructible_burst_update.c) | Alternates its hit color, then emits the three configured destruction bursts. | 29 |
| 4337 | [`destructible_smoke_burst_update`](../../../src/levels/16_snivelak/destructible_smoke_burst_update.c) | Runs a destructible object: it smokes, then bursts into sparks and fire when destroyed, then keeps puffing for a while. | 64 |
| 4347 | [`UpdateSnivelakContactSparks`](../../../src/levels/16_snivelak/update_snivelak_contact_sparks.c) | Animate the emitter and spawn three sparks at the qualifying collision point. | 3 |
| 4348, 4349, 4350 | [`rotating_platform_update`](../../../src/levels/16_snivelak/rotating_platform_update.c) | Moves and turns a platform when its switch is on, and carries a linked object along with it. | 13 |
| 4356 | [`path_follower_update_l16`](../../../src/levels/16_snivelak/path_follower_update.c) | Moves an object along a path of points, waits, then walks back along the path in reverse. | 2 |
| 4359 | [`moby_activate_linked`](../../../src/levels/16_snivelak/moby_activate_linked.c) | runs the object's start-up state once and marks the four sub-objects it carries as alive | 1 |
| 4379 | [`snivelak_curved_projectile_update`](../../../src/levels/16_snivelak/snivelak_curved_projectile_update.c) | Blends three motion segments and finishes with the object's destruction effect. | made by code |
| 4398 | [`spinning_marker_update_l16`](../../../src/levels/16_snivelak/spinning_marker_update.c) | Runs a glowing marker that spins and pulses, and reports when the player or a shot touches it. | 5 |
| 4421 | [`trigger_box_update`](../../../src/levels/16_snivelak/moby_activate_linked.c) | next frame: arms the object once the shared render state names it, then hands its box to the collision pass | 1 |
| 4428 | [`rotation_cycle_update`](../../../src/levels/16_snivelak/turret_explode_into_debris.c) | Controls the timed rotation cycle and restores the original settings. | 4 |
| 4436 | [`UpdateCuboidTrigger`](../../../src/levels/16_snivelak/update_cuboid_trigger.c) | Waits for its linked object or trigger, then wakes the eight targets it lists. | 3 |
| 4450 | [`sweeping_laser_update`](../../../src/levels/16_snivelak/sweeping_laser_update.c) | Swings a laser beam between two points, plays its sound, and hurts whatever the beam touches. | 5 |
| 4533 | [`triggered_burst_update_l16`](../../../src/levels/16_snivelak/triggered_burst_update.c) | Waits for activation, emits a burst and removes the spent object. | 23 |
| 4701 | [`swing_to_angle_update`](../../../src/levels/16_snivelak/swing_to_angle_update.c) | Swings an object to a set angle with a bounce, then stops once it has settled. | 4 |
| 4798 | [`fragment_shockwave_update`](../../../src/levels/16_snivelak/fragment_shockwave_update.c) | Moves a fragment until impact and runs its fading shock-wave effect. | made by code |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 11 | [`megacorp_vendor_update`](../../../src/levels/shared/gameplay/objects/megacorp_vendor_update.c) | **Megacorp Vendor** \*. Updates the Megacorp Vendor: pulses its glow, and when the hero stands close and presses the button, starts the vendor menu. | 3 |
| 500, 501, 511, 512 | [`CrateUpdate`](../../../src/game/gameplay/crate_update.c) | **Crate** \*. Updates a crate each frame. It handles hits, breaking, detonating, and coming back after a while. | 113 |
| 803 | [`swingshot_node_update`](../../../src/levels/shared/gameplay/objects/swingshot_node_update.c) | **Swingshot Node** \*. Updates a Swingshot node moby: sets it up, aims it at the hero, shoots sparks, and re-arms it when its trigger turns on. | 7 |
| 805 | [`checkpoint_trigger_update`](../../../src/levels/shared/gameplay/level/checkpoint_trigger_update.c) | **Spawn Point** \*. Applies a regional activation trigger and records its checkpoint flags. | 3 |
| 832 | [`visibomb_missile_watcher_update`](../../../src/levels/shared/weapons/visibomb_missile_watcher_update.c) | Marks the object not drawable, finds the first object of the global list with id 0xAC and counts one more frame in the object's state; checks the sixteen-byte regions of the state against the target's position and releases the count as soon as one holds. | 1 |
| 1134 | [`platinum_bolt_update`](../../../src/levels/shared/gameplay/objects/platinum_bolt_update.c) | **Platinum Bolt** \*. Updates the Platinum Bolt: it floats and spins, throws off sparkles, and is collected when the hero touches it. | 1 |
| 2329 | [`cam_override_moby_update`](../../../src/levels/shared/gameplay/objects/cam_override_moby_update.c) | Starts the settings override when the player gets close and its condition is met, and undoes it again when the condition stops being true. | 3 |
| 2366 | [`UpdateOceanWaterSheet`](../../../src/levels/shared/effects/update_ocean_water_sheet.c) | Per-frame update of a water sheet moby: sets up its layer offsets on the first call, tells the hero state whether the sheet's water applies to him, scrolls the two texture layers with camera motion and time, bobs the surface on a 360-frame sine and registers the draw callback. | 1 |
| 2480, 4747, 4928 | [`lamp_controller_update`](../../../src/levels/shared/math/math_random_curved_scale.c) | State machine of the controller object that owns a group id list. | 16 |
| 3168 | [`teleporter_update_l02`](../../../src/levels/shared/gameplay/objects/teleporter_update_2.c) | **Teleporter** \*. Run the control's activation, orbit and captured-object transition states. | 2 |
| 3171 | [`collectible_pickup_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Updates a collectible pickup: when the player touches it, it is marked as collected and the counters go up. | 3 |
| 3206 | [`enemy_update_explode`](../../../src/levels/shared/gameplay/level/level_list_add_key.c) | Keeps an enemy object alive, and when its health runs out makes a small explosion and removes it. | 5 |
| 3207 | [`decaying_enemy_update`](../../../src/levels/shared/enemies/decaying_enemy_update.c) | Updates an enemy that loses health over time, and makes a small explosion and removes it when its health runs out. | 4 |
| 3253 | [`flashing_ring_update`](../../../src/levels/shared/gameplay/objects/megacorp_vendor_logo_update.c) | Updates a ring moby: it lifts out of the ground, flashes between two colors while active, then resets. | 9 |
| 3305 | [`color_fade_update_l00`](../../../src/levels/shared/moby/moby_pulse_axis_scale.c) | Fades a group of lights or objects between two colors over time, and passes the new color to every object in the group. | 5 |
| 3334 | [`scrolling_texture_update_l09`](../../../src/levels/shared/render/scrolling_texture_update.c) | Update for moby class 3334. Slowly scrolls the texture offsets of its table entry so the surface appears to move. | 1 |
| 3546 | [`switch_update_l06`](../../../src/levels/shared/gameplay/objects/switch_update.c) | Updates a switch moby (class 3546): works out if it is on, and when that changes it tells the linked objects. | 2 |
| 3747 | [`guard_update_l13`](../../../src/levels/shared/enemies/guard_update.c) | **Thugs-4-Less Elite Henchman**. The per-frame update of the level-13 guard: the action states (+0x95) first, then the animation states (+0x20), then the shared timer update. | 34 |
| 3748 | [`guard_alt_update`](../../../src/levels/shared/enemies/guard_alt_update.c) | **Thugs-4-Less Brute, Class II**. Updates the guard moby of class 3748 (see the comment above). | 13 |
| 3845 | [`UpdateTargetedHeroLauncher`](../../../src/levels/shared/hero/update_targeted_hero_launcher.c) | Updates a launch pad (moby class 3845): it picks up the player, flings them toward a target, fades, and plays its looping sound. | 23 |
| 3960 | [`moby_noop_l03`](../../../src/levels/shared/moby/moby_place_held_object.c) | Does nothing. | 1 |
| 4407 | [`light_controller_update`](../../../src/levels/shared/effects/light/light_controller_update.c) | A light controller. | 5 |
| 4548 | [`nanotech_upgrade_update`](../../../src/levels/shared/gameplay/objects/nanotech_upgrade_update.c) | **Nanotech Upgrade** \*. Updates the Nanotech Upgrade pickup (moby class 4548). | 1 |
| 4810 | [`one_shot_trigger_update`](../../../src/levels/shared/weapons/shots/one_shot_trigger_update.c) | Update for the moby class 4810 trigger. Once the level counter is high enough in the right level, it sets a story flag and plays the one-time event. | 1 |
| 4853 | [`moby_update_via_shared_handler`](../../../src/levels/shared/gameplay/objects/stub_nop_3.c) | Update handler that just calls the shared update. | 1 |

## Other files

| File | What is in it |
|---|---|
| [`boss_turret_update.c`](../../../src/levels/16_snivelak/boss_turret_update.c) | Updates the boss turret each frame: animates it and shoots at the hero when he is lined up |
| [`cam_update_turret_follow.c`](../../../src/levels/16_snivelak/cam_update_turret_follow.c) | Moves the camera to sit behind the turret, following the way the turret faces |
| [`cam_update_zone_control.c`](../../../src/levels/16_snivelak/cam_update_zone_control.c) | Controls the camera while the player is near this spot, choosing distance and angle from what the player is doing |
| [`draw_beam_quads.c`](../../../src/levels/16_snivelak/draw_beam_quads.c) | Draws the object's 25-unit beam along its heading: a wide tinted quad, then a narrow white core |
| [`draw_layered_beam.c`](../../../src/levels/16_snivelak/draw_layered_beam.c) | Draws a glowing beam with scrolling layers towards the camera |
| [`emit_particles_outside_central_box.c`](../../../src/levels/16_snivelak/emit_particles_outside_central_box.c) | Spawns coloured particles around the object, skipping a box in the middle |
| [`emit_snivelak_bone_particles.c`](../../../src/levels/16_snivelak/emit_snivelak_bone_particles.c) | Emits two particle layers from five bones, with velocity chosen by bone group |
| [`emit_snivelak_falling_particles.c`](../../../src/levels/16_snivelak/emit_snivelak_falling_particles.c) | Emits one central particle and the configured ring of falling particles |
| [`fire_alternating_muzzle_shot.c`](../../../src/levels/16_snivelak/fire_alternating_muzzle_shot.c) | Once the refire timer runs out while a fire button is held: places the alternating muzzle and the aim point in the turret's frame, aims at the hit of a ray (or the camera-line collision point, or the far end of the camera line), spawns the projectile and rearms |
| [`gfx_draw_two_glow_sprites.c`](../../../src/levels/16_snivelak/gfx_draw_two_glow_sprites.c) | Draws two glowing sprites at the object, one bigger than the other |
| [`gfx_draw_two_layered_sprites.c`](../../../src/levels/16_snivelak/gfx_draw_two_layered_sprites.c) | Draws the two layered sprites of a moving effect object, each with a random frame |
| [`hero_decide_state_snivelak.c`](../../../src/levels/16_snivelak/hero_decide_state_snivelak.c) | Decides what the hero does each frame in this level and starts the matching action |
| [`hero_handle_contact_reaction.c`](../../../src/levels/16_snivelak/hero_handle_contact_reaction.c) | Handles the player touching a damaging or pushing object: picks the hurt reaction and shoves the player away |
| [`hero_read_command_start_action.c`](../../../src/levels/16_snivelak/hero_read_command_start_action.c) | Reads the controller command for the player and starts the attack, jump or hover state it asks for; Moves the player out of walls and floors after a step; returns -1 if it was pushed far, 1 otherwise |
| [`hero_set_move_state.c`](../../../src/levels/16_snivelak/hero_set_move_state.c) | Changes the player's action, initializes its movement parameters and selects animation |
| [`hero_update_state_handler.c`](../../../src/levels/16_snivelak/hero_update_state_handler.c) | Runs the player's per-frame behaviour for the current action (walking, jumping, swinging, swimming and so on) |
| [`math_clamp_speed_to_braking_limit.c`](../../../src/levels/16_snivelak/math_clamp_speed_to_braking_limit.c) | Limits a speed value so the object can still stop in time, using the given limit and braking rate |
| [`part_draw_ground_strip.c`](../../../src/levels/16_snivelak/part_draw_ground_strip.c) | Draws two fading, randomly tinted strips of ground effect around a hit point |
| [`part_spawn_random_bursts_outside_box.c`](../../../src/levels/16_snivelak/part_spawn_random_bursts_outside_box.c) | Spawns random bursts around the object, skipping a box in the middle |
| [`part_spawn_spinning_fragment.c`](../../../src/levels/16_snivelak/part_spawn_spinning_fragment.c) | Creates a spinning fragment and initializes its lifetime and velocity |
| [`path_follow_points.c`](../../../src/levels/16_snivelak/path_follow_points.c) | Steers the object towards the next point of its path and returns 1 when the path is finished; Updates a small enemy part each frame: sets it up on the first frame and wakes the group when hurt; Tells the other objects in the same group that one of them has been woken; and 10 more functions |
| [`set_moby_and_groups_enabled.c`](../../../src/levels/16_snivelak/set_moby_and_groups_enabled.c) | Turns this moby, its three linked parts and its three moby groups on or off |
| [`snivelak_attach_child_to_parent_pose.c`](../../../src/levels/16_snivelak/snivelak_attach_child_to_parent_pose.c) | Sets up a child object so it starts on the parent's position and direction; Plays voice lines and a sound when the hero reaches certain moments of the fight; Switches the boss between a flying state and a hovering state depending on how high the hero is; and 3 more functions |
| [`snivelak_clean_up_arena_mobys.c`](../../../src/levels/16_snivelak/snivelak_clean_up_arena_mobys.c) | Walks the level's entity list and reports the classes that need a second pass |
| [`snivelak_copy_bones_to_children.c`](../../../src/levels/16_snivelak/snivelak_copy_bones_to_children.c) | Copies body and arm bone transforms to the corresponding child objects |
| [`snivelak_draw_laser_beam.c`](../../../src/levels/16_snivelak/snivelak_draw_laser_beam.c) | Draws the boss's laser beam from its body to its target, hurts whatever it hits and sprays sparks along the beam |
| [`snivelak_drop_falling_shot.c`](../../../src/levels/16_snivelak/snivelak_drop_falling_shot.c) | Drops a small falling shot from one of the boss's two attach points |
| [`snivelak_emit_fire_burst.c`](../../../src/levels/16_snivelak/snivelak_emit_fire_burst.c) | Emits a small burst of fire particles from the object's two attach points |
| [`snivelak_emit_smoke_sparks.c`](../../../src/levels/16_snivelak/snivelak_emit_smoke_sparks.c) | Emits a puff of smoke and a few sparks from the object each frame |
| [`snivelak_find_closest_path_point.c`](../../../src/levels/16_snivelak/snivelak_find_closest_path_point.c) | Walks the level's table of short rows, keeping the closest match of the handle's measured pair in the handle and the winning row in the handle's second half; Picks which two path points the boss should walk between next when it has moved onto a different part of the path |
| [`snivelak_fire_arm_shot.c`](../../../src/levels/16_snivelak/snivelak_fire_arm_shot.c) | Fires a shot from the boss's current arm toward the player with a small random spread, then switches to the other arm |
| [`snivelak_fire_body_shots.c`](../../../src/levels/16_snivelak/snivelak_fire_body_shots.c) | Fires two shots from the boss's body toward the player, one straight and one with a small random offset |
| [`snivelak_fire_lobbed_shot.c`](../../../src/levels/16_snivelak/snivelak_fire_lobbed_shot.c) | Fires the object's spark: builds a short ray from its frame, tilts it by the resident angle and hands it to the effect spawner |
| [`snivelak_launch_projectile.c`](../../../src/levels/16_snivelak/snivelak_launch_projectile.c) | Starts a projectile with its velocity, gravity and perpendicular turn vector |
| [`snivelak_move_along_path.c`](../../../src/levels/16_snivelak/snivelak_move_along_path.c) | Walks the boss toward its next path point at a smooth speed, turns it to face the way it walks and updates the path points when it arrives |
| [`snivelak_room_scene_update.c`](../../../src/levels/16_snivelak/snivelak_room_scene_update.c) | Updates the boss room scene each frame and spawns the smoke and flash effects at the key moments |
| [`snivelak_spawn_aimed_shot.c`](../../../src/levels/16_snivelak/snivelak_spawn_aimed_shot.c) | Spawns a flying shot at the position, aims it along its velocity and starts two particle bursts |
| [`snivelak_spawn_rock_projectile.c`](../../../src/levels/16_snivelak/snivelak_spawn_rock_projectile.c) | Creates an aimed projectile or a random trajectory across the arena |
| [`snivelak_spawn_shot_from_matrix.c`](../../../src/levels/16_snivelak/snivelak_spawn_shot_from_matrix.c) | Creates a small shot object owned by another object, starting at the given position and facing |
| [`snivelak_spawn_spark_projectile.c`](../../../src/levels/16_snivelak/snivelak_spawn_spark_projectile.c) | Spawns the 0xF7A object at the position with the velocity, hands it to its owner, and starts two particle bursts on it |
| [`snivelak_sync_child.c`](../../../src/levels/16_snivelak/snivelak_sync_child.c) | Creates the attached child object on demand and keeps it on the owner's position |
| [`start_vendor_beam_pulse.c`](../../../src/levels/16_snivelak/start_vendor_beam_pulse.c) | The second particle loop draws this coin and never reads it; Builds a new random lightning beam with branches and spawns sparks along it |
| [`sweep_and_draw_ribbon_ring.c`](../../../src/levels/16_snivelak/sweep_and_draw_ribbon_ring.c) | Constructs and clips the expanding ring, then draws its two surfaces |
| [`transition_arm.c`](../../../src/levels/16_snivelak/start_white_fade.c) | Starts the shared transition once, storing how fast it should step |
| [`update_snivelak_boss_damage.c`](../../../src/levels/16_snivelak/update_snivelak_boss_damage.c) | Initializes the boss hierarchy and applies damage, phase changes and speech |
| [`update_snivelak_steering.c`](../../../src/levels/16_snivelak/update_snivelak_steering.c) | Smooth the steering inputs, update yaw/pitch rates, and limit pitch travel |
