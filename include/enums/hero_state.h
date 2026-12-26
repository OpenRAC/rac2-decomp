#ifndef ENUMS_HERO_STATE_H
#define ENUMS_HERO_STATE_H

/*
 * What the hero does: g_hero.state.current. The names are rac1-decomp's (include/enums/hero_state.h, GPL-3.0). RAC2
 * dropped some of RAC1's states and moved the ones after them down: RAC1's 0x18 is 0x17 here, its 0x40 is 0x3C and its
 * 0x5F is 0x5C. hero_set_move_state starts each of them, and there most were compared with RAC1: the mode, the
 * animation and what it sets. From 0x80 on the states are new and the names are ours. Clank, the giant one and the
 * robot disguise have states of their own, as in RAC1; those of the disguise (0x4F to 0x55) are not listed, since
 * nothing here starts them.
 */
enum HeroStateId {
    HERO_STATE_IDLE = 0x00,
    HERO_STATE_LOOK = 0x01, /* L1/L2 held */
    HERO_STATE_RUN = 0x02,
    HERO_STATE_STOP = 0x03, /* brakes after a run */
    HERO_STATE_CROUCH = 0x04, /* R1/R2 held */
    HERO_STATE_FALL = 0x06,
    HERO_STATE_JUMP = 0x07,
    HERO_STATE_PACK_GLIDE = 0x08, /* Cross held in the air: a slow fall */
    HERO_STATE_RUN_JUMP = 0x09, /* Cross at full run */
    HERO_STATE_PACK_JUMP = 0x0A, /* with a pack, while running */
    HERO_STATE_HIGH_JUMP = 0x0B, /* crouch, a push of the stick and Cross */
    HERO_STATE_JUMP_12 = 0x0C,
    HERO_STATE_THRUSTER_JUMP = 0x0D, /* with a pack, from a crouch */
    HERO_STATE_DOUBLE_JUMP = 0x0E, /* Cross again in the air */
    HERO_STATE_HELI_JUMP = 0x0F, /* with a pack, from a crouch, standing still */
    HERO_STATE_PACK_LONG_JUMP = 0x10, /* with a pack, from a crouch, while running: flat and fast */
    HERO_STATE_WALL_JUMP = 0x11, /* Cross while wall_jump_window is open, from a jump, a glide or another wall jump */
    HERO_STATE_WATER_JUMP = 0x12, /* Cross at the surface of the water */
    HERO_STATE_WRENCH_COMBO = 0x13, /* Square, up to three swings */
    HERO_STATE_WRENCH_SLAM = 0x14, /* Square in the air */
    HERO_STATE_WRENCH_THROW = 0x15, /* R1/R2 and Square: throws the wrench */
    HERO_STATE_HURT = 0x16,
    HERO_STATE_LEDGE_HANG_ENTRY = 0x17,
    HERO_STATE_LEDGE_HANG = 0x18,
    HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW = 0x19,
    HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW = 0x1A,
    HERO_STATE_LEDGE_JUMP = 0x1B, /* climbs up from a ledge */
    HERO_STATE_VISIBOMB = 0x1C, /* stands still while the missile flies */
    HERO_STATE_LOOK_WITH_WEAPON = 0x1D, /* first person with a weapon, which turns LOOK into this */
    HERO_STATE_STAND_STILL_30 = 0x1E,
    HERO_STATE_WALLOPER_ATTACK = 0x1F,
    HERO_STATE_ATTACK_BOUNCE = 0x20, /* the wrench hit something hard */
    HERO_STATE_THRUSTER_SLAM = 0x21, /* R1/R2 in a jump, stick centred, with the Thruster-Pack: slams down */
    HERO_STATE_GLOVE_THROW = 0x22, /* a glove throws; a jump ends it early */
    HERO_STATE_GRAPPLE_SHOOT = 0x23, /* Swingshot: throws the hook at a target that pulls */
    HERO_STATE_GRAPPLE_PULL = 0x24, /* Swingshot: flies to the target */
    HERO_STATE_GRAPPLE_HANG = 0x25, /* Swingshot: hangs at the end of the line */
    HERO_STATE_ITEM_RELEASE_WAIT_38 = 0x26,
    HERO_STATE_GRIND = 0x27,
    HERO_STATE_GRIND_JUMP = 0x28,
    HERO_STATE_GRIND_RAIL_TRANSFER = 0x29,
    HERO_STATE_GRIND_ATTACK = 0x2A,
    HERO_STATE_GRAPPLE_SWING = 0x2B, /* Swingshot: the whole swing */
    HERO_STATE_GRAPPLE_SWING_FALL = 0x2C, /* falls after letting go of a swing */
    HERO_STATE_ITEM_BUTTON_HOLD_ANIMATION_WAIT = 0x2D,
    HERO_STATE_ICE_RUN = 0x2E,
    HERO_STATE_WAIT_FOR_ITEM_RELEASE_THEN_IDLE = 0x2F,
    HERO_STATE_SLIDE = 0x30, /* carried along by GROUND_SLIDE */
    HERO_STATE_RIDE = 0x31, /* in a turret or a ship */
    HERO_STATE_SWIM = 0x32,
    HERO_STATE_SWIM_IDLE = 0x33,
    HERO_STATE_HYDRO_PACK_DASH = 0x34,
    HERO_STATE_WATER_SURFACE_MOVE = 0x35,
    HERO_STATE_WATER_SURFACE_ENTRY = 0x36, /* also rests there */
    HERO_STATE_CRANK = 0x37,
    HERO_STATE_BURN_JUMP = 0x38, /* thrown up, hurt, by GROUND_BURNING */
    HERO_STATE_DYING = 0x39,
    HERO_STATE_FIDGET = 0x3C, /* an idle animation */
    HERO_STATE_FIDGET_END = 0x3D, /* the end of a FIDGET that is cut short, 8 frames */
    HERO_STATE_GRIND_HURT = 0x3E, /* hurt on a rail */
    HERO_STATE_CLANK_IDLE = 0x3F, /* the player is Clank */
    HERO_STATE_CLANK_RUN = 0x40,
    HERO_STATE_CLANK_FALL = 0x41,
    HERO_STATE_CLANK_HURT = 0x42,
    HERO_STATE_CLANK_DYING = 0x43,
    HERO_STATE_CLANK_JUMP = 0x45,
    HERO_STATE_CLANK_LEDGE_HANG_ENTRY = 0x46,
    HERO_STATE_CLANK_LEDGE_HANG = 0x47,
    HERO_STATE_CLANK_LEDGE_JUMP = 0x48,
    HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90 = 0x49,
    HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_MINUS_90 = 0x4A,
    HERO_STATE_CLANK_GLIDE = 0x4B, /* Cross held in the air: glides down slowly */
    HERO_STATE_CLANK_ATTACK = 0x4D,
    HERO_STATE_CLANK_SLIP = 0x4E,
    HERO_STATE_GIANT_CLANK_IDLE = 0x56, /* the player is Giant Clank */
    HERO_STATE_GIANT_CLANK_RUN = 0x57,
    HERO_STATE_GIANT_CLANK_FALL = 0x58,
    HERO_STATE_GIANT_CLANK_HURT = 0x59,
    HERO_STATE_GIANT_CLANK_JUMP = 0x5B,
    HERO_STATE_GIANT_CLANK_CIRCLE_ATTACK = 0x5C, /* Circle held */
    HERO_STATE_GIANT_CLANK_PUNCH = 0x5D, /* Square; three in a row */
    HERO_STATE_GIANT_CLANK_TRIANGLE_ATTACK = 0x5E,
    HERO_STATE_GIANT_CLANK_DYING = 0x5F,
    HERO_STATE_CUTSCENE = 0x61,
    HERO_STATE_APPROACH_TARGET_POSE = 0x62, /* walks by itself to g_hero.target_pose */
    HERO_STATE_BRAKE_AT_TARGET_POSITION = 0x63, /* stops there */
    HERO_STATE_AT_TARGET_POSE = 0x64, /* stands there */
    HERO_STATE_QUICKSAND_STUCK = 0x65, /* stuck in GROUND_QUICKSAND */
    HERO_STATE_QUICKSAND_JUMP = 0x66, /* jumps out of it */
    HERO_STATE_DROWN = 0x67,
    HERO_STATE_MAGNET_ATTACK = 0x6D,
    HERO_STATE_MAGNET_JUMP = 0x6E,
    HERO_STATE_STAND_STILL = 0x6F, /* while a camera shows something */
    HERO_STATE_WADE = 0x70, /* runs through shallow water */
    HERO_STATE_ZIPLINE = 0x71, /* hangs from a rail by the hands and slides along */
    HERO_STATE_WATER_SURFACE_HURT = 0x72,
    HERO_STATE_SWIM_HURT = 0x73,
    HERO_STATE_FATAL_FALL = 0x74, /* below the bottom of the level */
    HERO_STATE_BEAM_HELD = 0x75,
    HERO_STATE_SLIP = 0x76, /* slides down GROUND_SLIPPERY */
    HERO_STATE_WALL_BONK = 0x77, /* jumped into a wall */
    HERO_STATE_DEADLY_GROUND_SINK = 0x78,
    HERO_STATE_BURN_DEATH = 0x79, /* burnt to death by GROUND_BURNING */
    HERO_STATE_CLANK_BURN_DEATH = 0x7A,
    HERO_STATE_CHARGE_BOOTS = 0x7B, /* item 0x36 carries the hero along */
    HERO_STATE_FREEZE_IN_WATER = 0x7C, /* dies floating in GROUND_ICE_WATER: ice water that freezes the hero (assumed) */
    HERO_STATE_ELECTRIC_DEATH = 0x7D,
    HERO_STATE_DYING_UNDERWATER = 0x7F,
    HERO_STATE_BOUNCE_JUMP = 0x81, /* thrown up by a moby of class 2489 or 3845 */
    HERO_STATE_LEVITATOR = 0x82, /* flies up while levitator_power lasts */
    HERO_STATE_AIMED_ATTACK = 0x83, /* an attack at a target up to 64 away */
    HERO_STATE_BIKE_85 = 0x85, /* on the hoverbike: the hero goes where ship_moby is */
    HERO_STATE_BIKE_RACE = 0x86, /* a race on the hoverbike begins */
    HERO_STATE_JUMP_137 = 0x89,
    HERO_STATE_PULL_SHOOT = 0x8A, /* Swingshot: throws the hook at pull_target */
    HERO_STATE_PULL = 0x8B, /* Swingshot: pulls at it */
    HERO_STATE_SURFACE_HURT = 0x8C, /* hurt by the surface or a moby that was touched */
    HERO_STATE_RECEIVER_BOT_IDLE = 0x8D, /* the player is a receiver bot (Hypnomatic) */
    HERO_STATE_RECEIVER_BOT_RUN = 0x8E,
    HERO_STATE_RECEIVER_BOT_FALL = 0x8F,
    HERO_STATE_RECEIVER_BOT_HURT = 0x90,
    HERO_STATE_RECEIVER_BOT_DYING = 0x91, /* it explodes */
    HERO_STATE_JUMP_146 = 0x92,
    HERO_STATE_ATTACK_147 = 0x93,
    HERO_STATE_RECEIVER_BOT_SLIP = 0x94 /* slides down GROUND_SLIPPERY */
};

