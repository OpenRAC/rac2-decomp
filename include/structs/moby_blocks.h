#ifndef STRUCTS_MOBY_BLOCKS_H
#define STRUCTS_MOBY_BLOCKS_H

#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/moby_blocks.h"

/*
 * The blocks that the private data (Moby.pvars) of many classes share. A moby with MOBY_HAS_BLOCKS
 * starts its pvars with pointers to them, so that other code can find them; each class puts them
 * where it likes. Named for what the code that reads them does. Where rac1-decomp has the same block
 * (include/structs, GPL-3.0) its names are used; the offsets are RAC2's own.
 */

/* Lets the light on a moby go to a colour and back, for a hit (gfx_start_color_fade, gfx_update_color_fade). */
typedef struct ColorFade {
    /* 0x00 */ s16 timer; /* frames left of this half, 0: none */
    /* 0x02 */ s16 goes_back;
    /* 0x04 */ u8 normal[3]; /* red, green, blue */
    /* 0x07 */ u8 color[3]; /* the same of the hit; 0: this part stays as it is */
    /* 0x0A */ u8 pad_0A[2];
    /* 0x0C */ s16 in_frames; /* how long it takes */
    /* 0x0E */ s16 out_frames;
} ColorFade;

/* What other code may know about a moby that can be hit, aimed at or looked at. */
typedef struct TargetInfo {
    /* 0x00 */ f32 health; /* alive while above 0 */
    /* 0x04 */ s16 max_health;
    /* 0x06 */ s16 hit_timer; /* while it runs a hit does nothing */
    /* 0x08 */ u8 weight; /* how much hits push it (rac1-decomp's meaning, assumed) */
    /* 0x09 */ u8 is_living; /* 1: it sounds like a body when it is hit, not like a machine (assumed) */
    /* 0x0A */ u8 radius; /* (rac1-decomp's meaning, assumed) */
    /* 0x0B */ u8 stops_homing; /* a shot that is aimed at it flies straight on (assumed) */
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 pushes_camera; /* the camera keeps clear of it (assumed) */
    /* 0x0E */ u8 morph; /* 1: it can be turned into another moby; 2: it has to remove itself now */
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ f32 aim_height; /* how far above Moby.position to aim */
    /* 0x14 */ u8 damage; /* that it does when it hits (assumed) */
    /* 0x15 */ u8 attack_damage[2]; /* what its two attacks take from the hero (assumed) */
    /* 0x17 */ u8 hit_kind; /* which weapon hit it last, a slot of g_item_slot_to_record */
    /* 0x18 */ Moby *attacker; /* who hit it last */
    /* 0x1C */ s16 attack_time; /* frames since then, 0: none */
    /* 0x1E */ s16 flags; /* 1: the hero can hold on to its edge; 0x80: a shot flies at it (assumed) */
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 look_range; /* the hero looks at it from this close (rac1-decomp's meaning, assumed) */
    /* 0x29 */ u8 look_priority; /* the hero looks at the one with the highest first */
    /* 0x2A */ u8 look_height; /* how far above Moby.position, in eighths (rac1-decomp's meaning, assumed) */
    /* 0x2B */ u8 unk_2B;
    /* 0x2C */ u8 look_item; /* the icon of this item shows while the hero looks at it, 0: the usual one */
    /* 0x2D */ u8 unk_2D;
    /* 0x2E */ u8 unk_2E[2];
} TargetInfo;

/* HitReaction.phase */
enum ReactionPhase { REACTION_RISES = 0, REACTION_FALLS = 1, REACTION_ON_GROUND = 2 };

/* HitReaction.flags */
#define REACTION_DEAD 1
#define REACTION_TUMBLES 2 /* a stronger death: it spins until it touches something */

/*
 * How a hit throws a moby away. moby_apply_damage_to_object picks how strong the reaction is,
 * moby_start_hit_reaction starts it, and moby_update_ground_motion does a frame.
 */
