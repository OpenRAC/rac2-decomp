# Kinds of objects (moby classes)

Every moby has a class, `Moby.oclass`. This page lists the classes that a level places or that have a struct in
[`include/pvars/`](../../include/pvars). What a moby is: [mobys.md](mobys.md). What is in the structs: [pvars.md](pvars.md).

- **Name**: from the Monsterpedia of the game, or from [moby-dispatch-tables.md](moby-dispatch-tables.md). With a `*` it comes from the model list of the PS3
  version, so it is likely but not checked on PS2. Empty: nobody has named it.
- **Update**: the function that runs it each frame. A class can have another one in another level.
- **Levels**: the numbers of the levels, as in [levels.md](../build/levels.md).
- **Placed**: how many of them are in the level files together. "made by code": only the game makes them, with `CreateMoby`.
- **pvars**: the size of the private data, as the level file gives it.

The levels, the counts and the sizes were read from the gameplay file of each level on the NTSC disc (v1.01).

| Class | Name | Update | Levels | Placed | pvars | Struct |
|---:|---|---|---|---:|---:|---|
| 0 |  |  | 27 levels | 27 | 0x20 |  |
| 11 | Megacorp Vendor * | `megacorp_vendor_update` | 17 levels | 41 | 0xA0 | [megacorp_vendor11.h](../../include/pvars/megacorp_vendor11.h) |
| 13 | Bolt * | `UpdateBoltPickupMoby` | 1, 3, 12 | 64 | 0x70 |  |
| 71 |  | `wrench_update` | 27 levels | made by code |  | [wrench.h](../../include/pvars/wrench.h) |
| 87 | Clank * | `moby_trigger_when_hero_near` | 3, 14 | 2 |  |  |
| 112 |  | `debris_update_shrinking_spinning` | 27 levels | made by code |  | [debris_shrinking_spinning.h](../../include/pvars/debris_shrinking_spinning.h) |
| 121 |  | `turning_fading_moby_update` | 27 levels | made by code |  | [aranos_projectile_falling.h](../../include/pvars/aranos_projectile_falling.h) |
| 122 |  | `spark_particle_update` | 27 levels | made by code |  | [spark_particle.h](../../include/pvars/spark_particle.h) |
| 163 | Visibomb Gun | `visibomb_gun_update` | 27 levels | made by code |  | [visibomb_gun.h](../../include/pvars/visibomb_gun.h) |
| 172 | Visibomb Missile * | `visibomb_missile_update` | 27 levels | made by code |  | [visibomb_missile172.h](../../include/pvars/visibomb_missile172.h) |
| 179 |  | `tether_fin_piece_update` | 27 levels | made by code |  | [tether_fin_piece.h](../../include/pvars/tether_fin_piece.h) |
| 192 | Bomb Glove | `UpdateAimedProjectileLauncher` | 27 levels | made by code |  | [aimed_projectile_launcher.h](../../include/pvars/aimed_projectile_launcher.h) |
| 203 | Decoy * | `decoy_update` | 27 levels | made by code |  | [decoy.h](../../include/pvars/decoy.h) |
| 204 |  | `ammo_pickup_update` | 0 | made by code |  | [ammo_pickup.h](../../include/pvars/ammo_pickup.h) |
| 209 | Swingshot Hook * | `swingshot_hook_update` | 27 levels | made by code |  | [swingshot_hook.h](../../include/pvars/swingshot_hook.h) |
| 258 |  | `UpdateSpatialTrigger` | 1, 3, 4, 12, 13, 17 | 33 | 0x80 |  |
| 280 |  | `follow_player_update` | 26 | 6 | 0x60 | [spinning_object.h](../../include/pvars/spinning_object.h) |
| 358 |  | `glow_fade_update` | 27 levels | made by code |  | [glow.h](../../include/pvars/glow.h) |
| 401 |  | `mirrored_fragment_update` | 12 | made by code |  | [mirrored_fragment.h](../../include/pvars/mirrored_fragment.h) |
| 428 |  | `debris_update_falling_piece` | 11 | made by code |  | [debris_falling_piece.h](../../include/pvars/debris_falling_piece.h) |
| 500 | Crate * | `CrateUpdate` | 18 levels | 1979 | 0x110 | [crate_drop_loot.h](../../include/pvars/crate_drop_loot.h) |
| 501 | Nanotech Crate * | `CrateUpdate` | 13 levels | 131 | 0x110 | [crate_drop_loot.h](../../include/pvars/crate_drop_loot.h) |
| 505 | Explosive Crate * | `CrateUpdate` | 7 levels | 159 | 0x110 | [crate_drop_loot.h](../../include/pvars/crate_drop_loot.h) |
| 511 | Ammo Crate * | `CrateUpdate` | 19 levels | 423 | 0x110 | [crate_drop_loot.h](../../include/pvars/crate_drop_loot.h) |
| 512 | Purple Nanotech Crate * | `CrateUpdate` | 11 levels | 96 | 0x110 | [crate_drop_loot.h](../../include/pvars/crate_drop_loot.h) |
| 562 | Decoy Glove | `UpdateProjectileLauncher` | 27 levels | made by code |  | [projectile_launcher.h](../../include/pvars/projectile_launcher.h) |
| 637 |  | `proximity_effect_update` | 22, 23 | 2 |  |  |
| 639 |  | `UpdateAnimatedPointLight` | 27 levels | made by code |  | [animated_point_light.h](../../include/pvars/animated_point_light.h) |
| 658 |  | `pulsing_light_update_l09` | 9 | 1 | 0x80 | [pulsing_light.h](../../include/pvars/pulsing_light.h) |
| 679 |  | `hero_steer_along_rail_paths` | 0, 1 | 2 | 0x80 |  |
| 702 |  | `part_burst_update` | 17 | 5 | 0x20 | [smolg_part_burst.h](../../include/pvars/smolg_part_burst.h) |
| 737 |  | `UpdateCameraPoseTrigger` | 1, 18, 19, 20 | 14 | 0x40 |  |
| 750 |  | `collectable_pickup_update` | 6 | 1 | 0x10 | [collectable_pickup.h](../../include/pvars/collectable_pickup.h) |
| 758 | Swingshot Node * | `swingshot_node_update` | 7 levels | 22 | 0x40 | [swingshot_node.h](../../include/pvars/swingshot_node.h) |
| 760 |  | `particle_emitter_update_l04` | 4, 19 | 2 | 0x60 | [particle_emitter.h](../../include/pvars/particle_emitter.h) |
| 794 |  | `link_watcher_update` | 6, 13, 17 | 8 | 0x60 | [link_watcher.h](../../include/pvars/link_watcher.h) |
| 803 | Swingshot Node * | `swingshot_node_update` | 10 levels | 42 | 0x40 | [swingshot_node.h](../../include/pvars/swingshot_node.h) |
| 804 |  | `sheepinator_trail_update` | 27 levels | made by code |  | [sheepinator_trail.h](../../include/pvars/sheepinator_trail.h) |
| 805 | Spawn Point * | `checkpoint_trigger_update` | 19 levels | 114 | 0x30 | [checkpoint_trigger.h](../../include/pvars/checkpoint_trigger.h) |
| 806 |  | `nanotech_ball_update` | 27 levels | made by code |  | [nanotech_ball.h](../../include/pvars/nanotech_ball.h) |
| 809 |  | `water_timer_update` | 4, 17, 19 | 3 |  |  |
| 816 | Taxi * | `UpdateRouteMoby` | 6, 9, 11, 13, 18 | 9 | 0x1B0 | [taxi.h](../../include/pvars/taxi.h) |
| 832 |  | `visibomb_missile_watcher_update` | 18 levels | 18 | 0x150 | [visibomb_missile.h](../../include/pvars/visibomb_missile.h) |
| 934 |  | `projectile_update_trail_impact` | 9, 12, 20, 22, 23 | made by code |  | [projectile_trail_impact.h](../../include/pvars/projectile_trail_impact.h) |
| 1039 |  | `trigger_list_check_hero` | 13, 14, 20 | 4 | 0x110 |  |
| 1060 |  | `color_fade_update_l12` | 12 | 1 | 0x10 | [color_fade_sync.h](../../include/pvars/color_fade_sync.h) |
| 1073 |  | `ripple_grid_update` | 6, 13, 17 | 3 | 0x12E20 |  |
| 1086 |  | `falling_debris_update_l03`, `falling_debris_update_l00` … | 13 levels | made by code |  | [falling_debris.h](../../include/pvars/falling_debris.h) |
| 1134 | Platinum Bolt * | `platinum_bolt_update` | 18 levels | 37 | 0x80 | [platinum_bolt.h](../../include/pvars/platinum_bolt.h) |
| 1135 | Teleporter * | `teleporter_update_l01` | 1, 8, 9, 12, 17 | 14 | 0x60 |  |
| 1140 |  | `UpdateChildMobyStream` | 4, 11 | 4 | 0x80 | [child_moby_stream.h](../../include/pvars/child_moby_stream.h) |
| 1143 | Megacorp Vendor Logo * | `megacorp_vendor_logo_update` | 17 levels | made by code |  | [megacorp_vendor.h](../../include/pvars/megacorp_vendor.h) |
| 1192 | Explosion Effect * | `debris_update_shrinking_spinning` | 27 levels | made by code |  | [debris_shrinking_spinning.h](../../include/pvars/debris_shrinking_spinning.h) |
| 1271 |  | `collectable_update` | 20 | 2 | 0x30 | [collectable.h](../../include/pvars/collectable.h) |
| 1352 |  | `scripted_pickup_update` | 20 | 1 | 0x20 | [scripted_pickup.h](../../include/pvars/scripted_pickup.h) |
| 1400 |  | `UpdateWeatherParticles` | 1, 15, 19 | 3 | 0xD0 |  |
| 1427 |  | `fading_scaled_moby_update` | 22, 23 | made by code |  | [fading_scaled.h](../../include/pvars/fading_scaled.h) |
| 1481 | Lava Gun | `UpdateHeldBeamWeapon`, `lava_gun_update_l00` … | 27 levels | made by code |  | [damosel_lava_gun.h](../../include/pvars/damosel_lava_gun.h) |
| 1482 | Plasma Storm | `charged_beam_weapon_update` | 27 levels | made by code |  | [charged_beam_weapon.h](../../include/pvars/charged_beam_weapon.h) |
| 1483 | Pulse Rifle | `UpdateScopedWeapon` | 27 levels | made by code |  | [pulse_rifle.h](../../include/pvars/pulse_rifle.h) |
| 1486 | Seeker Gun | `seeker_gun_update` | 27 levels | made by code |  | [seeker_gun.h](../../include/pvars/seeker_gun.h) |
| 1487 | Minirocket Tube | `minirocket_tube_update` | 27 levels | made by code |  | [minirocket_tube.h](../../include/pvars/minirocket_tube.h) |
| 1489 | Blitz Gun | `blitz_gun_update` | 27 levels | made by code |  | [blitz_gun.h](../../include/pvars/blitz_gun.h) |
| 1490 | Lancer | `lancer_update` | 27 levels | made by code |  | [lancer.h](../../include/pvars/lancer.h) |
| 1494 |  | `moving_beam_update` | 27 levels | made by code |  | [moving_beam.h](../../include/pvars/moving_beam.h) |
| 1496 | Hoverbomb Projectile * | `hoverbomb_projectile_update` | 27 levels | made by code |  | [hoverbomb_projectile.h](../../include/pvars/hoverbomb_projectile.h) |
| 1497 | Seeker Projectile * | `UpdateHomingProjectile` | 27 levels | made by code |  | [homing_projectile1497.h](../../include/pvars/homing_projectile1497.h) |
| 1498 |  | `homing_shot_update_l00` | 27 levels | made by code |  | [homing_shot2.h](../../include/pvars/homing_shot2.h) |
| 1502 |  | `projectile_update_l09`, `shot_update_l16` | 9, 16, 18, 19, 20 | made by code |  | [projectile4.h](../../include/pvars/projectile4.h) |
| 1523 |  | `UpdateChargedBlast`, `charged_shot_update` | 22, 23 | made by code |  | [charged_shot.h](../../include/pvars/charged_shot.h) |
| 1564 |  | `path_flying_target_update` | 1 | 22 | 0x80 | [oozla_path_flying.h](../../include/pvars/oozla_path_flying.h) |
| 1577 |  | `linked_object_watcher_update` | 19 | 18 | 0x50 | [linked_object_watcher.h](../../include/pvars/linked_object_watcher.h) |
| 1632 |  | `hit_relay_update` | 1 | made by code |  | [relay_helper.h](../../include/pvars/relay_helper.h) |
| 1885 |  | `SpawnerMobyUpdate` | 6 | made by code |  | [spawner1885.h](../../include/pvars/spawner1885.h) |
| 1886 |  | `flock_member_update` | 6 | made by code |  | [flock_member.h](../../include/pvars/flock_member.h) |
| 1951 |  | `UpdateSteeredMoby` | 1 | made by code |  | [steered.h](../../include/pvars/steered.h) |
| 2001 |  | `UpdateTodanoItemTradeNpc` | 12 | 1 | 0x130 | [todano_item_trade_npc.h](../../include/pvars/todano_item_trade_npc.h) |
| 2021 |  | `enemy_update_state_machine` | 23 | 25 | 0x3C0 | [damosel_enemy2.h](../../include/pvars/damosel_enemy2.h) |
| 2031 |  | `moby_clear_shared_and_delete` | 6 | 1 |  |  |
| 2043 |  | `lightning_beam_update_l16` | 16 | 48 | 0x670 | [snivelak_lightning_beam.h](../../include/pvars/snivelak_lightning_beam.h) |
| 2078 |  | `UpdateProjectileThrower` | 27 levels | made by code |  | [projectile_thrower.h](../../include/pvars/projectile_thrower.h) |
| 2121 |  | `rising_platform_update_l06` | 6 | 4 | 0xC0 | [rising_platform.h](../../include/pvars/rising_platform.h) |
| 2122 |  |  | 6 | 2 |  |  |
| 2123 |  |  | 12 | 6 |  |  |
| 2130 |  | `death_sequence_update` | 9, 12 | 9 |  |  |
| 2131 |  | `UpdateHoverVehicleMoby` | 30 | 1 | 0x60 | [hover_vehicle_moby.h](../../include/pvars/hover_vehicle_moby.h) |
| 2132 |  |  | 17 | 4 |  |  |
| 2140 |  | `RideableMobyUpdate` | 30 | 1 | 0xC0 |  |
| 2144 |  |  | 17 | 11 |  |  |
| 2148 |  |  | 17 | 44 |  |  |
| 2154 |  | `hero_tracking_head_update` | 12 | 3 | 0x130 | [todano_hero_tracking.h](../../include/pvars/todano_hero_tracking.h) |
| 2155 |  | `group_switch_update` | 6 | 6 | 0x70 | [group_switch.h](../../include/pvars/group_switch.h) |
| 2157 |  | `group_switch_update` | 6 | 4 | 0x70 | [group_switch.h](../../include/pvars/group_switch.h) |
| 2160 | Electrolyzer | `electrolyzer_update` | 27 levels | made by code |  | [electrolyzer.h](../../include/pvars/electrolyzer.h) |
| 2163 |  | `rotating_piece_update` | 8 levels | 129 | 0x20 | [rotating_piece.h](../../include/pvars/rotating_piece.h) |
| 2167 |  | `flashing_update` | 17 | 4 | 0x90 | [flashing.h](../../include/pvars/flashing.h) |
| 2168 |  | `UpdatePathHazard` | 17 | 30 | 0x90 | [path_hazard.h](../../include/pvars/path_hazard.h) |
| 2169 | Chopper | `chopper_update` | 27 levels | made by code |  | [chopper.h](../../include/pvars/chopper.h) |
| 2170 |  | `guided_rocket_update` | 27 levels | made by code |  | [guided_rocket.h](../../include/pvars/guided_rocket.h) |
| 2175 |  | `spinning_effect_update_todano` | 12 | 16 | 0x10 | [spinning_effect_todano.h](../../include/pvars/spinning_effect_todano.h) |
| 2180 |  | `death_sequence_update` | 12 | 4 |  |  |
| 2189 |  | `pair_game_update` | 27 levels | made by code |  | [pair_game.h](../../include/pvars/pair_game.h) |
| 2198 |  | `challenge_controller_update` | 8 levels | 12 | 0x150 | [challenge_controller.h](../../include/pvars/challenge_controller.h) |
| 2205 |  | `oscillating_height_update` | 6 | 17 | 0x10 | [oscillating_height.h](../../include/pvars/oscillating_height.h) |
| 2206 |  |  | 6 | 17 |  |  |
| 2208 |  | `ribbon_effect_update_variant` | 6, 13, 17 | 14 | 0x40 |  |
| 2209 |  | `FloorButtonUpdate` | 6, 13, 17 | 3 | 0x10 | [floor_button.h](../../include/pvars/floor_button.h) |
| 2215 |  | `UpdateSmolgPathLift` | 17 | 2 | 0xF0 | [smolg_path_lift.h](../../include/pvars/smolg_path_lift.h) |
| 2220 |  | `UpdateTriggeredAnchorMover` | 17 | 1 | 0x100 | [triggered_anchor_mover.h](../../include/pvars/triggered_anchor_mover.h) |
| 2221 |  | `UpdatePathHazard` | 17 | 27 | 0x90 | [path_hazard.h](../../include/pvars/path_hazard.h) |
| 2222 |  | `flashing_update` | 17 | 4 | 0x90 | [flashing.h](../../include/pvars/flashing.h) |
| 2223 |  | `UpdateBobbingSpinningObject` | 17 | 18 | 0x90 | [bobbing_spinning_object.h](../../include/pvars/bobbing_spinning_object.h) |
| 2224 |  | `flashing_update` | 17 | 4 | 0x90 | [flashing.h](../../include/pvars/flashing.h) |
| 2225 |  | `UpdateCarrierPlatform` | 17 | 11 | 0x90 | [carrier_platform.h](../../include/pvars/carrier_platform.h) |
| 2232 |  | `hit_reaction_burst_update` | 6 | 28 | 0x20 |  |
| 2234 | Barlowian Saur-Beast | `barlow_creature_update` | 4 | 19 | 0x310 | [barlow_creature.h](../../include/pvars/barlow_creature.h) |
| 2236 |  |  | 4 | 1 |  |  |
| 2241 |  |  | 4 | 1 |  |  |
| 2243 |  |  | 4 | 1 |  |  |
| 2244 |  | `orb_update` | 8 | made by code |  | [orb.h](../../include/pvars/orb.h) |
| 2249 |  | `UpdateHeightTriggeredPlatform` | 6 | 1 | 0x90 |  |
| 2263 |  | `museum_info_stand_update` | 30 | 4 | 0x1A0 | [museum_info.h](../../include/pvars/museum_info.h) |
| 2264 |  | `UpdatePathHazard` | 17 | 4 | 0x90 | [path_hazard.h](../../include/pvars/path_hazard.h) |
| 2274 | Levitator Pad * | `levitator_pad_update_l11`, `levitator_pad_update_l13` | 11, 13, 14, 17 | 16 | 0x40 | [levitator_pad.h](../../include/pvars/levitator_pad.h) |
| 2291 |  |  | 8 | 4 |  |  |
| 2292 |  |  | 8 | 1 |  |  |
| 2294 | Waterfall * | `UpdateWaterfall` | 8 | made by code |  | [waterfall.h](../../include/pvars/waterfall.h) |
| 2295 | Waterfall (frozen) * | `UpdateWaterfall` | 8 | made by code |  | [waterfall.h](../../include/pvars/waterfall.h) |
| 2296 | Waterfall (frozen) * | `UpdateWaterfall` | 8 | made by code |  | [waterfall.h](../../include/pvars/waterfall.h) |
| 2297 | Waterfall (frozen) * | `UpdateWaterfall` | 8 | 2 | 0x20 | [waterfall.h](../../include/pvars/waterfall.h) |
| 2298 |  | `UpdateEasedMoverMoby` | 1 | 1 | 0xB0 |  |
| 2299 |  | `moby_set_flag_bits` | 1 | 8 |  |  |
| 2309 | Glider * | `glider_flight_update` | 8, 9, 19 | 3 | 0xD0 | [vehicle_handle.h](../../include/pvars/vehicle_handle.h) |
| 2311 | Spiderbot Glove | `spiderbot_glove_pickup_update`, `spiderbot_glove_update` | 27 levels | made by code |  | [spiderbot_glove.h](../../include/pvars/spiderbot_glove.h) |
| 2312 | Water * | `water_update` | 8 | 3 | 0x30 | [water.h](../../include/pvars/water.h) |
| 2317 | Seesaw Beam * | `UpdateLinkedObjectTilt` | 8 | 1 | 0x20 | [linked_object_tilt.h](../../include/pvars/linked_object_tilt.h) |
| 2318 |  | `trail_follow_update` | 8 | 2 | 0xA0 | [trail2318.h](../../include/pvars/trail2318.h) |
| 2322 |  | `spark_burst_on_hit_update` | 6 | 6 | 0x10 | [spark_burst_on.h](../../include/pvars/spark_burst_on.h) |
| 2329 |  | `cam_override_moby_update` | 0, 4, 14, 16 | 21 | 0x50 | [field_override.h](../../include/pvars/field_override.h) |
| 2336 |  | `falling_breakable_update` | 17 | 11 | 0xC0 | [falling_breakable.h](../../include/pvars/falling_breakable.h) |
| 2337 |  | `falling_breakable_update` | 17 | made by code |  | [falling_breakable.h](../../include/pvars/falling_breakable.h) |
| 2338 |  | `UpdateRidePlatform` | 17 | 1 | 0x1E0 | [ride_platform.h](../../include/pvars/ride_platform.h) |
| 2345 |  | `falling_object_update_l17` | 17 | 13 | 0xC0 | [falling_object.h](../../include/pvars/falling_object.h) |
| 2357 |  | `UpdateTwoTriggerPathPlatform` | 17 | 2 | 0x100 | [two_trigger_platform.h](../../include/pvars/two_trigger_platform.h) |
| 2358 |  | `UpdateEasedMoverMoby` | 1 | 3 | 0xB0 |  |
| 2359 |  | `tilting_platform_update` | 17 | 25 | 0x110 |  |
| 2363 |  | `color_pulse_update` | 17 | 3 |  |  |
| 2364 |  | `bot_update` | 3 | 1 | 0x3C0 | [bot.h](../../include/pvars/bot.h) |
| 2365 |  | `UpdateTriggeredAnchorMover` | 17 | 1 | 0x100 | [triggered_anchor_mover.h](../../include/pvars/triggered_anchor_mover.h) |
| 2366 |  | `UpdateOceanWaterSheet` | 6, 8, 11, 13, 16, 18 | 7 | 0x40 | [ocean_water_sheet.h](../../include/pvars/ocean_water_sheet.h) |
| 2368 | Bridgebot * | `bot_update` | 3, 14 | 3 | 0x3C0 | [bot.h](../../include/pvars/bot.h) |
| 2372 |  | `rotor_update` | 3 | 5 | 0x20 |  |
| 2374 |  | `space_pickup_home_and_heal` | 5, 25 | 2 | 0x50 | [space_pickup_home_and_heal.h](../../include/pvars/space_pickup_home_and_heal.h) |
| 2375 |  | `hero_lift_update` | 6, 9, 12 | 10 | 0xE0 | [hero_lift.h](../../include/pvars/hero_lift.h) |
| 2376 |  | `parent_linked_sound_update` | 6 | 2 | 0x20 | [parent_linked_sound.h](../../include/pvars/parent_linked_sound.h) |
| 2377 |  | `camera_console_update` | 3 | 2 | 0x130 | [endako_camera_console.h](../../include/pvars/endako_camera_console.h) |
| 2378 |  | `spring_holder_update` | 3 | 2 | 0x110 | [spring_holder.h](../../include/pvars/spring_holder.h) |
| 2381 |  | `target_mover_update` | 9 | 1 | 0x40 | [target_mover.h](../../include/pvars/target_mover.h) |
| 2382 |  | `blast_hook_empty` | 3 | 1 | 0x100 |  |
| 2387 |  | `space_debris_update_piece` | 5, 25 | made by code |  | [space_debris.h](../../include/pvars/space_debris.h) |
| 2388 |  | `space_debris_update_piece` | 5, 25 | made by code |  | [space_debris.h](../../include/pvars/space_debris.h) |
| 2389 |  | `space_debris_update_piece` | 5, 25 | made by code |  | [space_debris.h](../../include/pvars/space_debris.h) |
| 2390 |  | `space_debris_update_piece` | 5, 25 | made by code |  | [space_debris.h](../../include/pvars/space_debris.h) |
| 2391 |  | `space_enemy_move_and_fire` | 5, 15, 25 | 67 | 0x1D0 | [space_enemy_and.h](../../include/pvars/space_enemy_and.h) |
| 2399 |  | `space_spawn_enemy_wave` | 5, 25 | 7 | 0x10 | [space.h](../../include/pvars/space.h) |
| 2400 |  | `grouped_object_update_by_state` | 4 | 9 | 0x30 | [grouped_object.h](../../include/pvars/grouped_object.h) |
| 2401 |  | `rising_moby_update` | 3, 14 | made by code |  | [rising_moby.h](../../include/pvars/rising_moby.h) |
| 2404 | Gadgebot * | `bot_update` | 3, 14 | 14 | 0x3C0 | [bot.h](../../include/pvars/bot.h) |
| 2408 |  | `UpdateRotatingObjectGroup` | 4 | 4 | 0x40 | [rotating_object_group.h](../../include/pvars/rotating_object_group.h) |
| 2409 |  |  | 4 | 16 | 0x60 |  |
| 2410 | Desert Crystal Shell * | `crystal_shell_update_damage` | 8 | 65 | 0x70 | [crystal_shell.h](../../include/pvars/crystal_shell.h) |
| 2416 |  | `lock_on_target_tracker_update` | 8 | 1 | 0x10 | [lock_on_target_tracker.h](../../include/pvars/lock_on_target_tracker.h) |
| 2417 |  | `space_debris_update_piece` | 5, 25 | made by code |  | [space_debris.h](../../include/pvars/space_debris.h) |
| 2418 |  | `breakable_moby_update` | 3 | 3 |  |  |
| 2420 |  | `space_shot_home_and_trail` | 5, 10, 15, 25 | made by code |  | [space_shot.h](../../include/pvars/space_shot.h) |
| 2425 | Fan | `fan_update_l03` | 3 | 8 |  |  |
| 2426 |  | `toggling_moby_update` | 3, 14 | 6 | 0x70 |  |
| 2427 |  | `UpdateThreeScrollOffsets` | 3 | 1 | 0x200 | [three_scroll_offsets.h](../../include/pvars/three_scroll_offsets.h) |
| 2428 |  | `space_enemy_aim_and_fire` | 5, 25 | 8 | 0x300 | [space_enemy.h](../../include/pvars/space_enemy.h) |
| 2431 |  |  | 4 | 21 |  |  |
| 2434 | Elevator Factory | `elevator_update_l02` | 3 | 2 | 0x90 |  |
| 2435 | Elevator - Res | `elevator_update_l02` | 3 | 2 | 0x90 |  |
| 2437 | Tube Start | `tube_start_update` | 3 | 5 | 0x40 | [tube.h](../../include/pvars/tube.h) |
| 2438 |  | `space_explosion_draw_slot` | 5, 10, 15, 25 | made by code |  | [space_explosion.h](../../include/pvars/space_explosion.h) |
| 2440 | Glider Pad * | `glider_pad_update` | 8, 9, 19 | 3 | 0x10 |  |
| 2452 | Ant Ring | `ant_ring_update` | 3 | 12 | 0x10 | [ant_ring.h](../../include/pvars/ant_ring.h) |
| 2453 | Ant Bridge | `ant_bridge_update` | 3 | 8 | 0x80 | [ant_bridge.h](../../include/pvars/ant_bridge.h) |
| 2456 |  | `target_follower_update_l08` | 8, 19, 30 | made by code |  | [target_follower.h](../../include/pvars/target_follower.h) |
| 2458 | Raritanium * | `raritanium_pickup_update` | 8, 19 | 60 | 0x10 |  |
| 2460 | Blade Ball | `path_walker_update` | 0 | 13 | 0x390 | [path_walker.h](../../include/pvars/path_walker.h) |
| 2461 | Blue Swingshot Target * | `blue_swingshot_target_update` | 3, 4, 11, 20 | 7 |  |  |
| 2465 |  | `hit_effect_update` | 8, 19, 30 | made by code |  | [hit_effect.h](../../include/pvars/hit_effect.h) |
| 2466 | Mutant Swamp Beast | `mutant_swamp_beast_update` | 1 | 41 | 0x3A0 | [oozla_swamp_beast.h](../../include/pvars/oozla_swamp_beast.h) |
| 2467 | Factory Door | `factory_door_update` | 3 | 6 |  |  |
| 2468 | Factory Bot Door | `factory_door_update` | 3 | 5 |  |  |
| 2470 | Res Bot Door | `factory_door_update` | 3 | 13 |  |  |
| 2473 |  | `UpdateMovingEffectState` | 27 levels | made by code |  | [moving_effect.h](../../include/pvars/moving_effect.h) |
| 2477 |  | `effect_spawner_update_l17` | 17 | 12 | 0x90 | [effect_spawner.h](../../include/pvars/effect_spawner.h) |
| 2478 |  | `fan_update_l17` | 17 | 4 | 0x30 | [fan.h](../../include/pvars/fan.h) |
| 2480 |  |  | 2, 3, 9, 13, 16, 20 | 64 | 0xD0 |  |
| 2481 | Trash Can * | `UpdateCollisionTriggeredSpawner` | 3 | 6 | 0xA0 | [collision_triggered_spawner.h](../../include/pvars/collision_triggered_spawner.h) |
| 2482 |  | `trigger_phase_update` | 3 | 12 | 0x80 |  |
| 2484 | MSR II - Flamethrower v3.0 | `hover_enemy_update_l00` | 14 | 26 | 0x410 | [hover_enemy.h](../../include/pvars/hover_enemy.h) |
| 2485 |  | `three_part_turret_update` | 0 | made by code |  | [three_part_turret.h](../../include/structs/three_part_turret.h) |
| 2486 |  | `attached_effect_update` | 3 | 4 | 0x120 | [attached_effect.h](../../include/pvars/attached_effect.h) |
| 2487 | Scenery Ship * |  | 7, 13, 18, 20 | 50 | 0xD0 |  |
| 2489 |  | `spark_lane_update` | 22, 26 | 12 | 0x40 | [spark_lane.h](../../include/pvars/spark_lane.h) |
| 2491 |  | `UpdateTimedChildEffects` | 18 levels | made by code |  | [timed_child_effects.h](../../include/pvars/timed_child_effects.h) |
| 2492 |  | `UpdatePathFollowerAI` | 2 | 1 | 0x3D0 | [path_follower_ai.h](../../include/pvars/path_follower_ai.h) |
| 2493 |  | `flying_vehicle_update` | 4 | 3 | 0x1F0 | [flying_vehicle.h](../../include/pvars/flying_vehicle.h) |
| 2497 |  |  | 4, 11 | 2 |  |  |
| 2501 | Thugs-4-Less Brute | `ranged_enemy_update_l02`, `ranged_enemy_update_l15` | 2 | 25 | 0x390 | [ranged_enemy.h](../../include/pvars/ranged_enemy.h) |
| 2502 | Spitting Dune Crawler | `UpdateTaboraChaseEnemyAI` | 8 | 244 | 0x490 | [crawler.h](../../include/pvars/crawler.h) |
| 2503 |  | `target_follower_update_l00` | 0, 2, 4, 14, 17 | 31 | 0x1FC0 |  |
| 2504 |  | `UpdateCountdownExplosive` | 2 | 3 | 0xF0 | [countdown_explosive.h](../../include/pvars/countdown_explosive.h) |
| 2506 | Megacorp Gladiator | `armed_enemy_update_combat` | 2 | 12 | 0x300 | [armed_enemy.h](../../include/pvars/armed_enemy.h) |
| 2520 |  | `moby_reset_and_run_dispatch` | 2, 11 | made by code |  | [and_dispatch.h](../../include/pvars/and_dispatch.h) |
| 2527 |  | `UpdateInterpolatedParticleEmitter` | 3, 7, 20 | made by code |  | [interpolated_particle_emitter.h](../../include/pvars/interpolated_particle_emitter.h) |
| 2538 |  | `lift_platform_update` | 4 | 3 | 0xB0 |  |
| 2539 |  | `triggered_mover_update_l04` | 4 | 4 | 0x40 | [triggered_mover.h](../../include/pvars/triggered_mover.h) |
| 2544 |  | `linked_sequence_controller_update` | 4 | 2 | 0x80 | [barlow_linked_sequence.h](../../include/pvars/barlow_linked_sequence.h) |
| 2547 |  | `counter_meter_update` | 8, 19 | 2 | 0x10 | [counter_meter.h](../../include/pvars/counter_meter.h) |
| 2549 |  |  | 0, 14 | 43 |  |  |
| 2551 |  |  | 4, 11 | 13 |  |  |
| 2552 | Chainblade | `chainblade_update` | 2 | 1 | 0x3C0 | [chainblade.h](../../include/pvars/chainblade.h) |
| 2556 |  | `path_ferry_update` | 1 | 15 | 0x380 | [oozla_path_ferry.h](../../include/pvars/oozla_path_ferry.h) |
| 2559 |  | `break_on_hit_update` | 3 | 5 | 0x60 |  |
| 2560 |  | `UpdateEasedMoverMoby` | 1 | 4 | 0xB0 |  |
| 2562 |  | `trail_projectile_update_l03` | 3 | made by code |  | [endako_trail_projectile.h](../../include/pvars/endako_trail_projectile.h) |
| 2563 |  | `snd_emitter_update` | 2, 11 | 36 | 0xD0 | [snd_emitter.h](../../include/pvars/snd_emitter.h) |
| 2568 |  | `clank_scene_switch_update` | 3 | 1 | 0x40 | [clank_scene.h](../../include/pvars/clank_scene.h) |
| 2570 |  | `shared_record_reset_update` | 3 | 1 |  |  |
| 2571 |  | `camera_trigger_area_update` | 3 | 2 | 0x90 | [camera_trigger_area.h](../../include/pvars/camera_trigger_area.h) |
| 2580 |  | `turn_record_update_l09` | 9 | 1 | 0x1F70 | [record.h](../../include/pvars/record.h) |
| 2581 |  | `sliding_platform_update_l02` | 2 | 6 | 0x30 | [sliding_platform.h](../../include/pvars/sliding_platform.h) |
| 2583 |  | `UpdateWaterSheet` | 1 | 1 | 0x60 | [water_sheet2583.h](../../include/pvars/water_sheet2583.h) |
| 2590 |  | `hero_grabber_update` | 1 | 9 | 0x80 | [oozla_hero_grabber.h](../../include/pvars/oozla_hero_grabber.h) |
| 2591 |  | `path_follower_update_l11` | 11 | 1 | 0x20 | [path_follower.h](../../include/pvars/path_follower.h) |
| 2596 |  | `table_positioned_update` | 8 levels | 129 | 0x20 | [table_positioned.h](../../include/pvars/table_positioned.h) |
| 2598 |  | `breakable_debris_update_l01` | 1 | 29 | 0x60 | [breakable_debris.h](../../include/pvars/breakable_debris.h) |
| 2599 |  | `debris_piece_update_l01` | 1 | made by code |  | [debris_piece.h](../../include/pvars/debris_piece.h) |
| 2600 |  | `debris_piece_update_l01` | 1 | made by code |  | [debris_piece.h](../../include/pvars/debris_piece.h) |
| 2602 |  |  | 0, 14 | 33 |  |  |
| 2611 |  |  | 0, 14 | 18 |  |  |
| 2612 |  |  | 0, 14 | 40 |  |  |
| 2616 |  | `turn_record_update_l00` | 0, 9, 14 | 24 | 0x1F70 | [tracked.h](../../include/pvars/tracked.h) |
| 2628 | B2 Brawler | `brawler_legs_update` | 2 | 1 | 0x320 | [brawler_legs.h](../../include/pvars/brawler_legs.h) |
| 2633 | Mutant Fireflies | `mutant_firefly_update` | 1 | 35 | 0x2A0 | [mutant_firefly.h](../../include/pvars/mutant_firefly.h) |
| 2635 | B2 Brawler Head * | `brawler_head_react_hero_near` | 2 | 1 |  |  |
| 2638 | Megacorp Chickenbot | `chickenbot_state_machine_update` | 2, 26 | 141 | 0x340 | [chickenbot.h](../../include/pvars/chickenbot.h) |
| 2640 |  | `LaunchSpawnerMobyUpdate` | 6 | 4 | 0x150 | [launch_spawner_moby.h](../../include/pvars/launch_spawner_moby.h) |
| 2643 |  | `UpdateOozlaTiltingLift` | 1 | 4 | 0xB0 |  |
| 2644 | Swamp Monster II | `swamp_monster_update` | 1 | 1 | 0x320 | [swamp_monster.h](../../include/pvars/swamp_monster.h) |
| 2645 |  | `table_positioned_b_update` | 8 levels | 59 | 0x20 | [table_positioned_b.h](../../include/pvars/table_positioned_b.h) |
| 2646 |  | `water_surface_update` | 1 | 8 | 0x150 |  |
| 2647 |  | `trigger_update_l02` | 2 | 1 | 0x10 | [trigger2647.h](../../include/pvars/trigger2647.h) |
| 2648 |  | `LaunchSpawnerMobyUpdate` | 4 | 2 | 0x150 | [launch_spawner_moby.h](../../include/pvars/launch_spawner_moby.h) |
| 2649 |  | `bot_update` | 14 | 2 | 0x3C0 | [bot.h](../../include/pvars/bot.h) |
| 2650 | Mini-Nuke | `mini_nuke_update_l00`, `mini_nuke_update_l04` | 27 levels | made by code |  | [mini_nuke.h](../../include/pvars/mini_nuke.h) |
| 2651 | Hoverbomb Gun | `hoverbomb_gun_update` | 27 levels | made by code |  | [hoverbomb_gun.h](../../include/pvars/hoverbomb_gun.h) |
| 2653 | Sheepinator | `sheepinator_update` | 27 levels | made by code |  | [sheepinator_gun.h](../../include/pvars/sheepinator_gun.h) |
| 2657 |  | `progress_pickup_update` | 2, 12 | 4 | 0xA0 | [progress_pickup.h](../../include/pvars/progress_pickup.h) |
| 2661 | Megaturret Glove | `megaturret_glove_update` | 27 levels | made by code |  | [megaturret_glove.h](../../include/pvars/megaturret_glove.h) |
| 2666 |  | `UpdateCuboidTriggeredMoby` | 1 | 1 | 0xC0 |  |
| 2667 |  | `UpdateCuboidTriggeredMoby` | 1 | 1 | 0xC0 |  |
| 2668 |  | `moby_hide_on_start` | 22 | 13 | 0x10 |  |
| 2674 |  | `spark_shot_update_l03` | 3, 7 | made by code |  | [spark_shot.h](../../include/pvars/spark_shot.h) |
| 2676 |  |  | 17 | 2 |  |  |
| 2679 | Hoverbike Race Bomb * | `hoverbike_bomb_update` | 11 | made by code |  | [hoverbike_bomb.h](../../include/pvars/hoverbike_bomb.h) |
| 2681 |  | `moby_state_update` | 26 | 6 | 0xD0 | [moby_state.h](../../include/pvars/moby_state.h) |
| 2682 |  |  | 26 | 4 |  |  |
| 2683 |  | `scrolling_ribbon_update` | 1 | 3 | 0xA0 | [scrolling_ribbon.h](../../include/pvars/scrolling_ribbon.h) |
| 2688 |  | `bouncing_debris_update_l16` | 16, 22, 23 | made by code |  | [bouncing_debris2.h](../../include/pvars/bouncing_debris2.h) |
| 2690 |  | `UpdateTargetSeekingProjectile` | 27 levels | made by code |  | [target_seeking_projectile.h](../../include/pvars/target_seeking_projectile.h) |
| 2701 | Swamp Monster I | `swamp_monster_arm_update` | 1 | 3 | 0x100 | [swamp_monster_arm.h](../../include/pvars/swamp_monster_arm.h) |
| 2702 | Swamp Monster I | `swamp_monster_eye_update` | 1 | 1 | 0xE0 | [swamp_monster_eye.h](../../include/pvars/swamp_monster_eye.h) |
| 2706 |  | `water_floater_update` | 1 | 16 | 0x30 | [water_floater.h](../../include/pvars/water_floater.h) |
| 2707 |  | `water_floater_update` | 1 | 12 | 0x30 | [water_floater.h](../../include/pvars/water_floater.h) |
| 2709 |  | `cutscene_trigger_update` | 1 | 1 | 0x10 |  |
| 2713 |  | `rotating_effect_update` | 4, 11 | 25 | 0x60 | [rotating_effect.h](../../include/pvars/rotating_effect.h) |
| 2715 |  | `thrown_shot_update` | 27 levels | made by code |  | [thrown_shot.h](../../include/pvars/thrown_shot.h) |
| 2716 | Slot Machine | `UpdateSlotMachine` | 2 | 13 | 0xB0 | [slot.h](../../include/pvars/slot.h) |
| 2717 |  | `UpdateTriggeredTransformMover` | 1 | 2 | 0xC0 | [triggered_transform_mover.h](../../include/pvars/triggered_transform_mover.h) |
| 2718 |  | `launched_projectile_update` | 1 | made by code |  | [launched_projectile.h](../../include/pvars/launched_projectile.h) |
| 2719 |  | `launched_projectile_update` | 1 | made by code |  | [launched_projectile.h](../../include/pvars/launched_projectile.h) |
| 2720 |  | `UpdateCuboidTriggeredMoby` | 1 | 2 | 0xC0 |  |
| 2721 |  | `UpdateCuboidTriggeredMoby` | 1 | 2 | 0xC0 |  |
| 2724 |  | `effect_spawner_update_l02` | 2 | 12 | 0x90 | [effect_spawner2724.h](../../include/pvars/effect_spawner2724.h) |
| 2726 |  | `tether_update` | 2 | 2 | 0x60 | [tether.h](../../include/pvars/tether.h) |
| 2727 |  | `UpdateTriggeredTransformMover` | 1 | 1 | 0xC0 | [triggered_transform_mover.h](../../include/pvars/triggered_transform_mover.h) |
| 2729 |  | `moby_trigger_explosion` | 22 | 127 | 0x40 |  |
| 2730 | Elevator * | `moving_platform_update` | 8, 18 | 3 | 0xA0 | [moving_platform.h](../../include/pvars/moving_platform.h) |
| 2731 |  | `pulsing_sliding_block_update`, `tether_anchor_update` | 2, 12 | 5 | 0x20 | [pulsing_sliding_block.h](../../include/pvars/pulsing_sliding_block.h) |
| 2732 |  | `pulsing_sliding_block_update`, `tether_anchor_update` | 2, 12 | 5 | 0x20 | [pulsing_sliding_block.h](../../include/pvars/pulsing_sliding_block.h) |
| 2734 |  | `oozla_launcher_update` | 1 | 1 | 0x50 |  |
| 2735 |  | `actor_prepare_first_frame` | 2 | 32 | 0x60 |  |
| 2736 |  | `swing_platform_update` | 2 | 64 | 0x60 | [maktar_nebula_swing_platform.h](../../include/pvars/maktar_nebula_swing_platform.h) |
| 2739 |  | `triggered_removal_update` | 1 | 1 | 0x60 |  |
| 2740 |  |  | 1 | 1 |  |  |
| 2744 | Hoverbike Race Item Box * | `hoverbike_race_item_box_update` | 4, 11 | 14 | 0x50 | [race_item_box.h](../../include/pvars/race_item_box.h) |
| 2748 |  | `homing_shot_update_l04` | 4, 11 | made by code |  | [homing_shot2748.h](../../include/pvars/homing_shot2748.h) |
| 2749 |  | `homing_rocket_update` | 4, 11 | made by code |  | [homing_rocket.h](../../include/pvars/homing_rocket.h) |
| 2752 |  | `ring_of_light_update` | 0 | 4 | 0x230 | [ring_of.h](../../include/pvars/ring_of.h) |
| 2753 |  | `UpdateAranosVerticalLift` | 0 | 1 | 0xC0 |  |
| 2754 |  | `UpdateAranosLift` | 0 | 1 | 0xB0 |  |
| 2755 |  | `proximity_trigger_update` | 0, 14 | 4 |  |  |
| 2756 |  | `gate_update_l00` | 0, 14 | 8 | 0x20 |  |
| 2757 |  | `triggered_push_update` | 0 | 2 | 0x10 | [triggered_push.h](../../include/pvars/triggered_push.h) |
| 2758 |  | `aranos_drift_update` | 0 | 2 | 0x10 |  |
| 2759 |  | `triggered_turn_update` | 0 | 3 | 0x20 | [triggered2759.h](../../include/pvars/triggered2759.h) |
| 2760 |  | `random_turner_update` | 0 | 1 | 0x20 | [random_turner.h](../../include/pvars/random_turner.h) |
| 2761 |  | `aranos_spark_burst_update` | 0 | 1 | 0x90 |  |
| 2762 |  | `UpdateAranosButtonLift` | 0 | 1 | 0xB0 |  |
| 2763 |  | `path_platform_update` | 1 | 1 | 0xF0 | [path_platform.h](../../include/pvars/path_platform.h) |
| 2764 |  | `path_platform_update` | 1 | 1 | 0xF0 | [path_platform.h](../../include/pvars/path_platform.h) |
| 2766 |  | `UpdateItemVendorMoby` | 1 | 1 | 0x130 | [oozla_item_vendor.h](../../include/pvars/oozla_item_vendor.h) |
| 2779 |  | `UpdatePairedSparkEmitter` | 0 | 9 | 0x30 | [paired_spark_emitter.h](../../include/pvars/paired_spark_emitter.h) |
| 2783 |  | `platform_rider_update` | 2 | 6 | 0x90 | [platform_rider.h](../../include/pvars/platform_rider.h) |
| 2784 |  | `AmmoPickupUpdate` | 25 | 1 | 0x80 | [ammo_pickup2784.h](../../include/pvars/ammo_pickup2784.h) |
| 2788 |  | `swinging_mover_update` | 14 | 2 | 0x110 | [swinging_mover.h](../../include/pvars/swinging_mover.h) |
| 2789 |  | `lift_update_l14` | 14 | 1 | 0x90 | [aranos_prison_lift.h](../../include/pvars/aranos_prison_lift.h) |
| 2791 |  | `swinging_glow_update` | 14 | 6 | 0x20 | [swinging_glow.h](../../include/pvars/swinging_glow.h) |
| 2792 |  | `elevator_platform_update` | 14 | 5 | 0x80 | [elevator_platform.h](../../include/pvars/elevator_platform.h) |
| 2793 |  | `elevator_platform_update` | 14 | 1 | 0x80 | [elevator_platform.h](../../include/pvars/elevator_platform.h) |
| 2795 |  | `flying_away_update` | 14 | 3 | 0x20 | [flying_away.h](../../include/pvars/flying_away.h) |
| 2800 |  | `camera_trigger_update` | 1, 8, 9 | 5 | 0x50 |  |
| 2801 | Blitz Cannon | `UpdateSpreadWeapon` | 27 levels | made by code |  | [blitz_cannon.h](../../include/pvars/blitz_cannon.h) |
| 2802 |  | `bobbing_update` | 14 | 5 | 0x20 | [bobbing.h](../../include/pvars/bobbing.h) |
| 2803 |  | `path_follower_update_l02` | 2 | 4 | 0x210 | [maktar_path_follower.h](../../include/pvars/maktar_path_follower.h) |
| 2804 |  | `looping_effect_update` | 26 | 10 | 0x130 | [looping_effect.h](../../include/pvars/looping_effect.h) |
| 2806 | Multi-Star | `chopper_update` | 27 levels | made by code |  | [chopper.h](../../include/pvars/chopper.h) |
| 2807 |  | `breakable_object_update_l01` | 1 | 4 | 0x10 |  |
| 2809 |  |  | 8 levels | 72 |  |  |
| 2810 |  |  | 8 levels | 312 |  |  |
| 2811 |  |  | 8 levels | 72 |  |  |
| 2812 |  | `blast_hook_empty` | 7 levels | 83 |  |  |
| 2813 |  |  | 8 levels | 48 |  |  |
| 2814 |  | `UpdatePrisonEnergyField` | 14 | 19 | 0x90 |  |
| 2818 | Kilonoid | `kilonoid_update` | 27 levels | made by code |  | [synthenoid.h](../../include/pvars/synthenoid.h) |
| 2819 |  |  | 8 levels | 120 |  |  |
| 2823 |  | `water_raft_update` | 1 | 2 | 0xB0 | [water_raft.h](../../include/pvars/water_raft.h) |
| 2826 | MSR II - Flamethrower Model | `flying_enemy_update_l00` | 0 | 14 | 0x4D0 |  |
| 2827 | MSR I - Chainsaw Model | `robot_update` | 0 | 31 | 0x630 | [robot.h](../../include/pvars/robot.h) |
| 2829 |  | `smoke_emitter_update` | 14 | 72 | 0x60 | [smoke_emitter.h](../../include/pvars/smoke_emitter.h) |
| 2832 |  | `timed_state_effect_update` | 14 | 6 | 0xF0 | [timed_effect.h](../../include/pvars/timed_effect.h) |
| 2833 |  | `group_steering_update` | 14 | 1 | 0x10 | [group_steering.h](../../include/pvars/group_steering.h) |
| 2835 |  |  | 3, 13 | 42 | 0xD0 |  |
| 2837 |  |  | 3, 13 | 43 | 0xD0 |  |
| 2838 |  |  | 14 | 4 |  |  |
| 2839 |  |  | 14 | 4 |  |  |
| 2840 |  |  | 14 | 10 |  |  |
| 2841 |  | `keyed_group_update` | 14 | 25 | 0x70 | [keyed_group.h](../../include/pvars/keyed_group.h) |
| 2842 |  | `bursting_pod_update` | 1 | 5 | 0x80 | [bursting_pod.h](../../include/pvars/bursting_pod.h) |
| 2843 |  | `projectile_update_l02` | 3 | made by code |  | [projectile3.h](../../include/pvars/projectile3.h) |
| 2849 |  | `UpdateFloatingPlatform` | 1 | 59 | 0xE0 | [floating_platform.h](../../include/pvars/floating_platform.h) |
| 2850 | MSR I - Chainsaw Model | `combat_actor_update` | 2 | 14 | 0x500 | [combat_actor.h](../../include/pvars/combat_actor.h) |
| 2851 |  | `swaying_floater_update` | 3 | 19 | 0x40 | [swaying_floater.h](../../include/pvars/swaying_floater.h) |
| 2852 |  | `falling_object_update_l01` | 1 | made by code |  | [falling_object2852.h](../../include/pvars/falling_object2852.h) |
| 2853 |  | `camera_point_actor_update` | 2 | 1 | 0x190 | [camera_point_actor.h](../../include/pvars/camera_point_actor.h) |
| 2854 |  |  | 9 | 24 |  |  |
| 2855 |  |  | 9 | 3 |  |  |
| 2856 | Infiltrator Ball * | `UpdateTimedPathPuzzle`, `infiltrator_ball_update` | 8 levels | made by code |  | [timed_path_puzzle.h](../../include/pvars/timed_path_puzzle.h) |
| 2857 | Infiltrator Lock * | `infiltrator_lock_update` | 7 levels | 10 | 0x80 | [infiltrator_lock.h](../../include/pvars/infiltrator_lock.h) |
| 2859 | Mutant Muckdweller | `muckdweller_update` | 1 | 41 | 0x420 | [muckdweller.h](../../include/pvars/muckdweller.h) |
| 2861 | Enemy Hoverbike * | `enemy_hoverbike_update` | 4, 11 | 38 | 0x2E0 | [enemy_hoverbike.h](../../include/pvars/enemy_hoverbike.h) |
| 2862 |  | `UpdateCollidingTrailProjectile` | 27 levels | made by code |  | [colliding_trail_projectile.h](../../include/pvars/colliding_trail_projectile.h) |
| 2871 |  | `barlow_water_register_update` | 4 | 1 | 0x10 |  |
| 2874 | Arachnoid | `arachnoid_update` | 11 | 1 | 0x320 | [arachnoid.h](../../include/pvars/arachnoid.h) |
| 2877 |  | `debris_piece_update_l04` | 4, 11 | made by code |  | [debris_piece2.h](../../include/pvars/debris_piece2.h) |
| 2878 |  | `debris_piece_update_l04` | 4, 11 | made by code |  | [debris_piece2.h](../../include/pvars/debris_piece2.h) |
| 2879 |  | `debris_piece_update_l04` | 4, 11 | made by code |  | [debris_piece2.h](../../include/pvars/debris_piece2.h) |
| 2880 |  | `debris_piece_update_l04` | 4, 11 | made by code |  | [debris_piece2.h](../../include/pvars/debris_piece2.h) |
| 2881 |  | `effect_moby_start` | 0 | 1 |  |  |
| 2882 |  | `moby_init_on_first_frame_a` | 0 | 1 |  |  |
| 2883 |  |  | 0 | 11 |  |  |
| 2884 |  |  | 0 | 1 |  |  |
| 2885 |  | `moby_init_on_first_frame_b` | 0 | 2 |  |  |
| 2893 |  | `moby_init_on_first_frame_c` | 0 | 1 |  |  |
| 2894 |  |  | 8 levels | 602 |  |  |
| 2896 |  |  | 0 | 3 |  |  |
| 2897 |  | `moby_activate_once` | 0 | 1 |  |  |
| 2898 |  | `moby_init_on_first_frame_d` | 0 | 1 |  |  |
| 2899 |  | `moby_init_on_first_frame_e` | 0 | 1 |  |  |
| 2900 |  | `trigger_wait_update` | 4 | 1 | 0x10 |  |
| 2903 |  | `UpdateBoltCrank` | 6 | 3 | 0x40 | [bolt_crank.h](../../include/pvars/bolt_crank.h) |
| 2904 | Spider Bot * | `spider_bot_update` | 27 levels | made by code |  | [spider_bot.h](../../include/pvars/spider_bot.h) |
| 2905 |  | `UpdateArenaController` | 2 | 1 | 0x240 | [maktar_nebula_arena.h](../../include/pvars/maktar_nebula_arena.h) |
| 2906 |  | `projectile_update_l02` | 2, 15 | made by code |  | [projectile3.h](../../include/pvars/projectile3.h) |
| 2907 |  | `moby_spin_yaw` | 13 | 1 |  |  |
| 2908 |  | `moby_spin_yaw_alt` | 13 | 4 |  |  |
| 2913 |  | `moby_spin_yaw_fast` | 13 | 1 |  |  |
| 2919 |  | `moby_spin_yaw_slow` | 13 | 2 |  |  |
| 2920 |  | `moby_spin_yaw_small` | 13 | 1 |  |  |
| 2921 | Protopet | `protopet_update` | 18, 19, 20 | 333 | 0x330 | [protopet.h](../../include/pvars/protopet.h) |
| 2922 |  |  | 9 | 28 |  |  |
| 2923 |  | `pulsing_platform_trigger_update` | 11 | 13 | 0x40 | [pulsing_platform_trigger.h](../../include/pvars/pulsing_platform_trigger.h) |
| 2925 |  | `UpdateMobyGroupTrigger` | 11 | 7 | 0x20 |  |
| 2927 |  | `bobbing_platform_update_l11` | 11 | 5 | 0x30 | [bobbing_platform.h](../../include/pvars/bobbing_platform.h) |
| 2928 |  |  | 11 | 3 |  |  |
| 2929 |  | `joba_sliding_door_update` | 11 | 2 | 0x80 | [joba_sliding_door.h](../../include/pvars/joba_sliding_door.h) |
| 2930 |  | `joba_sliding_door_update` | 11 | 4 | 0x80 | [joba_sliding_door.h](../../include/pvars/joba_sliding_door.h) |
| 2931 |  | `joba_sliding_door_update` | 11 | 2 | 0x80 | [joba_sliding_door.h](../../include/pvars/joba_sliding_door.h) |
| 2932 |  | `joba_sliding_door_update` | 11 | 1 | 0x80 | [joba_sliding_door.h](../../include/pvars/joba_sliding_door.h) |
| 2934 |  | `sway_path_update` | 2 | 2 | 0x170 | [sway_path.h](../../include/pvars/sway_path.h) |
| 2937 |  |  | 7 | 1 |  |  |
| 2940 | Deser Rider (Joba) * | `UpdateJobaDialogueActor` | 11 | 1 | 0x130 | [joba_dialogue_actor.h](../../include/pvars/joba_dialogue_actor.h) |
| 2942 |  |  | 9 | 12 |  |  |
| 2943 |  | `small_projectile_update` | 0, 6, 7, 11, 14 | made by code |  | [small_projectile.h](../../include/pvars/small_projectile.h) |
| 2945 |  |  | 0 | 1 |  |  |
| 2946 |  |  | 0 | 1 |  |  |
| 2947 |  |  | 0 | 3 |  |  |
| 2948 |  | `load_forward_resident_address` | 30 | 1 |  |  |
| 2949 |  | `explosive_crate_update` | 3 | 2 | 0x130 |  |
| 2951 |  |  | 0 | 1 |  |  |
| 2952 | Grulch | `grulch_update` | 17 | 88 | 0x460 | [grulch.h](../../include/pvars/grulch.h) |
| 2953 |  | `beam_hazard_update` | 2, 11 | 30 | 0x40 | [beam_hazard.h](../../include/pvars/beam_hazard.h) |
| 3000 | Space Tourist * | `space_tourist_update_l12` | 12 | 10 | 0x890 | [space_tourist.h](../../include/pvars/space_tourist.h) |
| 3002 | Thugs-4-Less Henchman | `patrol_shooter_update` | 6 | 40 | 0x5D0 | [patrol_shooter.h](../../include/pvars/patrol_shooter.h) |
| 3004 |  | `UpdateHoverbikeRace` | 4, 11 | 2 | 0x770 | [hoverbike_racer.h](../../include/pvars/hoverbike_racer.h) |
| 3007 | Megacorp Robot Guard | `robot_guard_update` | 12, 17 | 10 | 0x330 | [robot_guard.h](../../include/pvars/robot_guard.h) |
| 3015 | Thugs-4-Less Attack Ship | `path_gunner_update` | 6 | 4 | 0x340 | [notak_path_gunner.h](../../include/pvars/notak_path_gunner.h) |
| 3019 | Two-Headed Smolgian Snapper | `snapper_update` | 17 | 50 | 0x8F0 | [snapper.h](../../include/pvars/snapper.h) |
| 3029 |  | `sliding_object_update` | 30 | 2 | 0x200 | [sliding_object.h](../../include/pvars/sliding_object.h) |
| 3031 |  | `thrown_burst_update_l04`, `thrown_burst_update_l00` | 27 levels | made by code |  | [thrown_burst.h](../../include/pvars/thrown_burst.h) |
| 3032 |  | `falling_chunk_update` | 27 levels | made by code |  | [falling_chunk.h](../../include/pvars/falling_chunk.h) |
| 3059 |  |  | 3 | 4 |  |  |
| 3060 |  | `random_offset_anim_start_l09` | 9 | 27 |  |  |
| 3061 |  | `elevator_update_l02` | 7 | 1 | 0x90 |  |
| 3062 |  | `portal_update` | 2, 26 | 2 | 0x40 | [portal.h](../../include/pvars/portal.h) |
| 3063 |  | `random_offset_anim_start_2_l09` | 9 | 6 |  |  |
| 3070 |  | `UpdateHomingMissile` | 27 levels | made by code |  | [homing_missile.h](../../include/pvars/homing_missile.h) |
| 3071 |  | `scrolling_texture_update_l14` | 14 | 5 | 0x20 | [scrolling_texture.h](../../include/pvars/scrolling_texture.h) |
| 3072 |  | `orbiting_moby_update` | 26 | 7 | 0x1B0 | [orbiting_moby.h](../../include/pvars/orbiting_moby.h) |
| 3074 |  | `moby_init_on_first_frame_f` | 0 | 1 |  |  |
| 3076 | Vaporizer | `vaporizer_update` | 27 levels | made by code |  | [vaporizer.h](../../include/pvars/vaporizer.h) |
| 3079 | Mini Nuke Projectile * | `mini_nuke_projectile_update` | 27 levels | made by code |  | [mini_nuke_projectile.h](../../include/pvars/mini_nuke_projectile.h) |
| 3082 |  | `aranos_spark_burst_update` | 0 | 1 | 0x90 |  |
| 3083 |  | `aranos_spark_burst_update` | 0 | 1 | 0x90 |  |
| 3084 |  | `aranos_spark_burst_update` | 0 | 1 | 0x90 |  |
| 3085 |  | `aranos_spark_burst_update` | 0 | 1 | 0x90 |  |
| 3093 |  |  | 2 | 2 |  |  |
| 3095 |  | `barlow_hit_countdown_update` | 4 | 1 |  |  |
| 3098 | Spawner * | `spawner_update_l08` | 8, 17 | 14 | 0x150 | [spawner3098.h](../../include/pvars/spawner3098.h) |
| 3099 |  | `breakable_update_l02` | 2 | 2 |  |  |
| 3104 | Turret * | `TurretUpdate` | 11 | 4 | 0x100 |  |
| 3105 |  | `random_turn_update` | 9 | 30 |  |  |
| 3106 |  | `tutorial_prompt_trigger_update` | 0 | 1 | 0x20 | [tutorial_prompt_trigger.h](../../include/pvars/tutorial_prompt_trigger.h) |
| 3107 |  | `hint_message_controller_update` | 1 | 1 | 0xC0 | [hint_message_controller.h](../../include/pvars/hint_message_controller.h) |
| 3108 |  | `hint_trigger_update` | 2 | 1 | 0xA0 | [hint_trigger.h](../../include/pvars/hint_trigger.h) |
| 3109 |  | `endako_help_voice_update` | 3 | 1 | 0x90 | [help_voice.h](../../include/pvars/help_voice.h) |
| 3110 |  | `barlow_hint_triggers_update` | 4 | 1 | 0x50 | [hint_triggers.h](../../include/pvars/hint_triggers.h) |
| 3113 |  | `UpdateRotatingTransformGroups` | 7 | 1 | 0x20 | [rotating_transform_groups.h](../../include/pvars/rotating_transform_groups.h) |
| 3114 |  | `tabora_progress_update` | 8 | 1 | 0x40 | [progress.h](../../include/pvars/progress.h) |
| 3115 |  | `region_scan_objects` | 9 | 1 | 0x60 |  |
| 3117 |  | `joba_subtitle_triggers_update` | 11 | 1 | 0x20 | [joba_subtitle_triggers.h](../../include/pvars/joba_subtitle_triggers.h) |
| 3118 |  | `UpdateTodanoSubtitleTriggers` | 12 | 1 | 0x30 | [todano_subtitle_triggers.h](../../include/pvars/todano_subtitle_triggers.h) |
| 3119 |  | `trigger_hint_update` | 13 | 1 | 0x10 | [trigger_hint.h](../../include/pvars/trigger_hint.h) |
| 3120 |  | `help_prompt_update` | 14 | 1 | 0x30 | [help_prompt.h](../../include/pvars/help_prompt.h) |
| 3122 |  | `hero_pull_and_hurt_on_contact` | 16 | 1 | 0x10 | [hero_pull_and_hurt_on_contact.h](../../include/pvars/hero_pull_and_hurt_on_contact.h) |
| 3124 |  | `two_step_hero_trigger_update` | 18 | 1 | 0x10 | [two.h](../../include/pvars/two.h) |
| 3125 |  | `linked_object_mover_update` | 19 | 1 | 0x40 | [grelbin_linked_object.h](../../include/pvars/grelbin_linked_object.h) |
| 3126 |  | `UpdateLinkedPlatformController` | 20 | 1 | 0x90 | [linked_platform.h](../../include/pvars/linked_platform.h) |
| 3128 |  | `UpdateBarlowConversationNpc` | 4 | 1 | 0x130 | [barlow_conversation_npc.h](../../include/pvars/barlow_conversation_npc.h) |
| 3131 | MSR II - Flamethrower Model | `flamethrower_robot_update_l02` | 2 | 20 | 0x2F0 | [flamethrower_robot.h](../../include/pvars/flamethrower_robot.h) |
| 3134 | Blade Ball | `blade_ball_update` | 2 | 20 | 0x1C0 | [blade_ball.h](../../include/pvars/blade_ball.h) |
| 3135 |  | `moby_init_on_first_frame_g` | 0 | 1 |  |  |
| 3138 |  |  | 3 | 1 |  |  |
| 3139 |  |  | 3 | 3 |  |  |
| 3142 |  | `museum_firing_gadget_update` | 30 | 1 | 0x80 |  |
| 3147 |  | `five_state_mechanism_update` | 6 | 1 | 0x10 | [five_mechanism.h](../../include/pvars/five_mechanism.h) |
| 3148 |  | `sweeping_scale_update` | 0, 14 | 100 |  |  |
| 3152 |  |  | 7 | 5 |  |  |
| 3153 |  | `message_sequence_update` | 2 | 1 | 0x20 | [message_sequence.h](../../include/pvars/message_sequence.h) |
| 3160 |  | `pose_ease_update` | 1 | 1 | 0xA0 | [pose_ease.h](../../include/pvars/pose_ease.h) |
| 3161 | Meteor Gun | `meteor_gun_update` | 27 levels | made by code |  | [meteor_gun.h](../../include/pvars/meteor_gun.h) |
| 3162 | Miniturret Glove | `miniturret_glove_update_l00` | 27 levels | made by code |  | [miniturret_glove.h](../../include/pvars/miniturret_glove.h) |
| 3164 |  | `particle_burst_emitter_update` | 0 | 7 | 0x10 | [particle_burst_emitter.h](../../include/pvars/particle_burst_emitter.h) |
| 3167 |  |  | 9 | 12 |  |  |
| 3168 | Teleporter * | `teleporter_update_l02` | 7 levels | 20 | 0x50 | [teleporter.h](../../include/pvars/teleporter.h) |
| 3171 |  | `collectible_pickup_update` | 13 levels | 77 | 0x10 | [collectible_pickup.h](../../include/pvars/collectible_pickup.h) |
| 3174 |  | `rotating_parts_update` | 11 levels | 64 | 0x1940 |  |
| 3182 |  |  | 3 | 2 |  |  |
| 3183 |  |  | 3 | 1 |  |  |
| 3184 |  |  | 3 | 1 |  |  |
| 3185 |  |  | 3 | 1 |  |  |
| 3186 |  |  | 3 | 1 |  |  |
| 3192 |  | `joba_sliding_door_update` | 11 | 7 | 0x80 | [joba_sliding_door.h](../../include/pvars/joba_sliding_door.h) |
| 3194 |  | `UpdateJobaPathFollower` | 11 | 1 | 0x80 | [joba_path_follower.h](../../include/pvars/joba_path_follower.h) |
| 3195 |  | `pulsing_platform_linked_update` | 11 | 9 | 0x90 | [pulsing_platform_linked.h](../../include/pvars/pulsing_platform_linked.h) |
| 3196 |  | `swinging_linked_moby_update` | 11 | 2 | 0x10 | [swinging_linked.h](../../include/pvars/swinging_linked.h) |
| 3197 |  |  | 11 | 8 |  |  |
| 3199 |  | `sliding_gate_update_l11` | 11 | 8 | 0x30 | [sliding_gate.h](../../include/pvars/sliding_gate.h) |
| 3201 |  | `energy_gate_update` | 2 | 1 | 0x40 | [maktar_nebula_energy_gate.h](../../include/pvars/maktar_nebula_energy_gate.h) |
| 3202 |  | `beam_emitter_update` | 2 | 4 | 0x20 | [maktar_beam_emitter.h](../../include/pvars/maktar_beam_emitter.h) |
| 3206 |  | `enemy_update_explode` | 13, 16 | 31 | 0x130 |  |
| 3207 |  | `decaying_enemy_update` | 13, 14, 16 | 22 | 0x130 | [decaying_enemy.h](../../include/pvars/decaying_enemy.h) |
| 3208 |  |  | 0 | 1 |  |  |
| 3209 |  | `homing_shot_update_4_l00` | 27 levels | made by code |  | [homing_missile.h](../../include/pvars/homing_missile.h) |
| 3210 | Thugs-4-Less Leader (Helicopter) | `endako_boss_update` | 3 | 1 | 0x420 | [endako_boss.h](../../include/pvars/endako_boss.h) |
| 3211 |  | `hero_proximity_value_update` | 0 | 1 | 0x10 |  |
| 3212 |  | `object_group_toggle_update` | 0, 11 | 12 | 0x20 | [object_group.h](../../include/pvars/object_group.h) |
| 3214 | MSR I - Chainsaw Model | `creature_update` | 26 | 14 | 0x2F0 | [flying_creature.h](../../include/pvars/flying_creature.h) |
| 3215 |  | `lift_update_l02` | 2 | 2 | 0x100 | [maktar_nebula_lift.h](../../include/pvars/maktar_nebula_lift.h) |
| 3217 |  | `quad_flicker_update` | 26 | 1 | 0x20 | [quad_flicker.h](../../include/pvars/quad_flicker.h) |
| 3220 |  |  | 11 | 10 |  |  |
| 3232 |  | `collectible_marker_update` | 1 | 1 | 0x10 | [collectible_marker.h](../../include/pvars/collectible_marker.h) |
| 3242 |  |  | 2 | 1 |  |  |
| 3253 |  | `flashing_ring_update` | 7 levels | 45 | 0x70 | [flashing_ring.h](../../include/pvars/flashing_ring.h) |
| 3254 |  | `text_show_message_clear_flag` | 22 | 12 | 0x40 |  |
| 3259 |  | `homing_shot_update_2_l00` | 27 levels | made by code |  | [homing_shot.h](../../include/pvars/homing_shot.h) |
| 3260 | Megacorp Hover Tank | `hover_tank_update` | 9, 20 | 12 | 0x430 | [hover_tank.h](../../include/pvars/hover_tank.h) |
| 3261 |  |  | 2 | 3 |  |  |
| 3262 |  | `hrugis_beam_update` | 10 | 16 | 0x280 | [hrugis_beam.h](../../include/pvars/hrugis_beam.h) |
| 3275 |  | `cam_mode_noop_b` | 9 | 3 |  |  |
| 3276 |  | `capture_lift_update` | 2, 11 | 20 | 0x10 | [capture_lift.h](../../include/pvars/capture_lift.h) |
| 3279 |  | `coin_gated_door_update` | 6 | 3 | 0x130 | [coin_gated.h](../../include/pvars/coin_gated.h) |
| 3288 |  | `swinging_update` | 13 | 6 | 0x10 | [swinging.h](../../include/pvars/swinging.h) |
| 3290 |  | `part_spawn_three_bursts` | 0 | 4 |  |  |
| 3291 | Ammo * | `AmmoPickupUpdate` | 27 levels | made by code |  | [ammo_pickup2784.h](../../include/pvars/ammo_pickup2784.h) |
| 3293 |  | `skill_point_zone_update` | 6 | 1 | 0x40 | [skill_point_zone.h](../../include/pvars/skill_point_zone.h) |
| 3294 |  |  | 4 | 5 |  |  |
| 3299 | Gravity Bomb | `gravity_bomb_launcher_update` | 27 levels | made by code |  | [gravity_bomb_launcher.h](../../include/pvars/gravity_bomb_launcher.h) |
| 3300 |  | `gravity_bomb_projectile_update` | 27 levels | made by code |  | [gravity_bomb.h](../../include/pvars/gravity_bomb.h) |
| 3302 |  | `barlow_lift_update` | 4 | 2 | 0x10 | [barlow_lift.h](../../include/pvars/barlow_lift.h) |
| 3303 |  | `hero_lightning_burst_update` | 27 levels | made by code |  | [hero_lightning_burst.h](../../include/pvars/hero_lightning_burst.h) |
| 3305 |  | `color_fade_update_l00` | 12 levels | 77 | 0x70 | [color.h](../../include/pvars/color.h) |
| 3306 | Megacorp Security Turret | `UpdateBeamLinkEmitter` | 9 | 4 | 0xB0 | [beam_link_emitter.h](../../include/pvars/beam_link_emitter.h) |
| 3310 | HK-22 | `hk22_update` | 27 levels | made by code |  | [hk22.h](../../include/pvars/hk22.h) |
| 3311 |  | `UpdateChildMobyStream` | 4, 11 | 6 | 0x80 | [child_moby_stream.h](../../include/pvars/child_moby_stream.h) |
| 3315 |  | `UpdateBouncingExplosive` | 27 levels | made by code |  | [bouncing_explosive.h](../../include/pvars/bouncing_explosive.h) |
| 3317 | Joba Tribesmen | `tribesman_update_l11` | 11 | 34 | 0x590 | [joba_tribesman.h](../../include/pvars/joba_tribesman.h) |
| 3318 | Joba Tribesmen | `tribe_fighter_update` | 11 | 9 | 0x5C0 | [tribe_fighter.h](../../include/pvars/tribe_fighter.h) |
| 3319 |  | `vaporizer_bolt_update` | 27 levels | made by code |  | [vaporizer_bolt.h](../../include/pvars/vaporizer_bolt.h) |
| 3320 |  |  | 7 | 1 |  |  |
| 3321 |  |  | 7 | 11 |  |  |
| 3322 |  | `UpdateImpactProjectile` | 16 | made by code |  | [impact_projectile.h](../../include/pvars/impact_projectile.h) |
| 3324 |  | `explosive_crate_update` | 3 | 1 | 0x130 |  |
| 3325 |  | `pulsing_glow_update` | 4, 6, 7, 12, 13 | 100 | 0x10 | [pulsing_glow.h](../../include/pvars/pulsing_glow.h) |
| 3328 |  |  | 7 | 1 |  |  |
| 3329 |  | `UpdateHomingProjectile` | 27 levels | made by code |  | [homing_projectile1497.h](../../include/pvars/homing_projectile1497.h) |
| 3334 |  | `scrolling_texture_update_l09` | 9, 16 | 2 | 0x10 | [scrolling_texture3334.h](../../include/pvars/scrolling_texture3334.h) |
| 3335 | Jobian Saur-Beast | `saur_beast_update` | 11 | 10 | 0x350 | [saur_beast.h](../../include/pvars/saur_beast.h) |
| 3336 |  | `UpdateBeamEndpointAndParticles` | 2, 11 | made by code |  | [beam_endpoint_and_particles.h](../../include/pvars/beam_endpoint_and_particles.h) |
| 3337 | Megacorp Security Turret | `UpdateBeamLink` | 9 | made by code |  | [beam_link.h](../../include/pvars/beam_link.h) |
| 3339 |  |  | 11 | 6 |  |  |
| 3341 |  | `breakable_piece_update` | 2 | 26 | 0x10 | [breakable_piece.h](../../include/pvars/breakable_piece.h) |
| 3343 | Megacorp Trooper | `trooper_legs_update` | 9, 20 | 153 | 0x4D0 | [trooper.h](../../include/pvars/trooper.h) |
| 3346 |  | `UpdateBeamLinkSlots` | 9 | 1 | 0x10 |  |
| 3355 |  | `thrown_projectile_update_l11` | 11 | made by code |  | [thrown_projectile.h](../../include/pvars/thrown_projectile.h) |
| 3356 |  | `entity_sender_update` | 7 | 11 | 0x30 | [siberius_entity_sender.h](../../include/pvars/siberius_entity_sender.h) |
| 3357 | Blade Ball | `group_entity_update` | 7 | 16 | 0x280 | [siberius_group_entity.h](../../include/pvars/siberius_group_entity.h) |
| 3358 |  | `twin_trail_effect_update` | 0, 14 | 90 |  |  |
| 3361 |  | `moby_destroy_when_level_flag` | 7 | 2 |  |  |
| 3366 |  |  | 4 | 2 |  |  |
| 3367 |  |  | 4 | 1 |  |  |
| 3369 | MSR I - Chainsaw v2.0 | `UpdateSiberiusEntityActions` | 7 | 37 | 0x370 | [siberius_entity_actions.h](../../include/pvars/siberius_entity_actions.h) |
| 3370 | MSR II - Flamethrower v2.0 | `shooter_entity_update` | 7 | 34 | 0x360 | [siberius_shooter_entity.h](../../include/pvars/siberius_shooter_entity.h) |
| 3372 |  |  | 6, 13 | 37 | 0xD0 |  |
| 3376 | Megacorp Sentinel | `patrol_drone_update` | 9 | 8 | 0x450 | [patrol_drone.h](../../include/pvars/patrol_drone.h) |
| 3378 |  | `sliding_part_update` | 11 | 2 | 0x30 | [sliding_part.h](../../include/pvars/sliding_part.h) |
| 3383 | Nidbot | `flying_enemy_update_l11` | 11 | 24 | 0x310 | [joba_enemy3.h](../../include/pvars/joba_enemy3.h) |
| 3387 |  | `burst_debris_update` | 7 | 1 | 0x40 |  |
| 3388 |  | `timed_trigger_slots_update` | 7 | 1 | 0xC0 |  |
| 3389 |  | `barrier_pieces_update` | 22, 23 | 244 | 0x1CF0 | [barrier_pieces.h](../../include/pvars/barrier_pieces.h) |
| 3390 |  | `UpdateBarlowItemVendor` | 4 | 1 | 0x130 | [barlow_item_vendor.h](../../include/pvars/barlow_item_vendor.h) |
| 3392 |  |  | 3 | 15 | 0x10 |  |
| 3396 |  | `launcher_sequence_update` | 7 | 4 | 0x130 | [launcher_sequence.h](../../include/pvars/launcher_sequence.h) |
| 3398 |  |  | 9 | 9 |  |  |
| 3401 |  | `moving_platform_update` | 9 | 2 | 0xA0 | [moving_platform.h](../../include/pvars/moving_platform.h) |
| 3402 | Megapede | `UpdateRotorGroupState` | 11 | 1 | 0x390 | [chain_creature.h](../../include/pvars/chain_creature.h) |
| 3403 |  | `UpdateTumbleAndFireStates` | 11 | 10 | 0x2F0 | [tumbling_fighter.h](../../include/pvars/tumbling_fighter.h) |
| 3404 |  |  | 11 | 1 |  |  |
| 3406 |  | `UpdateTimedParticleEmitter` | 27 levels | made by code |  | [timed_particle_emitter.h](../../include/pvars/timed_particle_emitter.h) |
| 3412 |  |  | 26 | 1 |  |  |
| 3413 |  | `ramping_flyer_update` | 22, 23 | made by code |  | [ramping_flyer.h](../../include/pvars/ramping_flyer.h) |
| 3415 | Blade Ball v2.0 | `dobbo_path_enemy_update` | 9 | 12 | 0x2A0 | [dobbo_path_enemy.h](../../include/pvars/dobbo_path_enemy.h) |
| 3420 | Train with Rail * | `train_update_l18` | 18 | 12 | 0xF0 |  |
| 3422 |  | `spark_trail_update` | 27 levels | made by code |  | [spark_trail.h](../../include/pvars/spark_trail.h) |
| 3424 |  | `pulsing_tint_update` | 14 | 2 | 0x10 | [aranos_prison_pulsing_tint.h](../../include/pvars/aranos_prison_pulsing_tint.h) |
| 3425 |  | `barlow_linked_fade_out_update` | 4 | 3 | 0x20 | [barlow_linked_fade.h](../../include/pvars/barlow_linked_fade.h) |
| 3429 |  | `gate_update_l13` | 13 | 32 | 0x10 | [gate.h](../../include/pvars/gate.h) |
| 3449 |  |  | 5, 25 | 15 |  |  |
| 3466 |  | `arena_controller_update` | 11 | 1 | 0x310 | [joba_arena.h](../../include/pvars/joba_arena.h) |
| 3471 |  | `linked_groups_toggle` | 4 | 1 | 0x20 | [linked_groups_toggle.h](../../include/pvars/linked_groups_toggle.h) |
| 3472 | Megacorp Chickenbot v2.0 | `dobbo_wandering_update` | 9 | 18 | 0x3E0 | [wandering.h](../../include/pvars/wandering.h) |
| 3477 |  | `lift_arm_tilt_down_update` | 13 | 32 | 0x10 | [lift_arm.h](../../include/pvars/lift_arm.h) |
| 3479 |  | `lift_arm_tilt_up_update` | 13 | 32 | 0x10 | [lift_arm_tilt_up.h](../../include/pvars/lift_arm_tilt_up.h) |
| 3480 | Elite Megacorp Gladiators | `security_robot_update` | 11 | 16 | 0x370 | [security_robot.h](../../include/pvars/security_robot.h) |
| 3483 | Train * | `train_update_l18` | 18 | 7 | 0xF0 |  |
| 3484 |  | `large_spark_trail_update` | 27 levels | made by code |  | [large_spark_trail.h](../../include/pvars/large_spark_trail.h) |
| 3485 |  | `switch_controller_update` | 9 | 1 | 0x150 | [dobbo_switch_controller.h](../../include/pvars/dobbo_switch_controller.h) |
| 3486 |  |  | 8 | 1 |  |  |
| 3489 |  | `moby_init_flag_once` | 13 | 1 |  |  |
| 3491 |  | `moby_activate_once` | 13 | 1 |  |  |
| 3496 |  | `barlow_hint_npc_update` | 4 | 1 | 0x130 | [barlow_hint_npc.h](../../include/pvars/barlow_hint_npc.h) |
| 3499 |  |  | 13 | 37 |  |  |
| 3500 |  |  | 14 | 1 |  |  |
| 3501 |  |  | 14 | 1 |  |  |
| 3502 |  |  | 14 | 1 |  |  |
| 3503 |  |  | 14 | 1 |  |  |
| 3504 | Megacorp Chickenbot | `wandering_creature_update_l06` | 6 | 87 | 0x340 | [notak_wandering_creature.h](../../include/pvars/notak_wandering_creature.h) |
| 3505 |  |  | 14 | 1 |  |  |
| 3506 |  |  | 14 | 2 |  |  |
| 3507 |  |  | 14 | 1 |  |  |
| 3508 |  |  | 14 | 1 |  |  |
| 3509 |  |  | 14 | 1 |  |  |
| 3510 |  |  | 14 | 1 |  |  |
| 3512 |  |  | 8 | 1 |  |  |
| 3518 |  |  | 14 | 1 |  |  |
| 3534 |  | `text_show_message_sound_clear_flag` | 22 | 17 | 0x40 |  |
| 3535 | MSR I - Chainsaw v3.0 | `smasher_robot_update` | 11 | 20 | 0x560 | [smasher_robot.h](../../include/pvars/smasher_robot.h) |
| 3536 |  |  | 13 | 2 |  |  |
| 3537 |  | `effect_moby_start` | 13 | 1 |  |  |
| 3539 |  |  | 16 | 1 |  |  |
| 3543 |  |  | 3 | 1 |  |  |
| 3544 |  |  | 3 | 2 |  |  |
| 3545 |  | `shot_update_l11` | 11, 16 | made by code |  | [shot.h](../../include/pvars/shot.h) |
| 3546 |  | `switch_update_l06` | 10 levels | 43 | 0x80 |  |
| 3548 | Slim Cognito Button * | `slim_cognito_button_update` | 3, 8, 13 | 6 | 0x20 | [slim_cognito.h](../../include/pvars/slim_cognito.h) |
| 3550 |  |  | 16 | 2 |  |  |
| 3551 |  | `trigger_linked_records_update` | 0, 2, 3, 11 | 6 | 0x40 | [trigger_linked_records.h](../../include/pvars/trigger_linked_records.h) |
| 3552 |  | `trigger_switch_update` | 9 | 3 | 0xC0 |  |
| 3553 |  |  | 13 | 5 |  |  |
| 3572 | MSR II - Flamethrower v3.0 | `flamethrower_robot_update_l11` | 11 | 16 | 0x360 | [joba_turret_enemy.h](../../include/pvars/joba_turret_enemy.h) |
| 3575 | Blade Ball v2.0 | `drone_update` | 11 | 24 | 0x200 | [joba_drone.h](../../include/pvars/joba_drone.h) |
| 3577 | Jobian Saur-Beast | `UpdateJobaCombatActor` | 11 | 8 | 0x260 | [joba_fighter.h](../../include/pvars/joba_fighter.h) |
| 3581 |  | `joba_ring_effect_update` | 11 | 23 | 0xB0 |  |
| 3585 |  | `aranos_spark_burst_update` | 0 | 1 | 0x90 |  |
| 3586 |  | `aranos_spark_burst_update` | 0 | 1 | 0x90 |  |
| 3595 |  | `space_ship_update` | 22 | 1 | 0x4F0 | [space_ship.h](../../include/pvars/space_ship.h) |
| 3597 | Slim Cognito Ship * | `slim_cognito_ship_update` | 3, 8, 13 | 3 | 0x30 | [slim_cognito2.h](../../include/pvars/slim_cognito2.h) |
| 3599 |  |  | 11 | 1 |  |  |
| 3600 |  | `UpdateDobboPaidOfferNpc` | 9 | 1 | 0x10 | [dobbo_paid_offer_npc.h](../../include/pvars/dobbo_paid_offer_npc.h) |
| 3604 | Bouncer | `bouncer_update` | 27 levels | made by code |  | [bouncer.h](../../include/pvars/bouncer.h) |
| 3610 |  | `path_guide_update` | 9 | 1 | 0x2A0 | [dobbo_path_guide.h](../../include/pvars/dobbo_path_guide.h) |
| 3611 |  | `cam_mode_noop_d` | 4 | 1 |  |  |
| 3612 |  | `cam_mode_noop_c` | 11 | 1 |  |  |
| 3614 |  |  | 10 | 48 |  |  |
| 3616 |  | `joba_shot_update` | 11 | 11 | 0x180 | [joba_shot2.h](../../include/pvars/joba_shot2.h) |
| 3620 |  |  | 12 | 1 |  |  |
| 3624 |  | `beam_update` | 7 | made by code |  | [siberius_beam.h](../../include/pvars/siberius_beam.h) |
| 3626 |  | `path_platform_update` | 2 | 1 | 0xF0 | [path_platform.h](../../include/pvars/path_platform.h) |
| 3629 |  | `beam_shot_update` | 11 | made by code |  | [joba_beam_shot.h](../../include/pvars/joba_beam_shot.h) |
| 3631 | Tetrabomb Gun | `tetrabomb_gun_update` | 27 levels | made by code |  | [tetrabomb_gun.h](../../include/pvars/tetrabomb_gun.h) |
| 3632 |  | `platform_update` | 7 | 1 | 0x130 | [simple_platform.h](../../include/pvars/simple_platform.h) |
| 3640 |  | `activation_trigger_update` | 1, 8 | 2 | 0x20 | [activation_trigger.h](../../include/pvars/activation_trigger.h) |
| 3642 |  | `spinning_effect_update` | 22, 23 | made by code |  | [spinning_effect.h](../../include/pvars/spinning_effect.h) |
| 3643 |  | `spin_shrink_update` | 22, 23 | made by code |  | [spin_shrink.h](../../include/pvars/spin_shrink.h) |
| 3645 |  | `spinning_effect_update_alt` | 22, 23 | made by code |  | [spinning_effect2.h](../../include/pvars/spinning_effect2.h) |
| 3646 | The Mystic * | `UpdateItemTraderNpc` | 8 | 1 | 0x130 | [item_trader_npc.h](../../include/pvars/item_trader_npc.h) |
| 3652 |  | `spark_burst_update_l04` | 4, 6, 7, 12 | made by code |  | [spark_burst2.h](../../include/pvars/spark_burst2.h) |
| 3657 |  | `UpdateJobaPulseController` | 11 | 1 | 0x10 | [joba_pulse.h](../../include/pvars/joba_pulse.h) |
| 3660 |  | `siberius_turret_update` | 7 | 4 | 0x90 | [fuse.h](../../include/pvars/fuse.h) |
| 3661 |  |  | 16 | 3 |  |  |
| 3662 |  |  | 0 | 1 |  |  |
| 3666 |  | `homing_bomb_update` | 7 | 3 | 0xA0 | [homing_bomb.h](../../include/pvars/homing_bomb.h) |
| 3667 |  |  | 13 | 2 |  |  |
| 3668 |  |  | 13 | 1 |  |  |
| 3670 |  |  | 13 | 2 |  |  |
| 3671 |  |  | 13 | 1 |  |  |
| 3675 | Glider * | `glider_update` | 8 | 1 | 0x10 | [glider.h](../../include/pvars/glider.h) |
| 3677 |  |  | 11 | 1 |  |  |
| 3678 |  | `talking_npc_update` | 9 | 1 | 0x120 | [talking_npc.h](../../include/pvars/talking_npc.h) |
| 3679 | The Unknown Thief | `boss_update` | 7 | 1 | 0x480 | [siberius_boss.h](../../include/pvars/siberius_boss.h) |
| 3680 |  | `sliding_door_update_l09` | 9 | 12 | 0x30 | [sliding_door.h](../../include/pvars/sliding_door.h) |
| 3684 |  | `bouncing_shot_update_l00` | 27 levels | made by code |  | [shot_spawn.h](../../include/pvars/shot_spawn.h) |
| 3690 | Thugs-4-Less Leader (Giant Mech) | `collectible_update_todano` | 12 | 1 | 0x10 | [collectible_todano.h](../../include/pvars/collectible_todano.h) |
| 3696 | Charge Boots | `charge_boots_pickup_update` | 27 levels | made by code |  | [charge_boots_pickup.h](../../include/pvars/charge_boots_pickup.h) |
| 3697 |  |  | 16 | 2 |  |  |
| 3698 |  |  | 16 | 12 |  |  |
| 3699 |  | `sinking_platform_update_l16` | 16 | 13 |  |  |
| 3700 |  |  | 16 | 1 |  |  |
| 3704 |  | `thrown_object_update_l08` | 8 | made by code |  | [thrown_object.h](../../include/pvars/thrown_object.h) |
| 3705 | Turret Spider Bot * | `UpdateTimedGroundActor` | 27 levels | made by code |  | [timed_ground_actor.h](../../include/pvars/timed_ground_actor.h) |
| 3706 | Tankbot Glove | `placement_object_update` | 27 levels | made by code |  | [placement_object.h](../../include/pvars/placement_object.h) |
| 3707 |  | `thrown_projectile_update_2_l11` | 11 | made by code |  | [thrown_projectile3707.h](../../include/pvars/thrown_projectile3707.h) |
| 3709 | Sheep * | `sheep_update` | 12 | 12 | 0x80 | [sheep.h](../../include/pvars/sheep.h) |
| 3711 |  | `swinging_arm_update_l16` | 16 | 1 | 0x10 |  |
| 3712 | Giant Clank Pad * | `giant_clank_pad_update` | 9, 18, 22 | 3 | 0x10 | [giant_clank_pad.h](../../include/pvars/giant_clank_pad.h) |
| 3713 |  |  | 13 | 4 |  |  |
| 3714 |  |  | 11 | 5 |  |  |
| 3716 |  | `UpdateReturningWaypointMover` | 9, 12 | 4 | 0x90 | [returning_waypoint_mover.h](../../include/pvars/returning_waypoint_mover.h) |
| 3717 |  | `spawner_update_l16` | 16 | 6 |  |  |
| 3718 |  | `companion_carrier_update` | 11 | 3 | 0x20 | [companion_carrier.h](../../include/pvars/companion_carrier.h) |
| 3719 |  | `rising_moby_update` | 3 | 1 | 0xC0 | [rising_moby.h](../../include/pvars/rising_moby.h) |
| 3721 |  | `move_to_pose_update` | 1 | 1 | 0x90 | [move_to_pose.h](../../include/pvars/move_to_pose.h) |
| 3722 |  |  | 11 | 2 |  |  |
| 3723 |  | `barlow_proximity_trigger_update` | 4 | 1 | 0x10 |  |
| 3725 |  | `barlow_start_trigger_update` | 4 | 1 |  |  |
| 3726 |  | `gate_trigger_two_flags_update` | 6 | 1 | 0x10 |  |
| 3727 |  | `gate_trigger_flag_a_update` | 6 | 1 | 0x10 |  |
| 3728 |  | `gate_trigger_flag_b_update` | 6 | 1 | 0x10 |  |
| 3731 |  | `spark_pod_update` | 2 | 55 | 0x10 | [spark_pod.h](../../include/pvars/spark_pod.h) |
| 3733 | Shady Salesman * | `UpdateJobaPurchaseController` | 11 | 1 | 0x130 | [joba_purchase.h](../../include/pvars/joba_purchase.h) |
| 3734 |  | `wandering_creature_update_l02` | 2 | 60 | 0x10 | [wandering_creature.h](../../include/pvars/wandering_creature.h) |
| 3740 |  | `spinning_parts_group_update` | 2, 26 | 2 | 0x10 | [spinning_parts_group.h](../../include/pvars/spinning_parts_group.h) |
| 3741 |  | `UpdateBoldanClock` | 13 | 1 | 0x30 | [boldan_clock.h](../../include/pvars/boldan_clock.h) |
| 3742 | Heavy Bouncer | `bouncer_update` | 27 levels | made by code |  | [bouncer.h](../../include/pvars/bouncer.h) |
| 3746 |  |  | 14 | 1 |  |  |
| 3747 | Thugs-4-Less Elite Henchman | `guard_update_l13` | 13, 16 | 77 | 0x380 | [guard.h](../../include/pvars/guard.h) |
| 3748 | Thugs-4-Less Brute, Class II | `guard_alt_update` | 13, 16 | 46 | 0x370 | [guard.h](../../include/pvars/guard.h) |
| 3749 |  | `UpdateBlastProjectile` | 12, 13, 16, 17, 30 | made by code |  | [blast_projectile.h](../../include/pvars/blast_projectile.h) |
| 3751 |  | `flying_projectile_update` | 13, 14, 16, 30 | made by code |  | [flying_projectile.h](../../include/pvars/flying_projectile.h) |
| 3754 |  | `flying_shot_update_l00` | 27 levels | made by code |  | [sheep_shot.h](../../include/pvars/sheep_shot.h) |
| 3755 |  | `UpdateExplodingTrailProjectile` | 27 levels | made by code |  | [exploding_trail_projectile.h](../../include/pvars/exploding_trail_projectile.h) |
| 3756 |  | `moby_update_unless_paused` | 7 | 1 | 0xC0 |  |
| 3757 | Black Sheepinator | `MorphorayUpdate` | 27 levels | made by code |  | [sheepinator_gun.h](../../include/pvars/sheepinator_gun.h) |
| 3758 |  | `explosion_update` | 13, 14, 16, 30 | made by code |  | [explosion.h](../../include/structs/explosion.h) |
| 3760 | Dark Sheep * | `dark_sheep_update` | 27 levels | made by code |  | [dark_sheep.h](../../include/pvars/dark_sheep.h) |
| 3761 |  | `gate_trigger_flag_c_update` | 6 | 1 | 0x10 |  |
| 3771 | Attack-Copter | `UpdateSnivelakAimingAndDebris` | 16 | 7 | 0x2C0 | [snivelak_aiming_and_debris.h](../../include/pvars/snivelak_aiming_and_debris.h) |
| 3773 |  | `projectile_update_l16` | 16, 30 | made by code |  | [projectile5.h](../../include/pvars/projectile5.h) |
| 3776 | Receiver Bot v1.0 | `receiver_bot_update` | 18, 19 | 27 | 0x400 |  |
| 3777 |  | `explosion_update`, `timed_effect_update` | 16, 23, 30 | made by code |  | [explosion.h](../../include/structs/explosion.h) |
| 3784 | Zodiac | `charging_weapon_update` | 27 levels | made by code |  | [charging_weapon.h](../../include/pvars/charging_weapon.h) |
| 3788 |  |  | 13 | 17 |  |  |
| 3789 |  |  | 12 | 9 |  |  |
| 3790 |  | `UpdateBouncingBlastProjectile` | 27 levels | made by code |  | [bouncing_blast_projectile.h](../../include/pvars/bouncing_blast_projectile.h) |
| 3792 |  | `rotating_trigger_update` | 18, 19, 20 | 16 | 0x20 | [rotating_trigger.h](../../include/pvars/rotating_trigger.h) |
| 3799 |  | `homing_shot_update_3_l00` | 27 levels | made by code |  | [homing_shot3799.h](../../include/pvars/homing_shot3799.h) |
| 3801 |  |  | 13 | 3 |  |  |
| 3803 |  | `triggered_move_to_target_update` | 19 | 8 | 0xA0 | [triggered.h](../../include/pvars/triggered.h) |
| 3804 |  | `warp_pad_update` | 19 | 8 | 0x20 | [warp_pad.h](../../include/pvars/warp_pad.h) |
| 3805 | Attack-Copter | `flying_enemy_update_l22` | 22 | 25 | 0x2C0 | [flying_enemy.h](../../include/pvars/flying_enemy.h) |
| 3806 |  | `leader_update` | 18 | 7 | 0xE0 | [leader.h](../../include/pvars/leader.h) |
| 3807 |  |  | 13 | 1 |  |  |
| 3808 |  | `UpdateRibbonTrailPoints` | 11, 13 | 38 | 0x40 | [ribbon_trail_points.h](../../include/pvars/ribbon_trail_points.h) |
| 3809 | Receiver Bot v3.0 | `receiver_bot_update` | 18, 19, 20 | 73 | 0x400 |  |
| 3814 |  |  | 13 | 1 |  |  |
| 3815 |  | `lightning_beam_machine_update` | 13 | 80 | 0x660 | [lightning_beam.h](../../include/pvars/lightning_beam.h) |
| 3816 |  | `rising_object_update` | 12 | 1 |  |  |
| 3820 |  |  | 18 | 35 |  |  |
| 3822 |  | `mission_timer_update` | 25 | 1 | 0x40 | [mission_timer.h](../../include/pvars/mission_timer.h) |
| 3823 | Mining Vehicle * | `mining_vehicle_update` | 8, 19 | 2 | 0x1F0 | [mining_vehicle.h](../../include/pvars/mining_vehicle.h) |
| 3826 |  | `rising_platform_update_l13` | 13 | 1 | 0x10 | [rising_platform3826.h](../../include/pvars/rising_platform3826.h) |
| 3827 |  |  | 13 | 1 |  |  |
| 3828 |  | `robot_update_l18` | 18 | 11 | 0x7F0 |  |
| 3833 |  | `linked_door_update_l03` | 3, 14 | 4 | 0x20 | [linked_door.h](../../include/pvars/linked_door.h) |
| 3834 |  | `cam_set_value_from_trigger_boxes` | 13 | 3 | 0x10 | [cam_value_from_trigger_boxes.h](../../include/pvars/cam_value_from_trigger_boxes.h) |
| 3836 |  | `floor_switch_update_l09` | 9, 13 | 3 | 0x10 | [floor_switch.h](../../include/pvars/floor_switch.h) |
| 3840 |  | `UpdateLinkedMobyFade` | 12 | 2 | 0x20 | [linked3840.h](../../include/pvars/linked3840.h) |
| 3841 |  | `UpdateDamoselGroupTriggerController` | 18 | 1 | 0x110 | [damosel_group_trigger.h](../../include/pvars/damosel_group_trigger.h) |
| 3842 |  | `breakable_object_update_timed` | 1 | 2 | 0x10 | [breakable_object_timed.h](../../include/pvars/breakable_object_timed.h) |
| 3843 |  |  | 19 | 20 |  |  |
| 3845 |  | `UpdateTargetedHeroLauncher` | 16, 17 | 25 | 0x50 | [targeted_hero_launcher.h](../../include/pvars/targeted_hero_launcher.h) |
| 3846 |  | `UpdateGroupLauncher` | 18 | 4 | 0x30 | [group_launcher.h](../../include/pvars/group_launcher.h) |
| 3848 |  | `breakable_object_update_basic` | 1 | 4 | 0x10 | [breakable_object.h](../../include/pvars/breakable_object.h) |
| 3850 | Extermibot | `extermibot_update_subsystems` | 18 | 38 | 0x890 | [extermibot.h](../../include/pvars/extermibot.h) |
| 3859 |  | `aranos_controller_update` | 0 | 1 | 0x50 | [aranos.h](../../include/pvars/aranos.h) |
| 3860 |  | `moby_wake_on_first_update` | 1 | 1 |  |  |
| 3861 |  | `stage_controller_update` | 2 | 1 | 0x10 |  |
| 3862 |  | `scripted_light_update` | 3 | 1 | 0x10 | [scripted_light.h](../../include/pvars/scripted_light.h) |
| 3871 |  | `linked_chain_reset` | 12 | 1 |  |  |
| 3872 |  | `flag_nodes_effect_update` | 13 | 1 |  |  |
| 3879 |  | `cutscene_update_spark_effects` | 17 | 1 |  |  |
| 3882 |  | `spark_burst_update_l20` | 20 | 1 |  |  |
| 3885 |  | `route_init_pool_record` | 3, 14 | 5 | 0x4A0 |  |
| 3886 |  | `breakable_object_update_burst` | 1 | 22 | 0x10 | [breakable_object_burst.h](../../include/pvars/breakable_object_burst.h) |
| 3887 |  | `MuseumVehicleUpdate` | 30 | 1 | 0xA0 |  |
| 3889 | Megacorp Trooper | `todano_guard_update` | 12 | 50 | 0x4B0 | [trooper.h](../../include/pvars/trooper.h) |
| 3890 |  | `breakable_debris_update_2_l01` | 1 | 4 | 0x10 | [breakable_debris3890.h](../../include/pvars/breakable_debris3890.h) |
| 3891 |  | `breakable_object_update_2_l01` | 1 | 28 | 0x10 |  |
| 3893 | Megacorp Hover Tank v2.0 | `UpdateSnivelakActivationAndDebris` | 16 | 4 | 0x360 | [snivelak_activation.h](../../include/pvars/snivelak_activation.h) |
| 3895 |  | `endako_breakable_update` | 3 | 50 | 0x10 | [endako_breakable.h](../../include/pvars/endako_breakable.h) |
| 3896 |  | `wall_arc_effect_update` | 3 | 13 | 0x10 | [wall_arc.h](../../include/pvars/wall_arc.h) |
| 3902 |  | `UpdateDestructibleObjectEffects` | 3 | 49 | 0x10 | [destructible_object_effects.h](../../include/pvars/destructible_object_effects.h) |
| 3913 |  |  | 30 | 3 |  |  |
| 3915 |  | `UpdateTriggeredTiltingPlatform` | 19 | 16 | 0xE0 |  |
| 3916 |  |  | 8 | 1 |  |  |
| 3917 |  | `swing_update` | 14 | 2 | 0x90 | [aranos_prison_swing.h](../../include/pvars/aranos_prison_swing.h) |
| 3918 |  | `snivelak_missile_update` | 16 | made by code |  | [snivelak_missile.h](../../include/pvars/snivelak_missile.h) |
| 3921 |  | `warp_ring_update` | 13, 30 | 4 | 0x50 | [warp_ring.h](../../include/pvars/warp_ring.h) |
| 3924 |  | `two_child_fade_update` | 18 | 1 | 0x20 |  |
| 3925 |  | `push_zone_update` | 13 | 1 | 0x30 |  |
| 3927 | Arctic Leviathan | `leviathan_update` | 19 | 33 | 0x320 | [leviathan.h](../../include/pvars/leviathan.h) |
| 3929 |  | `effect_ring_update` | 18 | 22 | 0x30 | [damosel_effect_ring.h](../../include/pvars/damosel_effect_ring.h) |
| 3933 |  | `timed_record_update` | 22 | made by code |  | [timed_record.h](../../include/pvars/timed_record.h) |
| 3937 |  | `barlow_effect_burst_update` | 4 | 4 | 0x10 | [barlow_effect_burst.h](../../include/pvars/barlow_effect_burst.h) |
| 3943 |  | `siberius_trigger_update` | 7 | 1 | 0x10 | [siberius_trigger.h](../../include/pvars/siberius_trigger.h) |
| 3945 |  | `slow_spinning_update` | 12 | 22 |  |  |
| 3946 |  | `single_child_rise_controller_update` | 12 | 1 | 0x20 | [single_child_rise_controller.h](../../include/pvars/single_child_rise_controller.h) |
| 3950 |  | `item_trigger_update_l14`, `item_trigger_update_l05` … | 16 levels | 33 | 0x10 |  |
| 3953 |  | `barlow_effect_emitter_update` | 4 | 33 | 0x10 | [barlow_effect_emitter.h](../../include/pvars/barlow_effect_emitter.h) |
| 3955 |  | `feltzin_enemy_a_update` | 5 | 10 | 0x280 | [feltzin_enemy_a.h](../../include/pvars/feltzin_enemy_a.h) |
| 3958 |  | `feltzin_enemy_b_update` | 5 | 5 | 0x280 | [feltzin_enemy_b.h](../../include/pvars/feltzin_enemy_b.h) |
| 3960 |  | `moby_noop_l03` | 16 | 1 | 0x160 |  |
| 3961 |  | `snivelak_update` | 16 | 1 | 0x410 | [snivelak.h](../../include/pvars/snivelak.h) |
| 3962 |  | `homing_projectile_update_l16` | 16, 30 | made by code |  | [homing_projectile.h](../../include/pvars/homing_projectile.h) |
| 3966 |  | `cam_update_swingshot` | 23 | 10 | 0x230 |  |
| 3967 | Mothership Boss Part * | `mothership_boss_part_update` | 23 | 1 | 0x630 | [mothership.h](../../include/pvars/mothership.h) |
| 3968 |  | `ribbon_update` | 14 | 18 | 0x50 | [ribbon.h](../../include/pvars/ribbon.h) |
| 3969 |  | `homing_helper_update` | 5 | made by code |  | [homing_helper.h](../../include/pvars/homing_helper.h) |
| 3970 |  | `moby_follow_point_route` | 5, 10, 15 | 3 | 0x1D0 | [point_route.h](../../include/pvars/point_route.h) |
| 3973 |  | `hrugis_boss_update` | 10 | 6 | 0x3F0 | [hrugis_cloud_boss.h](../../include/pvars/hrugis_cloud_boss.h) |
| 3974 |  | `hanging_object_update` | 10 | made by code |  | [hanging_object.h](../../include/pvars/hanging_object.h) |
| 3976 |  | `tethered_body_update` | 20 | 1 | 0xF0 | [tethered_body.h](../../include/pvars/tethered_body.h) |
| 3979 |  |  | 18 | 1 |  |  |
| 3981 |  | `cloud_puff_update` | 10 | 8 | 0x270 | [cloud_puff.h](../../include/pvars/cloud_puff.h) |
| 3982 |  | `mission_target_ship_update` | 10 | 30 | 0x270 | [mission_target.h](../../include/pvars/mission_target.h) |
| 3985 | Space Tourist * | `space_tourist_update_l14` | 14 | 2 | 0x780 |  |
| 3987 |  | `flying_enemy_update_l10` | 10, 15 | 52 | 0x270 | [flying_enemy3987.h](../../include/pvars/flying_enemy3987.h) |
| 3993 |  |  | 11 | 1 |  |  |
| 3994 |  |  | 19 | 26 |  |  |
| 3996 |  | `barlow_puff_update` | 4 | 1 |  |  |
| 3998 |  | `fireball_update` | 18 | made by code |  | [fireball.h](../../include/pvars/fireball.h) |
| 3999 |  | `barrier_field_update` | 12 | 3 | 0x120 |  |
| 4000 | TV Screens * | `tv_screens_update_l01`, `tv_screens_update_l07` | 1, 6, 8, 12, 14 | 7 | 0x10 |  |
| 4005 |  | `UpdateTodanoPathDriver` | 12 | 1 | 0x1A0 | [todano_path_driver.h](../../include/pvars/todano_path_driver.h) |
| 4010 |  | `fragments_burst_on_hit` | 6 | 4 |  |  |
| 4011 |  | `expanding_ring_blast_update` | 12 | 23 | 0x160 |  |
| 4014 |  | `sweeping_beam_update` | 12 | 4 | 0x120 | [sweeping_beam.h](../../include/pvars/sweeping_beam.h) |
| 4018 | Therm Water | `effect_group_update` | 6 | 5 | 0x40 | [therm_water.h](../../include/pvars/therm_water.h) |
| 4019 |  |  | 12 | 8 |  |  |
| 4020 | Mutant Test-Squirrels | `mutant_squirrel_update` | 12 | 53 | 0x480 | [mutant_squirrel.h](../../include/pvars/mutant_squirrel.h) |
| 4021 |  | `trigger_slot_burst_update` | 6 | 11 | 0x10 | [trigger_slot.h](../../include/pvars/trigger_slot.h) |
| 4022 | Gadgetron Hound of Cuddly Death | `gadgetron_hound_update` | 4 | 118 | 0x340 | [gadgetron_hound.h](../../include/pvars/gadgetron_hound.h) |
| 4024 |  | `three_child_break_controller_update` | 12 | 1 | 0x30 |  |
| 4025 |  | `UpdateThreeChildRiseController` | 12 | 1 | 0x20 | [three_child_rise.h](../../include/pvars/three_child_rise.h) |
| 4028 |  | `UpdateTodanoRotatingLift` | 12 | 3 | 0x90 | [todano_rotating_lift.h](../../include/pvars/todano_rotating_lift.h) |
| 4029 |  | `follower_update_l17` | 17 | 43 | 0xE0 | [smolg_follower.h](../../include/pvars/smolg_follower.h) |
| 4031 |  | `equipment_holder_update` | 5, 10, 15, 25 | 4 | 0x280 | [equipment_holder.h](../../include/pvars/equipment_holder.h) |
| 4032 |  | `spinning_trigger_burst_update` | 6 | 3 | 0x10 | [spinning_trigger.h](../../include/pvars/spinning_trigger.h) |
| 4033 |  | `rotating_trigger_burst_update` | 6 | 18 | 0x10 | [rotating_trigger_burst.h](../../include/pvars/rotating_trigger_burst.h) |
| 4034 |  | `destructible_machine_update` | 6 | 1 | 0x140 | [destructible_machine.h](../../include/pvars/destructible_machine.h) |
| 4036 |  | `UpdateTodanoShuttlePlatform` | 12 | 4 | 0x170 | [todano_shuttle_platform.h](../../include/pvars/todano_shuttle_platform.h) |
| 4037 |  | `UpdateTodanoShuttlePlatform` | 12 | 2 | 0x170 | [todano_shuttle_platform.h](../../include/pvars/todano_shuttle_platform.h) |
| 4038 |  | `UpdateTodanoPathMover` | 12 | 3 | 0x110 | [todano_path_mover.h](../../include/pvars/todano_path_mover.h) |
| 4039 |  | `UpdateTodanoPathMover` | 12 | 2 | 0x110 | [todano_path_mover.h](../../include/pvars/todano_path_mover.h) |
| 4040 |  | `UpdateTodanoPathMover` | 12 | 1 | 0x110 | [todano_path_mover.h](../../include/pvars/todano_path_mover.h) |
| 4046 |  | `effect_group_update` | 6 | 1 | 0x40 | [therm_water.h](../../include/pvars/therm_water.h) |
| 4047 |  | `effect_group_update` | 6 | 1 | 0x40 | [therm_water.h](../../include/pvars/therm_water.h) |
| 4048 |  |  | 6 | 1 |  |  |
| 4050 |  | `breakable_object_update_l06` | 6 | 41 | 0x10 | [breakable_object4050.h](../../include/pvars/breakable_object4050.h) |
| 4051 |  |  | 6 | 1 |  |  |
| 4052 |  | `breakable_object_alt_update` | 6 | 19 | 0x10 | [breakable_object_alt.h](../../include/pvars/breakable_object_alt.h) |
| 4054 |  | `effect_group_update` | 6 | 7 | 0x40 | [therm_water.h](../../include/pvars/therm_water.h) |
| 4055 |  | `hit_burst_update_l17` | 17 | 12 | 0x10 |  |
| 4056 | Elevator Dam | `UpdateTodanoLift` | 12 | 2 | 0x90 | [todano_lift.h](../../include/pvars/todano_lift.h) |
| 4057 | Secret Door | `secret_door_update` | 12 | 1 | 0x50 | [secret_door.h](../../include/pvars/secret_door.h) |
| 4058 |  |  | 6 | 16 |  |  |
| 4060 |  | `wake_actors_trigger_update` | 6 | 7 | 0x10 | [wake_actors.h](../../include/pvars/wake_actors.h) |
| 4062 |  |  | 6 | 17 |  |  |
| 4066 |  | `linked_rotation_follower_update` | 6 | 2 | 0x40 | [notak_linked_rotation.h](../../include/pvars/notak_linked_rotation.h) |
| 4068 |  | `effect_group_update` | 6 | 1 | 0x40 | [therm_water.h](../../include/pvars/therm_water.h) |
| 4069 |  | `trail_projectile_update_l06` | 6 | made by code |  | [notak_trail_projectile.h](../../include/pvars/notak_trail_projectile.h) |
| 4070 |  | `UpdateMoby4070` | 6 | 5 | 0x180 | [moby4070.h](../../include/pvars/moby4070.h) |
| 4072 |  | `burst_on_hit_update` | 6 | 13 |  |  |
| 4073 |  | `fragment_burst_update` | 6 | 21 | 0x10 | [fragment_burst.h](../../include/pvars/fragment_burst.h) |
| 4074 |  | `debris_burst_on_hit` | 6 | 6 |  |  |
| 4075 |  | `particle_emitter_update_l06` | 6 | 3 | 0x10 | [particle_emitter4075.h](../../include/pvars/particle_emitter4075.h) |
| 4076 |  | `path_shooter_update` | 12, 13 | 2 | 0x260 | [path_enemy.h](../../include/pvars/path_enemy.h) |
| 4081 |  |  | 6 | 42 |  |  |
| 4082 |  |  | 6 | 40 |  |  |
| 4083 | Megacorp Sweeper Bot | `UpdateEndakoRespawningEnemy` | 3 | 87 | 0x2F0 | [endako_respawning_enemy.h](../../include/pvars/endako_respawning_enemy.h) |
| 4088 | Vukovar Tribesmen | `tribesman_update_l04` | 4 | 49 | 0x580 | [barlow_tribesman.h](../../include/pvars/barlow_tribesman.h) |
| 4090 |  | `UpdateFeltzinProjectile` | 5, 10, 15, 25 | made by code |  | [feltzin_projectile.h](../../include/pvars/feltzin_projectile.h) |
| 4092 | Megacorp Rivet Bot | `UpdateEndakoPathActor` | 3 | 5 | 0x3E0 | [endako_path_actor.h](../../include/pvars/endako_path_actor.h) |
| 4093 | Megacorp Laser Bot | `laser_bot_update` | 3 | 28 | 0x350 | [laser_bot.h](../../include/pvars/laser_bot.h) |
| 4095 | Mutant Sandfly | `sandfly_update` | 8 | 296 | 0x260 | [sandfly.h](../../include/pvars/sandfly.h) |
| 4098 | Desert Dune Monster | `dune_monster_update` | 8 | 35 | 0x230 | [desert_dune_monster.h](../../include/pvars/desert_dune_monster.h) |
| 4100 | Megarocket Cannon | `megarocket_cannon_update` | 27 levels | made by code |  | [megarocket_cannon.h](../../include/pvars/megarocket_cannon.h) |
| 4102 |  | `UpdateTaboraSlotStates` | 8 | 1 | 0x10 |  |
| 4303 |  | `UpdateHomingPickup` | 5, 10, 15, 25 | made by code |  | [homing_pickup.h](../../include/pvars/homing_pickup.h) |
| 4304 | Y.E.T.I. | `yeti_update` | 19 | 700 | 0x320 | [yeti.h](../../include/pvars/yeti.h) |
| 4327 |  | `breakable_object_update_l09` | 9 | 25 | 0x10 | [breakable_object4327.h](../../include/pvars/breakable_object4327.h) |
| 4329 |  |  | 12, 18, 19, 20, 30 | 77 |  |  |
| 4330 |  | `spark_orb_update` | 11 | 48 | 0xA0 | [joba_spark_orb.h](../../include/pvars/joba_spark_orb.h) |
| 4332 |  | `spray_effect_update` | 17 | 8 | 0x10 | [spray_effect.h](../../include/pvars/spray_effect.h) |
| 4333 |  | `triggered_mover_update_l18` | 18 | 1 | 0xA0 | [damosel_triggered_mover.h](../../include/pvars/damosel_triggered_mover.h) |
| 4334 |  | `snivelak_turret_update` | 16 | 14 | 0x100 | [snivelak_turret.h](../../include/pvars/snivelak_turret.h) |
| 4335 |  | `triggered_flash_update` | 1 | 2 | 0x10 | [triggered_flash.h](../../include/pvars/triggered_flash.h) |
| 4336 |  | `destructible_burst_update` | 16 | 29 | 0x10 | [destructible_burst.h](../../include/pvars/destructible_burst.h) |
| 4337 |  | `destructible_smoke_burst_update` | 16 | 64 | 0x10 | [destructible_smoke_burst.h](../../include/pvars/destructible_smoke_burst.h) |
| 4339 |  | `item_seller_update` | 14 | 1 | 0x130 | [item_seller.h](../../include/pvars/item_seller.h) |
| 4341 |  | `feltzin_enemy_c_update` | 5 | 30 | 0x270 | [feltzin_enemy_c.h](../../include/pvars/feltzin_enemy_c.h) |
| 4342 |  | `endako_exploding_barrier_update` | 3 | 3 | 0x10 | [exploding_barrier.h](../../include/pvars/exploding_barrier.h) |
| 4344 |  | `spinning_target_update` | 18 | 1 | 0x70 | [spinning_target.h](../../include/pvars/spinning_target.h) |
| 4345 |  | `space_pickup_home_and_reward_b` | 5, 10, 15, 25 | made by code |  | [space_pickup_home_and_reward_b.h](../../include/pvars/space_pickup_home_and_reward_b.h) |
| 4346 |  | `spark_burst_update_l01` | 1 | 18 | 0x10 | [spark_burst.h](../../include/pvars/spark_burst.h) |
| 4347 |  | `UpdateSnivelakContactSparks` | 16 | 3 | 0x20 | [snivelak_contact_sparks.h](../../include/pvars/snivelak_contact_sparks.h) |
| 4348 |  | `rotating_platform_update` | 16 | 4 | 0x80 | [rotating_platform.h](../../include/pvars/rotating_platform.h) |
| 4349 |  | `rotating_platform_update` | 16 | 6 | 0x80 | [rotating_platform.h](../../include/pvars/rotating_platform.h) |
| 4350 |  | `rotating_platform_update` | 16 | 3 | 0x80 | [rotating_platform.h](../../include/pvars/rotating_platform.h) |
| 4351 |  | `lift_scene_update` | 14 | 1 | 0x90 | [lift_scene.h](../../include/pvars/lift_scene.h) |
| 4352 |  | `searchlight_update` | 14 | 1 | 0x20 |  |
| 4353 |  |  | 13 | 4 |  |  |
| 4355 |  | `feltzin_challenge_controller_update` | 5 | 1 | 0x60 | [feltzin_challenge.h](../../include/pvars/feltzin_challenge.h) |
| 4356 |  | `path_follower_update_l16` | 16 | 2 | 0x70 | [snivelak_path_follower.h](../../include/pvars/snivelak_path_follower.h) |
| 4357 | Joba Bird * | `wandering_creature_update_l11` | 11 | 38 | 0x1E0 | [joba_wandering_creature.h](../../include/pvars/joba_wandering_creature.h) |
| 4359 |  | `moby_activate_linked` | 16 | 1 | 0x20 | [linked_activator.h](../../include/pvars/linked_activator.h) |
| 4360 |  | `beam_to_target_update` | 14 | 21 | 0x10 | [beam_to_target.h](../../include/pvars/beam_to_target.h) |
| 4361 |  | `zone_color_pulse_update` | 12 | 1 | 0x10 | [zone_color_pulse.h](../../include/pvars/zone_color_pulse.h) |
| 4362 |  | `pulsing_light_update_l10` | 10 | 32 | 0x270 | [pulsing_light4362.h](../../include/pvars/pulsing_light4362.h) |
| 4364 |  | `hit_flash_update_l12` | 12 | 71 | 0x10 | [flash4364.h](../../include/pvars/flash4364.h) |
| 4370 |  |  | 20 | 1 |  |  |
| 4371 |  | `UpdateWaveMesh` | 12 | 1 | 0x30 | [wave_mesh.h](../../include/pvars/wave_mesh.h) |
| 4372 |  | `hit_burst_update_l12` | 12 | 26 | 0x10 | [burst4372.h](../../include/pvars/burst4372.h) |
| 4373 |  |  | 18 | 5 |  |  |
| 4378 |  | `feltzin_target_spawner_update` | 5 | 12 | 0x270 | [feltzin_target_spawner.h](../../include/pvars/feltzin_target_spawner.h) |
| 4379 |  | `snivelak_curved_projectile_update` | 16 | made by code |  | [curved_projectile.h](../../include/pvars/curved_projectile.h) |
| 4388 |  | `flying_away_update` | 14 | 2 | 0x20 | [flying_away.h](../../include/pvars/flying_away.h) |
| 4392 |  |  | 0 | 1 |  |  |
| 4393 |  |  | 0 | 1 |  |  |
| 4394 |  |  | 0 | 1 |  |  |
| 4395 | Megacorp Chickenbot | `guard_update_l14` | 14 | 23 | 0x340 | [aranos_prison_guard.h](../../include/pvars/aranos_prison_guard.h) |
| 4396 | MSR I - Chainsaw Model | `climbing_enemy_update` | 14 | 5 | 0x380 | [climbing_enemy.h](../../include/pvars/climbing_enemy.h) |
| 4398 |  | `spinning_marker_update_l16`, `spinning_marker_update_l13` | 13, 16 | 10 | 0x30 | [spinning_marker.h](../../include/pvars/spinning_marker.h) |
| 4400 |  | `hud_init_display_width_value`, `moby_init_from_rotation` | 14, 19 | 56 | 0x20 | [hud_display.h](../../include/pvars/hud_display.h) |
| 4402 |  | `big_burst_spark_emitter_update` | 12 | made by code |  | [big_burst_spark_emitter.h](../../include/pvars/big_burst_spark_emitter.h) |
| 4407 |  | `light_controller_update` | 8 levels | 40 | 0xF0 | [light_controller.h](../../include/pvars/light_controller.h) |
| 4409 |  | `debris_burst_update` | 2 | made by code |  | [debris_burst.h](../../include/pvars/debris_burst.h) |
| 4410 |  |  | 16 | 6 |  |  |
| 4411 |  | `glow_marker_update` | 14 | 1 | 0x20 | [glow_marker.h](../../include/pvars/glow_marker.h) |
| 4412 |  | `rising_platform_sound_update` | 13 | 1 | 0x10 | [rising_platform_sound.h](../../include/pvars/rising_platform_sound.h) |
| 4414 |  | `sliding_gate_update_l14` | 14 | 1 | 0x20 |  |
| 4419 |  | `hit_flash_update_l00` | 0 | 27 | 0x10 | [flash.h](../../include/pvars/flash.h) |
| 4421 |  | `trigger_box_update` | 16 | 1 |  |  |
| 4422 |  | `triggered_move_to_target_update` | 19 | 4 | 0xA0 | [triggered.h](../../include/pvars/triggered.h) |
| 4423 |  |  | 20 | 1 |  |  |
| 4424 |  |  | 20 | 3 |  |  |
| 4428 |  | `rotation_cycle_update` | 16 | 4 | 0x30 | [rotation_cycle.h](../../include/pvars/rotation_cycle.h) |
| 4429 |  | `grelbin_lift_update` | 19 | 8 | 0x10 | [grelbin_lift.h](../../include/pvars/grelbin_lift.h) |
| 4432 |  | `linked_door_update_l13` | 13 | 20 | 0x30 | [boldan_linked_door.h](../../include/pvars/boldan_linked_door.h) |
| 4433 |  | `sliding_platform_update_l18` | 18 | 17 | 0x30 | [damosel_sliding_platform.h](../../include/pvars/damosel_sliding_platform.h) |
| 4434 |  |  | 18 | 17 |  |  |
| 4435 |  |  | 13 | 3 |  |  |
| 4436 |  | `UpdateCuboidTrigger` | 16 | 3 | 0x30 | [cuboid_trigger.h](../../include/pvars/cuboid_trigger.h) |
| 4437 |  | `UpdateHrugisController` | 10 | 1 | 0x70 | [hrugis_finish_mission_reward.h](../../include/pvars/hrugis_finish_mission_reward.h) |
| 4439 |  | `barlow_encounter_trigger_update` | 4 | 1 | 0x10 | [barlow_encounter_trigger.h](../../include/pvars/barlow_encounter_trigger.h) |
| 4440 |  | `UpdateBouncingChildLauncher` | 18 | 8 | 0x90 | [bouncing_child_launcher.h](../../include/pvars/bouncing_child_launcher.h) |
| 4441 |  |  | 23 | 1 |  |  |
| 4447 |  | `pulsing_light_group_update` | 12, 30 | 4 | 0x40 | [pulsing_light_group.h](../../include/pvars/pulsing_light_group.h) |
| 4449 |  | `space_shot_home_and_trail` | 5, 10, 15, 25 | made by code |  | [space_shot.h](../../include/pvars/space_shot.h) |
| 4450 |  | `sweeping_laser_update` | 16 | 5 | 0x30 | [sweeping_laser.h](../../include/pvars/sweeping_laser.h) |
| 4452 |  | `UpdatePrisonPulseEffect` | 14 | 1 | 0xD0 |  |
| 4457 |  | `path_wandering_enemy_update` | 12 | 2 | 0x370 | [todano_path_wandering.h](../../include/pvars/todano_path_wandering.h) |
| 4458 |  | `explosion_update`, `timed_effect_update` | 5, 6, 10, 15, 25 | made by code |  | [explosion.h](../../include/structs/explosion.h) |
| 4461 |  | `UpdateBoldanVerticalPlatform` | 13 | 9 | 0xC0 | [boldan_vertical_platform.h](../../include/pvars/boldan_vertical_platform.h) |
| 4462 |  |  | 13 | 1 |  |  |
| 4464 |  | `rotating_object_update` | 20 | 3 | 0xA0 | [rotating_object.h](../../include/pvars/rotating_object.h) |
| 4467 |  | `homing_projectile_update_l05` | 5, 10, 15, 25 | made by code |  | [homing_projectile4467.h](../../include/pvars/homing_projectile4467.h) |
| 4470 |  | `moving_platform_update` | 19 | 1 | 0xA0 | [moving_platform.h](../../include/pvars/moving_platform.h) |
| 4471 |  | `yeti_group_spawner_update` | 19 | 32 | 0x150 | [yeti_group_spawner.h](../../include/pvars/yeti_group_spawner.h) |
| 4474 |  | `moby_wake_from_idle` | 11 | 2 |  |  |
| 4475 |  | `zone_event_trigger_update` | 12 | 1 | 0x10 | [zone_event_trigger.h](../../include/pvars/zone_event_trigger.h) |
| 4476 |  | `space_pickup_home_and_reward_a` | 5, 10, 15, 25 | made by code |  | [space_pickup_home_and_reward_a.h](../../include/pvars/space_pickup_home_and_reward_a.h) |
| 4477 |  | `space_pickup_home_and_reward_c` | 5, 10, 15, 25 | made by code |  | [space_pickup_c.h](../../include/pvars/space_pickup_c.h) |
| 4478 |  | `collectible_spot_update` | 11 | 1 | 0x30 | [collectible_spot.h](../../include/pvars/collectible_spot.h) |
| 4479 |  | `space_pickup_home_and_reward_d` | 5, 10, 15, 25 | made by code |  | [space_pickup_d.h](../../include/pvars/space_pickup_d.h) |
| 4482 |  | `UpdateProjectile` | 5, 10, 15, 25 | made by code |  | [projectile4482.h](../../include/pvars/projectile4482.h) |
| 4483 |  | `breakable_debris_update_l06` | 6 | 39 | 0x10 | [breakable_debris4483.h](../../include/pvars/breakable_debris4483.h) |
| 4484 |  | `breakable_object_update_l18` | 18 | 35 | 0x10 | [breakable_object4484.h](../../include/pvars/breakable_object4484.h) |
| 4486 |  | `breakable_debris_update_l18` | 18 | 17 | 0x10 | [breakable_debris4486.h](../../include/pvars/breakable_debris4486.h) |
| 4488 |  |  | 18 | 1 |  |  |
| 4490 |  | `museum_tweak_menu_update` | 30 | made by code |  | [museum_tweak_menu.h](../../include/pvars/museum_tweak_menu.h) |
| 4492 |  | `spark_orb_update` | 11 | 20 | 0xA0 | [joba_spark_orb.h](../../include/pvars/joba_spark_orb.h) |
| 4494 |  | `timed_record_update` | 23 | made by code |  | [timed_record.h](../../include/pvars/timed_record.h) |
| 4495 |  | `homing_shot_update_l22`, `homing_shot_update_l23` | 22, 23 | made by code |  | [dobbo_orbit_homing_shot.h](../../include/pvars/dobbo_orbit_homing_shot.h) |
| 4496 |  | `UpdateChargedProjectile`, `UpdateChargedProjectileEffects` | 22, 23 | made by code |  | [charged_projectile_effects.h](../../include/pvars/charged_projectile_effects.h) |
| 4497 |  | `trailing_projectile_update` | 5, 10, 15, 25 | made by code |  | [trailing_projectile.h](../../include/pvars/trailing_projectile.h) |
| 4499 |  | `expanding_effect_update` | 5, 10, 15, 25 | made by code |  | [explosion.h](../../include/structs/explosion.h) |
| 4501 |  | `wave_line_update` | 27 levels | made by code |  | [wave_line.h](../../include/pvars/wave_line.h) |
| 4504 |  | `museum_water_update` | 30 | 1 |  |  |
| 4506 |  |  | 30 | 1 |  |  |
| 4507 |  | `level_marker_update_fading` | 20 | 11 | 0x20 | [level_marker.h](../../include/pvars/level_marker.h) |
| 4509 |  | `orbiting_shard_update` | 20 | made by code |  | [orbiting_shard.h](../../include/pvars/orbiting_shard.h) |
| 4510 |  | `yeedil_small_enemy_update` | 20 | 20 | 0x330 | [yeedil_small_enemy.h](../../include/pvars/yeedil_small_enemy.h) |
| 4511 |  | `UpdateGornController` | 15 | 1 | 0x70 | [gorn_controller.h](../../include/pvars/gorn_controller.h) |
| 4518 |  | `UpdateBoltPurchaseMoby` | 17 | 1 | 0x130 | [bolt_purchase.h](../../include/pvars/bolt_purchase.h) |
| 4522 |  | `gorn_armed_update` | 15 | made by code |  | [gorn_armed_enemy.h](../../include/pvars/gorn_armed_enemy.h) |
| 4524 |  | `ribbon_trail_update` | 23 | made by code |  | [ribbon_trail.h](../../include/pvars/ribbon_trail.h) |
| 4525 |  | `falling_debris_update_l20` | 20 | made by code |  | [yeedil_falling_debris.h](../../include/pvars/yeedil_falling_debris.h) |
| 4526 |  | `sliding_door_update_l18` | 18 | 2 | 0x80 | [sliding_door4526.h](../../include/pvars/sliding_door4526.h) |
| 4527 |  | `sliding_door_update_l18` | 18 | 4 | 0x80 | [sliding_door4526.h](../../include/pvars/sliding_door4526.h) |
| 4528 |  | `boldan_set_progress_flags_from_triggers` | 13 | 1 | 0x20 | [boldan_progress_flags_from_triggers.h](../../include/pvars/boldan_progress_flags_from_triggers.h) |
| 4529 |  | `spark_effect_update_l06` | 6 | 22 | 0x10 | [spark_effect.h](../../include/pvars/spark_effect.h) |
| 4531 |  | `sliding_door_update_l18` | 18 | 1 | 0x80 | [sliding_door4526.h](../../include/pvars/sliding_door4526.h) |
| 4532 |  | `sliding_door_update_l18` | 18 | 1 | 0x80 | [sliding_door4526.h](../../include/pvars/sliding_door4526.h) |
| 4533 |  | `triggered_burst_update_l16` | 16 | 23 | 0x10 |  |
| 4535 |  | `swaying_effect_update` | 6, 18 | made by code |  | [swaying_effect.h](../../include/pvars/swaying_effect.h) |
| 4537 |  | `cloud_sparkle_field_update` | 10 | 1 | 0x10 | [cloud_sparkle.h](../../include/pvars/cloud_sparkle.h) |
| 4539 |  |  | 19 | 14 |  |  |
| 4547 |  |  | 4, 20 | 2 |  |  |
| 4548 | Nanotech Upgrade * | `nanotech_upgrade_update` | 9 levels | 10 | 0x60 | [nanotech_upgrade.h](../../include/pvars/nanotech_upgrade.h) |
| 4551 |  | `UpdateBreakablePickupSpawner` | 19 | 68 | 0x60 | [breakable_pickup_spawner.h](../../include/pvars/breakable_pickup_spawner.h) |
| 4552 |  | `cloud_body_update` | 10 | 2 | 0x10 | [cloud_body.h](../../include/pvars/cloud_body.h) |
| 4553 |  | `cloud_puff_startup_update` | 10 | 1 |  |  |
| 4556 |  | `train_update_l18` | 18 | 13 | 0xF0 |  |
| 4559 |  | `train_update_l18` | 18 | 28 | 0xF0 |  |
| 4564 |  | `museum_projectile_tester_update` | 30 | 2 | 0x20 | [museum_projectile.h](../../include/pvars/museum_projectile.h) |
| 4569 |  | `siberius_ship_update` | 7 | 2 | 0x16D0 | [siberius_ship.h](../../include/pvars/siberius_ship.h) |
| 4570 |  | `siberius_ship_update` | 7 | 2 | 0x16D0 | [siberius_ship.h](../../include/pvars/siberius_ship.h) |
| 4571 |  | `siberius_ship_update` | 7 | 2 | 0x16D0 | [siberius_ship.h](../../include/pvars/siberius_ship.h) |
| 4572 |  | `siberius_ship_update` | 7 | 2 | 0x16D0 | [siberius_ship.h](../../include/pvars/siberius_ship.h) |
| 4573 |  | `siberius_ship_update` | 7 | 2 | 0x16D0 | [siberius_ship.h](../../include/pvars/siberius_ship.h) |
| 4575 |  | `slot_effect_update` | 23 | made by code |  | [explosion.h](../../include/structs/explosion.h) |
| 4576 | Mutant Protopet | `yeedil_boss_update` | 20 | 1 | 0x1A70 | [yeedil_boss.h](../../include/pvars/yeedil_boss.h) |
| 4577 |  |  | 7 | 3 |  |  |
| 4578 |  |  | 7 | 3 |  |  |
| 4579 |  |  | 19 | 36 |  |  |
| 4580 |  | `UpdateMuseumExplosionTester` | 30 | 1 | 0x40 | [museum_explosion_tester.h](../../include/pvars/museum_explosion_tester.h) |
| 4581 |  | `screen_flash_update` | 30 | made by code |  | [explosion.h](../../include/structs/explosion.h) |
| 4582 |  | `scrolling_stream_update` | 5, 10, 15, 25 | made by code |  | [scrolling_stream.h](../../include/pvars/scrolling_stream.h) |
| 4583 |  | `object_group_pulse_colors` | 3 | 1 | 0x30 | [endako_object_group.h](../../include/pvars/endako_object_group.h) |
| 4584 |  | `swinging_arm_update_l20` | 20 | 1 | 0x20 | [swinging_arm.h](../../include/pvars/swinging_arm.h) |
| 4586 |  | `UpdateMuseumProjectile` | 30 | made by code |  | [museum_projectile4586.h](../../include/pvars/museum_projectile4586.h) |
| 4587 | Megacorp Chickenbot v2.0 | `hopping_enemy_update` | 12, 13 | 42 | 0x360 | [hopping_enemy.h](../../include/pvars/hopping_enemy.h) |
| 4588 |  | `launch_platform_update` | 20 | 11 | 0x90 | [launch_platform.h](../../include/pvars/launch_platform.h) |
| 4589 |  | `cam_mode_noop_c` | 20 | 3 |  |  |
| 4591 |  | `switch_platform_update` | 20 | 2 | 0x20 | [yeedil_switch_platform.h](../../include/pvars/yeedil_switch_platform.h) |
| 4592 |  | `UpdateGrelbinTriggeredShuttle` | 19 | 6 | 0x50 | [grelbin_triggered_shuttle.h](../../include/pvars/grelbin_triggered_shuttle.h) |
| 4596 |  | `rotated_rig_update` | 19 | 1 | 0xFD0 | [rotated_rig.h](../../include/pvars/rotated_rig.h) |
| 4604 |  |  | 18 | 1 |  |  |
| 4606 |  | `door_update_vertical` | 8, 19 | 17 | 0x30 |  |
| 4607 |  | `rise_slam_object_update` | 19 | 10 | 0x60 | [rise_slam.h](../../include/pvars/rise_slam.h) |
| 4612 |  | `level_marker_update_fading` | 19 | 4 | 0x20 | [level_marker.h](../../include/pvars/level_marker.h) |
| 4613 |  | `group_release_linked_when_triggered` | 19 | 1 | 0x30 |  |
| 4617 |  | `floor_switch_update_l20` | 20 | 1 | 0x30 | [floor_switch.h](../../include/pvars/floor_switch.h) |
| 4619 |  |  | 19 | 12 |  |  |
| 4620 |  |  | 1, 20 | 2 |  |  |
| 4621 |  | `target_pad_update` | 17 | 2 | 0x40 | [target_pad.h](../../include/pvars/target_pad.h) |
| 4623 |  | `boss_part_update` | 23 | 1 | 0x230 | [damosel_orbit_boss_part.h](../../include/pvars/damosel_orbit_boss_part.h) |
| 4625 |  | `gorn_ship_update` | 15 | 4 | 0x660 | [gorn_ship.h](../../include/pvars/gorn_ship.h) |
| 4626 |  | `banner_update` | 18, 20 | 23 | 0x170 | [banner.h](../../include/pvars/banner.h) |
| 4627 |  | `moby_trigger_explosion` | 23 | 196 | 0x40 |  |
| 4630 |  | `UpdateGornPathMover` | 15 | 1 | 0x280 | [gorn_path_mover.h](../../include/pvars/gorn_path_mover.h) |
| 4645 |  | `switch_setup_update` | 13 | 1 | 0x10 |  |
| 4650 |  | `breakable_debris_update_2_l18` | 18 | 77 | 0x10 |  |
| 4652 |  | `breakable_debris_update_2_l18` | 18 | 99 | 0x10 |  |
| 4653 |  | `breakable_debris_update_2_l18` | 18 | 28 | 0x10 |  |
| 4654 |  |  | 4 | 6 |  |  |
| 4656 |  | `flying_shot_update_l23` | 23 | made by code |  | [flying_shot.h](../../include/pvars/flying_shot.h) |
| 4658 |  |  | 20 | 3 |  |  |
| 4659 |  |  | 20 | 18 |  |  |
| 4662 |  | `switch_platform_quiet_update` | 20 | 2 | 0x20 | [switch_platform_quiet.h](../../include/pvars/switch_platform_quiet.h) |
| 4663 |  | `fast_shot_update` | 23 | made by code |  | [fast_shot.h](../../include/pvars/fast_shot.h) |
| 4666 |  | `hero_check_state_repeat_helper` | 11, 13 | 2 | 0x10 |  |
| 4668 |  |  | 23 | 1 |  |  |
| 4671 |  | `barlow_item_pickup_trigger_update` | 4 | 1 | 0x10 | [barlow_item_pickup.h](../../include/pvars/barlow_item_pickup.h) |
| 4672 |  | `linked_trigger_update` | 6 | 1 | 0x10 | [notak_linked_trigger.h](../../include/pvars/notak_linked_trigger.h) |
| 4675 |  | `elevator_update_l20` | 20 | 1 | 0x80 | [elevator.h](../../include/pvars/elevator.h) |
| 4678 |  | `cycling_platform_update` | 20 | 3 | 0x90 | [cycling_platform.h](../../include/pvars/cycling_platform.h) |
| 4681 |  | `UpdateProximityPickup` | 17 | 1 | 0x10 | [proximity_pickup.h](../../include/pvars/proximity_pickup.h) |
| 4682 |  | `ship_part_pickup_update` | 18 | 1 | 0x10 | [ship_part_pickup.h](../../include/pvars/ship_part_pickup.h) |
| 4685 |  | `water_patch_update` | 20 | 6 | 0x40 | [water_patch.h](../../include/pvars/water_patch.h) |
| 4687 |  | `eased_platform_update` | 20 | 14 | 0xA0 | [eased_platform.h](../../include/pvars/eased_platform.h) |
| 4688 |  | `GoldBoltUpdate` | 1 | made by code |  | [gold_bolt4688.h](../../include/pvars/gold_bolt4688.h) |
| 4689 |  | `effect_controller_update` | 23 | 1 | 0x10 | [effect.h](../../include/pvars/effect.h) |
| 4690 |  | `counter_effect_update` | 23 | 1 | 0x80 | [counter_effect.h](../../include/pvars/counter_effect.h) |
| 4692 |  | `UpdateGrelbinCharacterLookAt` | 19 | 1 | 0x130 | [grelbin_character_look_at.h](../../include/pvars/grelbin_character_look_at.h) |
| 4694 |  | `UpdateLinkedMobyController` | 17 | 2 | 0x60 | [linked.h](../../include/pvars/linked.h) |
| 4695 |  | `UpdateTriggeredTiltingPlatform` | 20 | 2 | 0xE0 |  |
| 4696 |  | `carried_marker_update` | 19 | 1 | 0x10 | [carried_marker.h](../../include/pvars/carried_marker.h) |
| 4697 |  | `hovering_object_update` | 2, 3 | 26 | 0x60 | [hovering_object.h](../../include/pvars/hovering_object.h) |
| 4698 |  | `debris_update_l20` | 20 | made by code |  | [yeedil_debris.h](../../include/pvars/yeedil_debris.h) |
| 4699 |  |  | 16 | 4 |  |  |
| 4701 |  | `swing_to_angle_update` | 16 | 4 |  |  |
| 4703 |  |  | 24 | 2 |  |  |
| 4707 |  | `spark_shot_update_l18` | 18, 19, 20 | made by code |  | [spark_shot4707.h](../../include/pvars/spark_shot4707.h) |
| 4708 |  |  | 19 | 1 |  |  |
| 4710 |  | `UpdateHomingCollectible` | 19 | made by code |  | [homing_collectible.h](../../include/pvars/homing_collectible.h) |
| 4711 |  | `warp_trigger_update` | 19 | 1 | 0x130 | [warp_trigger.h](../../include/pvars/warp_trigger.h) |
| 4712 |  | `UpdateJammingArraySubtitleTriggers` | 26 | 1 | 0x20 | [jamming_array_subtitle_triggers.h](../../include/pvars/jamming_array_subtitle_triggers.h) |
| 4713 |  | `triggered_burst_update_2_l20` | 20 | 12 | 0x10 | [triggered_burst4713.h](../../include/pvars/triggered_burst4713.h) |
| 4716 |  | `spinning_collectible_update` | 5, 10, 15 | made by code |  | [spinning_collectible.h](../../include/pvars/spinning_collectible.h) |
| 4718 | Arena Crowd * | `arena_crowd_update` | 11 | 60 | 0x10 | [arena_crowd.h](../../include/pvars/arena_crowd.h) |
| 4720 |  | `UpdateRegionTriggeredObject` | 19 | 5 | 0x10 |  |
| 4721 |  | `sinking_platform_update_l19` | 19 | 5 | 0x90 | [sinking_platform.h](../../include/pvars/sinking_platform.h) |
| 4722 |  | `message_flag_switch_update` | 17 | 1 | 0x20 | [message_flag_switch.h](../../include/pvars/message_flag_switch.h) |
| 4724 |  | `gorn_register_grid_draw_callbacks` | 15 | 1 | 0x20 |  |
| 4729 |  | `gorn_group_aim_update` | 15 | 10 | 0x6C0 | [gorn_group.h](../../include/pvars/gorn_group.h) |
| 4733 |  |  | 2, 3 | 23 | 0xD0 |  |
| 4739 |  | `rising_platform_update_l20` | 20 | 1 | 0xA0 | [yeedil_rising_platform.h](../../include/pvars/yeedil_rising_platform.h) |
| 4747 |  |  | 2, 6, 16 | 39 | 0xD0 |  |
| 4752 |  |  | 3, 18 | 39 | 0xD0 |  |
| 4754 |  | `UpdatePartsPurchaseNpc` | 18 | 1 | 0x130 | [parts_purchase_npc.h](../../include/pvars/parts_purchase_npc.h) |
| 4755 |  | `triggered_effect_update` | 4, 20 | 21 | 0x10 | [triggered_effect.h](../../include/pvars/triggered_effect.h) |
| 4760 |  | `three_state_effect_update` | 9 | 109 | 0x10 | [three_effect.h](../../include/pvars/three_effect.h) |
| 4761 |  | `part_update_periodic_emitter` | 9 | made by code |  | [part_periodic_emitter.h](../../include/pvars/part_periodic_emitter.h) |
| 4764 |  | `emitter_update` | 8 | 22 | 0x10 | [emitter.h](../../include/pvars/emitter.h) |
| 4766 |  | `emitter_burst_update` | 8 | 18 | 0x10 | [emitter_burst.h](../../include/pvars/emitter_burst.h) |
| 4767 |  | `burst_update` | 8 | 6 | 0x10 | [burst.h](../../include/pvars/burst.h) |
| 4769 |  | `effect_spawner_update_l07` | 7 | 4 | 0x10 | [effect_spawner4769.h](../../include/pvars/effect_spawner4769.h) |
| 4773 |  | `breakable_pickup_update` | 18 | 8 | 0x10 | [breakable_pickup.h](../../include/pvars/breakable_pickup.h) |
| 4774 |  | `breakable_item_update` | 18 | 5 | 0x10 | [breakable_item.h](../../include/pvars/breakable_item.h) |
| 4776 |  | `siberius_debris_update` | 7 | 344 | 0x30 | [siberius_debris.h](../../include/pvars/siberius_debris.h) |
| 4778 |  | `emitter_alt_update` | 8 | 25 | 0x10 | [emitter_alt.h](../../include/pvars/emitter_alt.h) |
| 4783 |  | `door_update_vertical` | 9 | 15 | 0x30 |  |
| 4785 |  | `flying_boss_update` | 12 | 4 | 0x90 | [flying_boss.h](../../include/pvars/flying_boss.h) |
| 4787 |  |  | 5 | 1 |  |  |
| 4788 |  | `door_update_vertical` | 9, 19 | 4 | 0x30 |  |
| 4789 |  | `water_sheet_update` | 9, 20 | 2 | 0x60 | [water_sheet.h](../../include/pvars/water_sheet.h) |
| 4790 |  |  | 5 | 1 |  |  |
| 4791 |  |  | 5 | 1 |  |  |
| 4793 |  | `ambient_sound_surface_update` | 14 | 2 | 0x50 | [ambient_sound_surface.h](../../include/pvars/ambient_sound_surface.h) |
| 4794 |  | `UpdateSpinningBlastProjectile` | 12, 17 | made by code |  | [spinning_blast_projectile.h](../../include/pvars/spinning_blast_projectile.h) |
| 4798 |  | `fragment_shockwave_update` | 16 | made by code |  | [fragment_shockwave.h](../../include/pvars/fragment_shockwave.h) |
| 4799 |  | `destructible_object_update` | 18 | 1 | 0x110 | [destructible_object.h](../../include/pvars/destructible_object.h) |
| 4801 |  |  | 12 | 43 |  |  |
| 4802 |  | `UpdateYeedilParticleEmitter` | 20 | made by code |  | [yeedil_particle_emitter.h](../../include/pvars/yeedil_particle_emitter.h) |
| 4804 |  | `breakable_machine_update` | 6 | 3 | 0x90 | [breakable_machine.h](../../include/pvars/breakable_machine.h) |
| 4807 |  | `level_update_progress_flags` | 11 | 1 |  | [level_progress_flags.h](../../include/pvars/level_progress_flags.h) |
| 4808 |  | `particle_burst_update` | 6 | 57 | 0x10 | [particle_burst.h](../../include/pvars/particle_burst.h) |
| 4810 |  | `one_shot_trigger_update` | 16 | 1 |  |  |
| 4815 |  | `enemy_count_trigger_update` | 2, 3 | 2 |  |  |
| 4816 |  | `breakable_update_l08` | 8 | 8 | 0x70 | [breakable.h](../../include/pvars/breakable.h) |
| 4817 |  |  | 30 | 1 |  |  |
| 4818 |  |  | 30 | 1 |  |  |
| 4819 |  | `pop_target_update` | 20 | 1 | 0xC0 | [pop_target.h](../../include/pvars/pop_target.h) |
| 4820 |  |  | 30 | 2 |  |  |
| 4821 |  |  | 30 | 1 |  |  |
| 4822 |  |  | 30 | 1 |  |  |
| 4823 |  |  | 30 | 1 |  |  |
| 4824 |  | `homing_projectile_update_l05` | 5, 10, 15, 25 | made by code |  | [homing_projectile4467.h](../../include/pvars/homing_projectile4467.h) |
| 4825 |  |  | 30 | 1 |  |  |
| 4827 |  | `moby_wait_no_active_trigger_event` | 22 | 1 |  |  |
| 4828 |  | `oozla_intro_sequence_trigger` | 1 | 1 |  |  |
| 4836 |  |  | 23 | 1 |  |  |
| 4839 |  | `museum_trigger_update` | 30 | 1 | 0x10 | [museum_trigger.h](../../include/pvars/museum_trigger.h) |
| 4840 |  | `explosion_update` | 5, 10 | made by code |  | [explosion.h](../../include/structs/explosion.h) |
| 4841 |  |  | 8 | 1 |  |  |
| 4842 |  | `hit_spark_update` | 3 | 1 | 0x20 |  |
| 4844 |  | `snowfall_update` | 7 | 1 | 0x70 | [snowfall.h](../../include/pvars/snowfall.h) |
| 4845 |  | `toggle_switch_trigger_boxes_update` | 13 | 1 | 0x20 | [toggle_switch_trigger_boxes.h](../../include/pvars/toggle_switch_trigger_boxes.h) |
| 4846 |  | `yeedil_projectile_update` | 20 | made by code |  | [yeedil_projectile.h](../../include/pvars/yeedil_projectile.h) |
| 4847 |  | `UpdateTargetedProjectileBursts` | 20 | 8 | 0x1D0 | [yeedil_turret.h](../../include/pvars/yeedil_turret.h) |
| 4850 |  | `projectile_update_l20` | 20 | made by code |  | [projectile4850.h](../../include/pvars/projectile4850.h) |
| 4851 |  | `trooper_update` | 20 | 8 | 0x2D0 | [yeedil_trooper.h](../../include/pvars/yeedil_trooper.h) |
| 4853 |  | `level_hook_update`, `moby_update_via_shared_handler` | 17 levels | 17 |  |  |
| 4855 |  | `homing_shot_update_l20` | 20 | made by code |  | [yeedil_homing_shot.h](../../include/pvars/yeedil_homing_shot.h) |
| 4856 |  | `yeedil_enemy_update` | 20 | 2 | 0x210 | [yeedil_enemy.h](../../include/pvars/yeedil_enemy.h) |
| 4857 |  | `linked_pair_watcher_update` | 0 | 3 | 0x10 | [aranos_linked_pair.h](../../include/pvars/aranos_linked_pair.h) |
| 4858 | Lamp * | `lamp_update` | 0, 14 | 62 | 0x10 | [lamp.h](../../include/pvars/lamp.h) |
| 4868 |  | `linked_effect_group_update` | 3 | 4 | 0x90 |  |
| 4869 |  | `linked_moby_group_update` | 17 | 4 | 0x60 | [smolg_linked_moby.h](../../include/pvars/smolg_linked_moby.h) |
| 4870 |  | `bobbing_platform_update_l20` | 20 | 2 | 0x90 | [yeedil_bobbing_platform.h](../../include/pvars/yeedil_bobbing_platform.h) |
| 4871 |  | `hit_trigger_update` | 12 | 20 | 0x10 | [hit_trigger.h](../../include/pvars/hit_trigger.h) |
| 4873 |  | `interact_prompt_update` | 24 | 1 | 0x10 |  |
| 4874 |  | `spark_burst_update_l13` | 13 | 28 | 0x10 | [spark_burst4874.h](../../include/pvars/spark_burst4874.h) |
| 4875 |  | `fade_in_update` | 13, 30 | 40 | 0x10 | [in.h](../../include/pvars/in.h) |
| 4877 |  | `spinning_sprite_burst_update` | 13 | 11 | 0x10 | [spinning_sprite_burst.h](../../include/pvars/spinning_sprite_burst.h) |
| 4878 |  | `museum_exhibit_selector_update` | 30 | 1 | 0x150 | [museum_exhibit_selector.h](../../include/pvars/museum_exhibit_selector.h) |
| 4879 |  | `fade_in_spark_update` | 13, 30 | 21 | 0x10 | [in_spark.h](../../include/pvars/in_spark.h) |
| 4881 |  |  | 30 | 1 |  |  |
| 4882 |  | `museum_exhibit_update` | 30 | 1 | 0x70 | [museum_effect.h](../../include/pvars/museum_effect.h) |
| 4883 |  | `UpdateTwoItemTraderNpc` | 19 | 1 | 0x90 | [two_item_trader_npc.h](../../include/pvars/two_item_trader_npc.h) |
| 4885 |  | `cloud_object_update` | 10 | made by code |  | [cloud_object.h](../../include/pvars/cloud_object.h) |
| 4886 |  | `electric_orb_update` | 20 | made by code |  | [electric_orb.h](../../include/pvars/electric_orb.h) |
| 4887 |  | `UpdateMuseumParticleTester` | 30 | 3 | 0x50 | [museum_particle_tester.h](../../include/pvars/museum_particle_tester.h) |
| 4888 |  |  | 20 | 18 |  |  |
| 4890 |  | `triggered_burst_update_l20` | 20 | 2 | 0x10 | [triggered_burst.h](../../include/pvars/triggered_burst.h) |
| 4892 |  |  | 8 | 2 |  |  |
| 4902 |  | `switch_update_l17` | 17 | 2 | 0x10 | [switch.h](../../include/pvars/switch.h) |
| 4903 |  | `cloud_object_update` | 10 | made by code |  | [cloud_object.h](../../include/pvars/cloud_object.h) |
| 4904 |  | `cloud_object_update` | 10 | made by code |  | [cloud_object.h](../../include/pvars/cloud_object.h) |
| 4908 |  |  | 14 | 1 |  |  |
| 4909 |  | `lens_flare_update` | 0, 7, 14 | 3 | 0x10 |  |
| 4910 |  |  | 22 | 39 |  |  |
| 4912 |  | `aranos_launch_update` | 0 | 1 | 0x30 |  |
| 4913 |  | `moby_toggle_active_by_level_mode` | 19 | 1 |  |  |
| 4917 |  | `goal_controller_update` | 27 levels | made by code |  | [goal_controller.h](../../include/pvars/goal_controller.h) |
| 4922 |  | `timer_trigger_update` | 22 | 1 | 0x10 | [timer_trigger.h](../../include/pvars/timer_trigger.h) |
| 4926 |  | `lightning_strip_refresh_call_ctor` | 10, 15 | made by code |  | [lightning_strip_call_ctor.h](../../include/pvars/lightning_strip_call_ctor.h) |
| 4928 |  |  | 2, 16 | 10 | 0xD0 |  |
| 4933 |  | `factory_door_update` | 30 | 2 |  |  |
| 4939 |  |  | 3 | 21 | 0xD0 |  |
| 4941 |  |  | 30 | 1 |  |  |
| 4942 |  | `museum_random_look_update` | 30 | 29 | 0x10 | [museum_random_look.h](../../include/pvars/museum_random_look.h) |
| 4944 |  | `water_wave_update` | 12 | 1 | 0x30 | [water_wave.h](../../include/pvars/water_wave.h) |
| 4945 |  | `homing_follower_update` | 12 | 45 | 0x100 | [homing_follower.h](../../include/pvars/homing_follower.h) |
| 4948 |  | `moby_update_empty_3_l00` | 12 | 1 | 0x30 |  |
| 4951 |  |  | 20 | 3 |  |  |
| 4952 |  |  | 19 | 1 |  |  |
| 4953 |  |  | 4 | 5 |  |  |
| 4954 |  |  | 4 | 4 |  |  |
| 4955 |  |  | 4 | 3 |  |  |
| 4956 |  |  | 4 | 4 |  |  |
| 4957 |  |  | 4 | 2 |  |  |
| 4959 |  | `rise_fall_moby_update` | 14, 19 | 14 | 0xA0 | [rise_fall_moby.h](../../include/pvars/rise_fall_moby.h) |
| 4962 |  | `proximity_loop_sound_update` | 4 | 1 | 0x10 | [proximity_loop.h](../../include/pvars/proximity_loop.h) |
| 4966 | Miniturret * | `miniturret_glove_update`, `miniturret_update` | 27 levels | made by code |  | [miniturret.h](../../include/pvars/miniturret.h) |
| 4967 | Megaturret * | `megaturret_update` | 27 levels | made by code |  | [megaturret.h](../../include/pvars/megaturret.h) |
| 5003 |  |  | 0 | 1 |  |  |
| 5005 |  |  | 3 | 1 |  |  |
| 5008 |  |  | 26 | 1 |  |  |
| 5011 |  |  | 13 | 5 |  |  |
| 5020 |  | `parented_explosion_update` | 27 levels | made by code |  | [parented_explosion.h](../../include/pvars/parented_explosion.h) |
| 5021 |  | `explosion_update`, `screen_flash_update` … | 27 levels | made by code |  | [explosion.h](../../include/structs/explosion.h) |
| 5022 |  | `spark_effect_update_l00` | 27 levels | made by code |  | [spark_records.h](../../include/pvars/spark_records.h) |
| 5024 |  | `follow_target_update` | 27 levels | made by code |  | [emit_explosion_particles.h](../../include/pvars/emit_explosion_particles.h) |
| 5050 |  | `effect_with_child_update` | 0, 3, 6, 9, 14, 18 | made by code |  | [effect_with.h](../../include/pvars/effect_with.h) |
