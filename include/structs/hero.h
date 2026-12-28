#ifndef STRUCTS_HERO_H
#define STRUCTS_HERO_H

#include "common.h"
#include "structs/moby_anim.h"
#include "structs/space_ship_ammo.h"
#include "structs/vector.h"
#include "structs/moby_blocks.h"
#include "structs/moby_trail.h"
#include "enums/ground_type.h"
#include "enums/hero_state.h"

struct Impact;

/*
 * The hero: g_hero, about 0x2540 bytes. Most names are rac1-decomp's (include/structs/hero.h, GPL-3.0), given where
 * the code of both games does the same with the field. RAC2 keeps RAC1's order but puts new fields in between, so
 * every offset is RAC2's own (docs/game/hero.md). A field that no code here reads is left out as pad_XX; one that is
 * read but not understood is unk_XX.
 */

struct Moby;
struct MobyAnimSlot;

enum HeroForm {
    HERO_AS_RATCHET = 0,
    HERO_AS_CLANK = 1,
    HERO_AS_GIANT_CLANK = 2,
    HERO_AS_HOLOGUISE = 3, /* RAC1's robot disguise; the checks for it are still here (assumed) */
    HERO_AS_RECEIVER_BOT = 4 /* the robot that the Hypnomatic steers, in Damosel, Grelbin and Yeedil */
};

enum HeroItemState {
    HERO_ITEM_EMPTY = 0,
    HERO_ITEM_READY = 2,
    HERO_ITEM_RELEASED = 3 /* being put away */
};

typedef struct HeroMotion {
    /* 0x000 */ f32 pos[4]; /* where the hero is, in units */
    /* 0x010 */ f32 rot[4]; /* [2] is the yaw */
    /* 0x020 */ f32 rot_spring_vel[4];
    /* 0x030 */ f32 gravity_point[4];
    /* 0x040 */ u8 pad_0C0[0x10];
    /* 0x050 */ f32 near_ground_point[4]; /* just over the ground under a hero who is near it, else body_center */
    /* 0x060 */ f32 body_center[4]; /* 0.7 above the feet: what others aim at and where pickups fly to */
    /* 0x070 */ f32 velocity[4]; /* what the state asks for, per frame */
    /* 0x080 */ f32 platform_delta[4]; /* how far the ground carries the hero this frame */
    /* 0x090 */ f32 displacement[4]; /* how far they moved this frame, with everything */
    /* 0x0A0 */ f32 resolved_velocity[4]; /* the same without the ground's own move */
    /* 0x0B0 */ f32 resolved_velocity_z[4];
    /* 0x0C0 */ f32 resolved_velocity_xy[4];
    /* 0x0D0 */ f32 platform_carry[4];
    /* 0x0E0 */ f32 momentum[4]; /* kept from the state before */
    /* 0x0F0 */ f32 full_speed; /* length of resolved_velocity */
    /* 0x0F4 */ f32 flat_speed; /* the horizontal part of it */
    /* 0x0F8 */ f32 forward_speed;
    /* 0x0FC */ f32 move_slope;
    /* 0x100 */ f32 vertical_speed;
    /* 0x104 */ f32 platform_speed;
    /* 0x108 */ u8 pad_188[0x8];
    /* 0x110 */ f32 move_dir[4];
    /* 0x120 */ f32 move_yaw; /* where the stick asks to go */
    /* 0x124 */ f32 yaw_rate;
    /* 0x128 */ f32 yaw_error; /* move_yaw less the yaw */
    /* 0x12C */ u8 pad_1AC[0x4];
} HeroMotion;

typedef struct HeroState {
    /* 0x00 */ s32 current; /* enum HeroStateId */
    /* 0x04 */ s32 step; /* counts inside a state, from 0 */
    /* 0x08 */ s32 control_mode; /* enum HeroControlMode: what kind of move the state is */
    /* 0x0C */ s32 prev; /* the state before */
    /* 0x10 */ s32 prev_control_mode;
    /* 0x14 */ s32 prev_timer; /* state_timer when it ended */
    /* 0x18 */ s32 prev2; /* enum HeroStateId: the state before prev */
    /* 0x1C */ s32 prev2_control_mode;
} HeroState;

typedef struct HeroHealth {
    /* 0x00 */ s32 hp; /* 0: dead */
    /* 0x04 */ s32 vehicle_mode_hp; /* that of Clank, while the player is Ratchet (RAC1's meaning) */
    /* 0x08 */ s16 saved_hp; /* that of Ratchet, while the player is Clank (RAC1's meaning) */
    /* 0x0A */ s16 fall_voice_slot; /* the cry of a deadly fall */
} HeroHealth;

typedef struct HeroItemSlot {
    /* 0x00 */ f32 joint_pos[4]; /* the joint of the hero that carries it */
    /* 0x10 */ f32 joint_rot[4];
    /* 0x20 */ struct Moby *moby;
    /* 0x24 */ struct Moby *moby2; /* a second one, for the other hand or foot */
    /* 0x28 */ struct Moby *moby3; /* a third one: only the pack and the slots 1 and 4 */
    /* 0x2C */ struct Moby *glow_moby; /* items[3]: the glow of the pack (RAC1's meaning) */
    /* 0x30 */ u32 button_mask; /* the button that uses it */
    /* 0x34 */ s32 respawn_frame; /* no new item in the hand before this frame */
    /* 0x38 */ u8 out_of_ammo; /* 255: the weapon in the hand has no shots left */
    /* 0x39 */ u8 timer; /* a slot change waits until it is 0 (assumed) */
    /* 0x3A */ u8 thrown; /* the wrench is in the air */
    /* 0x3B */ u8 released_frames;
    /* 0x3C */ u8 switch_lock; /* not 0: no other item */
    /* 0x3D */ u8 timer_reload;
    /* 0x3E */ u8 pad_3E[2];
    /* 0x40 */ s32 ready_frames; /* frames in HERO_ITEM_READY */
    /* 0x44 */ s32 state; /* enum HeroItemState */
    /* 0x48 */ s32 item_id;
    /* 0x4C */ f32 glow_phase;
} HeroItemSlot;

/* What the records of g_hero_joint_eases are for, as far as known (rac1-decomp's names; the order is the same). */
enum HeroJoint {
    HERO_JOINT_BASE = 0,
    HERO_JOINT_NECK = 1,
    HERO_JOINT_HEAD_BASE = 2,
    HERO_JOINT_HEAD = 3,
    HERO_JOINT_FOOT_1 = 4,
    HERO_JOINT_FOOT_2 = 5,
    HERO_JOINT_LEG_1 = 6,
    HERO_JOINT_LEG_2 = 7,
    HERO_JOINT_ARM_1 = 8,
    HERO_JOINT_ARM_2 = 9,
    HERO_JOINT_BODY = 12,
    HERO_JOINT_TAIL_1 = 13, /* the tail is (assumed): four joints that trail behind a turn */
    HERO_JOINT_TAIL_2 = 14,
    HERO_JOINT_TAIL_3 = 15,
    HERO_JOINT_TAIL_4 = 16,
    HERO_JOINT_BIG_HEAD = 17,
    HERO_JOINT_PACK = 18, /* the pack, or Clank, on Ratchet's back */
    CLANK_JOINT_NECK = 24,
    CLANK_JOINT_HEAD = 25,
    CLANK_JOINT_BASE = 26,
    CLANK_JOINT_BIG_HEAD = 28
};