typedef struct HitReaction {
    /* 0x00 */ ColorFade fade;
    /* 0x10 */ u8 state; /* of the moby while it reacts */
    /* 0x11 */ u8 small_anim; /* 0xFF: none, as the ones below */
    /* 0x12 */ u8 big_anim;
    /* 0x13 */ u8 unk_13[2];
    /* 0x15 */ u8 air_anim; /* while it falls deep */
    /* 0x16 */ u8 death_anim;
    /* 0x17 */ u8 tumble_anim;
    /* 0x18 */ u8 burns;
    /* 0x19 */ u8 burn_particles;
    /* 0x1A */ u8 phase; /* REACTION_* */
    /* 0x1B */ u8 water_frames; /* since it fell in water, 0: it did not */
    /* 0x1C */ f32 speed; /* at the start, over the ground */
    /* 0x20 */ f32 rise_speed; /* at the start */
    /* 0x24 */ f32 gravity;
    /* 0x28 */ f32 fall_gravity;
    /* 0x2C */ f32 drag;
    /* 0x30 */ f32 radius; /* of the ball that it is for collisions */
    /* 0x34 */ f32 height; /* of the middle of that ball */
    /* 0x38 */ u16 flags; /* REACTION_* */
    /* 0x3A */ u8 unk_3A[2];
    /* 0x3C */ f32 bounce; /* off walls: 0 it stops there, 1 it keeps all its speed */
    /* 0x40 */ f32 min_height; /* below this it is lost */
    /* 0x44 */ s32 last_time; /* frame of the last reaction */
    /* 0x48 */ s32 behavior; /* of the moby while it reacts, -1: it keeps its own */
    /* 0x4C */ f32 gravity_now; /* of this reaction */
    /* 0x50 */ f32 fall_gravity_now;
    /* 0x54 */ f32 top_anim_time; /* frame of its animation at the top, -1: none */
    /* 0x58 */ f32 small_hit; /* the part of max_health that makes it react */
    /* 0x5C */ f32 big_hit; /* and react strongly */
    /* 0x60 */ f32 land_anim_time; /* frame of its animation when it lands, -1: none */
    /* 0x64 */ f32 yaw; /* it turns to this: its back to where it goes */
    /* 0x68 */ f32 turn_velocity;
    /* 0x6C */ s8 small_top_time; /* top_anim_time and land_anim_time of each animation */
    /* 0x6D */ s8 small_land_time;
    /* 0x6E */ s8 big_top_time;
    /* 0x6F */ s8 big_land_time;
    /* 0x70 */ s16 attacker_slot; /* in the moby table, -1: none */
    /* 0x72 */ s8 death_top_time;
    /* 0x73 */ s8 death_land_time;
    /* 0x74 */ u8 unk_74;
    /* 0x75 */ u8 no_repeat; /* 1: a hit while it reacts does not start another one */
    /* 0x76 */ u8 no_motion; /* 1: it only plays the animation unless it dies */
    /* 0x77 */ u8 ignores_small;
    /* 0x78 */ u8 unk_78[4];
    /* 0x7C */ s32 area_path; /* it stays inside this path, -1: none */
    /* 0x80 */ f32 velocity[4]; /* per frame */
    /* 0x90 */ f32 spin[4]; /* per frame, around each axis */
    /* 0xA0 */ u8 unk_A0[8];
    /* 0xA8 */ f32 own_class_damage; /* hits of its own class count this much, 0: as all others */
    /* 0xAC */ f32 special_damage;
} HitReaction;

/* A turn that is laid over one joint; the animation code reads it. */
typedef struct Manipulator {
    /* 0x00 */ u8 joint;
    /* 0x01 */ u8 attached;
    /* 0x02 */ s8 scale_on;
    /* 0x03 */ u8 absolute;
    /* 0x04 */ s32 joint_id;
    /* 0x08 */ struct Manipulator *next;
    /* 0x0C */ f32 blend;
    /* 0x10 */ Vec4 quat;
    /* 0x20 */ Vec4 scale;
    /* 0x30 */ Vec4 offset;
} Manipulator;

/* Turns a joint softly to a goal (joint_turn_update). The goal is for one frame. */
typedef struct JointTurn {
    /* 0x00 */ Manipulator manip;
    /* 0x40 */ f32 rot[4]; /* now */
    /* 0x50 */ f32 velocity[4];
    /* 0x60 */ f32 goal[4]; /* around x, y and z */
    /* 0x70 */ f32 scale;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ Moby *moby;
    /* 0x7C */ s32 unk_7C;
} JointTurn;

