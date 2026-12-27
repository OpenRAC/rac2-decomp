# Notak: Canal City (level 6)

A city on canals. The hero looks for the thief and buys a recording from robots. The wharf and the Promenade are two paths from the same start.

The code is in [`src/levels/06_notak/`](../../../src/levels/06_notak) (50 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Missions

| Mission | In the list when | Done when |
|---|---|---|
| Search Canal City for thief | from the start | scene 74 has played |
| Purchase Transmission | scene 74 has played | the player has the coordinates of Siberius (level 7) |
| Investigate wharf area | progress flag `WHARF_SEEN` is set | progress flag `WHARF_INVESTIGATED` is set |
| Explore the Promenade | from the start | progress flag `PROMENADE_EXPLORED` is set |

## Enemies in the Monsterpedia

| Name | Class | Placed |
|---|---|---|
| Megacorp Chickenbot | 3504 | 87 |
| Thugs-4-Less Henchman | 3002 | 40 |
| Thugs-4-Less Attack Ship | 3015 | 4 |

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 1885 | [`SpawnerMobyUpdate`](../../../src/levels/06_notak/spawner_moby_update.c) | Select a spawn point, launch a child and retire the spawner when destroyed. | made by code |
| 1886 | [`flock_member_update`](../../../src/levels/06_notak/flock_member_update.c) | Move a small flock member, separating it from walls and its live siblings. | made by code |
| 2031 | [`moby_clear_shared_and_delete`](../../../src/levels/06_notak/falling_object_update.c) | zeroes the six words a finished moby left behind | 1 |
| 2121 | [`rising_platform_update_l06`](../../../src/levels/06_notak/rising_platform_update.c) | Raise and lower a platform while maintaining its motion sound. | 4 |
| 2155, 2157 | [`group_switch_update`](../../../src/levels/06_notak/spark_burst_on_hit_update.c) | Updates a switch-like object (moby classes 2155 and 2157) that controls a group of other mobys, turning them on and off. | 10 |
| 2205 | [`oscillating_height_update`](../../../src/levels/06_notak/oscillating_height_update.c) | Moves a platform up and down on a sine wave between 4 units below its starting height and that height, playing a sound near each end of the swing. The speed is in degrees per second. | 17 |
| 2232 | [`hit_reaction_burst_update`](../../../src/levels/06_notak/hit_reaction_burst_update.c) | Updates an object (moby class 2232) that waits to be hit, then either floats up trailing smoke or bursts with a blast, and goes away. | 28 |
| 2249 | [`UpdateHeightTriggeredPlatform`](../../../src/levels/06_notak/falling_object_update.c) | Move a platform between its two paths according to the player's height. | 1 |
| 2322 | [`spark_burst_on_hit_update`](../../../src/levels/06_notak/spark_burst_on_hit_update.c) | Updates a one-shot effect object (moby class 2322): it waits, then bursts into sparks and rings when hit, and goes away. | 6 |
| 2376 | [`parent_linked_sound_update`](../../../src/levels/06_notak/spark_burst_on_hit_update.c) | Updates a helper object (moby class 2376) that follows its parent's progress and plays or stops a looping sound as that changes. | 2 |
| 2903 | [`UpdateBoltCrank`](../../../src/levels/06_notak/update_bolt_crank.c) | Bolt crank interaction, completion tracking and player motion around the crank. | 3 |
| 2918 | [`flock_second_member_update`](../../../src/levels/06_notak/flock_second_member_update.c) | Move a small flock member, separating it from walls and its live siblings. | made by code |
| 3002 | [`patrol_shooter_update`](../../../src/levels/06_notak/patrol_shooter_update.c) | **Thugs-4-Less Henchman**. Updates the actor's alert mode, movement and attack animation states. | 40 |
| 3015 | [`path_gunner_update`](../../../src/levels/06_notak/path_gunner_update.c) | **Thugs-4-Less Attack Ship**. Updates a gunner that follows a path, tracks the hero and fires shots; it blows up with a burst of debris when it dies. | 4 |
| 3147 | [`five_state_mechanism_update`](../../../src/levels/06_notak/actor_choose_idle_anim.c) | Opens and closes a mechanism in five steps, playing an animation for each step. | 1 |
| 3279 | [`coin_gated_door_update`](../../../src/levels/06_notak/coin_gated_door_update.c) | Updates a coin-gated door: waits for the hero, asks for payment, takes the coins and opens. | 3 |
| 3293 | [`skill_point_zone_update`](../../../src/levels/06_notak/skill_point_zone_update.c) | Watches the hero inside the Notak trigger zones and awards the matching skill point or stat when its conditions are met. | 1 |
| 3504 | [`wandering_creature_update_l06`](../../../src/levels/06_notak/wandering_creature_update.c) | **Megacorp Chickenbot**. Updates a walking creature: it picks animations, wanders, turns toward its target and switches between its states. | 87 |
| 3726 | [`gate_trigger_two_flags_update`](../../../src/levels/06_notak/actor_choose_idle_anim.c) | When the hero reaches the object's trigger, switches on both gate flags and moves the object to its next state. | 1 |
| 3727 | [`gate_trigger_flag_a_update`](../../../src/levels/06_notak/actor_choose_idle_anim.c) | When the hero reaches the object's trigger, sets the first gate flag and moves the object to its next state. | 1 |
| 3728 | [`gate_trigger_flag_b_update`](../../../src/levels/06_notak/actor_choose_idle_anim.c) | When the hero reaches the object's trigger, sets the second gate flag and moves the object to its next state. | 1 |
| 3761 | [`gate_trigger_flag_c_update`](../../../src/levels/06_notak/actor_choose_idle_anim.c) | When the hero reaches the object's trigger and the level check passes, sets the third gate flag and moves on. | 1 |
| 3950 | [`item_trigger_update_l06`](../../../src/levels/06_notak/item_trigger_update.c) | Updates a trigger object (moby class 3950) that waits for the player, checks the needed items, then plays its message or gives its reward and goes away. | 2 |
| 4010 | [`fragments_burst_on_hit`](../../../src/levels/06_notak/fragments_burst_on_hit.c) | When hit, bursts the object into a flash and six flying fragments, then removes it. | 4 |
| 4018, 4046, 4047, 4054, 4068 | [`effect_group_update`](../../../src/levels/06_notak/actor_alert_group.c) | **Therm Water**. Runs a group of effect objects for the owner: sets them up, updates each step and hides them when the hero is too close. | 15 |
| 4021 | [`trigger_slot_burst_update`](../../../src/levels/06_notak/trigger_slot_burst_update.c) | Keep the trigger slot alive until touched, then release it and emit the final burst. | 11 |
| 4032 | [`spinning_trigger_burst_update`](../../../src/levels/06_notak/spinning_trigger_burst_update.c) | A rotating trigger that waits to be hit, remembers if a certain object hit it, then bursts and removes itself. | 3 |
| 4033 | [`rotating_trigger_burst_update`](../../../src/levels/06_notak/rotating_trigger_burst_update.c) | A trigger that waits to be hit, remembers if a certain object hit it, then bursts and removes itself. | 18 |
| 4034 | [`destructible_machine_update`](../../../src/levels/06_notak/destructible_machine_update.c) | Runs a destructible machine: it waits until hit, then charges up and finally blows apart with a big effect. | 1 |
| 4050 | [`breakable_object_update_l06`](../../../src/levels/06_notak/actor_choose_idle_anim.c) | A breakable object: waits to be hit, then bursts into particles and disappears. | 41 |
| 4052 | [`breakable_object_alt_update`](../../../src/levels/06_notak/actor_choose_idle_anim.c) | Same breakable object behaviour as breakable_object_update_l06, used by another object type. | 19 |
| 4060 | [`wake_actors_trigger_update`](../../../src/levels/06_notak/actor_choose_idle_anim.c) | When hit, wakes up the actors in its linked groups and then removes itself. | 7 |
| 4066 | [`linked_rotation_follower_update`](../../../src/levels/06_notak/linked_rotation_follower_update.c) | Turns this part to follow the progress value of the object it is linked to, and plays a sound while it moves. | 2 |
| 4069 | [`trail_projectile_update_l06`](../../../src/levels/06_notak/trail_projectile_update.c) | Updates a flying projectile: it moves, leaves a twisting trail and bursts when it hits something. | made by code |
| 4070 | [`UpdateMoby4070`](../../../src/levels/06_notak/update_moby4070.c) | Updates a Notak walking creature: it wanders, chases the player when it spots them, grabs and carries them, and removes itself if it leaves the map. | 5 |
| 4072 | [`burst_on_hit_update`](../../../src/levels/06_notak/part_emit_spark_burst_remove.c) | When hit, bursts into a spray of pieces and removes itself. | 13 |
| 4073 | [`fragment_burst_update`](../../../src/levels/06_notak/part_emit_spark_burst_remove.c) | Waits until hit, then bursts into fragments and removes itself. | 21 |
| 4074 | [`debris_burst_on_hit`](../../../src/levels/06_notak/part_emit_spark_burst_remove.c) | Looks up the object bound to the given flags; unless the hit object's own field says 0xFE5, it starts a smoke emitter, spawns one particle with the level's own callback and six more in a loop, then clears the object's byte at 0xA8. | 6 |
| 4075 | [`particle_emitter_update_l06`](../../../src/levels/06_notak/part_emit_spark_burst_remove.c) | Updates an emitter that rests, then spits particles while the hero is near, and bursts when hit. | 3 |
| 4483 | [`breakable_debris_update_l06`](../../../src/levels/06_notak/breakable_debris_update.c) | Updates a breakable object: once hit it throws out debris and sparks, then removes itself. | 39 |
| 4529 | [`spark_effect_update_l06`](../../../src/levels/06_notak/spark_effect_update.c) | Updates a Notak effect object: it waits for a trigger, then sprays sparks and particles and removes itself. | 22 |
| 4672 | [`linked_trigger_update`](../../../src/levels/06_notak/part_emit_spark_burst_remove.c) | Waits for the first linked object to reach state 2 while the second one still exists, then fires the camera trigger and copies state 2. It re-arms when the first object leaves that state. | 1 |
| 4804 | [`breakable_machine_update`](../../../src/levels/06_notak/breakable_machine_update.c) | Updates a Notak breakable machine: it takes damage until its health runs out, tips over with smoke and sparks, then falls and crashes. | 3 |
| 4808 | [`particle_burst_update`](../../../src/levels/06_notak/particle_burst_update.c) | Updates an effect object (moby class 4808): it waits to be hit, then throws out a burst of particles and disappears. | 57 |

## Shared objects that are placed here

| Class | Update | What it is | Placed |
|---|---|---|---|
| 11 | [`megacorp_vendor_update`](../../../src/levels/shared/gameplay/objects/megacorp_vendor_update.c) | **Megacorp Vendor** \*. Updates the Megacorp Vendor: pulses its glow, and when the hero stands close and presses the button, starts the vendor menu. | 1 |
| 500, 501, 511 | [`CrateUpdate`](../../../src/game/gameplay/crate_update.c) | **Crate** \*. Updates a crate each frame. It handles hits, breaking, detonating, and coming back after a while. | 259 |
| 750 | [`collectable_pickup_update`](../../../src/levels/shared/gameplay/objects/table_set_entry_field.c) | Updates a collectable pickup (moby class 750): it waits for the hero to touch it, gives the item, then shrinks and fades away. | 1 |
| 794 | [`link_watcher_update`](../../../src/levels/shared/gameplay/objects/link_watcher_update.c) | Updates moby class 794. | 1 |
| 805 | [`checkpoint_trigger_update`](../../../src/levels/shared/gameplay/level/checkpoint_trigger_update.c) | **Spawn Point** \*. Applies a regional activation trigger and records its checkpoint flags. | 9 |
| 816 | [`UpdateRouteMoby`](../../../src/levels/shared/moby/update_route_moby.c) | **Taxi** \*. Updates the Taxi moby (class 816). It waits at a stop, flies along a path to the next stop when called, and flies back when it is done. | 1 |
| 832 | [`visibomb_missile_watcher_update`](../../../src/levels/shared/weapons/visibomb_missile_watcher_update.c) | Marks the object not drawable, finds the first object of the global list with id 0xAC and counts one more frame in the object's state; checks the sixteen-byte regions of the state against the target's position and releases the count as soon as one holds. | 1 |
| 1073 | [`ripple_grid_update`](../../../src/levels/shared/ui/menus/ripple_grid_update.c) | Updates the ripple grid moby (class 1073): starts the waves in each column on a timer and moves the grid points. | 1 |
| 1134 | [`platinum_bolt_update`](../../../src/levels/shared/gameplay/objects/platinum_bolt_update.c) | **Platinum Bolt** \*. Updates the Platinum Bolt: it floats and spins, throws off sparkles, and is collected when the hero touches it. | 3 |
| 2208 | [`ribbon_effect_update_variant`](../../../src/levels/shared/effects/ribbon_effect_update.c) | Updates moby class 2208, another flowing ribbon of glowing strips. It works like the first one but uses its own settings and drawing. | 1 |
| 2209 | [`FloorButtonUpdate`](../../../src/levels/shared/collision/floor_button_update.c) | A floor button: sinks into place, then glows until the hero stands on it (or its mission is complete), then counts the press in the level's progress and unblocks its path. | 1 |
| 2366 | [`UpdateOceanWaterSheet`](../../../src/levels/shared/effects/update_ocean_water_sheet.c) | Per-frame update of a water sheet moby: sets up its layer offsets on the first call, tells the hero state whether the sheet's water applies to him, scrolls the two texture layers with camera motion and time, bobs the surface on a 360-frame sine and registers the draw callback. | 1 |
| 2375 | [`hero_lift_update`](../../../src/levels/shared/hero/hero_lift_update.c) | Updates a moby (class 2375) that patrols a path, grabs the hero when he is in range, lifts him up and lets him go. | 2 |
| 2640 | [`LaunchSpawnerMobyUpdate`](../../../src/levels/shared/vehicles/hoverbike_race_item_box_update.c) | Update for a launcher: picks a target point near a record or the player and fires a shot at it, until it runs out of shots. | 4 |
| 3168 | [`teleporter_update_l02`](../../../src/levels/shared/gameplay/objects/teleporter_update_2.c) | **Teleporter** \*. Run the control's activation, orbit and captured-object transition states. | 2 |
| 3171 | [`collectible_pickup_update`](../../../src/levels/shared/moby/moby_get_attachment_point.c) | Updates a collectible pickup: when the player touches it, it is marked as collected and the counters go up. | 8 |
| 3253 | [`flashing_ring_update`](../../../src/levels/shared/gameplay/objects/megacorp_vendor_logo_update.c) | Updates a ring moby: it lifts out of the ground, flashes between two colors while active, then resets. | 2 |
| 3305 | [`color_fade_update_l00`](../../../src/levels/shared/moby/moby_pulse_axis_scale.c) | Fades a group of lights or objects between two colors over time, and passes the new color to every object in the group. | 3 |
| 3325 | [`pulsing_glow_update`](../../../src/levels/shared/effects/light/pulsing_glow_update.c) | Pulsing glow marker: spins a phase stored in its record, derives a pulsing alpha from it and, while the distance test passes, spawns a 0xC0-tick light effect with that colour. | 32 |
| 3372, 4747 | [`lamp_controller_update`](../../../src/levels/shared/math/math_random_curved_scale.c) | State machine of the controller object that owns a group id list. | 27 |
| 3546 | [`switch_update_l06`](../../../src/levels/shared/gameplay/objects/switch_update.c) | Updates a switch moby (class 3546): works out if it is on, and when that changes it tells the linked objects. | 16 |
| 4000 | [`tv_screens_update_l01`](../../../src/levels/shared/moby/moby_increment_saved_switch_counter.c) | **TV Screens** \*. Updates a TV Screens moby: starts it, then keeps its screen effect running. | 2 |
| 4407 | [`light_controller_update`](../../../src/levels/shared/effects/light/light_controller_update.c) | A light controller. | 1 |
| 4548 | [`nanotech_upgrade_update`](../../../src/levels/shared/gameplay/objects/nanotech_upgrade_update.c) | **Nanotech Upgrade** \*. Updates the Nanotech Upgrade pickup (moby class 4548). | 1 |
| 4853 | [`moby_update_via_shared_handler`](../../../src/levels/shared/gameplay/objects/stub_nop_3.c) | Update handler that just calls the shared update. | 1 |

## Other files

| File | What is in it |
|---|---|
| [`actor_aim_body_at_target.c`](../../../src/levels/06_notak/actor_aim_body_at_target.c) | Keeps the actor on the ground and turns its upper body toward the player while it attacks |
| [`actor_choose_path_goal.c`](../../../src/levels/06_notak/actor_choose_path_goal.c) | Chooses where the actor should walk next and returns 0 if it has arrived, 1 if it must walk, or 2 if it is close |
| [`actor_find_path_area_point.c`](../../../src/levels/06_notak/actor_find_path_area_point.c) | Finds a spot near the actor that lies inside its current path area; returns 1 if it found one |
| [`actor_move_local_axes.c`](../../../src/levels/06_notak/actor_move_local_axes.c) | Moves the actor toward its goal using the given side-to-side and forward limits, and turns it to face the yaw; returns 1 when both directions have slowed to a stop |
| [`actor_move_toward_goal.c`](../../../src/levels/06_notak/actor_move_toward_goal.c) | Steps the follower's weight toward its goal and blends the state vectors; returns 1 on arrival |
| [`aim_find_best_target.c`](../../../src/levels/06_notak/aim_find_best_target.c) | Target selection: the nearest visible candidate in front of the player within the aim cone |
| [`draw_notak_ribbon_with_halo.c`](../../../src/levels/06_notak/draw_notak_ribbon_with_halo.c) | Draws the narrow ribbon and its camera-facing halo along the point chain |
| [`flock_create_member.c`](../../../src/levels/06_notak/flock_create_member.c) | Creates a flock member (moby class 1886) at the given position with the given starting motion vector, a random orientation and 30% of its class scale. field1a and field1c are stored as bytes at +0x1A and +0x1C of its pvars |
| [`gfx_draw_facing_glow_sprite.c`](../../../src/levels/06_notak/gfx_draw_facing_glow_sprite.c) | Draws a small glowing sprite that always faces the camera at the object's position |
| [`initialize_path_moby_group.c`](../../../src/levels/06_notak/initialize_path_moby_group.c) | Space the group's objects around a path and initialize their movement; Advance a moving object's path and keep its spacing from the next object |
| [`lock_on_tether_update.c`](../../../src/levels/06_notak/lock_on_tether_update.c) | Updates the lock-on tether: it picks up to two targets in front of the player and stretches a rope of twenty points to them, with sparks |
| [`menu_build_level_rows.c`](../../../src/levels/06_notak/menu_build_level_rows.c) | Fills the menu's row table with one row per listed level (at most 28, ending at the first zero id), ends it with a zero id, and selects the row of the currently chosen level |
| [`moby_find_nearest_target.c`](../../../src/levels/06_notak/moby_find_nearest_target.c) | Find the nearest active target and fill the target's position frames |
| [`part_emit_rings.c`](../../../src/levels/06_notak/part_emit_rings.c) | Emit three rings of particles around the moby's local frame |
| [`part_spawn_crash_debris.c`](../../../src/levels/06_notak/part_spawn_crash_debris.c) | Makes a big burst of debris and particles flying outward when the machine crashes to the ground |
| [`part_spawn_debris_pieces.c`](../../../src/levels/06_notak/part_spawn_debris_pieces.c) | Breaks the object into fifteen flying pieces, each with its own update callback |
| [`part_spawn_radial_emitters.c`](../../../src/levels/06_notak/part_spawn_radial_emitters.c) | Sets up eight effect emitters around the object, each aimed in its own direction |
| [`part_update_attached_scale.c`](../../../src/levels/06_notak/part_update_attached_scale.c) | Starts or stops an attached effect depending on a global switch, and sets its three size values while it is on |
| [`thrown_object_update.c`](../../../src/levels/06_notak/thrown_object_update.c) | Updates a thrown object: it moves each frame, checks what it hits, and either bounces off or splashes into a spray of particles |
| [`update_notak_scene_effects.c`](../../../src/levels/06_notak/update_notak_scene_effects.c) | Update special scene objects, then emit the ship's paired exhaust particles |