/* A joint that is eased toward a turn and a place of its own. */
typedef struct HeroEase {
    /* 0x00 */ u8 joint;
    /* 0x01 */ u8 attached;
    /* 0x02 */ u8 pad_02[14];
    /* 0x10 */ Vec4 quat;
    /* 0x20 */ Vec4 scale3;
    /* 0x30 */ Vec4 translation;
    /* 0x40 */ Vec4 rot; /* eased toward rot_target */
    /* 0x50 */ Vec4 rot_vel;
    /* 0x60 */ Vec4 rot_target; /* cleared every frame */
    /* 0x70 */ Vec4 pos;
    /* 0x80 */ Vec4 pos_vel;
    /* 0x90 */ Vec4 pos_target;
    /* 0xA0 */ s16 attach_joint; /* -1: unused */
    /* 0xA2 */ s16 kind;
    /* 0xA4 */ f32 accel;
    /* 0xA8 */ f32 max_speed;
    /* 0xAC */ f32 scale;
} HeroEase;

typedef struct Hero {
    /* 0x0000 */ f32 rot_matrix[16]; /* made from motion.rot */
    /* 0x0040 */ f32 inv_rot_matrix[16];
    /* 0x0080 */ HeroMotion motion;
    /* 0x01B0 */ f32 target_speed; /* ground_speed goes to it; made from the stick */
    /* 0x01B4 */ f32 ground_speed; /* the speed forwards on foot */
    /* 0x01B8 */ s32 state_timer; /* frames in state.current */
    /* 0x01BC */ s32 control_mode_timer; /* frames in state.control_mode */
    /* 0x01C0 */ s32 step_frames; /* frames in state.step */
    /* 0x01C4 */ s32 anim_seq_frames; /* frames since another animation began */
    /* 0x01C8 */ s32 stick_held_frames;
    /* 0x01CC */ s32 stick_idle_frames;
    /* 0x01D0 */ s16 ledge_probe_cooldown; /* no ledge is looked for until it is 0 */
    /* 0x01D2 */ s16 item_select_unlock_timer; /* the item wheel opens even if it is blocked */
    /* 0x01D4 */ s32 wall_jump_window; /* a wall jump is possible while it runs */
    /* 0x01D8 */ s32 item_anim_frames; /* frames that item_anim_active was set */
    /* 0x01DC */ s16 invulnerable_frames; /* no hit counts until it is 0 */
    /* 0x01DE */ s16 grab_lockout; /* no swingshot target and no grab until it is 0 */
    /* 0x01E0 */ s16 move_lock_timer; /* the stick does not start a move until it is 0 */
    /* 0x01E2 */ s16 attack_record_frames; /* frames since the last swing: after 170 attack_record starts again */
    /* 0x01E4 */ s16 long_jump_lockout; /* no PACK_LONG_JUMP until it is 0 */
    /* 0x01E6 */ s16 triangles_off_timer; /* no collision with the level's triangles while it runs (assumed) */
    /* 0x01E8 */ s32 not_locked_on_frames; /* frames since locked_on was last set */
    /* 0x01EC */ s16 item_release_timer; /* stands still at least this long after an item */
    /* 0x01EE */ s16 jump_buffer_lockout; /* an earlier press of Cross does not jump until it is 0 */
    /* 0x01F0 */ s16 collision_off_frames; /* no collision until it is 0 */
    /* 0x01F2 */ s16 levitator_timer; /* on a levitator pad: a jump becomes LEVITATOR */
    /* 0x01F4 */ s16 rail_grab_lockout; /* no new rail until it is 0 */
    /* 0x01F6 */ s16 rail_catch_grace; /* while it runs, a rail is caught from farther away */
    /* 0x01F8 */ s16 jump_lockout_timer;
    /* 0x01FA */ s16 item_hold_up_timer; /* while it runs, another state does not stop the vibration */
    /* 0x01FC */ s16 condition_anim_timer; /* runs while condition_anim shows */
    /* 0x01FE */ s16 dive_lockout; /* no dive until it is 0 */
    /* 0x0200 */ s16 slide_timer; /* runs while a path in the level carries the hero */
    /* 0x0202 */ s16 still_frames; /* frames that a falling hero has not moved */
    /* 0x0204 */ s16 rail_grab_cooldown; /* no rail to hang from until it is 0 */
    /* 0x0206 */ s16 grapple_lockout_timer; /* no Swingshot until it is 0 */
    /* 0x0208 */ s16 fidget_cooldown; /* no idle animation until it is 0 */
    /* 0x020A */ s16 wall_push_timer; /* frames the wall still pushes the hero away */
    /* 0x020C */ s16 unk_20C; /* only zeroed, while L1 is up */
    /* 0x020E */ s16 hurt_glow_timer;
    /* 0x0210 */ s16 ledge_ahead_timer;
    /* 0x0212 */ s16 jump_lock_timer; /* every jump is refused until it is 0 */
    /* 0x0214 */ s16 carried_timer; /* a moving platform carries the hero */
    /* 0x0216 */ s16 path_push_timer; /* runs after the hero was pushed back inside a path */
    /* 0x0218 */ s16 ground_tilt_timer; /* the hero tilts with the ground while it runs */
    /* 0x021A */ s16 ledge_camera_timer; /* HERO_CAMERA_LEDGE stays while it runs (assumed) */
    /* 0x021C */ s16 glow_quads_timer; /* the hero's glow is drawn while it runs */
    /* 0x021E */ s16 death_hold_timer; /* the pose of death is held while it runs, so that a boss can finish a line */
    /* 0x0220 */ s16 locked_on_frames; /* 0 when not locked on */
    /* 0x0222 */ s16 gadget_hold_timer; /* a lock or a gadget holds the hero; nothing reads it */
    /* 0x0224 */ s16 charge_hit_timer; /* hits the enemies nearby while it runs */
    /* 0x0226 */ s16 grapple_pull_timer; /* the Swingshot pulls the hero; nothing reads it */
    /* 0x0228 */ s16 white_fade_frames; /* a white picture is given up after 120 frames */
    /* 0x022A */ s16 black_fade_frames; /* a black picture is given up after 120 frames */
    /* 0x022C */ u8 pad_022C[0x4];
    /* 0x0230 */ f32 wall_contact_normal[4]; /* of the wall that stopped the hero */
    /* 0x0240 */ f32 wall_contact_point[4];
    /* 0x0250 */ f32 capsule_top; /* height above pos of the middle of the collision capsule's upper ball */
    /* 0x0254 */ f32 capsule_bottom; /* and of its lower ball */
    /* 0x0258 */ f32 capsule_top_target;
    /* 0x025C */ f32 capsule_bottom_target;
    /* 0x0260 */ f32 capsule_radius_target;
    /* 0x0264 */ f32 capsule_radius;
    /* 0x0268 */ f32 capsule_radius_velocity;
    /* 0x026C */ struct Moby *coll_hit_moby; /* what the hero was last pushed out of */
    /* 0x0270 */ struct Moby *moby_ahead; /* what a probe ahead of the hero hit */
    /* 0x0274 */ f32 wall_push_speed; /* while wall_push_timer runs */
    /* 0x0278 */ f32 wall_probe_distance; /* to the wall ahead, 4 when there is none */
    /* 0x027C */ u8 pad_027C[0x4];
    /* 0x0280 */ f32 wall_normal_pitch; /* slope of that wall */
    /* 0x0284 */ u8 wall_is_crate;
    /* 0x0285 */ u8 wall_is_moby;
    /* 0x0286 */ u8 pad_0286[0x1];
    /* 0x0287 */ u8 wall_hit; /* a wall stops the hero */
    /* 0x0288 */ f32 edge_drop_depth; /* how deep it goes down behind the edge */
    /* 0x028C */ f32 edge_probe_offset; /* distance to the edge */
    /* 0x0290 */ s32 edge_ahead; /* an edge is just ahead */
    /* 0x0294 */ struct Moby *wall_moby; /* what a probe ahead hit in the air */
    /* 0x0298 */ u8 pad_0298[0x8];
    /* 0x02A0 */ f32 ground_normal[4];
    /* 0x02B0 */ f32 water_surface_normal[4];
    /* 0x02C0 */ f32 gravity_dir[4];
    /* 0x02D0 */ f32 ground_point[4]; /* where a probe down from the hero hit the ground */
    /* 0x02E0 */ f32 last_ground_point[4];
    /* 0x02F0 */ f32 gravity_override[4];
    /* 0x0300 */ f32 foot_height[2];
    /* 0x0308 */ f32 foot_pitch[2];
    /* 0x0310 */ f32 foot_roll[2];
    /* 0x0318 */ f32 ground_z;
    /* 0x031C */ f32 ground_distance; /* from the hero down to ground_point */
    /* 0x0320 */ f32 ground_slope;
    /* 0x0324 */ f32 ground_pitch;
    /* 0x0328 */ f32 ground_roll;
    /* 0x032C */ f32 downhill_yaw; /* the way down the slope */
    /* 0x0330 */ f32 water_surface_z;
    /* 0x0334 */ f32 sink_surface_z; /* surface of quicksand or deadly ground */
    /* 0x0338 */ s32 in_water_frames; /* frames since they came below the surface */
    /* 0x033C */ struct Moby *ground_moby; /* what the hero stands on, 0: the level */
    /* 0x0340 */ s32 grounded_frames; /* frames on the ground */
    /* 0x0344 */ f32 ground_spring_velocity;
    /* 0x0348 */ s16 magnet_mode; /* 1: the boots hold the hero on magnetic ground */
    /* 0x034A */ s16 on_no_walk_moby; /* stands on a crate or something like it */
    /* 0x034C */ s16 frames_off_ground; /* 0 on any ground, steep or not */
    /* 0x034E */ s16 air_frames; /* 0 only on ground that is not too steep */
    /* 0x0350 */ f32 attach_anchor_pos[4]; /* where the hero stands, in the moving object's own space */
    /* 0x0360 */ f32 attach_anchor_rot[4];
    /* 0x0370 */ f32 attach_anchor_alt_pos[4]; /* second point, for a ledge */
    /* 0x0380 */ u8 pad_0380[0x10];
    /* 0x0390 */ f32 attached_moby_move[4]; /* move of that object in this frame */
    /* 0x03A0 */ struct Moby *platform_moby; /* what carries the hero */
    /* 0x03A4 */ s32 attach_flags; /* 1: the position is kept, 2: the rotation is kept */
    /* 0x03A8 */ u8 pad_03A8[0x48];
    /* 0x03F0 */ f32 run_start_dir[4]; /* rot_matrix's first row when RUN began */
    /* 0x0400 */ f32 run_blend; /* how far the first steps are blended in (assumed) */
    /* 0x0404 */ f32 ice_ground_pitch;
    /* 0x0408 */ f32 run_yaw; /* the yaw the run goes along */
    /* 0x040C */ u8 run_turning; /* starts to run from standing: goes along move_yaw until they face it */
    /* 0x040D */ u8 pad_040D[0x1];
    /* 0x040E */ u8 run_start_blending; /* the first steps still blend in */
    /* 0x040F */ u8 run_quick_turn; /* turns faster after a fresh push of the stick */
    /* 0x0410 */ s32 run_dir_held; /* run_start_dir follows the stick at once (assumed) */
    /* 0x0414 */ u8 pad_0414[0x1C];
    /* 0x0430 */ s32 velocity_keys_start_frame; /* state_timer at which velocity_keys begin */
    /* 0x0434 */ s32 velocity_keys_end_frame;
    /* 0x0438 */ f32 keyed_move_target_frame; /* frame of the animation to reach when they begin */
    /* 0x043C */ f32 keyed_apex_anim_frame;
    /* 0x0440 */ s32 keyed_anim_target_frame;
    /* 0x0444 */ void *velocity_keys;
    /* 0x0448 */ s32 velocity_key; /* the current one, -1 before the first */
    /* 0x044C */ u8 pad_044C[0x8];
    /* 0x0454 */ f32 long_jump_speed; /* of PACK_LONG_JUMP */
    /* 0x0458 */ f32 fall_gravity; /* gravity after the top of a jump; 0: jump_gravity */
    /* 0x045C */ u8 pad_045C[0x4];
    /* 0x0460 */ f32 fall_look_point[4];
    /* 0x0470 */ f32 high_jump_dir_vec[4];
    /* 0x0480 */ f32 takeoff_forward[4]; /* rot_matrix's first row at the start of a high jump */
    /* 0x0490 */ f32 smoothed_ground_z; /* follows the height of the ground during a jump */
    /* 0x0494 */ f32 air_turn_rate; /* angle per frame */
    /* 0x0498 */ f32 wall_jump_speed; /* away from the wall */
    /* 0x049C */ u8 frames_since_landing; /* since the landing of any jump */
    /* 0x049D */ u8 velocity_keys_active;
    /* 0x049E */ u8 past_jump_apex; /* on the way down */
    /* 0x049F */ u8 jump_blocks_items; /* no item in this jump (assumed) */
    /* 0x04A0 */ f32 max_fall_speed;
    /* 0x04A4 */ f32 air_stick_speed; /* top speed the stick gives in the air */
    /* 0x04A8 */ f32 jump_height; /* how high the jump goes; holding Cross raises it */
    /* 0x04AC */ s16 takeoff_frame; /* state_timer at which a jump leaves the ground */
    /* 0x04AE */ s16 past_apex_frames; /* frames since past_jump_apex (assumed) */
    /* 0x04B0 */ f32 jump_push; /* speed upwards that is added next */
    /* 0x04B4 */ f32 jump_push_total; /* the sum of it in this jump */
    /* 0x04B8 */ f32 jump_capsule_bottom; /* capsule_bottom_target on the way up */
    /* 0x04BC */ f32 ledge_jump_speed;
    /* 0x04C0 */ f32 high_jump_drift_yaw; /* where the stick pointed at the start */
    /* 0x04C4 */ f32 takeoff_yaw; /* where the hero faced 10 frames before the start */
    /* 0x04C8 */ f32 apex_anim_frame; /* frame of the animation for the top */
    /* 0x04CC */ f32 target_anim_frame; /* frame of the animation for the landing */
    /* 0x04D0 */ f32 jump_land_anim_frame; /* a fall too short for the animation skips to it */
    /* 0x04D4 */ s32 high_jump_dir; /* which way the stick pointed, seen from the hero */
    /* 0x04D8 */ f32 air_target_speed; /* flat_speed at the start of a high jump */
    /* 0x04DC */ f32 high_jump_drift_speed;
    /* 0x04E0 */ f32 wall_plane[4]; /* the wall at hand; [3] is its yaw */
    /* 0x04F0 */ f32 wall_jump_plane[4]; /* the wall they last jumped off */
    /* 0x0500 */ f32 air_speed_step_up; /* how fast the hero gets faster in the air */
    /* 0x0504 */ f32 jump_decel; /* and slower */
    /* 0x0508 */ f32 jump_height_start; /* jump_height when Cross is only tapped */
    /* 0x050C */ f32 jump_height_max; /* and when it is held */
    /* 0x0510 */ f32 fall_start_distance; /* a jump past its top turns into a fall when so far above the ground */
    /* 0x0514 */ f32 jump_anim_retime_scale;
    /* 0x0518 */ s16 jump_rise_frames; /* so many frames of holding Cross give the full height */
    /* 0x051A */ s16 jump_max_frames; /* a longer jump is ended */
    /* 0x051C */ s16 foot_smoke_timer;
    /* 0x051E */ s16 foot_spark_timer;
    /* 0x0520 */ f32 jump_gravity;
    /* 0x0524 */ s16 jump_blocked_ahead; /* a wall ahead */
    /* 0x0526 */ s16 glide_min_frames; /* a jump turns into a glide only after so many frames */
    /* 0x0528 */ s16 jump_from_ice;
    /* 0x052A */ s16 fall_delay_frames; /* a jump does not turn into a fall before this frame */
    /* 0x052C */ u8 jump_allows_items; /* items work during this jump */
    /* 0x052D */ u8 high_jump_strafes; /* a high jump while locked on: around the target */
    /* 0x052E */ u8 can_chain_high_jump;
    /* 0x052F */ u8 can_double_jump;
    /* 0x0530 */ u8 pad_0530[0x20];
    /* 0x0550 */ f32 ledge_pull_pos[4]; /* where the hero is drawn to before they hang */
    /* 0x0560 */ f32 ledge_hang_pos[4];
    /* 0x0570 */ u8 pad_0570[0x4];
    /* 0x0574 */ f32 ledge_normal_yaw;
    /* 0x0578 */ s32 ledge_found; /* a ledge can be grabbed now */
    /* 0x057C */ f32 ledge_pull_gravity; /* while the hero is drawn to the ledge */
    /* 0x0580 */ f32 ledge_smoothed_z;
    /* 0x0584 */ u8 pad_0584[0x4];
    /* 0x0588 */ struct Moby *ledge_moby; /* what the ledge is on, 0: the level */
    /* 0x058C */ u8 pad_058C[0x8];
    /* 0x0594 */ s32 jump_blocks_grab; /* only zeroed */
    /* 0x0598 */ u8 pad_0598[0x8];
    /* 0x05A0 */ f32 levitator_gauge_angle;
    /* 0x05A4 */ s32 unk_5A4;
    /* 0x05A8 */ s32 unk_5A8;
    /* 0x05AC */ u8 pad_05AC[0x4];
    /* 0x05B0 */ f32 levitator_power; /* 50 when LEVITATOR begins; it runs down */
    /* 0x05B4 */ f32 levitator_power_vel;
    /* 0x05B8 */ f32 levitator_next_power; /* not 0: what levitator_power begins with */
    /* 0x05BC */ s16 levitator_start_frames; /* only set, to 7 */
    /* 0x05BE */ s16 levitator_low_frames; /* (assumed) */
    /* 0x05C0 */ struct Moby *lock_moby; /* what the held lock weapon has caught */
    /* 0x05C4 */ f32 lock_moby_yaw;
    /* 0x05C8 */ u8 pad_05C8[0x8];
    /* 0x05D0 */ f32 rail_point[4];
    /* 0x05E0 */ f32 joint9_world_pos[4];
    /* 0x05F0 */ f32 joint14_world_pos[4];
    /* 0x0600 */ f32 root_joint_pos[4];
    /* 0x0610 */ f32 prev_rail_point[4];
    /* 0x0620 */ f32 jump_target_pos[4];
    /* 0x0630 */ void *rail_spline;
    /* 0x0634 */ s32 rail_segment;
    /* 0x0638 */ f32 rail_seg_frac; /* distance from the start of rail_segment */
    /* 0x063C */ s32 grind_rail;
    /* 0x0640 */ s32 rail_off_frames; /* frames off the rail, 0 on it */
    /* 0x0644 */ f32 grind_speed;
    /* 0x0648 */ s32 grind_direction; /* 1: forwards along the path */
    /* 0x064C */ f32 rail_dir_yaw;
    /* 0x0650 */ f32 rail_pitch;
    /* 0x0654 */ s32 rail_spline_loops;
    /* 0x0658 */ f32 grind_yaw_offset; /* 90 degrees to one side: the hero stands across the rail */
    /* 0x065C */ s32 grind_anim_variant; /* 1 for the other side */
    /* 0x0660 */ s32 rail_switching; /* on the way to another rail */
    /* 0x0664 */ void *transfer_from_spline;
    /* 0x0668 */ s32 prev_rail_segment;
    /* 0x066C */ f32 prev_rail_seg_frac;
    /* 0x0670 */ s32 transfer_from_loops;
    /* 0x0674 */ f32 grind_slope_speed;
    /* 0x0678 */ s32 rail_transfer_frames;
    /* 0x067C */ s32 grind_pose; /* -1: none */
    /* 0x0680 */ f32 grind_base_speed;
    /* 0x0684 */ s32 grind_hook_flying; /* the Swingshot hook is on its way from a rail */
    /* 0x0688 */ s32 rail_gap_ahead; /* a jump now waits for the end of the rail */
    /* 0x068C */ s16 rail_gap_reached; /* that jump starts */
    /* 0x068E */ s16 grind_hit; /* the hero was hurt on a rail */
    /* 0x0690 */ s32 rail_jump_queued;
    /* 0x0694 */ s32 rail_gap_jump;
    /* 0x0698 */ f32 rail_jump_gravity; /* jump_gravity of a jump from a rail */
    /* 0x069C */ f32 grind_recoil_speed;
    /* 0x06A0 */ f32 rail_lean;
    /* 0x06A4 */ f32 grind_lean_vel;
    /* 0x06A8 */ struct Moby *grind_look_moby; /* the side of the rail is chosen to face it */
    /* 0x06AC */ f32 rail_pull_speed; /* speed toward the rail */
    /* 0x06B0 */ f32 grind_roll; /* only zeroed */
    /* 0x06B4 */ s32 unk_6B4;
    /* 0x06B8 */ u8 pad_06B8[0x4];
    /* 0x06BC */ s16 grind_rolls; /* the hero turns to grind_roll (assumed) */
    /* 0x06BE */ s16 unk_6BE;
    /* 0x06C0 */ u8 pad_06C0[0x4];
    /* 0x06C4 */ struct Impact *last_impact; /* what hurt the hero last; its damage counts when he is on a rail */
    /* 0x06C8 */ s32 rail_drop_frames; /* frames too high above a rail */
    /* 0x06CC */ u8 pad_06CC[0x4];
    /* 0x06D0 */ f32 grab_rail_point[4]; /* the nearest rail to hang from */
    /* 0x06E0 */ void *zipline_spline;
    /* 0x06E4 */ s32 zipline_segment;
    /* 0x06E8 */ f32 zipline_seg_frac;
    /* 0x06EC */ s32 grab_rail_found; /* a rail is in reach of the hands */
    /* 0x06F0 */ s32 zipline_end_frames;
    /* 0x06F4 */ f32 zipline_speed;
    /* 0x06F8 */ u8 pad_06F8[0x4];
    /* 0x06FC */ s32 zipline_loops;
    /* 0x0700 */ f32 grab_rail_yaw;
    /* 0x0704 */ f32 zipline_pitch;
    /* 0x0708 */ f32 zipline_pull_speed; /* speed toward the rail */
    /* 0x070C */ u8 pad_070C[0x24];
    /* 0x0730 */ f32 basis[3][4]; /* rotation rows */
    /* 0x0760 */ f32 facing[4];
    /* 0x0770 */ f32 held_pose_rot[4]; /* the angles of the pose that the held items go by */
    /* 0x0780 */ s32 stick_sway_step; /* for the hint after the stick goes to one side and to the other */
    /* 0x0784 */ s32 stick_sway_left;
    /* 0x0788 */ s32 stick_sway_hold_frames;
    /* 0x078C */ s32 stick_sway_frames;
    /* 0x0790 */ f32 surface_bob; /* height above the resting height in the water */
    /* 0x0794 */ f32 surface_bob_vel;
    /* 0x0798 */ s32 surface_still_timer; /* no paddling yet while it runs */
    /* 0x079C */ f32 surface_z; /* the water surface, followed with a spring */
    /* 0x07A0 */ f32 surface_z_vel;
    /* 0x07A4 */ struct Moby *freeze_moby; /* the ice around the hero */
    /* 0x07A8 */ f32 bob_phase; /* an angle: up and down */
    /* 0x07AC */ f32 bob_offset;
    /* 0x07B0 */ f32 rock_phase_a;
    /* 0x07B4 */ f32 rock_phase_b;
    /* 0x07B8 */ u8 pad_07B8[0x8];
    /* 0x07C0 */ f32 slip_lean;
    /* 0x07C4 */ f32 slip_lean_vel;
    /* 0x07C8 */ u8 pad_07C8[0x1E8];
    /* 0x09B0 */ f32 swim_surface_z; /* surface_z goes to it in control mode 22 */
    /* 0x09B4 */ u8 pad_09B4[0x3C];
    /* 0x09F0 */ f32 swim_stick[4]; /* the left stick, smoothed */
    /* 0x0A00 */ f32 swim_pos_vel[4];
    /* 0x0A10 */ u8 pad_0A10[0x10];
    /* 0x0A20 */ s32 swim_enter_frames;
    /* 0x0A24 */ f32 swim_roll_vel;
    /* 0x0A28 */ f32 swim_pitch_vel;
    /* 0x0A2C */ f32 swim_yaw_rate;
    /* 0x0A30 */ s32 puff_timer;
    /* 0x0A34 */ s32 swim_enter_timer;
    /* 0x0A38 */ s16 pack_particle_timer;
    /* 0x0A3A */ u8 pad_0A3A[0x2];
    /* 0x0A3C */ f32 water_spring_vel;
    /* 0x0A40 */ u16 swim_cross_hold_frames; /* frames that Cross was held while swimming */
    /* 0x0A42 */ u16 swim_square_hold_frames;
    /* 0x0A44 */ s16 puff_count;
    /* 0x0A46 */ s16 spray_count;
    /* 0x0A48 */ u16 wake_count;
    /* 0x0A4A */ s16 splash_effect_timer;
    /* 0x0A4C */ u16 swim_hard_press_frames;
    /* 0x0A4E */ u16 jump_button_frames; /* frames that Cross was held under water */
    /* 0x0A50 */ s32 swim_cross_tap_count; /* taps of Cross in a row */
    /* 0x0A54 */ s32 swim_last_tap_frame; /* when Cross was pressed last */
    /* 0x0A58 */ u8 pad_0A58[0x8];
    /* 0x0A60 */ f32 move_impulse[4]; /* a step for this frame only */
    /* 0x0A70 */ f32 impulse_speed; /* a push: move_impulse is made from these three */
    /* 0x0A74 */ f32 impulse_pitch;
    /* 0x0A78 */ f32 impulse_yaw;
    /* 0x0A7C */ u8 pad_0A7C[0x4];
    /* 0x0A80 */ f32 fall_state_gravity; /* of FALL; jumps have jump_gravity */
    /* 0x0A84 */ f32 stickless_decel; /* how fast a fall loses speed with the stick centred */
    /* 0x0A88 */ f32 fatal_fall_roll_rate; /* this and the next three tumble the hero in FATAL_FALL */
    /* 0x0A8C */ f32 fixed_pivot_rot_y;
    /* 0x0A90 */ f32 pivot_rot_x_target;
    /* 0x0A94 */ f32 fatal_fall_tumble_target_y;
    /* 0x0A98 */ f32 glide_sink_vel;
    /* 0x0A9C */ u8 pad_0A9C[0x4];
    /* 0x0AA0 */ f32 grapple_pull_speed;
    /* 0x0AA4 */ struct Moby *grapple_target; /* a Swingshot target that pulls */
    /* 0x0AA8 */ s32 grapple_target_in_sight;
    /* 0x0AAC */ f32 target_arrival_frames; /* frames until the hero is there */
    /* 0x0AB0 */ f32 grapple_distance;
    /* 0x0AB4 */ s32 grapple_pull_ending;
    /* 0x0AB8 */ s32 grapple_hangs; /* the hero hangs from it after the pull */
    /* 0x0ABC */ f32 tether_radius; /* length of the line while hanging from the target */
    /* 0x0AC0 */ f32 grapple_target_radius;
    /* 0x0AC4 */ f32 grapple_target_dist;
    /* 0x0AC8 */ s32 swingshot_released; /* the button was let go early */
    /* 0x0ACC */ u8 pad_0ACC[0x4];
    /* 0x0AD0 */ struct Moby *swing_target; /* a Swingshot target to swing from */
    /* 0x0AD4 */ struct Moby *swing_target_moby; /* the one in use */
    /* 0x0AD8 */ f32 swing_target_dist;
    /* 0x0ADC */ s16 swing_hooked; /* the Swingshot hook holds */
    /* 0x0ADE */ s16 swing_target_in_sight;
    /* 0x0AE0 */ f32 swing_rest_length; /* the length that swing_length goes to */
    /* 0x0AE4 */ f32 swing_length;
    /* 0x0AE8 */ f32 swing_length_vel;
    /* 0x0AEC */ f32 swing_yaw;
    /* 0x0AF0 */ f32 swing_gravity; /* that of the jump or the fall before the swing */
    /* 0x0AF4 */ f32 swing_push_speed;
    /* 0x0AF8 */ f32 swing_yaw_vel;
    /* 0x0AFC */ s16 swing_anim_dir; /* while the animation turns: 1 to forwards, 2 to back */
    /* 0x0AFE */ s16 swing_entry_push;
    /* 0x0B00 */ u8 pad_0B00[0x4];
    /* 0x0B04 */ f32 swing_rope_spring_k; /* the line is a spring */
    /* 0x0B08 */ f32 swing_rope_damping;
    /* 0x0B0C */ f32 swing_rope_max_speed;
    /* 0x0B10 */ struct Moby *pull_target; /* a blue Swingshot target: the hero pulls at it */
    /* 0x0B14 */ s32 pull_target_in_sight;
    /* 0x0B18 */ u8 pad_0B18[0x4];
    /* 0x0B1C */ s32 pull_hook_landed; /* zeroed when the pull begins */
    /* 0x0B20 */ u8 pad_0B20[0x20];
    /* 0x0B40 */ f32 slide_yaw; /* along the path that carries the hero */
    /* 0x0B44 */ f32 slide_pitch;
    /* 0x0B48 */ u8 pad_0B48[0x4];
    /* 0x0B4C */ f32 slide_speed; /* eased toward the speed of the path */
    /* 0x0B50 */ f32 slide_pull_speed; /* speed toward the path */
    /* 0x0B54 */ f32 roll_spring_velocity;
    /* 0x0B58 */ f32 slide_pitch_vel;
    /* 0x0B5C */ u8 pad_0B5C[0x4];
    /* 0x0B60 */ f32 wrench_handle[4]; /* the ends of the wrench during a swing */
    /* 0x0B70 */ f32 wrench_tip[4];
    /* 0x0B80 */ f32 last_wrench_handle[4]; /* the same in the last frame */
    /* 0x0B90 */ f32 last_wrench_tip[4];
    /* 0x0BA0 */ u8 pad_0BA0[0x20];
    /* 0x0BC0 */ f32 melee_target_dir[4];
    /* 0x0BD0 */ f32 pushback_dir[4]; /* the hero faces the other way */
    /* 0x0BE0 */ struct Moby *throw_target;
    /* 0x0BE4 */ struct Moby *melee_target;
    /* 0x0BE8 */ s32 heading_locked;
    /* 0x0BEC */ f32 attack_target_yaw;
    /* 0x0BF0 */ f32 pushback_yaw; /* the way they are thrown back */
    /* 0x0BF4 */ f32 speed_scale; /* factor on the speed of an attack */
    /* 0x0BF8 */ struct Moby *aim_target; /* what the held weapon points at */
    /* 0x0BFC */ s16 attack_record; /* row of the attack table */
    /* 0x0BFE */ s16 wrench_hit_latch; /* a swing has hit something and played its sound */
    /* 0x0C00 */ f32 slam_descending; /* 1.0 when WRENCH_SLAM comes down */
    /* 0x0C04 */ f32 aim_yaw; /* of gadgets */
    /* 0x0C08 */ f32 aim_pitch;
    /* 0x0C0C */ s32 wrench_throw_flip;
    /* 0x0C10 */ struct Moby *last_landed_moby;
    /* 0x0C14 */ struct Moby *vehicle_moby;
    /* 0x0C18 */ struct Moby *own_moby; /* Ratchet's, while moby is the one the player plays as */
    /* 0x0C1C */ u8 pad_0C1C[0x4];
    /* 0x0C20 */ f32 anim_speed; /* 1 is normal */
    /* 0x0C24 */ f32 anim_frame_rate; /* frames of the animation per frame, before anim_speed */
    /* 0x0C28 */ s32 anim_flags; /* 1: came to a new frame; 2: came to the end and began again */
    /* 0x0C2C */ s32 anim_changing; /* the old animation still blends into the new one */
    /* 0x0C30 */ s32 anim_blend_curve; /* row of the blend curves, -1: none */
    /* 0x0C34 */ s32 anim_blend_step;
    /* 0x0C38 */ f32 anim_frame; /* with a fraction */
    /* 0x0C3C */ f32 anim_frame_delta;
    /* 0x0C40 */ s32 anim_loop_frame; /* -1: off */
    /* 0x0C44 */ s32 queued_anim_frame;
    /* 0x0C48 */ s32 queued_frame_request; /* not 0: goes to queued_anim_frame next */
    /* 0x0C4C */ u8 pad_0C4C[0x4];
    /* 0x0C50 */ f32 joint_matrices[9][4][4]; /* where the joints that carry items are; row 3 is the place */
    /* 0x0E90 */ struct MobyAnimSlot *hand_anim_slot[2]; /* hold the item in slot 0, one for each hand */
    /* 0x0E98 */ struct MobyAnimSlot *held_item_anim_blend[2]; /* animation of using the item, one for each hand */
    /* 0x0EA0 */ struct MobyAnimSlot *condition_anim_slot; /* animation of being tired, short of air or hurt */
    /* 0x0EA4 */ s32 item_anim_fade; /* 1 fades held_item_anim_blend out, 2 does it fast */
    /* 0x0EA8 */ u8 pad_0EA8[0x8];
    /* 0x0EB0 */ f32 height_probe_pitch;
    /* 0x0EB4 */ u8 pad_0EB4[0xC];
    /* 0x0EC0 */ Manipulator manipulators[7]; /* on the face while the hero blinks */
    /* 0x1080 */ Manipulator clank_manipulators[4]; /* the same for Clank on the back */
    /* 0x1180 */ s32 blink_fired; /* the hero blinks when blink_deadline has passed */
    /* 0x1184 */ s32 blink_deadline;
    /* 0x1188 */ s32 blink_range; /* random span; 0 holds it off */
    /* 0x118C */ s16 clank_blink_delay;
    /* 0x118E */ s16 clank_blink_phase;
    /* 0x1190 */ u8 pad_1190[0x4];
    /* 0x1194 */ f32 idle_look_pitch; /* where the hero looks while standing still */
    /* 0x1198 */ f32 idle_look_yaw;
    /* 0x119C */ u8 pad_119C[0x4];
    /* 0x11A0 */ s32 idle_look_timer; /* frames to the next look */
    /* 0x11A4 */ f32 idle_look_ease_rate;
    /* 0x11A8 */ f32 idle_look_damping;
    /* 0x11AC */ u8 pad_11AC[0x44];
    /* 0x11F0 */ s32 idle_joint_timers[4]; /* frames to the next turn of each (RAC1's meaning) */
    /* 0x1200 */ HeroItemSlot items[7]; /* 0 hand, 1 feet, 2 head, 3 back, 4 body; 5 and 6 stay empty */
    /* 0x1430 */ f32 dust_size; /* dust at the hero's feet */
    /* 0x1434 */ f32 dust_size_range;
    /* 0x1438 */ s32 dust_frames;
    /* 0x143C */ s16 dust_count;
    /* 0x143E */ s16 dust_flags;
    /* 0x1440 */ f32 lock_dir[4]; /* toward what the weapons lock on to */
    /* 0x1450 */ struct Moby *lock_target; /* what the weapons lock on to while locked_on is set */
    /* 0x1454 */ s16 locked_on;
    /* 0x1456 */ u8 lock_no_strafe; /* (assumed) */
    /* 0x1457 */ u8 strafe_anim_state;
    /* 0x1458 */ f32 lock_yaw;
    /* 0x145C */ f32 saved_yaw_rate;
    /* 0x1460 */ u8 pad_1460[0xC];
    /* 0x146C */ s16 strafe_lean_timer;
    /* 0x146E */ s16 strafe_turn_timer;
    /* 0x1470 */ u8 pad_1470[0x10];
    /* 0x1480 */ struct Moby *reticle_target; /* as lock_target, but stays while the picture fades out */
    /* 0x1484 */ f32 reticle_fade;
    /* 0x1488 */ f32 reticle_spin;
    /* 0x148C */ u8 pad_148C[0x4];
    /* 0x1490 */ s16 ground_type; /* enum GroundType */
    /* 0x1492 */ u8 on_ice_ground; /* this and the next ones follow from ground_type, every frame */
    /* 0x1493 */ u8 on_slide_ground;
    /* 0x1494 */ u8 in_water; /* the ground is water of any depth */
    /* 0x1495 */ u8 on_burning_ground;
    /* 0x1496 */ u8 on_quicksand;
    /* 0x1497 */ u8 on_magnet_ground;
    /* 0x1498 */ u8 on_jump_boost_ground;
    /* 0x1499 */ u8 on_ground_type_6;
    /* 0x149A */ u8 on_slip_ground;
    /* 0x149B */ u8 on_deadly_ground;
    /* 0x149C */ u8 on_ice_water;
    /* 0x149D */ u8 ground_sound_class; /* what the steps sound like */
    /* 0x149E */ u8 on_no_ledge_ground;
    /* 0x149F */ u8 pad_149F[0x1];
    /* 0x14A0 */ f32 view_offset[4]; /* from the hero to the item they look through */
    /* 0x14B0 */ f32 view_start_quat[4]; /* the turn of the view when item_mode begins */
    /* 0x14C0 */ f32 view_quat[4];
    /* 0x14D0 */ f32 view_pos[4]; /* above the hero's feet by view_height */
    /* 0x14E0 */ f32 view_dir[4];
    /* 0x14F0 */ f32 view_pitch_rate;
    /* 0x14F4 */ f32 view_yaw_rate;
    /* 0x14F8 */ f32 item_mode_blend; /* 1: seen from the item, 0: the usual view (assumed) */
    /* 0x14FC */ f32 item_mode_blend_vel;
    /* 0x1500 */ s32 item_mode; /* not 0: the hero looks through a weapon or uses it without a wrench swing (assumed) */
    /* 0x1504 */ f32 held_offset_vel;
    /* 0x1508 */ f32 held_offset;
    /* 0x150C */ f32 held_offset_goal; /* the held item is drawn back when something is near (assumed) */
    /* 0x1510 */ f32 held_bob_phase;
    /* 0x1514 */ f32 held_bob_speed;
    /* 0x1518 */ u8 pad_1518[0x4];
    /* 0x151C */ f32 view_height; /* 1.5, or 0.75 when the hero crouches */
    /* 0x1520 */ f32 view_height_vel;
    /* 0x1524 */ u8 pad_1524[0xC];
    /* 0x1530 */ f32 item_history[16][3][4]; /* rotations of the item in the hand, in the last frames */
    /* 0x1830 */ struct Moby *ship_moby; /* the ship or bike the hero drives */
    /* 0x1834 */ s16 ship_class; /* its class */
    /* 0x1836 */ u8 ship_ammo;
    /* 0x1837 */ u8 ship_ammo_max;
    /* 0x1838 */ u8 pad_1838[0x4];
    /* 0x183C */ f32 ship_hp;
    /* 0x1840 */ f32 ship_hp_max;
    /* 0x1844 */ u8 pad_1844[0x4];
    /* 0x1848 */ s32 ship_hp_percent;
    /* 0x184C */ u8 pad_184C[0x8];
    /* 0x1854 */ struct Moby *fidget_moby; /* the prop of an idle move */
    /* 0x1858 */ u8 pad_1858[0x8];
    /* 0x1860 */ struct Moby *clank_pack_moby; /* Clank's own pack, when the player is Clank (RAC1's meaning) */
    /* 0x1864 */ struct Moby *antenna_moby;
    /* 0x1868 */ f32 glow_phase; /* of the hero's colour pulse */
    /* 0x186C */ f32 antenna_glow_size;
    /* 0x1870 */ MobyAnimSlot *giant_clank_shoot_anim; /* played on top of his own animation while Circle is held */
    /* 0x1874 */ s32 vehicle_hud_time;
    /* 0x1878 */ s16 vehicle_hud_element; /* the HUD element with the health of giant Clank, -1: none */
    /* 0x187A */ s16 vehicle_triangle_cooldown; /* no Triangle attack until it is 0 */
    /* 0x187C */ s32 giant_clank_shoots;
    /* 0x1880 */ s32 giant_clank_shoot_ends; /* the animation fades out */
    /* 0x1884 */ s32 giant_clank_shoot_timer; /* frames to the next pair of shots */
    /* 0x1888 */ SpaceShipAmmo *giant_clank_ammo;
    /* 0x188C */ void *giant_clank_aim; /* where the last homing shot goes */
    /* 0x1890 */ u8 pad_1890[0x10];
    /* 0x18A0 */ f32 target_pose[4]; /* where APPROACH_TARGET_POSE walks to; [3] is the yaw to stand with */
    /* 0x18B0 */ s32 target_pose_quick;
    /* 0x18B4 */ u8 pad_18B4[0xC];
    /* 0x18C0 */ s32 sink_jump_count; /* jumps in a row out of quicksand or off burning ground */
    /* 0x18C4 */ u8 pad_18C4[0xC];
    /* 0x18D0 */ struct Moby *beam_target; /* what the beam weapon aims at */
    /* 0x18D4 */ s32 beam_hit;
    /* 0x18D8 */ s32 beam_timer;
    /* 0x18DC */ u8 pad_18DC[0x4];
    /* 0x18E0 */ MobyTrail trail; /* copies that follow the hero */
    /* 0x1A30 */ MobyTrail wrench_trail; /* behind the thrown wrench */
    /* 0x1B80 */ HeroEase item_eases[3];
    /* 0x1D90 */ f32 pos_history[32][4]; /* ring, by pos_history_index */
    /* 0x1F90 */ u8 pad_1F90[0x20];
    /* 0x1FB0 */ f32 stick_x; /* the left stick, or the d-pad when the stick is idle */
    /* 0x1FB4 */ f32 stick_y;
    /* 0x1FB8 */ u8 pad_1FB8[0x28];
    /* 0x1FE0 */ f32 glow_pos[4][4];
    /* 0x2020 */ f32 body_scale[3]; /* of the hero's own moby */
    /* 0x202C */ u8 pad_202C[0x4];
    /* 0x2030 */ f32 saved_pos[4]; /* where the hero stands still, they are held here */
    /* 0x2040 */ u8 pad_2040[0x40];
    /* 0x2080 */ f32 draw_queue_vec[8][4]; /* quads that glow, drawn at the end of the frame */
    /* 0x2100 */ s32 draw_queue_color[8];
    /* 0x2120 */ f32 draw_queue_size[8];
    /* 0x2140 */ f32 draw_queue_fade[8];
    /* 0x2160 */ s16 draw_queue_count;
    /* 0x2162 */ s16 glow_draw_queued;
    /* 0x2164 */ u8 pad_2164[0x9C];
    /* 0x2200 */ f32 visibomb_fins[2][16]; /* the manipulators that turn the fins of the missile */
    /* 0x2280 */ struct Moby *visibomb_missile;
    /* 0x2284 */ u8 pad_2284[0xC];
    /* 0x2290 */ struct Moby *moby; /* the hero's own moby */
    /* 0x2294 */ HeroState state;
    /* 0x22B4 */ u8 vehicle_mode; /* who the player is: enum HeroForm */
    /* 0x22B5 */ u8 hide_hero; /* also hides the items */
    /* 0x22B6 */ u8 force_wrench; /* takes the wrench in hand */
    /* 0x22B7 */ u8 item_select_blocked; /* no item can be taken in hand */
    /* 0x22B8 */ u8 item_anim_active; /* an item is in use */
    /* 0x22B9 */ u8 wading; /* in shallow water */
    /* 0x22BA */ u8 item_anim_held; /* the hero holds the item up while it is in use */
    /* 0x22BB */ u8 item_hands;
    /* 0x22BC */ u8 item_use_locked; /* items do nothing */
    /* 0x22BD */ u8 tilt_disabled; /* the hero neither tilts nor moves by themselves */
    /* 0x22BE */ u8 hide_wrench; /* hides the item in hand when it is the wrench */
    /* 0x22BF */ u8 hide_item; /* hides the item in hand */
    /* 0x22C0 */ u8 death_anim_held; /* the pose of death is held (death_hold_timer) */
    /* 0x22C1 */ u8 fall_fade_pending; /* the screen is black and the level starts again */
    /* 0x22C2 */ u8 quick_drops; /* bolts fly to the hero at once */
    /* 0x22C3 */ u8 gravity_mode; /* enum HeroGravityMode */
    /* 0x22C4 */ u8 unk_22C4;
    /* 0x22C5 */ u8 short_beam_count; /* beams of less than 30 frames in a row */
    /* 0x22C6 */ u8 last_area_mission; /* mission of the last pickup area, 15: none */
    /* 0x22C7 */ u8 pad_22C7[0x1];
    /* 0x22C8 */ s32 pending_item[7]; /* per slot: item to switch to */
    /* 0x22E4 */ s32 selected_item[7]; /* per slot: item after a switch */
    /* 0x2300 */ s32 saved_item[7]; /* per slot: item kept while another is forced in */
    /* 0x231C */ s32 restore_item[7]; /* per slot: 1 puts saved_item back */
    /* 0x2338 */ s32 loading_item; /* item for the hand whose model still has to be loaded */
    /* 0x233C */ f32 yaw_history[32]; /* ring of the last yaws */
    /* 0x23BC */ s32 yaw_history_index;
    /* 0x23C0 */ s32 yaw_history_count;
    /* 0x23C4 */ s32 pos_history_index;
    /* 0x23C8 */ s32 pos_history_count;
    /* 0x23CC */ s32 item_history_index;
    /* 0x23D0 */ s32 item_history_count;
    /* 0x23D4 */ s32 item_history_delay; /* how many of the last rows count */
    /* 0x23D8 */ s8 cheat_moves[16]; /* ring of the last moves, to find the cheat codes in (RAC1's meaning) */
    /* 0x23E8 */ s32 cheat_moves_index;
    /* 0x23EC */ s16 delayed_sounds[32]; /* eight of four halfwords */
    /* 0x242C */ s32 sound_slots[9]; /* voices of the hero's own sounds, -1: none */
    /* 0x2450 */ struct Moby *sound_slot_mobys[9]; /* what the sound plays on, 0: the hero */
    /* 0x2474 */ u8 pad_2474[0x18];
    /* 0x248C */ s32 fidget_index; /* row of the idle moves */
    /* 0x2490 */ struct Moby *look_target; /* what the hero looks at */
    /* 0x2494 */ struct Moby *linked_moby; /* its animation follows the hero's */
    /* 0x2498 */ s16 *linked_anims; /* pairs of the hero's animation and its own one, ends with -1 */
    /* 0x249C */ struct Moby *damage_source_moby;
    /* 0x24A0 */ s32 camera_id; /* the camera this state asks for; 0: the follow camera */
    /* 0x24A4 */ f32 reach_distance; /* how far bolts come to the hero */
    /* 0x24A8 */ f32 reach_height;
    /* 0x24AC */ f32 stop_decel;
    /* 0x24B0 */ s32 item_hold_anim;
    /* 0x24B4 */ s32 item_anim_item_id;
    /* 0x24B8 */ f32 stick_magnitude; /* 0 to 1 */
    /* 0x24BC */ f32 raw_stick_magnitude;
    /* 0x24C0 */ s32 underwater_air;
    /* 0x24C4 */ f32 water_depth; /* from the ground to the surface */
    /* 0x24C8 */ f32 glide_boost;
    /* 0x24CC */ HeroHealth health;
    /* 0x24D8 */ s16 wall_jump_used; /* the next wall must face the other way */
    /* 0x24DA */ u8 low_wall_jumps;
    /* 0x24DB */ u8 wall_jump_count; /* wall jumps in a row */
    /* 0x24DC */ f32 current_path_dist; /* distance to the nearest path that carries, this frame */
    /* 0x24E0 */ u8 pad_24E0[0x4];
    /* 0x24E4 */ s32 bot_command; /* enum BotCommand */
    /* 0x24E8 */ s32 slot3_anim_timer;
    /* 0x24EC */ s16 item_near_wall; /* 1 when a wall ahead makes the hero lift the item */
    /* 0x24EE */ u8 unk_24EE;
    /* 0x24EF */ u8 hover_active; /* LEVITATOR, and after it until another move ends it */
    /* 0x24F0 */ u8 vent_updraft;
    /* 0x24F1 */ u8 pad_24F1[0x1];
    /* 0x24F2 */ s16 condition_anim;
    /* 0x24F4 */ s16 condition_item; /* the icon that shows while condition_anim_timer runs */
    /* 0x24F6 */ s16 item_selector_timer;
    /* 0x24F8 */ s16 quick_swap_tap_timer;
    /* 0x24FA */ s16 quick_swap_tap_window;
    /* 0x24FC */ s16 pack_disabled;
    /* 0x24FE */ s16 path_constrain_pending; /* a path keeps the hero inside in this frame */
    /* 0x2500 */ s16 scale_sequence_step;
    /* 0x2502 */ u8 pad_2502[0x2];
    /* 0x2504 */ s16 glow_pulse_level;
    /* 0x2506 */ u8 pad_2506[0x2];
    /* 0x2508 */ s32 glow_color;
    /* 0x250C */ f32 item_glow_angles[3]; /* phase of the glow of items[4]: Mapper, Box Breaker, Armor Magnetizer */
    /* 0x2518 */ u8 pad_2518[0x8];
    /* 0x2520 */ s16 antenna_flash_timer;
    /* 0x2522 */ s16 antenna_flash_kind;
    /* 0x2524 */ s32 antenna_glow_color;
    /* 0x2528 */ u8 pad_2528[0x4];
    /* 0x252C */ s32 next_level_experience; /* and at which the next begins */
    /* 0x2530 */ s32 level_experience; /* experience at which this level of health began */
    /* 0x2534 */ s32 weapon_cooldown; /* no shot until it is 0 */
    /* 0x2538 */ s32 item_change_pending;
    /* 0x253C */ u8 pad_253C[0x4];
} Hero;

extern Hero g_hero;

typedef int HeroQuad __attribute__((mode(TI)));

/* The same memory as plain words, for the reads that only match as a union. */
typedef union HeroWords {
    u8 b[0x2600];
    s8 c[0x2600];
    s16 h[0x1300];
    u16 uh[0x1300];
    s32 i[0x980];
    u32 u[0x980];
    f32 f[0x980];
    s64 d[0x4C0];
    struct Moby *ptr[0x980];
    HeroQuad q[0x260];
} HeroWords;

#endif