/* MoveController.flags */
#define MOVE_NO_FALL_CHECK 1 /* it may go over an edge */
#define MOVE_NO_GRAVITY 4
#define MOVE_NO_TURN 0x10
#define MOVE_TURN_ANIMS 0x40
#define MOVE_SPEED_ANIMS 0x80 /* its walk animation goes as fast as it does */
#define MOVE_NOT_CARRIED 0x100 /* a platform does not take it along */

/* MoveController.result, what moby_step_controller returns */
#define MOVED_AT_EDGE 1
#define MOVED_BLOCKED 2 /* a step that is too high */
#define MOVED_TOO_STEEP 4
#define MOVED_NO_CONTROLLER 8
#define MOVED_AT_AREA_EDGE 0x10
#define MOVED_IN_AIR 0x20
#define MOVED_BY_PLATFORM 0x40
#define MOVED_ARRIVED 0x80
#define MOVED_OUTSIDE_AREA 0x100

/* How a moby walks to a place (moby_step_controller). All speeds are per frame. */
typedef struct MoveController {
    /* 0x00 */ f32 radius; /* of the ball that it is for collisions */
    /* 0x04 */ f32 clearance; /* of that ball above the ground */
    /* 0x08 */ f32 max_step_up;
    /* 0x0C */ f32 max_step_down;
    /* 0x10 */ f32 max_slope;
    /* 0x14 */ f32 turn_accel;
    /* 0x18 */ f32 turn_braking;
    /* 0x1C */ f32 max_turn_speed;
    /* 0x20 */ f32 accel;
    /* 0x24 */ f32 braking;
    /* 0x28 */ f32 max_speed;
    /* 0x2C */ f32 gravity;
    /* 0x30 */ f32 walk_angle; /* it walks when it faces the place within this */
    /* 0x34 */ f32 arrive_distance;
    /* 0x38 */ s32 flags; /* MOVE_* */
    /* 0x3C */ s32 area_path; /* it stays inside this path, -1: none */
    /* 0x40 */ u8 unk_40[8];
    /* 0x48 */ JointTurn *body_turns[2]; /* joints that turn ahead of the rest, 0: none */
    /* 0x50 */ f32 ground_normal[4];
    /* 0x60 */ f32 wall_point[4];
    /* 0x70 */ f32 last_step[4];
    /* 0x80 */ s32 blocked_frames;
    /* 0x84 */ Moby *wall_moby;
    /* 0x88 */ Moby *ground_moby;
    /* 0x8C */ s32 ground_shape; /* of ground_moby (assumed) */
    /* 0x90 */ f32 ground_height;
    /* 0x94 */ s32 result; /* MOVED_* */
    /* 0x98 */ s32 last_result;
    /* 0x9C */ s32 inner_flags; /* 1: it is outside its area; 2: it only turns */
    /* 0xA0 */ f32 velocity[4];
    /* 0xB0 */ f32 speed; /* over the ground */
    /* 0xB4 */ f32 turn_velocity;
    /* 0xB8 */ s32 unk_B8;
    /* 0xBC */ s32 last_frame; /* in which it moved */
    /* 0xC0 */ s16 ground_frames;
    /* 0xC2 */ s16 air_frames;
    /* 0xC4 */ void *path;
    /* 0xC8 */ s16 path_point;
    /* 0xCA */ s16 path_goal;
    /* 0xCC */ f32 target_distance;
    /* 0xD0 */ f32 anim_base_speed; /* at which the walk animation fits, 0: max_speed */
    /* 0xD4 */ f32 max_anim_speed;
    /* 0xD8 */ s32 ground_material; /* -1: none */
    /* 0xDC */ f32 weave_angle; /* it swings to both sides of its way, 0: no */
    /* 0xE0 */ s16 weave_timer;
    /* 0xE2 */ s16 weave_min_frames;
    /* 0xE4 */ s16 weave_max_frames;
    /* 0xE6 */ u8 turn_left_anim;
    /* 0xE7 */ u8 turn_right_anim;
    /* 0xE8 */ u8 walk_anim;
    /* 0xE9 */ u8 run_anim;
    /* 0xEA */ u8 anim_before_turn; /* 0xFF: none */
    /* 0xEB */ u8 unk_EB[5];
} MoveController;

