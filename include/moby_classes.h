/*
 * Moby class ids (oClass, the s16 at moby +0xAA) that have a label in
 * docs/game/moby-dispatch.tsv (class_label, from community model lists).
 * Generated from that table; a label several ids share gets _2, _3 ... in id order.
 * Classes with no name here keep their number in code, with a "moby class N" comment.
 */
#ifndef MOBY_CLASSES_H
#define MOBY_CLASSES_H

#define MOBY_CLASS_MEGACORP_VENDOR                      0xB /* Megacorp Vendor */
#define MOBY_CLASS_BOLT                                 0xD /* Bolt */
#define MOBY_CLASS_BOLT_2                               0xE /* Bolt */
#define MOBY_CLASS_BOLT_3                               0xF /* Bolt */
#define MOBY_CLASS_BOLT_4                               0x10 /* Bolt */
#define MOBY_CLASS_BOLT_5                               0x11 /* Bolt */
#define MOBY_CLASS_BOLT_6                               0x12 /* Bolt */
#define MOBY_CLASS_BOLT_7                               0x13 /* Bolt */
#define MOBY_CLASS_CLANK                                0x57 /* Clank */
#define MOBY_CLASS_VISIBOMB_GUN                         0xA3 /* Visibomb Gun */
#define MOBY_CLASS_VISIBOMB_MISSILE                     0xAC /* Visibomb Missile */
#define MOBY_CLASS_TESLA_CLAW                           0xB1 /* Tesla Claw */
#define MOBY_CLASS_WALLOPER                             0xB4 /* Walloper */
#define MOBY_CLASS_TRACTOR_BEAM                         0xBC /* Tractor Beam */
#define MOBY_CLASS_BOMB_GLOVE                           0xC0 /* Bomb Glove */
#define MOBY_CLASS_DECOY                                0xCB /* Decoy */
#define MOBY_CLASS_SWINGSHOT                            0xD0 /* Swingshot */
#define MOBY_CLASS_SWINGSHOT_HOOK                       0xD1 /* Swingshot Hook */
#define MOBY_CLASS_CRATE                                0x1F4 /* Crate */
#define MOBY_CLASS_NANOTECH_CRATE                       0x1F5 /* Nanotech Crate */
#define MOBY_CLASS_EXPLOSIVE_CRATE                      0x1F9 /* Explosive Crate */
#define MOBY_CLASS_AMMO_CRATE                           0x1FF /* Ammo Crate */
#define MOBY_CLASS_PURPLE_NANOTECH_CRATE                0x200 /* Purple Nanotech Crate */
#define MOBY_CLASS_DECOY_GLOVE                          0x232 /* Decoy Glove */
#define MOBY_CLASS_HELIPACK                             0x25F /* Helipack */
#define MOBY_CLASS_PROXIMITY_EFFECT                     0x27D /* runs proximity_effect_update */
#define MOBY_CLASS_COLLECTABLE_PICKUP_NOTAK             0x2EE /* runs collectable_pickup_update */
#define MOBY_CLASS_SWINGSHOT_NODE                       0x2F6 /* Swingshot Node */
#define MOBY_CLASS_LINK_WATCHER                         0x31A /* runs link_watcher_update */
#define MOBY_CLASS_SWINGSHOT_NODE_2                     0x323 /* Swingshot Node */
#define MOBY_CLASS_SPAWN_POINT                          0x325 /* Spawn Point */
#define MOBY_CLASS_TAXI                                 0x330 /* Taxi */
#define MOBY_CLASS_FALLING_DEBRIS                       0x43E /* runs falling_debris_update_l03 */
#define MOBY_CLASS_PLATINUM_BOLT                        0x46E /* Platinum Bolt */
#define MOBY_CLASS_TELEPORTER                           0x46F /* Teleporter */
#define MOBY_CLASS_MEGACORP_VENDOR_LOGO                 0x477 /* Megacorp Vendor Logo */
#define MOBY_CLASS_EXPLOSION_EFFECT                     0x4A8 /* Explosion Effect */
#define MOBY_CLASS_LAVA_GUN                             0x5C9 /* Lava Gun */
#define MOBY_CLASS_PLASMA_STORM                         0x5CA /* Plasma Storm */
#define MOBY_CLASS_PULSE_RIFLE                          0x5CB /* Pulse Rifle */
#define MOBY_CLASS_SEEKER_GUN                           0x5CE /* Seeker Gun */
#define MOBY_CLASS_MINIROCKET_TUBE                      0x5CF /* Minirocket Tube */
#define MOBY_CLASS_BLITZ_GUN                            0x5D1 /* Blitz Gun */
#define MOBY_CLASS_LANCER                               0x5D2 /* Lancer */
#define MOBY_CLASS_HOVERBOMB_PROJECTILE                 0x5D8 /* Hoverbomb Projectile */
#define MOBY_CLASS_SEEKER_PROJECTILE                    0x5D9 /* Seeker Projectile */
#define MOBY_CLASS_HOMING_SHOT_6                        0x5DA /* runs homing_shot_update_l00 */
#define MOBY_CLASS_STATE_MACHINE_ENEMY                  0x7E5 /* runs enemy_update_state_machine */
#define MOBY_CLASS_FIREBOOT_WEAPON                      0x820 /* Fireboot Weapon */
#define MOBY_CLASS_DYNAMO                               0x825 /* Dynamo */
#define MOBY_CLASS_HOVER_VEHICLE                        0x853 /* runs UpdateHoverVehicleMoby */
#define MOBY_CLASS_RIDEABLE                             0x85C /* runs RideableMobyUpdate */
#define MOBY_CLASS_ELECTROLYZER                         0x870 /* Electrolyzer */
#define MOBY_CLASS_CHOPPER                              0x879 /* Chopper */
#define MOBY_CLASS_HIT_REACTION_BURST                   0x8B8 /* runs hit_reaction_burst_update */
#define MOBY_CLASS_LEVITATOR_PAD                        0x8E2 /* Levitator Pad */
#define MOBY_CLASS_ENEMY_HOVERBIKE_RACER                0x8EF /* Enemy Hoverbike Racer */
#define MOBY_CLASS_WATERFALL                            0x8F6 /* Waterfall */
#define MOBY_CLASS_WATERFALL_FROZEN                     0x8F7 /* Waterfall (frozen) */
#define MOBY_CLASS_WATERFALL_FROZEN_2                   0x8F8 /* Waterfall (frozen) */
#define MOBY_CLASS_WATERFALL_FROZEN_3                   0x8F9 /* Waterfall (frozen) */
#define MOBY_CLASS_GLIDER                               0x905 /* Glider */
#define MOBY_CLASS_SPIDERBOT_GLOVE                      0x907 /* Spiderbot Glove */
#define MOBY_CLASS_WATER                                0x908 /* Water */
#define MOBY_CLASS_SEESAW_BEAM                          0x90D /* Seesaw Beam */
#define MOBY_CLASS_BRIDGEBOT                            0x940 /* Bridgebot */
#define MOBY_CLASS_SPACE_PICKUP_HEAL                    0x946 /* runs space_pickup_home_and_heal */
#define MOBY_CLASS_EXPLOSIVE_CRATE_2                    0x94C /* Explosive Crate */
#define MOBY_CLASS_HYPNOMATIC                           0x950 /* Hypnomatic */
#define MOBY_CLASS_SPACE_ENEMY                          0x957 /* runs space_enemy_move_and_fire */
#define MOBY_CLASS_GADGEBOT                             0x964 /* Gadgebot */
#define MOBY_CLASS_DESERT_CRYSTAL_SHELL                 0x96A /* Desert Crystal Shell */
#define MOBY_CLASS_CRYSTAL_SHELL_SHARD                  0x96D /* Crystal Shell Shard */
#define MOBY_CLASS_CRYSTAL_SHELL_SHARD_2                0x96E /* Crystal Shell Shard */
#define MOBY_CLASS_CRYSTAL_SHELL_SHARD_3                0x96F /* Crystal Shell Shard */
#define MOBY_CLASS_FAN                                  0x979 /* Fan */
#define MOBY_CLASS_SPACE_ENEMY_GUNNER                   0x97C /* runs space_enemy_aim_and_fire */
#define MOBY_CLASS_ELEVATOR_FACTORY                     0x982 /* Elevator Factory */
#define MOBY_CLASS_ELEVATOR_RES                         0x983 /* Elevator - Res */
#define MOBY_CLASS_TUBE_START                           0x985 /* Tube Start */
#define MOBY_CLASS_GLIDER_PAD                           0x988 /* Glider Pad */
#define MOBY_CLASS_ANT_RING                             0x994 /* Ant Ring */
#define MOBY_CLASS_ANT_BRIDGE                           0x995 /* Ant Bridge */
#define MOBY_CLASS_RARITANIUM                           0x99A /* Raritanium */
#define MOBY_CLASS_BLUE_SWINGSHOT_TARGET                0x99D /* Blue Swingshot Target */
#define MOBY_CLASS_MUTANT_SWAMP_BEAST                   0x9A2 /* Mutant Swamp Beast */
#define MOBY_CLASS_FACTORY_DOOR                         0x9A3 /* Factory Door */
#define MOBY_CLASS_FACTORY_BOT_DOOR                     0x9A4 /* Factory Bot Door */
#define MOBY_CLASS_RES_BOT_DOOR                         0x9A6 /* Res Bot Door */
#define MOBY_CLASS_TRASH_CAN                            0x9B1 /* Trash Can */
#define MOBY_CLASS_SCENERY_SHIP                         0x9B7 /* Scenery Ship */
#define MOBY_CLASS_SPITTING_DUNE_CRAWLER                0x9C6 /* Spitting Dune Crawler */
#define MOBY_CLASS_MEGACORP_GLADIATOR                   0x9CA /* Megacorp Gladiator, runs armed_enemy_update_combat */
#define MOBY_CLASS_CHAINBLADE                           0x9F8 /* Chainblade */
#define MOBY_CLASS_TABLE_POSITIONED                     0xA24 /* runs table_positioned_update */
#define MOBY_CLASS_DEBRIS_PIECE                         0xA27 /* runs debris_piece_update_l01 */
#define MOBY_CLASS_DEBRIS_PIECE_2                       0xA28 /* runs debris_piece_update_l01 */
#define MOBY_CLASS_B2_BRAWLER_LEGS                      0xA44 /* B2 Brawler Legs */
#define MOBY_CLASS_MUTANT_FIREFLY                       0xA49 /* Mutant Firefly */
#define MOBY_CLASS_B2_BRAWLER_HEAD                      0xA4B /* B2 Brawler Head */
#define MOBY_CLASS_MEGACORP_CHICKENBOT                  0xA4E /* Megacorp Chickenbot */
#define MOBY_CLASS_SWAMP_MONSTER_II                     0xA54 /* Swamp Monster II */
#define MOBY_CLASS_TABLE_POSITIONED_B                   0xA55 /* runs table_positioned_b_update */
#define MOBY_CLASS_LAUNCH_SPAWNER                       0xA58 /* runs LaunchSpawnerMobyUpdate */
#define MOBY_CLASS_MINI_NUKE                            0xA5A /* Mini-Nuke */
#define MOBY_CLASS_HOVERBOMB_GUN                        0xA5B /* Hoverbomb Gun */
#define MOBY_CLASS_SHIELD_CHARGER                       0xA5C /* Shield Charger */
#define MOBY_CLASS_SHEEPINATOR                          0xA5D /* Sheepinator */
#define MOBY_CLASS_MEGATURRET_GLOVE                     0xA65 /* Megaturret Glove */
#define MOBY_CLASS_RYNO_II                              0xA67 /* RYNO II */
#define MOBY_CLASS_HOVERBIKE_RACE_BOMB                  0xA77 /* Hoverbike Race Bomb */
#define MOBY_CLASS_SWAMP_MONSTER_I_ARM                  0xA8D /* Swamp Monster I Arm */
#define MOBY_CLASS_SWAMP_MONSTER_I_EYE                  0xA8E /* Swamp Monster I Eye */
#define MOBY_CLASS_SLOT_MACHINE                         0xA9C /* Slot Machine */
#define MOBY_CLASS_LAUNCHED_PROJECTILE                  0xA9E /* runs launched_projectile_update */
#define MOBY_CLASS_EFFECT_SPAWNER                       0xAA4 /* runs effect_spawner_update_l02 */
#define MOBY_CLASS_ELEVATOR                             0xAAA /* Elevator */
#define MOBY_CLASS_ACTOR_PREPARED                       0xAAF /* runs actor_prepare_first_frame */
#define MOBY_CLASS_HOVERBIKE_RACE_ITEM_BOX              0xAB8 /* Hoverbike Race Item Box */
#define MOBY_CLASS_AMMO_PICKUP                          0xAE0 /* runs AmmoPickupUpdate */
#define MOBY_CLASS_BLITZ_CANNON                         0xAF1 /* Blitz Cannon */
#define MOBY_CLASS_MULTI_STAR                           0xAF6 /* Multi-Star */
#define MOBY_CLASS_KILONOID                             0xB02 /* Kilonoid */
#define MOBY_CLASS_MSR_CHAINSAW_MODEL                   0xB22 /* MSR I - Chainsaw Model, runs combat_actor_update */
#define MOBY_CLASS_INFILTRATOR_BALL                     0xB28 /* Infiltrator Ball */
#define MOBY_CLASS_INFILTRATOR_LOCK                     0xB29 /* Infiltrator Lock */
#define MOBY_CLASS_MUTANT_MUCKDWELLER                   0xB2B /* Mutant Muckdweller */
#define MOBY_CLASS_ENEMY_HOVERBIKE                      0xB2D /* Enemy Hoverbike */
#define MOBY_CLASS_COLLIDING_TRAIL_PROJECTILE           0xB2E /* runs UpdateCollidingTrailProjectile */
#define MOBY_CLASS_ARACHNOID                            0xB3A /* Arachnoid */
#define MOBY_CLASS_DEBRIS_PIECE_3                       0xB3D /* runs debris_piece_update_l04 */
#define MOBY_CLASS_DEBRIS_PIECE_4                       0xB3E /* runs debris_piece_update_l04 */
#define MOBY_CLASS_DEBRIS_PIECE_5                       0xB3F /* runs debris_piece_update_l04 */
#define MOBY_CLASS_DEBRIS_PIECE_6                       0xB40 /* runs debris_piece_update_l04 */
#define MOBY_CLASS_BOLT_CRANK_2                         0xB57 /* runs UpdateBoltCrank */
#define MOBY_CLASS_SPIDER_BOT                           0xB58 /* Spider Bot */
#define MOBY_CLASS_YAW_SPINNER                          0xB5B /* runs moby_spin_yaw */
#define MOBY_CLASS_PROTOPET                             0xB69 /* Protopet */
#define MOBY_CLASS_PULSING_PLATFORM_TRIGGER             0xB6B /* runs pulsing_platform_trigger_update */
#define MOBY_CLASS_DESER_RIDER_JOBA                     0xB7C /* Deser Rider (Joba) */
#define MOBY_CLASS_GRULCH                               0xB88 /* Grulch */
#define MOBY_CLASS_SPACE_TOURIST                        0xBB8 /* Space Tourist */
#define MOBY_CLASS_MEGACORP_ROBOT_GUARD                 0xBBF /* Megacorp Robot Guard */
#define MOBY_CLASS_TWO_HEADED_SMOLGIAN_SNAPPER          0xBCB /* Two-headed Smolgian snapper */
#define MOBY_CLASS_ELEVATOR_2                           0xBF5 /* runs elevator_update_l02 */
#define MOBY_CLASS_VAPORIZER                            0xC04 /* Vaporizer */
#define MOBY_CLASS_HEAVY_LANCER                         0xC05 /* Heavy Lancer */
#define MOBY_CLASS_MINI_NUKE_PROJECTILE                 0xC07 /* Mini Nuke Projectile */
#define MOBY_CLASS_SPAWNER                              0xC1A /* Spawner */
#define MOBY_CLASS_TURRET                               0xC20 /* Turret */
#define MOBY_CLASS_MEGACORP_SECURITY_ROBOT_FLAMETHROWER 0xC3B /* Megacorp Security Robot - Flamethrower */
#define MOBY_CLASS_PX6_BLADEBALL                        0xC3E /* PX6 BladeBall */
#define MOBY_CLASS_PLASMA_COIL                          0xC4A /* Plasma Coil */
#define MOBY_CLASS_METEOR_GUN                           0xC59 /* Meteor Gun */
#define MOBY_CLASS_MINITURRET_GLOVE                     0xC5A /* Miniturret Glove */
#define MOBY_CLASS_TELEPORTER_2                         0xC60 /* Teleporter */
#define MOBY_CLASS_BEAM_EMITTER                         0xC82 /* runs beam_emitter_update */
#define MOBY_CLASS_SYNTHENOID                           0xCB2 /* Synthenoid */
#define MOBY_CLASS_MEGACORP_HOVER_TANK                  0xCBC /* Megacorp Hover Tank */
#define MOBY_CLASS_AMMO                                 0xCDB /* Ammo */
#define MOBY_CLASS_GRAVITY_BOMB                         0xCE3 /* Gravity Bomb */
#define MOBY_CLASS_HK_22                                0xCEE /* HK-22 */
#define MOBY_CLASS_BOUNCING_EXPLOSIVE                   0xCF3 /* runs UpdateBouncingExplosive */
#define MOBY_CLASS_JOBA_TRIBESMAN                       0xCF5 /* Joba Tribesman */
#define MOBY_CLASS_VAPORIZER_BOLT                       0xCF7 /* runs vaporizer_bolt_update */
#define MOBY_CLASS_JOBIAN_SAUR_BEAST                    0xD07 /* Jobian Saur-Beast */
#define MOBY_CLASS_BREAKABLE_PIECE                      0xD0D /* runs breakable_piece_update */
#define MOBY_CLASS_MEGACORP_TROOPER_TORSO               0xD0E /* Megacorp Trooper Torso */
#define MOBY_CLASS_MEGACORP_TROOPER_LEGS                0xD0F /* Megacorp Trooper Legs */
#define MOBY_CLASS_BURST_DEBRIS                         0xD3B /* runs burst_debris_update */
#define MOBY_CLASS_UNKNOWN_THIEFS_WEAPON                0xD45 /* Unknown Thief's Weapon */
#define MOBY_CLASS_MOVING_PLATFORM                      0xD49 /* runs moving_platform_update */
#define MOBY_CLASS_TRAIN_WITH_RAIL                      0xD5C /* Train with Rail */
#define MOBY_CLASS_TRAIN                                0xD9B /* Train */
#define MOBY_CLASS_SLIM_COGNITO_BUTTON                  0xDDC /* Slim Cognito Button */
#define MOBY_CLASS_SLIM_COGNITO_SHIP                    0xE0D /* Slim Cognito Ship */
#define MOBY_CLASS_BOUNCER                              0xE14 /* Bouncer */
#define MOBY_CLASS_JOBA_SHOT                            0xE20 /* runs joba_shot_update */
#define MOBY_CLASS_TETRABOMB_GUN                        0xE2F /* Tetrabomb Gun */
#define MOBY_CLASS_THE_MYSTIC                           0xE3E /* The Mystic */
#define MOBY_CLASS_GLIDER_2                             0xE5B /* Glider */
#define MOBY_CLASS_CHARGE_BOOTS                         0xE70 /* Charge Boots */
#define MOBY_CLASS_TURRET_SPIDER_BOT                    0xE79 /* Turret Spider Bot */
#define MOBY_CLASS_TANKBOT_GLOVE                        0xE7A /* Tankbot Glove */
#define MOBY_CLASS_SHEEP                                0xE7D /* Sheep */
#define MOBY_CLASS_GIANT_CLANK_PAD                      0xE80 /* Giant Clank Pad */
#define MOBY_CLASS_SPARK_POD                            0xE93 /* runs spark_pod_update */
#define MOBY_CLASS_SHADY_SALESMAN                       0xE95 /* Shady Salesman */
#define MOBY_CLASS_HEAVY_BOUNCER                        0xE9E /* Heavy Bouncer */
#define MOBY_CLASS_BLACK_SHEEPINATOR                    0xEAD /* Black Sheepinator */
#define MOBY_CLASS_DARK_SHEEP                           0xEB0 /* Dark Sheep */
#define MOBY_CLASS_ZODIAC                               0xEC8 /* Zodiac */
#define MOBY_CLASS_HOMING_SHOT_7                        0xED7 /* runs homing_shot_update_3_l00 */
#define MOBY_CLASS_CLANK_ZAPPER                         0xED8 /* Clank Zapper */
#define MOBY_CLASS_TRIGGERED_MOVE_TO_TARGET             0xEDB /* runs triggered_move_to_target_update */
#define MOBY_CLASS_RECEIVER_BOT                         0xEE1 /* Receiver Bot */
#define MOBY_CLASS_MINING_VEHICLE                       0xEEF /* Mining Vehicle */
#define MOBY_CLASS_EXTERMIBOT_LEGS                      0xF0A /* Extermibot Legs */
#define MOBY_CLASS_EXTERMIBOT_TORSO                     0xF0B /* Extermibot Torso */
#define MOBY_CLASS_MUSEUM_VEHICLE                       0xF2F /* runs MuseumVehicleUpdate */
#define MOBY_CLASS_ENDAKO_BREAKABLE                     0xF37 /* runs endako_breakable_update */
#define MOBY_CLASS_DESTRUCTIBLE_OBJECT_EFFECTS          0xF3E /* runs UpdateDestructibleObjectEffects */
#define MOBY_CLASS_ARCTIC_LEVIATHAN                     0xF57 /* Arctic Leviathan */
#define MOBY_CLASS_FELTZIN_ENEMY_A                      0xF73 /* runs feltzin_enemy_a_update */
#define MOBY_CLASS_MOTHERSHIP_BOSS_PART                 0xF7F /* Mothership Boss Part */
#define MOBY_CLASS_SPACE_TOURIST_2                      0xF91 /* Space Tourist */
#define MOBY_CLASS_TV_SCREENS                           0xFA0 /* TV Screens */
#define MOBY_CLASS_THERMANATOR                          0xFB0 /* Thermanator */
#define MOBY_CLASS_THERM_WATER                          0xFB2 /* Therm Water */
#define MOBY_CLASS_MUTANT_TEST_SQUIRREL                 0xFB4 /* Mutant Test-Squirrel */
#define MOBY_CLASS_GADGETRON_HOUND_OF_CUDDLY_DEATH      0xFB6 /* Gadgetron Hound of Cuddly Death */
#define MOBY_CLASS_THREE_CHILD_BREAK_CONTROLLER         0xFB8 /* runs three_child_break_controller_update */
#define MOBY_CLASS_ELEVATOR_DAM                         0xFD8 /* Elevator Dam */
#define MOBY_CLASS_SECRET_DOOR                          0xFD9 /* Secret Door */
#define MOBY_CLASS_MEGACORP_SWEEPER_BOT                 0xFF3 /* Megacorp Sweeper Bot */
#define MOBY_CLASS_TRIBESMAN                            0xFF8 /* Tribesman */
#define MOBY_CLASS_MEGACORP_RIVET_BOT                   0xFFC /* Megacorp Rivet Bot */
#define MOBY_CLASS_MEGACORP_LASER_BOT                   0xFFD /* Megacorp Laser Bot */
#define MOBY_CLASS_MUTANT_SANDFLY                       0xFFF /* Mutant Sandfly */
#define MOBY_CLASS_DESERT_DUNE_MONSTER                  0x1002 /* Desert Dune Monster */
#define MOBY_CLASS_MEGAROCKET_CANNON                    0x1004 /* Megarocket Cannon */
#define MOBY_CLASS_YETI                                 0x10D0 /* Y.E.T.I. */
#define MOBY_CLASS_SPACESHIP_ATTACHMENT                 0x10D4 /* Spaceship Attachment */
#define MOBY_CLASS_SPACESHIP_ATTACHMENT_2               0x10D5 /* Spaceship Attachment */
#define MOBY_CLASS_SPACESHIP_ATTACHMENT_3               0x10D6 /* Spaceship Attachment */
#define MOBY_CLASS_SPACESHIP_ATTACHMENT_4               0x10D7 /* Spaceship Attachment */
#define MOBY_CLASS_SPACESHIP_ATTACHMENT_5               0x10D8 /* Spaceship Attachment */
#define MOBY_CLASS_SPACESHIP_ATTACHMENT_6               0x10D9 /* Spaceship Attachment */
#define MOBY_CLASS_SPACESHIP_ATTACHMENT_7               0x10DA /* Spaceship Attachment */
#define MOBY_CLASS_SPACESHIP_ATTACHMENT_8               0x10DB /* Spaceship Attachment */
#define MOBY_CLASS_SPACESHIP_ATTACHMENT_9               0x10DC /* Spaceship Attachment */
#define MOBY_CLASS_SPACESHIP_ATTACHMENT_10              0x10DD /* Spaceship Attachment */
#define MOBY_CLASS_SPACESHIP_ATTACHMENT_11              0x10DE /* Spaceship Attachment */
#define MOBY_CLASS_SPACESHIP_ATTACHMENT_12              0x10DF /* Spaceship Attachment */
#define MOBY_CLASS_SPACESHIP_ATTACHMENT_13              0x10E0 /* Spaceship Attachment */
#define MOBY_CLASS_SPACESHIP_ATTACHMENT_14              0x10E1 /* Spaceship Attachment */
#define MOBY_CLASS_SPACESHIP_ATTACHMENT_15              0x10E3 /* Spaceship Attachment */
#define MOBY_CLASS_SPACESHIP_ATTACHMENT_16              0x10E5 /* Spaceship Attachment */
#define MOBY_CLASS_SPARK_ORB                            0x10EA /* runs spark_orb_update */
#define MOBY_CLASS_TRIGGERED_MOVER                      0x10ED /* runs triggered_mover_update_l18 */
#define MOBY_CLASS_SPACE_PICKUP_B                       0x10F9 /* runs space_pickup_home_and_reward_b */
#define MOBY_CLASS_JOBA_BIRD                            0x1105 /* Joba Bird */
#define MOBY_CLASS_TRIGGERED_MOVE_TO_TARGET_2           0x1146 /* runs triggered_move_to_target_update */
#define MOBY_CLASS_SPACE_PICKUP_A                       0x117C /* runs space_pickup_home_and_reward_a */
#define MOBY_CLASS_SPACE_PICKUP_C                       0x117D /* runs space_pickup_home_and_reward_c */
#define MOBY_CLASS_SPACE_PICKUP_D                       0x117F /* runs space_pickup_home_and_reward_d */
#define MOBY_CLASS_SPARK_ORB_2                          0x118C /* runs spark_orb_update */
#define MOBY_CLASS_TESLA_BARRIER                        0x1192 /* Tesla Barrier */
#define MOBY_CLASS_NANOTECH_UPGRADE                     0x11C4 /* Nanotech Upgrade */
#define MOBY_CLASS_BOSS_PART                            0x120F /* runs boss_part_update */
#define MOBY_CLASS_HOVERING_OBJECT                      0x1259 /* runs hovering_object_update */
#define MOBY_CLASS_ARENA_CROWD                          0x126E /* Arena Crowd */
#define MOBY_CLASS_LAMP                                 0x12FA /* Lamp */
#define MOBY_CLASS_TIMER_TRIGGER                        0x133A /* runs timer_trigger_update */
#define MOBY_CLASS_RISE_FALL                            0x135F /* runs rise_fall_moby_update */
#define MOBY_CLASS_MINITURRET                           0x1366 /* Miniturret */
#define MOBY_CLASS_MEGATURRET                           0x1367 /* Megaturret */