/* The kind of move a state is: g_hero.state.control_mode. RAC1's numbers, up to 0x1A. */
enum HeroControlMode {
    HERO_MODE_IDLE = 0x0,
    HERO_MODE_RUN = 0x1,
    HERO_MODE_FALL = 0x2,
    HERO_MODE_LEDGE = 0x3,
    HERO_MODE_JUMP = 0x4,
    HERO_MODE_GLIDE = 0x5, /* PACK_GLIDE and CLANK_GLIDE */
    HERO_MODE_ATTACK = 0x6,
    HERO_MODE_HURT = 0x7,
    HERO_MODE_ITEM_RELEASE_WAIT = 0x8,
    HERO_MODE_NO_CONTROL = 0x9, /* something else moves the hero, or they stand still */
    HERO_MODE_PUSHBACK = 0xA, /* thrown back by the own hit or a wall */
    HERO_MODE_THRUSTER_SLAM = 0xB,
    HERO_MODE_CROUCH = 0xC,
    HERO_MODE_GRAPPLE = 0xD,
    HERO_MODE_GRAPPLE_SWING = 0xE,
    HERO_MODE_GRIND = 0xF,
    HERO_MODE_SLIDE = 0x10,
    HERO_MODE_SWIM = 0x11,
    HERO_MODE_WATER_SURFACE = 0x12,
    HERO_MODE_DYING = 0x14,
    HERO_MODE_CUTSCENE = 0x18,
    HERO_MODE_QUICKSAND = 0x19, /* also DEADLY_GROUND_SINK */
    HERO_MODE_ZIPLINE = 0x1A,
    HERO_MODE_CHARGE_BOOTS = 0x1C,
    HERO_MODE_LEVITATOR = 0x1E,
    HERO_MODE_VEHICLE = 0x20,
    HERO_MODE_PULL = 0x21
};

/* g_hero.gravity_mode */
enum HeroGravityMode {
    HERO_GRAVITY_WORLD_DOWN = 0x0,
    HERO_GRAVITY_OPPOSITE_GROUND_NORMAL = 0x1, /* on magnetic ground and small planets */
    HERO_GRAVITY_TOWARD_REFERENCE_POINT = 0x2
};

/* g_hero.camera_id: the camera that the state asks for. RAC1's numbers. */
enum HeroCameraId {
    HERO_CAMERA_FOLLOW = 0,
    HERO_CAMERA_RAIL = 3,
    HERO_CAMERA_LOOK = 4,
    HERO_CAMERA_SWINGSHOT = 7,
    HERO_CAMERA_BIKE = 8,
    HERO_CAMERA_SWIM = 11,
    HERO_CAMERA_LEDGE = 13,
    HERO_CAMERA_JUMP = 80,
    HERO_CAMERA_LOOK_WITH_WEAPON = 81
};

#endif