/* How an object goes to a place with moby_move_toward_target. */
typedef struct TargetMove {
    /* 0x00 */ s32 steps; /* the collision test cuts the way into this many (assumed) */
    /* 0x04 */ f32 radius;
    /* 0x08 */ f32 max_step_up;
    /* 0x0C */ f32 max_step_down;
    /* 0x10 */ f32 speed;
    /* 0x14 */ u8 unk_14[4];
    /* 0x18 */ f32 fall_speed;
    /* 0x1C */ f32 accel;
    /* 0x20 */ f32 slow_down; /* the part of the speed that it loses near the target */
    /* 0x24 */ f32 max_speed;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ f32 arrive_distance;
    /* 0x30 */ f32 height; /* of the tested place under the position */
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ s32 flags; /* 1: it does not fall; 4: it goes to `direction` and not where it looks; 8: it can go over edges */
    /* 0x3C */ u8 unk_3C[0x10];
    /* 0x4C */ f32 direction;
} TargetMove;

/* AimTarget.kind */
enum AimTargetKind { AIM_NONE = 0, AIM_HERO = 1, AIM_DECOY = 2, AIM_OTHER = 3, AIM_SHEEP = 4 };

/* What an enemy aims at (weapon_select_aim_target). */
typedef struct AimTarget {
    /* 0x00 */ f32 position[4];
    /* 0x10 */ Moby *moby;
    /* 0x14 */ s32 found;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 kind; /* AIM_* */
} AimTarget;

/* Walks about around a place (moby_wander_around_home_point). */
typedef struct WanderState {
    /* 0x00 */ f32 home[4];
    /* 0x10 */ f32 height; /* of the ground that it may walk on */
    /* 0x14 */ f32 speed;
    /* 0x18 */ f32 turn_speed;
    /* 0x1C */ f32 home_radius; /* outside of it, it turns back */
    /* 0x20 */ f32 hero_radius; /* it turns away from a hero that is this close */
    /* 0x24 */ f32 yaw; /* the way it goes */
    /* 0x28 */ s16 turning;
    /* 0x2A */ s16 turn_timer;
    /* 0x2C */ s16 min_frames;
    /* 0x2E */ s16 max_frames;
} WanderState;

/* A part breaks off when the health falls below its threshold (part_spawn_damage_debris). */
typedef struct BreakableParts {
    /* 0x00 */ u8 thresholds[16]; /* 255 is full health, 0: never */
    /* 0x10 */ f32 last_health;
} BreakableParts;

/* MobyRide.flags */
#define RIDE_LEDGE 1 /* the hero can hang from its edge (rac1-decomp's meaning, assumed) */
#define RIDE_KEEPS_ROT 2 /* last_rot is kept (moby_ride_from_poses) */
#define RIDE_FULL_STEP 4 /* what hangs on it moves with the whole step */
#define RIDE_USES_ANGLES 0x40 /* it is turned by Moby.rot, not by rot_rows (coll_apply_push_to_object) */

/* How a moby moved and turned in this frame, for what stands on it (moby_ride_from_poses). */
typedef struct MobyRide {
    /* 0x00 */ f32 turn[4];
    /* 0x10 */ f32 step[4];
    /* 0x20 */ f32 last_rot[4];
    /* 0x30 */ u8 unk_30[0xC];
    /* 0x3C */ s32 flags; /* RIDE_* */
} MobyRide;

/* A moby that the hero pushes or drags (pushable_moby_update). */
typedef struct MobyPush {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ f32 position[4]; /* without the bob of the water (assumed) */
    /* 0x20 */ s32 flags; /* 2: no gravity */
    /* 0x24 */ u8 unk_24[0xC];
    /* 0x30 */ s32 cuboid; /* it stays inside, -1: none */
    /* 0x34 */ f32 hold_distance; /* from the hero, 0: 4 */
    /* 0x38 */ f32 use_distance; /* the hero can use it from this close */
    /* 0x3C */ u8 unk_3C[4];
    /* 0x40 */ s32 sound;
    /* 0x44 */ u8 unk_44[0xC];
} MobyPush;