/*
 * More classes that the code asks for. They have no label in the community lists. The name is that of RAC1, which
 * has the same numbers up to about 1500, or comes from the function that runs the class or from its use (our own name).
 */
#define MOBY_CLASS_RATCHET                              0x0 /* RAC1's name */
#define MOBY_CLASS_CLANK_2                              0xA /* RAC1's name */
#define MOBY_CLASS_ROCKET                               0x31 /* RAC1's name */
#define MOBY_CLASS_FIGHTER_JET                          0x45 /* RAC1's name */
#define MOBY_CLASS_WRENCH                               0x47 /* RAC1's name */
#define MOBY_CLASS_MINE                                 0x4A /* RAC1's name */
#define MOBY_CLASS_GLOW_PARTICLE                        0x70 /* RAC1's name */
#define MOBY_CLASS_YELLOW_SHIP                          0x75 /* RAC1's name */
#define MOBY_CLASS_BOMB                                 0x79 /* RAC1's name */
#define MOBY_CLASS_FALLING_SPARK                        0x7A /* RAC1's name */
#define MOBY_CLASS_THRUSTER_PACK_FLAME                  0xA7 /* RAC1's name */
#define MOBY_CLASS_TRAILING_FLAME                       0xB3 /* RAC1's name */
#define MOBY_CLASS_SPATIAL_TRIGGER                      0x102 /* runs UpdateSpatialTrigger */
#define MOBY_CLASS_DISPLAY                              0x114 /* RAC1's name */
#define MOBY_CLASS_BOLT_CRANK                           0x118 /* RAC1's name */
#define MOBY_CLASS_ESCALATOR                            0x128 /* RAC1's name */
#define MOBY_CLASS_BLASTER_SHOT                         0x131 /* RAC1's name */
#define MOBY_CLASS_TELEPORTER_PART                      0x13B /* RAC1's name */
#define MOBY_CLASS_TELEPORTER_3                         0x13E /* RAC1's name */
#define MOBY_CLASS_UNMARKED_COUNTED_TARGET              0x184 /* RAC1's name */
#define MOBY_CLASS_FEATHER                              0x1AC /* RAC1's name */
#define MOBY_CLASS_METAL_CRATE                          0x1F6 /* RAC1's name */
#define MOBY_CLASS_SHUTTLE                              0x22D /* RAC1's name */
#define MOBY_CLASS_THRUSTER_PACK                        0x260 /* RAC1's name */
#define MOBY_CLASS_HYDRO_PACK                           0x261 /* RAC1's name */
#define MOBY_CLASS_FLASH_LIGHT                          0x27F /* RAC1's name */
#define MOBY_CLASS_BURST                                0x307 /* RAC1's name */
#define MOBY_CLASS_NANOTECH_BALL                        0x326 /* RAC1's name */
#define MOBY_CLASS_METROPOLIS_TRAIN_LOCOMOTIVE          0x336 /* RAC1's train; the shots' code still tests for it */
#define MOBY_CLASS_MINE_GROUP                           0x367 /* RAC1's number and name */
#define MOBY_CLASS_SENTRYBOT_SHOT                       0x3A6 /* RAC1's name */
#define MOBY_CLASS_CAMERA_OBJECT                        0x3EF /* RAC1's name */
#define MOBY_CLASS_HOVERBOARD_BOOST_PAD                 0x474 /* RAC1's name */
#define MOBY_CLASS_PACK_GLOW                            0x4B4 /* by use: the glow of Clank's pack in the hero's hand (slot 3) */
#define MOBY_CLASS_TURRET_SHOT                          0x4EA /* RAC1's name */
#define MOBY_CLASS_ELECTRIC_ARC_LIGHT                   0x4EB /* RAC1's name */
#define MOBY_CLASS_PILOTS_HELMET                        0x50A /* RAC1's name */
#define MOBY_CLASS_ICE_CUBE                             0x52A /* RAC1's name */
#define MOBY_CLASS_FLEET_TURRET_SHOT                    0x558 /* RAC1's name */
#define MOBY_CLASS_MOVING_BEAM                          0x5D6 /* runs moving_beam_update */
#define MOBY_CLASS_SHOT                                 0x5DE /* runs shot_update_l16 */
#define MOBY_CLASS_CHARGED_SHOT                         0x5F3 /* runs charged_shot_update */
#define MOBY_CLASS_HIT_RELAY                            0x660 /* runs hit_relay_update */
#define MOBY_CLASS_SPAWNER_2                            0x75D /* runs SpawnerMobyUpdate */
#define MOBY_CLASS_FLOCK_MEMBER                         0x75E /* runs flock_member_update */
#define MOBY_CLASS_GOLD_DECOY                           0x76C /* RAC1's number and name; enemies aim at it as at the Decoy */
#define MOBY_CLASS_ITEM_THROWER                 0x81E /* runs UpdateProjectileThrower */
#define MOBY_CLASS_HELD_BOT                             0x81F /* runs UpdateHeldBot */
#define MOBY_CLASS_DEATH_SEQUENCE                       0x852 /* runs death_sequence_update */
#define MOBY_CLASS_GROUP_SWITCH                         0x86B /* runs group_switch_update */
#define MOBY_CLASS_ROTATING_PIECE                       0x873 /* runs rotating_piece_update */
#define MOBY_CLASS_GUIDED_ROCKET                        0x87A /* runs guided_rocket_update */
#define MOBY_CLASS_PAIR_GAME                            0x88D /* runs pair_game_update */
#define MOBY_CLASS_CHALLENGE_CONTROLLER                 0x896 /* runs challenge_controller_update */
#define MOBY_CLASS_PATH_HAZARD                          0x8AD /* runs UpdatePathHazard */
#define MOBY_CLASS_BARLOW_CREATURE                      0x8BA /* runs barlow_creature_update */
#define MOBY_CLASS_ORB                                  0x8C4 /* runs orb_update */
#define MOBY_CLASS_PATH_HAZARD_2                        0x8D8 /* runs UpdatePathHazard */
#define MOBY_CLASS_TRIBESMAN_RIDER_OBJECT               0x911 /* by use: what a riding tribesman has at 0.75 above it */
#define MOBY_CLASS_FALLING_BREAKABLE                    0x920 /* runs falling_breakable_update */
#define MOBY_CLASS_RIDE_PLATFORM                        0x922 /* runs UpdateRidePlatform */
#define MOBY_CLASS_FALLING_OBJECT                       0x929 /* runs falling_object_update_l17 */
#define MOBY_CLASS_TWO_TRIGGER_PATH_PLATFORM            0x935 /* runs UpdateTwoTriggerPathPlatform */
#define MOBY_CLASS_COLOR_PULSE                          0x93B /* runs color_pulse_update */
#define MOBY_CLASS_BOT                                  0x93C /* runs bot_update */
#define MOBY_CLASS_SPACE_DEBRIS_PIECE                   0x954 /* runs space_debris_update_piece */
#define MOBY_CLASS_SPACE_DEBRIS_PIECE_2                 0x955 /* runs space_debris_update_piece */
#define MOBY_CLASS_SPACE_DEBRIS_PIECE_3                 0x956 /* runs space_debris_update_piece */
#define MOBY_CLASS_BREAKABLE                            0x972 /* runs breakable_moby_update */
#define MOBY_CLASS_TOGGLING                             0x97A /* runs toggling_moby_update */
#define MOBY_CLASS_SPACE_EXPLOSION                      0x986 /* runs space_explosion_draw_slot */
#define MOBY_CLASS_PUFF                                 0x987 /* runs puff_update */
#define MOBY_CLASS_PATH_WALKER                          0x99C /* runs path_walker_update */
#define MOBY_CLASS_MOVING_EFFECT_STATE                  0x9A9 /* runs UpdateMovingEffectState */
#define MOBY_CLASS_TRIBESMAN_HELD_OBJECT                0x9AC /* by use: it follows joint 3 of a tribesman on foot */
#define MOBY_CLASS_LAMP_CONTROLLER                      0x9B0 /* runs lamp_controller_update */
#define MOBY_CLASS_SHOOTING_ENEMY                       0x9B4 /* runs hover_enemy_update_l00 */
#define MOBY_CLASS_THREE_PART_TURRET                    0x9B5 /* runs three_part_turret_update */
#define MOBY_CLASS_SPARK_LANE                           0x9B9 /* runs spark_lane_update */
#define MOBY_CLASS_TIMED_CHILD_EFFECTS                  0x9BB /* runs UpdateTimedChildEffects */
#define MOBY_CLASS_PATH_FOLLOWER_AI                     0x9BC /* runs UpdatePathFollowerAI */
#define MOBY_CLASS_COUNTDOWN_EXPLOSIVE                  0x9C8 /* runs UpdateCountdownExplosive */
#define MOBY_CLASS_INTERPOLATED_PARTICLE_EMITTER        0x9DF /* runs UpdateInterpolatedParticleEmitter */
#define MOBY_CLASS_TRAIL_PROJECTILE                     0xA02 /* runs trail_projectile_update_l03 */
#define MOBY_CLASS_SND_EMITTER                          0xA03 /* runs snd_emitter_update */
#define MOBY_CLASS_PATH_FOLLOWER                        0xA1F /* runs path_follower_update_l11 */
#define MOBY_CLASS_LINKED_EFFECT                        0xA20 /* by use: linked_effect_update keeps it alive */
#define MOBY_CLASS_LINKED_EFFECT_2                      0xA21 /* by use: linked_effect_update keeps it alive */
#define MOBY_CLASS_BREAKABLE_DEBRIS                     0xA26 /* runs breakable_debris_update_l01 */
#define MOBY_CLASS_ROTATING_BOUNCING_EFFECT             0xA4C /* runs rotating_bouncing_effect_update */
#define MOBY_CLASS_OOZLA_TILTING_LIFT                   0xA53 /* runs UpdateOozlaTiltingLift */
#define MOBY_CLASS_WATER_SURFACE                        0xA56 /* runs water_surface_update */
#define MOBY_CLASS_BOT_2                                0xA59 /* runs bot_update */
#define MOBY_CLASS_PROGRESS_PICKUP                      0xA61 /* runs progress_pickup_update */
#define MOBY_CLASS_SPARK_SHOT                           0xA72 /* runs spark_shot_update_l03 */
#define MOBY_CLASS_BOUNCING_DEBRIS                      0xA80 /* runs bouncing_debris_update */
#define MOBY_CLASS_TARGET_SEEKING_PROJECTILE            0xA82 /* runs UpdateTargetSeekingProjectile */
#define MOBY_CLASS_ROTATING_EFFECT                      0xA99 /* runs rotating_effect_update */
#define MOBY_CLASS_THROWN_SHOT                          0xA9B /* runs thrown_shot_update */
#define MOBY_CLASS_TRIGGERED_TRANSFORM_MOVER            0xA9D /* runs UpdateTriggeredTransformMover */
#define MOBY_CLASS_CUBOID_TRIGGERED                     0xAA0 /* runs UpdateCuboidTriggeredMoby */
#define MOBY_CLASS_CUBOID_TRIGGERED_2                   0xAA1 /* runs UpdateCuboidTriggeredMoby */
#define MOBY_CLASS_TETHER_ANCHOR                        0xAAC /* runs tether_anchor_update */
#define MOBY_CLASS_SWING_PLATFORM                       0xAB0 /* runs swing_platform_update */
#define MOBY_CLASS_HIT_BOX                      0xAB7 /* the hit box of a flying enemy (assumed) */
#define MOBY_CLASS_HOMING_SHOT                          0xABC /* runs homing_shot_update_l04 */
#define MOBY_CLASS_HOMING_ROCKET                        0xABD /* runs homing_rocket_update */
#define MOBY_CLASS_BLAST_EFFECT                         0xABE /* runs blast_effect_update */
#define MOBY_CLASS_PRISON_ENERGY_FIELD                  0xAFE /* runs UpdatePrisonEnergyField */
#define MOBY_CLASS_FLYING_ENEMY                         0xB0A /* runs flying_enemy_update_l00 */
#define MOBY_CLASS_ROBOT                                0xB0B /* runs robot_update */
#define MOBY_CLASS_TIMED_STATE_EFFECT                   0xB10 /* runs timed_state_effect_update */
#define MOBY_CLASS_LAMP_CONTROLLER_2                    0xB13 /* runs lamp_controller_update */
#define MOBY_CLASS_LAMP_CONTROLLER_3                    0xB15 /* runs lamp_controller_update */
#define MOBY_CLASS_KEYED_GROUP                          0xB19 /* runs keyed_group_update */
#define MOBY_CLASS_BURSTING_POD                         0xB1A /* runs bursting_pod_update */
#define MOBY_CLASS_PROJECTILE                           0xB1B /* runs projectile_update_l02 */
#define MOBY_CLASS_FLOATING_PLATFORM                    0xB21 /* runs UpdateFloatingPlatform */
#define MOBY_CLASS_FALLING_OBJECT_2                     0xB24 /* runs falling_object_update_l01 */
#define MOBY_CLASS_ARENA_CONTROLLER                     0xB59 /* runs UpdateArenaController */
#define MOBY_CLASS_PROJECTILE_2                         0xB5A /* runs projectile_update_l02 */
#define MOBY_CLASS_FLOCK_SECOND_MEMBER                  0xB66 /* runs flock_second_member_update */
#define MOBY_CLASS_JOBA_SLIDING_DOOR                    0xB71 /* runs joba_sliding_door_update */
#define MOBY_CLASS_JOBA_SLIDING_DOOR_2                  0xB73 /* runs joba_sliding_door_update */
#define MOBY_CLASS_SMALL_PROJECTILE                     0xB7F /* runs small_projectile_update */
#define MOBY_CLASS_EXPLOSIVE_CRATE_3                    0xB85 /* runs explosive_crate_update */
#define MOBY_CLASS_BEAM_HAZARD                          0xB89 /* runs beam_hazard_update */
#define MOBY_CLASS_PATROL_SHOOTER                       0xBBA /* runs patrol_shooter_update */
#define MOBY_CLASS_HOVERBIKE_RACE                       0xBBC /* runs UpdateHoverbikeRace */
#define MOBY_CLASS_THROWN_BURST_PROJECTILE              0xBD7 /* runs thrown_burst_update_l00 */
#define MOBY_CLASS_FALLING_CHUNK                        0xBD8 /* runs falling_chunk_update */
#define MOBY_CLASS_HOMING_MISSILE                       0xBFE /* runs UpdateHomingMissile */
#define MOBY_CLASS_MINI_NUKE_BLAST                      0xC06 /* runs mini_nuke_blast_update */
#define MOBY_CLASS_ARANOS_LIFT_TOP                      0xC16 /* by use: the lifts of Aranos make it at 0.25 above them */
#define MOBY_CLASS_BREAKABLE_2                          0xC1B /* runs breakable_update_l02 */
#define MOBY_CLASS_FADING_MOBY_LIST                     0xC41 /* runs UpdateFadingMobyList */
#define MOBY_CLASS_EXPLODING_ENEMY              0xC86 /* runs enemy_update_explode */
#define MOBY_CLASS_DECAYING_ENEMY                       0xC87 /* runs decaying_enemy_update */
#define MOBY_CLASS_HOMING_SHOT_2                        0xC89 /* runs homing_shot_update_4_l00 */
#define MOBY_CLASS_CREATURE                             0xC8E /* runs creature_update */
#define MOBY_CLASS_FLASHING_RING                        0xCB5 /* runs flashing_ring_update */
#define MOBY_CLASS_HOMING_SHOT_3                        0xCBB /* runs homing_shot_update_2_l00 */
#define MOBY_CLASS_HRUGIS_BEAM                          0xCBE /* runs hrugis_beam_update */
#define MOBY_CLASS_GRAVITY_BOMB_PROJECTILE              0xCE4 /* runs gravity_bomb_projectile_update */
#define MOBY_CLASS_BLAST                                0xCE5 /* runs blast_update_l00 */
#define MOBY_CLASS_HERO_LIGHTNING_BURST                 0xCE7 /* runs hero_lightning_burst_update */
#define MOBY_CLASS_BEAM_LINK_EMITTER                    0xCEA /* runs UpdateBeamLinkEmitter */
#define MOBY_CLASS_SHAPE_A                              0xCEB /* runs shape_a_update */
#define MOBY_CLASS_SHAPE_B                              0xCEC /* runs shape_b_update */
#define MOBY_CLASS_CHILD_MOBY_STREAM                    0xCEF /* runs UpdateChildMobyStream */
#define MOBY_CLASS_TRIBE_FIGHTER                        0xCF6 /* runs tribe_fighter_update */
#define MOBY_CLASS_EXPLOSIVE_CRATE_4                    0xCFC /* runs explosive_crate_update */
#define MOBY_CLASS_HOMING_PROJECTILE                    0xD01 /* runs UpdateHomingProjectile */
#define MOBY_CLASS_HEALTH_DRAIN_SLOTS                   0xD04 /* runs UpdateHealthDrainSlots */
#define MOBY_CLASS_BEAM_ENDPOINT_AND_PARTICLES          0xD08 /* runs UpdateBeamEndpointAndParticles */
#define MOBY_CLASS_BEAM_LINK                            0xD09 /* runs UpdateBeamLink */
#define MOBY_CLASS_THROWN_PROJECTILE                    0xD1B /* runs thrown_projectile_update_l11 */
#define MOBY_CLASS_GROUP_ENTITY                         0xD1D /* runs group_entity_update */
#define MOBY_CLASS_SIBERIUS_ENTITY_ACTIONS              0xD29 /* runs UpdateSiberiusEntityActions */
#define MOBY_CLASS_SHOOTER_ENTITY                       0xD2A /* runs shooter_entity_update */
#define MOBY_CLASS_LAMP_CONTROLLER_4                    0xD2C /* runs lamp_controller_update */
#define MOBY_CLASS_MEGACORP_SENTINEL            0xD30 /* runs patrol_drone_update */
#define MOBY_CLASS_FLYING_ENEMY_2                       0xD37 /* runs flying_enemy_update_l11 */
#define MOBY_CLASS_BARRIER_PIECES                       0xD3D /* runs barrier_pieces_update */
#define MOBY_CLASS_ROTOR_GROUP_STATE                    0xD4A /* runs UpdateRotorGroupState */
#define MOBY_CLASS_TUMBLE_AND_FIRE_STATES               0xD4B /* runs UpdateTumbleAndFireStates */
#define MOBY_CLASS_TIMED_PARTICLE_EMITTER               0xD4E /* runs UpdateTimedParticleEmitter */
#define MOBY_CLASS_PLAYER_SHIP                  0xD54 /* has the parts of ship_update_parts (assumed) */
#define MOBY_CLASS_RAMPING_FLYER                        0xD55 /* runs ramping_flyer_update */
#define MOBY_CLASS_DOBBO_PATH_ENEMY                     0xD57 /* runs dobbo_path_enemy_update */
#define MOBY_CLASS_SPARK_TRAIL                          0xD5E /* runs spark_trail_update */
#define MOBY_CLASS_ROTATING_BOUNCING_EFFECT_2           0xD66 /* runs rotating_bouncing_effect_update */
#define MOBY_CLASS_TRIGGER_EFFECT                       0xD75 /* runs trigger_effect_update */
#define MOBY_CLASS_ITEM_VENDOR_CHILD                    0xD7E /* by use: update_item_vendor_moby makes it */
#define MOBY_CLASS_DOBBO_WANDERING                      0xD90 /* runs dobbo_wandering_update */
#define MOBY_CLASS_SECURITY_ROBOT                       0xD98 /* runs security_robot_update */
#define MOBY_CLASS_LARGE_SPARK_TRAIL                    0xD9C /* runs large_spark_trail_update */
#define MOBY_CLASS_WANDERING_CREATURE                   0xDB0 /* runs wandering_creature_update_l06 */
#define MOBY_CLASS_TEXT_SHOW_MESSAGE_SOUND_CLEAR_FLAG   0xDCE /* runs text_show_message_sound_clear_flag */
#define MOBY_CLASS_SMASHER_ROBOT                        0xDCF /* runs smasher_robot_update */
#define MOBY_CLASS_SHOT_2                               0xDD9 /* runs shot_update_l11 */
#define MOBY_CLASS_TRIGGER_SWITCH                       0xDE0 /* runs trigger_switch_update */
#define MOBY_CLASS_FLAMETHROWER_ROBOT                   0xDF4 /* runs flamethrower_robot_update_l11 */
#define MOBY_CLASS_DRONE                                0xDF7 /* runs drone_update */
#define MOBY_CLASS_JOBA_COMBAT_ACTOR                    0xDF9 /* runs UpdateJobaCombatActor */
#define MOBY_CLASS_SPACE_SHIP_PART                      0xE0A /* by use: space_ship_init_and_update makes it */
#define MOBY_CLASS_SPACE_SHIP                           0xE0B /* runs space_ship_update */
#define MOBY_CLASS_SPACE_SHIP_PART_2                    0xE0C /* by use: space_ship_init_and_update makes it */
#define MOBY_CLASS_SPARK_TRAIL_SHOT                     0xE1D /* runs spark_trail_shot_update */
#define MOBY_CLASS_BEAM                                 0xE28 /* runs beam_update */
#define MOBY_CLASS_SCENE_ACTOR                          0xE29 /* by use: the scenes set flag 0x800 on it */
#define MOBY_CLASS_PATH_PLATFORM                        0xE2A /* runs path_platform_update */
#define MOBY_CLASS_BEAM_SHOT                            0xE2D /* runs beam_shot_update */
#define MOBY_CLASS_SPINNING_EFFECT                      0xE3A /* runs spinning_effect_update */
#define MOBY_CLASS_SPIN_SHRINK                          0xE3B /* runs spin_shrink_update */
#define MOBY_CLASS_SPINNING_PATH                        0xE3C /* runs spinning_path_update */
#define MOBY_CLASS_SPINNING_EFFECT_ALT                  0xE3D /* runs spinning_effect_update_alt */
#define MOBY_CLASS_SPARK_BURST                          0xE44 /* runs spark_burst_update_l04 */
#define MOBY_CLASS_BOUNCING_SHOT                        0xE64 /* runs bouncing_shot_update_l00 */
#define MOBY_CLASS_THROWN_OBJECT                        0xE78 /* runs thrown_object_update_l08 */
#define MOBY_CLASS_THROWN_PROJECTILE_2                  0xE7B /* runs thrown_projectile_update_2_l11 */
#define MOBY_CLASS_SWINGING_ARM                         0xE7F /* runs swinging_arm_update */
#define MOBY_CLASS_RISING                               0xE87 /* runs rising_moby_update */
#define MOBY_CLASS_HIDDEN_TARGET                        0xE9B /* by use: not drawn, but weapons aim at it and hit it */
#define MOBY_CLASS_GUARD                                0xEA3 /* runs guard_update_l13 */
#define MOBY_CLASS_GUARD_ALT                            0xEA4 /* runs guard_alt_update */
#define MOBY_CLASS_BLAST_PROJECTILE                     0xEA5 /* runs UpdateBlastProjectile */
#define MOBY_CLASS_FLYING_PROJECTILE                    0xEA7 /* runs flying_projectile_update */
#define MOBY_CLASS_GUARD_WEAPON                         0xEA9 /* by use: the guards hold it */
#define MOBY_CLASS_FLYING_SHOT                          0xEAA /* runs flying_shot_update_l00 */
#define MOBY_CLASS_EXPLODING_TRAIL_PROJECTILE           0xEAB /* runs UpdateExplodingTrailProjectile */
#define MOBY_CLASS_EXPLOSION                            0xEAE /* runs explosion_update */
#define MOBY_CLASS_ATTACK_COPTER                0xEBB /* runs UpdateSnivelakAimingAndDebris */
#define MOBY_CLASS_PROJECTILE_3                         0xEBD /* runs projectile_update_l16 */
#define MOBY_CLASS_RECEIVER_BOT_2                       0xEC0 /* runs receiver_bot_update */
#define MOBY_CLASS_TIMED_EFFECT                         0xEC1 /* runs timed_effect_update */
#define MOBY_CLASS_ENEMY_NOT_HIT_BY_BLASTS              0xECC /* by use: blasts and rockets pass it over */
#define MOBY_CLASS_BOUNCING_BLAST_PROJECTILE            0xECE /* runs UpdateBouncingBlastProjectile */
#define MOBY_CLASS_RECEIVER_BOT_3                       0xED4 /* by use: the third class of receiver_bot_update */
#define MOBY_CLASS_FLYING_ENEMY_3                       0xEDD /* runs flying_enemy_update_l22 */
#define MOBY_CLASS_LIGHTNING_BEAM_MACHINE               0xEE7 /* runs lightning_beam_machine_update */
#define MOBY_CLASS_ROBOT_2                              0xEF4 /* runs robot_update_l18 */
#define MOBY_CLASS_LINKED_DOOR                          0xEF9 /* runs linked_door_update_l03 */
#define MOBY_CLASS_TARGETED_HERO_LAUNCHER               0xF05 /* runs UpdateTargetedHeroLauncher */
#define MOBY_CLASS_ROUTE_INIT_POOL_RECORD               0xF2D /* runs route_init_pool_record */
#define MOBY_CLASS_TODANO_GUARD                         0xF31 /* runs todano_guard_update */
#define MOBY_CLASS_SNIVELAK_ACTIVATION_AND_DEBRIS       0xF35 /* runs UpdateSnivelakActivationAndDebris */
#define MOBY_CLASS_SWING                                0xF4D /* runs swing_update */
#define MOBY_CLASS_SNIVELAK_MISSILE                     0xF4E /* runs snivelak_missile_update */
#define MOBY_CLASS_EFFECT_RING                          0xF59 /* runs effect_ring_update */
#define MOBY_CLASS_TIMED_RECORD                         0xF5D /* runs timed_record_update */
#define MOBY_CLASS_FLARE                                0xF6D /* runs flare_update */
#define MOBY_CLASS_TRIGGER_ZONE                         0xF6E /* runs item_trigger_update_l00 */
#define MOBY_CLASS_FELTZIN_ENEMY_B                      0xF76 /* runs feltzin_enemy_b_update */
#define MOBY_CLASS_HOMING_PROJECTILE_2                  0xF7A /* runs homing_projectile_update_l16 */
#define MOBY_CLASS_HOMING_HELPER                        0xF81 /* runs homing_helper_update */
#define MOBY_CLASS_FOLLOW_POINT_ROUTE                   0xF82 /* runs moby_follow_point_route */
#define MOBY_CLASS_HRUGIS_BOSS                          0xF85 /* runs hrugis_boss_update */
#define MOBY_CLASS_HANGING_OBJECT                       0xF86 /* runs hanging_object_update */
#define MOBY_CLASS_MISSION_TARGET_SHIP                  0xF8E /* runs mission_target_ship_update */
#define MOBY_CLASS_SPACE_SHIP_PART_3                    0xF8F /* by use: space_ship_init_and_update makes it */
#define MOBY_CLASS_FLYING_ENEMY_4                       0xF93 /* runs flying_enemy_update_l10 */
#define MOBY_CLASS_FIREBALL                             0xF9E /* runs fireball_update */
#define MOBY_CLASS_TODANO_PATH_DRIVER                   0xFA5 /* runs UpdateTodanoPathDriver */
#define MOBY_CLASS_EXPANDING_RING_BLAST                 0xFAB /* runs expanding_ring_blast_update */
#define MOBY_CLASS_SWEEPING_BEAM                        0xFAE /* runs sweeping_beam_update */
#define MOBY_CLASS_EQUIPMENT_HOLDER                     0xFBF /* runs equipment_holder_update */
#define MOBY_CLASS_TODANO_SHUTTLE_PLATFORM              0xFC4 /* runs UpdateTodanoShuttlePlatform */
#define MOBY_CLASS_WAKE_ACTORS_TRIGGER                  0xFDC /* runs wake_actors_trigger_update */
#define MOBY_CLASS_LINKED_ROTATION_FOLLOWER             0xFE2 /* runs linked_rotation_follower_update */
#define MOBY_CLASS_TRAIL_PROJECTILE_2                   0xFE5 /* runs trail_projectile_update_l06 */
#define MOBY_CLASS_TRIBESMAN_RIDER_PART                 0xFF9 /* by use: it follows joint 1 of a riding tribesman */
#define MOBY_CLASS_FELTZIN_PROJECTILE                   0xFFA /* runs UpdateFeltzinProjectile */
#define MOBY_CLASS_SNIVELAK_REMAINS                     0x10CE /* by use: what is left when update_snivelak_activation_and_debris breaks its moby */
#define MOBY_CLASS_HOMING_PICKUP                        0x10CF /* runs UpdateHomingPickup */
#define MOBY_CLASS_FELTZIN_ENEMY_C                      0x10F5 /* runs feltzin_enemy_c_update */
#define MOBY_CLASS_SNIVELAK_CONTACT_SPARKS              0x10FB /* runs UpdateSnivelakContactSparks */
#define MOBY_CLASS_ROTATING_PLATFORM                    0x10FC /* runs rotating_platform_update */
#define MOBY_CLASS_ROTATING_PLATFORM_2                  0x10FD /* runs rotating_platform_update */
#define MOBY_CLASS_ROTATING_PLATFORM_3                  0x10FE /* runs rotating_platform_update */
#define MOBY_CLASS_PULSING_LIGHT                        0x110A /* runs pulsing_light_update_l10 */
#define MOBY_CLASS_FELTZIN_TARGET_SPAWNER               0x111A /* runs feltzin_target_spawner_update */
#define MOBY_CLASS_GUARD_2                              0x112B /* runs guard_update_l14 */
#define MOBY_CLASS_HUD_INIT_DISPLAY_WIDTH_VALUE         0x1130 /* runs hud_init_display_width_value */
#define MOBY_CLASS_PART_ATTACHED_GLOW_EFFECTS           0x1136 /* runs part_update_attached_glow_effects_l01 */
#define MOBY_CLASS_COURSE_GATE                  0x114A /* the gates of a flying course */
#define MOBY_CLASS_TROOPER_TORSO                        0x114B /* runs trooper_torso_update */
#define MOBY_CLASS_GRELBIN_LIFT                         0x114D /* runs grelbin_lift_update */
#define MOBY_CLASS_EXPLOSION_2                          0x116A /* runs explosion_update */
#define MOBY_CLASS_HIDDEN_GATE                          0x1172 /* by use: the sliding gates and platforms make it; it is not drawn */
#define MOBY_CLASS_HOMING_PROJECTILE_3                  0x1173 /* runs homing_projectile_update_l05 */
#define MOBY_CLASS_PROJECTILE_4                         0x1182 /* runs UpdateProjectile */
#define MOBY_CLASS_MUSEUM_TWEAK_MENU                    0x118A /* runs museum_tweak_menu_update */
#define MOBY_CLASS_TIMED_RECORD_2                       0x118E /* runs timed_record_update */
#define MOBY_CLASS_HOMING_SHOT_4                        0x118F /* runs homing_shot_update_l22 */
#define MOBY_CLASS_CHARGED_PROJECTILE                   0x1190 /* runs UpdateChargedProjectile */
#define MOBY_CLASS_TRAILING_PROJECTILE                  0x1191 /* runs trailing_projectile_update */
#define MOBY_CLASS_EXPANDING_EFFECT                     0x1193 /* runs expanding_effect_update */
#define MOBY_CLASS_WAVE_LINE                            0x1195 /* runs wave_line_update */
#define MOBY_CLASS_ORBITING_SHARD                       0x119D /* runs orbiting_shard_update */
#define MOBY_CLASS_YEEDIL_SMALL_ENEMY                   0x119E /* runs yeedil_small_enemy_update */
#define MOBY_CLASS_GORN_ARMED                           0x11AA /* runs gorn_armed_update */
#define MOBY_CLASS_RIBBON_TRAIL                         0x11AC /* runs ribbon_trail_update */
#define MOBY_CLASS_SWAYING_EFFECT                       0x11B7 /* runs swaying_effect_update */
#define MOBY_CLASS_BREAKABLE_PICKUP_SPAWNER             0x11C7 /* runs UpdateBreakablePickupSpawner */
#define MOBY_CLASS_TRAIN_2                              0x11CC /* runs train_update_l18 */
#define MOBY_CLASS_TRAIN_3                              0x11CF /* runs train_update_l18 */
#define MOBY_CLASS_SIBERIUS_SHIP                        0x11D9 /* runs siberius_ship_update */
#define MOBY_CLASS_SIBERIUS_SHIP_2                      0x11DA /* runs siberius_ship_update */
#define MOBY_CLASS_SIBERIUS_SHIP_3                      0x11DB /* runs siberius_ship_update */
#define MOBY_CLASS_SIBERIUS_SHIP_4                      0x11DC /* runs siberius_ship_update */
#define MOBY_CLASS_SLOT_EFFECT                          0x11DF /* runs slot_effect_update */
#define MOBY_CLASS_YEEDIL_BOSS                          0x11E0 /* runs yeedil_boss_update */
#define MOBY_CLASS_MUSEUM_PROJECTILE                    0x11EA /* runs UpdateMuseumProjectile */
#define MOBY_CLASS_HOPPING_ENEMY                        0x11EB /* runs hopping_enemy_update */
#define MOBY_CLASS_LEVEL_MARKER_FADING                  0x1204 /* runs level_marker_update_fading */
#define MOBY_CLASS_LEVIATHAN_REMAINS                    0x1208 /* by use: it takes the place of the part of the Leviathan that broke */
#define MOBY_CLASS_GORN_SHIP                            0x1211 /* runs gorn_ship_update */
#define MOBY_CLASS_TRIGGER_EXPLOSION                    0x1213 /* runs moby_trigger_explosion */
#define MOBY_CLASS_FLYING_SHOT_2                        0x1230 /* runs flying_shot_update_l23 */
#define MOBY_CLASS_FAST_SHOT                            0x1237 /* runs fast_shot_update */
#define MOBY_CLASS_PROXIMITY_PICKUP                     0x1249 /* runs UpdateProximityPickup */
#define MOBY_CLASS_GOLD_BOLT                            0x1250 /* runs GoldBoltUpdate */
#define MOBY_CLASS_EFFECT_CONTROLLER                    0x1251 /* runs effect_controller_update */
#define MOBY_CLASS_COUNTER_EFFECT                       0x1252 /* runs counter_effect_update */
#define MOBY_CLASS_LINKED_MOBY_CONTROLLER               0x1256 /* runs UpdateLinkedMobyController */
#define MOBY_CLASS_DEBRIS                               0x125A /* runs debris_update_l20 */
#define MOBY_CLASS_SWING_TO_ANGLE                       0x125D /* runs swing_to_angle_update */
#define MOBY_CLASS_SPARK_SHOT_2                         0x1263 /* runs spark_shot_update_l18 */
#define MOBY_CLASS_HOMING_COLLECTIBLE                   0x1266 /* runs UpdateHomingCollectible */
#define MOBY_CLASS_SPINNING_COLLECTIBLE                 0x126C /* runs spinning_collectible_update */
#define MOBY_CLASS_ARMOR_MAGNETIZER_SHOWN               0x127B /* by use: Todano's trader shows it until the hero owns the item */
#define MOBY_CLASS_LAMP_CONTROLLER_5                    0x127D /* runs lamp_controller_update */
#define MOBY_CLASS_LAMP_CONTROLLER_6                    0x128B /* runs lamp_controller_update */
#define MOBY_CLASS_TRANSITION_SHIP                      0x128C /* by use: the ship of the flight between levels; blue flames */
#define MOBY_CLASS_TRANSITION_SHIP_2                    0x128D /* by use: the same with orange flames */
#define MOBY_CLASS_LAMP_CONTROLLER_7                    0x1290 /* runs lamp_controller_update */
#define MOBY_CLASS_PART_GROW_FADE_GLOW                  0x12B2 /* runs part_update_grow_fade_glow */
#define MOBY_CLASS_FRAGMENT_SHOCKWAVE                   0x12BE /* runs fragment_shockwave_update */
#define MOBY_CLASS_YEEDIL_PARTICLE_EMITTER              0x12C2 /* runs UpdateYeedilParticleEmitter */
#define MOBY_CLASS_BREAKABLE_MACHINE                    0x12C4 /* runs breakable_machine_update */
#define MOBY_CLASS_POP_TARGET                           0x12D3 /* runs pop_target_update */
#define MOBY_CLASS_HOMING_PROJECTILE_4                  0x12D8 /* runs homing_projectile_update_l05 */
#define MOBY_CLASS_BURST_PART                           0x12E0 /* by use: hit_burst_update breaks it into pieces */
#define MOBY_CLASS_BURST_PART_2                         0x12E1 /* by use: hit_burst_update breaks it into pieces */
#define MOBY_CLASS_BURST_PART_3                         0x12E2 /* by use: hit_burst_update breaks it into pieces */
#define MOBY_CLASS_HIT_SPARK                            0x12EA /* runs hit_spark_update */
#define MOBY_CLASS_YEEDIL_PROJECTILE                    0x12EE /* runs yeedil_projectile_update */
#define MOBY_CLASS_TARGETED_PROJECTILE_BURSTS           0x12EF /* runs UpdateTargetedProjectileBursts */
#define MOBY_CLASS_PROJECTILE_5                         0x12F2 /* runs projectile_update_l20 */
#define MOBY_CLASS_HOMING_SHOT_5                        0x12F7 /* runs homing_shot_update_l20 */
#define MOBY_CLASS_LINKED_MOBY_GROUP                    0x1305 /* runs linked_moby_group_update */
#define MOBY_CLASS_INTERACT_PROMPT                      0x1309 /* runs interact_prompt_update */
#define MOBY_CLASS_CLOUD_OBJECT                         0x1315 /* runs cloud_object_update */
#define MOBY_CLASS_ELECTRIC_ORB                         0x1316 /* runs electric_orb_update */
#define MOBY_CLASS_CLOUD_OBJECT_2                       0x1327 /* runs cloud_object_update */
#define MOBY_CLASS_CLOUD_OBJECT_3                       0x1328 /* runs cloud_object_update */
#define MOBY_CLASS_GOAL_CONTROLLER                      0x1335 /* runs goal_controller_update */
#define MOBY_CLASS_LIGHTNING_STRIP_REFRESH_CALL_CTOR    0x133E /* runs lightning_strip_refresh_call_ctor */
#define MOBY_CLASS_LAMP_CONTROLLER_8                    0x1340 /* runs lamp_controller_update */
#define MOBY_CLASS_TRANSITION_SHIP_3                    0x1342 /* by use: the same with orange flames */
#define MOBY_CLASS_LAMP_CONTROLLER_9                    0x134B /* runs lamp_controller_update */
#define MOBY_CLASS_PARENTED_EXPLOSION                   0x139C /* runs parented_explosion_update */
#define MOBY_CLASS_EXPLOSION_3                          0x139D /* runs explosion_update */
#define MOBY_CLASS_SPARK_EFFECT                         0x139E /* runs spark_effect_update_l00 */
#define MOBY_CLASS_EXPLOSION_RELEASE_HANDLE             0x139F /* runs explosion_release_handle */
#define MOBY_CLASS_FOLLOW_TARGET                        0x13A0 /* runs follow_target_update */
#define MOBY_CLASS_EFFECT_WITH_CHILD                    0x13BA /* runs effect_with_child_update */

#endif /* MOBY_CLASSES_H */
