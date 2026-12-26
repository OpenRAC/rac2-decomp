# Private data of mobys (pvars)

Each kind of moby keeps data of its own: a timer, a path, the moby it hunts. `Moby.pvars` points to it, and the update
function of the class gives the pointer the struct of that class. This page says where those structs are and how far they
can be trusted. What a moby is: [mobys.md](mobys.md).

## Where the structs are

- A struct that one file uses is in that file, above the functions, and is called `<Name>Vars`.
- One that several files use is in [`include/pvars/`](../../include/pvars), by the name of the object.
- The blocks that many classes share (health, hits, movement) are in
  [moby_blocks.h](../../include/structs/moby_blocks.h). See [Blocks in pvars](mobys.md#blocks-in-pvars).

To find the struct of a class, look for its update function in [moby-dispatch-tables.md](moby-dispatch-tables.md). Its first
lines take the pvars:

```c
void lava_l00_gun_update(Moby *moby) {
    LavaGunVars *vars = moby->pvars;
```

## What a field name means

- A field with a name has it from the code that uses it, such as `timer`, `health` or `target`. A number at the end
  (`timer_14`) is its offset, when two fields would have the same name.
- `unk_34` is a field that the code reads or writes at 0x34. Its type is proved by the code, its meaning is not known.
- `pad_24` is room that the code in this repository does not touch through this struct.
- A struct shows only what its own files use, so it can end before the data of the object does.

When you find out what an `unk_` field is, rename it in the header or in the file, in all three versions
(`src/levels`, `src/pal`, `src/us2`). The objects must stay the same.

## Written by hand

These have comments on their fields: [bot.h](../../include/pvars/bot.h), [guard.h](../../include/pvars/guard.h),
[hopping_enemy.h](../../include/pvars/hopping_enemy.h), [hover_enemy.h](../../include/pvars/hover_enemy.h),
[receiver_bot.h](../../include/pvars/receiver_bot.h), [robot.h](../../include/pvars/robot.h),
[robot_guard.h](../../include/pvars/robot_guard.h) and [trooper.h](../../include/pvars/trooper.h). See
[mobys.md](mobys.md#pvars) and [shared-enemies.md](shared-enemies.md).

## Made from the code

These were made from what the code reads and writes. Which files belong to one object was taken from the names of the
functions, and checked only by their fields not contradicting each other (assumed).

| Header | Struct | Level | What it is |
|---|---|---|---|
| [armed_enemy.h](../../include/pvars/armed_enemy.h) | `ArmedEnemyVars` | Maktar Nebula | the armed fighters of the arena |
| [backdrop.h](../../include/pvars/backdrop.h) | `BackdropVars` | Gorn | backdrop |
| [banner.h](../../include/pvars/banner.h) | `BannerVars` | several | banner |
| [blade_ball.h](../../include/pvars/blade_ball.h) | `BladeBallVars` | Maktar Nebula | the blade ball |
| [chain_creature.h](../../include/pvars/chain_creature.h) | `ChainCreatureVars` | Joba | the creature made of links |
| [chainblade.h](../../include/pvars/chainblade.h) | `ChainbladeVars` | Maktar Nebula | Chainblade, the arena boss that throws a blade on a chain |
| [chainblade_flight.h](../../include/pvars/chainblade_flight.h) | `ChainbladeFlightVars` | Maktar Nebula | the same, when it lands and takes off |
| [clank_scene.h](../../include/pvars/clank_scene.h) | `ClankSceneVars` | Endako | clank scene |
| [crawler.h](../../include/pvars/crawler.h) | `CrawlerVars` | Tabora | crawler |
| [damosel_orbit_boss_part.h](../../include/pvars/damosel_orbit_boss_part.h) | `DamoselOrbitBossPartVars` | Damosel Orbit | damosel orbit boss part |
| [electric_orb.h](../../include/pvars/electric_orb.h) | `ElectricOrbVars` | Yeedil | electric orb |
| [elevator_platform.h](../../include/pvars/elevator_platform.h) | `ElevatorPlatformVars` | Aranos Prison | elevator platform |
| [endako_boss.h](../../include/pvars/endako_boss.h) | `EndakoBossVars` | Endako | the boss of Endako |
| [extermibot.h](../../include/pvars/extermibot.h) | `ExtermibotVars` | Damosel | the Extermibot |
| [falling_debris.h](../../include/pvars/falling_debris.h) | `FallingDebrisVars` | several | falling debris |
| [flamethrower_robot.h](../../include/pvars/flamethrower_robot.h) | `FlamethrowerRobotVars` | Maktar Nebula | flamethrower robot |
| [flying_enemy.h](../../include/pvars/flying_enemy.h) | `FlyingEnemyVars` | several | flying enemy |
| [gorn_ship.h](../../include/pvars/gorn_ship.h) | `GornShipVars` | Gorn | gorn ship |
| [gravity_bomb.h](../../include/pvars/gravity_bomb.h) | `GravityBombVars` | several | gravity bomb |
| [grulch.h](../../include/pvars/grulch.h) | `GrulchVars` | Smolg | grulch |
| [homing_bomb.h](../../include/pvars/homing_bomb.h) | `HomingBombVars` | Siberius | homing bomb |
| [homing_projectile.h](../../include/pvars/homing_projectile.h) | `HomingProjectileVars` | several | homing projectile |
| [homing_shot.h](../../include/pvars/homing_shot.h) | `HomingShotVars` | several | homing shot |
| [joba_arena.h](../../include/pvars/joba_arena.h) | `JobaArenaVars` | Joba | the arena of Joba: waves and fighters |
| [joba_arena_activate.h](../../include/pvars/joba_arena_activate.h) | `JobaArenaActivateVars` | Joba | joba arena activate |
| [joba_boss.h](../../include/pvars/joba_boss.h) | `JobaBossVars` | Joba | joba boss |
| [joba_drone.h](../../include/pvars/joba_drone.h) | `JobaDroneVars` | Joba | the drone |
| [joba_flamethrower_robot.h](../../include/pvars/joba_flamethrower_robot.h) | `JobaFlamethrowerRobotVars` | Joba | joba flamethrower robot |
| [lava_gun.h](../../include/pvars/lava_gun.h) | `LavaGunVars` | several | lava gun |
| [leviathan.h](../../include/pvars/leviathan.h) | `LeviathanVars` | Grelbin | leviathan |
| [maktar_nebula_arena.h](../../include/pvars/maktar_nebula_arena.h) | `MaktarNebulaArenaVars` | Maktar Nebula | the arena of Maktar: menu and tally |
| [megaturret.h](../../include/pvars/megaturret.h) | `MegaturretVars` | several | megaturret |
| [mini_nuke.h](../../include/pvars/mini_nuke.h) | `MiniNukeVars` | several | mini nuke |
| [miniturret.h](../../include/pvars/miniturret.h) | `MiniturretVars` | several | miniturret |
| [miniturret_glove.h](../../include/pvars/miniturret_glove.h) | `MiniturretGloveVars` | several | miniturret glove |
| [mothership.h](../../include/pvars/mothership.h) | `MothershipVars` | Damosel Orbit | the mothership and its guns, shield and scan |
| [muckdweller.h](../../include/pvars/muckdweller.h) | `MuckdwellerVars` | Oozla | muckdweller |
| [museum.h](../../include/pvars/museum.h) | `MuseumVars` | Insomniac Museum | museum |
| [museum_effect.h](../../include/pvars/museum_effect.h) | `MuseumEffectVars` | Insomniac Museum | museum effect |
| [museum_info.h](../../include/pvars/museum_info.h) | `MuseumInfoVars` | Insomniac Museum | museum info |
| [protopet.h](../../include/pvars/protopet.h) | `ProtopetVars` | several | the Protopet |
| [protopet_spawn.h](../../include/pvars/protopet_spawn.h) | `ProtopetSpawnVars` | several | a Protopet that shoots and goes back to its start |
| [rivet_bot.h](../../include/pvars/rivet_bot.h) | `RivetBotVars` | Endako | rivet bot |
| [sandfly.h](../../include/pvars/sandfly.h) | `SandflyVars` | Tabora | sandfly |
| [security_robot.h](../../include/pvars/security_robot.h) | `SecurityRobotVars` | Joba | the security robot |
| [sheepinator.h](../../include/pvars/sheepinator.h) | `SheepinatorVars` | several | sheepinator |
| [siberius_boss.h](../../include/pvars/siberius_boss.h) | `SiberiusBossVars` | Siberius | the boss of Siberius |
| [siberius_ship.h](../../include/pvars/siberius_ship.h) | `SiberiusShipVars` | Siberius | the ship of the boss fight |
| [siberius_shooter_entity.h](../../include/pvars/siberius_shooter_entity.h) | `SiberiusShooterEntityVars` | Siberius | siberius shooter entity |
| [slot_machine.h](../../include/pvars/slot_machine.h) | `SlotMachineVars` | Maktar Nebula | slot machine |
| [smasher_robot.h](../../include/pvars/smasher_robot.h) | `SmasherRobotVars` | Joba | the smasher robot |
| [snivelak_turret.h](../../include/pvars/snivelak_turret.h) | `SnivelakTurretVars` | Snivelak | snivelak turret |
| [space_ship.h](../../include/pvars/space_ship.h) | `SpaceShipVars` | several | space ship |
| [space_ship_trace.h](../../include/pvars/space_ship_trace.h) | `SpaceShipTraceVars` | several | the ship, where it looks for a safe point ahead |
| [oozla_swamp_beast.h](../../include/pvars/oozla_swamp_beast.h) | `OozlaSwampBeastVars` | Oozla | the swamp beast, its start and how it notices the hero |
| [swamp_beast.h](../../include/pvars/swamp_beast.h) | `SwampBeastVars` | Oozla | the swamp beast |
| [swamp_monster.h](../../include/pvars/swamp_monster.h) | `SwampMonsterVars` | Oozla | swamp monster |
| [sweeper_bot.h](../../include/pvars/sweeper_bot.h) | `SweeperBotVars` | Endako | sweeper bot |
| [swing_platform.h](../../include/pvars/swing_platform.h) | `SwingPlatformVars` | Maktar Nebula | swing platform |
| [teleporter.h](../../include/pvars/teleporter.h) | `TeleporterVars` | several | teleporter |
| [thrown_burst.h](../../include/pvars/thrown_burst.h) | `ThrownBurstVars` | several | thrown burst |
| [thrown_projectile.h](../../include/pvars/thrown_projectile.h) | `ThrownProjectileVars` | Joba | thrown projectile |
| [todano_guard.h](../../include/pvars/todano_guard.h) | `TodanoGuardVars` | Todano | the guards |
| [vaporizer_bolt.h](../../include/pvars/vaporizer_bolt.h) | `VaporizerBoltVars` | several | vaporizer bolt |
| [walker_boss.h](../../include/pvars/walker_boss.h) | `WalkerBossVars` | Maktar Nebula | walker boss |
| [wave_line_draw.h](../../include/pvars/wave_line_draw.h) | `WaveLineDrawVars` | several | wave line draw |
| [yeedil_boss.h](../../include/pvars/yeedil_boss.h) | `YeedilBossVars` | Yeedil | the boss of Yeedil |
| [yeedil_trooper.h](../../include/pvars/yeedil_trooper.h) | `YeedilTrooperVars` | Yeedil | the troopers of Yeedil |
| [yeedil_turret.h](../../include/pvars/yeedil_turret.h) | `YeedilTurretVars` | Yeedil | yeedil turret |

## PAL and v2.00

Both use the USA struct when the function reads the same fields. A function that differs has a struct of its own in its
file, with `Pal` or `Us2` in the name. It keeps the USA name of each field that is at the same place with the same type.