/* Swings like a spring around a place, when something pushes it (moby_update_sway). */
typedef struct MobySway {
    /* 0x00 */ f32 anchor[4];
    /* 0x10 */ f32 offset[4];
    /* 0x20 */ f32 rotation[4];
    /* 0x30 */ f32 position[3];
    /* 0x3C */ f32 velocity[3];
    /* 0x48 */ f32 spring[3];
    /* 0x54 */ f32 damping[3];
    /* 0x60 */ f32 limit[3];
    /* 0x6C */ f32 scale[3];
    /* 0x78 */ f32 kick[3];
    /* 0x84 */ f32 phase[3];
    /* 0x90 */ f32 speed[3];
    /* 0x9C */ f32 amplitude[3];
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ s32 timer;
} MobySway;

/* Knockback.phase */
enum KnockbackPhase { KNOCK_RISES = 0, KNOCK_FALLS = 1, KNOCK_ON_GROUND = 2 };

/* Knockback.flags */
#define KNOCK_NO_TURN 4 /* it does not turn to `yaw` */
#define KNOCK_STAYS_ON_LEDGE 0x10 /* it does not fly over an edge */

/* What knockback_step returns, added together. */
#define KNOCK_HIT_GROUND 1
#define KNOCK_TOUCHES 2 /* ground or a wall */
#define KNOCK_ANIM_ENDED 0x40
#define KNOCK_LOST 0x100 /* outside of the level */

/* A moby that is thrown through the air (knockback_step does a frame). The same as in rac1-decomp. */
typedef struct Knockback {
    /* 0x00 */ f32 velocity[4]; /* per frame */
    /* 0x10 */ f32 gravity;
    /* 0x14 */ f32 drag; /* the speed over the ground goes to end_speed, or to 0 on the ground, by this each frame */
    /* 0x18 */ f32 speed; /* at the start, over the ground (rac1-decomp) */
    /* 0x1C */ f32 rise_speed; /* it never rises faster */
    /* 0x20 */ s32 radius; /* of the ball that it is for collisions, in 1024ths */
    /* 0x24 */ s32 flags; /* KNOCK_* */
    /* 0x28 */ f32 height; /* of the middle of that ball */
    /* 0x2C */ s16 timer; /* (rac1-decomp) */
    /* 0x2E */ u8 burns;
    /* 0x2F */ u8 burn_particles;
    /* 0x30 */ f32 bounce; /* off walls: 0 it stops there, 1 it keeps all its speed */
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ u8 unk_3C;
    /* 0x3D */ u8 unk_3D;
    /* 0x3E */ s16 phase; /* KNOCK_* */
    /* 0x40 */ f32 yaw; /* it turns to this: its back to where it goes */
    /* 0x44 */ f32 turn_velocity;
    /* 0x48 */ f32 turn_max;
    /* 0x4C */ f32 end_speed; /* over the ground */
    /* 0x50 */ f32 top_anim_time; /* frame of its animation at the top, -1: none */
    /* 0x54 */ f32 land_anim_time; /* and when it lands */
    /* 0x58 */ u8 unk_58[4];
    /* 0x5C */ f32 splash; /* not 0: it fell in water; counts frames from 1 to 7 */
} Knockback;

/* The start of the pvars of a moby with MOBY_HAS_BLOCKS. 0: it has none of that kind. */
typedef struct MobyBlocks {
    /* 0x00 */ TargetInfo *info;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ MobyRide *ride;
    /* 0x0C */ AimTarget *aim;
    /* 0x10 */ HitReaction *reaction;
    /* 0x14 */ struct FlightMotion *flight;
    /* 0x18 */ MoveController *move;
    /* 0x1C */ BreakableParts *parts;
} MobyBlocks;

/* Compiles only while the blocks keep their sizes. */
typedef char MobyBlocksSizeCheck[(sizeof(ColorFade) == 0x10 && sizeof(TargetInfo) == 0x30 && sizeof(HitReaction) == 0xB0
                                  && sizeof(JointTurn) == 0x80 && sizeof(MoveController) == 0xF0
                                  && sizeof(AimTarget) == 0x20 && sizeof(WanderState) == 0x30 && sizeof(MobyRide) == 0x40
                                  && sizeof(MobyPush) == 0x50 && sizeof(MobySway) == 0xB0 && sizeof(Knockback) == 0x60 && sizeof(MobyBlocks) == 0x20) ? 1 : -1];

/* What Moby.pvars of an enemy starts with, for code that handles any kind of enemy. */
typedef struct EnemyVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
} EnemyVars;

#endif /* STRUCTS_MOBY_BLOCKS_H */
