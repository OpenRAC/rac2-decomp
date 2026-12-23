#include "names.h"
/* func_L22_002BF1B0 (Dobbo Orbit): the hero's per-frame state handler, a switch on the
   state at 0x2294 through one 147-entry jump table over 63 bodies (37268 bytes, level 22
   only; twin of func_L23_002C38B0).  One function: one prologue, one return.

   The unit's flags (config/cflags.txt) are each needed by retail's code:
   -ffast-math      retail's one max.s;
   -g               the line labels that put retail's nop pairs before the div.s
                    instructions;
   -frac2-zero-ti-por           the por+sq clears of 0($sp);
   -frac2-keep-block-order and  no Cygnus block counting before cse, so case 0x7C's spawn
   -frac2-no-null-pointer-checks  block keeps no stray no-op after its last call;
   (the quadword clears' zeros in $a0/$v0 are the compiler's one-GPR TImode reload);
   -frac2-hazard-labels         the branch target on the mtc1 hazard nop.
   See docs/build/compiler-notes.md for each option.

   The common 0xF0 tail is GCC's cross-jumping of the inline func_L00_002D34C0 calls, not a
   source label.  Call argument orders follow retail's register setup (same ABI).

   Function-scope shared_rate and shared_limit: one variable each serves two cases, as
   retail's register choices show.  shared_rate is case 0x00's frame count (state 3) and 0x57's
   turn rate: a pseudo with a second, live set is kept through gcse's constant propagation
   (cse2 substitutes it back), so 0x57 loads 0.3f into $f13 at the join as retail does.
   shared_limit is case 0x82's turn rate g and 0x57's turn limit: the wider conflicts put the
   limit in $f22.  Case 0x57's do { } while (0) ends between the rate and the 0x1454
   test; its loop notes are a scheduling barrier, so the rate load stays first and the
   two 0x40F branches keep empty delay slots. */

#include "common.h"
typedef unsigned int U128 __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } Vec4 __attribute__((aligned(16)));

extern unsigned char g_hero_state[];
extern unsigned char g_drive_velocity_view[];
#define FLD(base, type, offset) (((struct { u8 pad[offset]; type v; } *)(base))->v)
#define H(type, offset) FLD(D_00189E20, type, offset)
#define HP(offset) ((void *)&H(u8, offset))

extern unsigned char g_sound_state[];
extern unsigned char g_hero_tuning_block[];
extern unsigned char g_hero_l22_state_block[];
typedef struct { u16 count; u16 pad; u32 time; u32 levels; } StatRecord;
typedef struct { StatRecord records[32]; } StatTable;
extern StatTable g_progress_statistics;
extern unsigned int g_frame_counter __attribute__((sda));
extern unsigned int g_current_map_index __attribute__((sda));
extern unsigned char g_pad_state[];
extern u32 g_pad_pressed_flags;  /* the pad-buttons word inside D_00138180 */
extern u16 g_hero_state_machine_word;
/* Counts one more occurrence of statistic `index`: adds 1 to its count (stopping at 0xFFFF),
   moves its time forward to the current frame counter, and sets the current map's bit, plus bit
   31, in its level mask. */
static __inline__ void stat_bump(StatTable *table, int index)
{
    u32 now;
    if (table->records[index].count < 0xFFFF) table->records[index].count++;
    now = g_frame_counter;
    if (table->records[index].time < now) table->records[index].time = now;
    table->records[index].levels = (table->records[index].levels | (1 << g_current_map_index)) | 0x80000000;
}
extern u8 g_status_flag_b[0x40] __attribute__((sda));
extern unsigned char g_hero_override_flag __attribute__((sda));
typedef struct { int f[11]; } Rec44;
extern Rec44 g_hero_anim_records[];
extern float g_hero_l22_speed_scale_table[];
extern int g_hero_flag_a __attribute__((sda));
extern void *g_water_surface __attribute__((sda));
extern void *g_water_l22_ripple_state __attribute__((sda));
extern void *g_hit_l22_moby_list[];

extern void part_spawn_jittered_after_delay(int, int);
extern void part_emit_hero_side_particles(int, int);
extern void part_emit_hero_trail_spark(int, int);
extern void EmitHeroRandomizedMotionEffects(int, int, int);
extern void part_emit_hero_dust_and_debris(int, int, int);
extern void EmitHeroTimedEffects(void);
extern float AdjustHeroAnimationSpeedForTargetFrame(float, float, float, float);
extern void hero_start_pose_offset(float, float, float);
extern int hero_slot_item_id(int);
extern int hero_find_ledge_grab(void *, void *, void *);
extern void ProbeHeroAirborneWallContact(void);
extern void hero_update_turn_from_anim(void);
extern int math_is_below_plane_within_depth(float);
extern void hero_resolve_stick_direction(float, int);
extern void hero_update_target_speed(void);
extern void hero_steer_heading(int, float, float, float);
extern void hero_set_turn_rates(void);
extern void hero_approach_speed(float, float);
extern void hero_compute_push_direction(float);
extern void hero_set_push_direction(void *);
extern void hero_build_move_impulse(float, float);
extern float hero_get_speed_along_forward(void *);
extern void ApplyHeroGravityAndJumpMotion(void);
extern void hero_update_airborne_steering(void);
extern void hero_l00_select_aim_target(float, float, float);
extern void hero_apply_mode_pose_offsets(void);
extern void UpdateHeroMotionResponseParameters(void);
extern void UpdateHeroLeanAndSwayParameters(void);
extern void hero_shrink_vector_by_amount(float);
extern void hero_steer_reference_point(void);
extern float hero_get_direction_angle_delta(void *, int);
extern int hero_play_sound(int index, int flags);
extern void snd_update_slot_object(int, void *, int);
extern void hero_try_surface_push_response(float, float, float);
extern void hero_setup_attached_object_transform(void);
extern int hero_try_start_grab(void);
extern void set_hero_animation(int, int, float);
extern void hero_apply_mode_transform(void *, void *, float);
extern void hero_build_relative_point(void *, int, float, float, float);
extern void hero_apply_mode_transform_reversed(void *, void *, float);
extern void cam_offset_point_by_side_direction(void *, void *, float);
extern void cam_offset_point_in_view_space(void *, void *, float);
extern void cam_project_vector_onto_view_plane(void *, void *);
extern float cam_get_view_space_vector_length(void *);
extern float cam_get_view_space_height(void *);
extern void cam_set_view_space_vector_length(void *, void *, float);
extern int actuator_play_pattern(unsigned int index);
extern void moby_update_transform_history_followers(void *, int);
extern float ReadPadFloatHistory(int);
extern void UpdateHeroAimTarget(float, float, float);
extern void hero_slide_along_walls(int);

extern int CollLine(void *, void *, int, void *, int);
extern int coll_process_hit(void *, int, float, void *, void *);
extern float math_fabs(float);
extern void vec_clear_128(void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern float vec_length_xy(void *);
extern float fast_vec_dist(void *, void *);
extern float vec_distance_xy(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void vec_fast_normalize_helper(void *, void *, float);
extern void matrix_mul_vec3(void *, void *, void *);
extern float math_fast_sin_or_cos_a(float);
extern float math_fast_sin_or_cos_b(float);
extern float mat_fast_helper_a(float, float);
extern float FastAddRotations(float, float);
extern float fast_subtract_rotations(float, float);
extern float FastDiffRots(float, float);
extern int FloatToInt(float);
extern void make_hit_descriptor(void *, void *, int, float, void *);
extern void part_queue_impact_effect(void *, void *, int, void *, void *, float);
extern float ApproachValue(void *, float, float);
extern float math_spring_float_to_goal(void *, void *, float, float, float, float);
extern float math_shortest_angle_delta(float, int, float);
extern void StepAngleTowardTarget(void *, int, float, float);
extern float math_approach_with_velocity(float *position, float target, float *velocity, float acceleration,
                           float damping, float limit, int direction);
extern int moby_is_in_special_class_range(void *);
extern void vec_clamp_length(void *, float);
extern void snd_stop_voice(int);
extern void RippleDisturb(void *, void *, int, float, float, float, float);

extern int math_fast_float_d(void *);
extern float FastVecDot(void *, void *);
extern float FastVecLength(void *);
extern void gauge_popup_show(int, int, int, float);
extern void *CreateMoby(int);
extern void func_002A0F48(void *);
extern int math_random_int_range(int, int);
extern float math_random_float_range(float, float);
extern float math_random_signed_float_range(float, float);
extern float vec_spring_to_target(void *, void *, void *, float, float, float);
extern void part_spawn_white_flash(void *, void *, int, float);
extern int PlayMobySound(int, int, void *);
extern void pad_clamp_stick_to_unit_range(void *, void *, float);
extern void cam_set_limits_first(float, float);
extern void cam_set_limits_third(float, float);
extern void cam_set_limits_fourth(float, float);
extern void hero_get_offset_vector(void *);
extern void hero_rotate_matrix(float, float, float);
extern void hero_cancel_velocity_into_wall(void);
extern void ApproachHeroVelocity(float);
extern void part_emit_hero_radial_particles(void);
extern void hero_update_height_offset(void);
extern void hero_build_relative_offset(void *, int, float, float, float);
extern void cam_set_view_space_height(void *, void *, float);
extern s32 func_L00_002EE4D8(void *, void *, float);
extern int math_lerp_int(int, int, float);
extern int path_advance_index(void *, int, int, int);
extern u8 g_item_slot_to_record[];
extern u32 g_frame_l22_counter __attribute__((sda));
extern float g_hero_speed_blend_table[], g_hero_shared_table[];
extern u8 g_weapon_l22_table[];
extern int FastDecTimer(void *);
extern float square_root(float);
extern void transform_vector(void *,void *,void *);
extern void euler_to_matrix(void *,void *);
extern void matrix_from_basis_rows(void *,void *);
extern int math_random_int_below(int);
extern int math_solve_quadratic(float *,float *,float,float,float);
extern void vec_build_spherical_offset(void *,float,float,float);
extern float math_blend_table_entries_by_clock(float *,int);
extern void cam_set_limits_second(float,float);
extern void part_emit_effects_at_nearby_mobys(void *,int);
extern void level_init_pending_slot(void *,void *);
extern void level_append_record_to_table(void *,int,int,float);
extern void vec_add_offset(void *,void *,float,float,float);
extern void *part_spawn_two_point_effect(void *,void *,float);
extern int shop_get_entry_for_state(int);
extern float g_hero_distance_params[][4] __attribute__((sda));
extern s32 coll_sweep_from_object(u8 *object, const Vec4 *position, s32 mask,
                        float radius, float strength, float direction_scale, s32 type, s32 kind, s32 last);
extern void keyed_object_place(u8 *object, const Vec4 *position, s32 alternate);
extern void moby_transform_joint_to_world(u8 *object, s32 joint_index, Vec4 *out);
extern void vec_add_transformed_point(u8 *object, Vec4 *out, float x, float y, float z);
extern s32 math_update_angle_and_blend(float *angle, s32 first_color, s32 second_color, float step);
extern s32 Spline_AdvanceByDistance(void *path, Vec4 *out, s32 *index, float *fraction, float step, s32 wrap);
extern s32 find_nearest_path_point(void *path, Vec4 *position, Vec4 *state, s32 *index, float *fraction,
                            s32 wrap, float max_distance, float first, float second);
extern void hero_apply_reference_tilt_rotation(const Vec4 *input, Vec4 output_matrix[4], s32 mode,
                            float first, float second, float third);
extern u8 *part_spawn_bubble(const Vec4 *from, const Vec4 *to, float radius, float floor);

typedef struct Probe48 {
    Vec4 vector;            /* +00..0f; w is the strength */
    u32 unused10;
    u32 unused14;
    u8 type;                /* +18 */
    u8 kind;                /* +19 */
    u16 id;                 /* +1a */
    u32 unused1c[5];
} Probe48;

typedef union Vec { U128 q; f32 f[4]; } Vec;
typedef struct Moby {
    u8 pad0[0x10];
    /* 0x10 */ Vec pos;
    u8 pad20[0x3];
    /* 0x23 */ u8 alpha;
    u8 pad24[0xC];
    /* 0x30 */ u8 f30;
    /* 0x31 */ u8 f31;
    /* 0x32 */ u16 f32;
    /* 0x34 */ u16 f34;
    u8 pad36[0xB];
    /* 0x41 */ u8 f41;
    /* 0x42 */ u8 f42;
    /* 0x43 */ u8 f43;
    u8 pad44[0x1C];
    /* 0x60 */ u8 f60;
    u8 pad61[0x7];
    /* 0x68 */ u8* pvars;
    u8 pad6C[0x3E];
    /* 0xAA */ s16 fAA;
    u8 padAC[0x14];
    /* 0xC0 */ Vec fC0[3];
    /* 0xF0 */ Vec rot;
} Moby;

/* Runs one frame of the hero's current state (the id at 0x2294 of the hero block): reads the
   pad, steers, sets speed and velocity, picks animations and spawns sounds, particles and hits.
   If the sub-state (0x2298) or the animation changed during the frame, it clears the matching
   frame counter (0x1C0 or 0x1C4). */
void hero_l22_update_state_machine(void)
{
    u8 *hero_moby = H(u8 *, 0x2290);
    int entry_substate = H(int, 0x2298);
    u8 entry_anim = hero_moby[0x43];
    float shared_scale, shared_speed;
    float shared_rate;
    float shared_limit;
    int shared_mode, shared_index;
    float *shared_table;
    u8 *hero_ptr;
    u8 *target_moby;

    /* Only one state arm runs per invocation. Its temporary vectors and probe
     * records share storage; every pointer passed to a common tail is resident. */
    union {
        struct {
            Vec4 forward;
        } state_00;
        struct {
            Vec4 position;
            Vec4 velocity;
            Vec4 lateral;
        } state_32;
        struct {
            Vec4 joint_position;
            Vec4 projected_position;
            Vec4 offset;
        } state_67;
        struct {
            Vec4 local;
            Vec4 impulse;
            Vec4 output_matrix[4];
        } state_86;
        struct {
            Vec4 targetPosition;
            Vec4 desired;
            Vec4 offset;
        } state_24;
        struct {
            Vec4 targetPosition;
            Vec4 relative;
            Vec4 scaled;
            Vec4 delta;
        } state_25;
        struct {
            Vec4 direction;
            Vec4 angles;
            Vec4 matrices[4];
            Vec4 rotation;
            Vec4 inverse[4];
            Vec4 lateral;
            Vec4 relative;
            Vec4 point;
        } state_2b;
        struct {
            Vec4 delta;             /* also the contact origin */
            union {
                Vec4 movement;
                unsigned char contact[48] __attribute__((aligned(16)));
            } u;
            Vec4 force;
        } state_14;
        struct {
            unsigned char query[48] __attribute__((aligned(16)));
            Vec4 impulse;
            Vec4 point;
        } state_1f;
        struct {
            Vec4 impulse;
        } state_02;
        struct {
            Vec4 local;
            Vec4 target_position;
            Vec4 impulse;
        } state_7b;
        struct {
            Vec4 position;
            Vec4 velocity;
        } state_30;
        struct {
            Vec4 first;             /* path sample, or the spawned debris origin */
            Vec4 second;            /* second path sample, or the debris velocity */
            union {
                struct { Vec4 displacement; Vec4 previousStep; } d;
                struct { Vec4 probeA; Vec4 probeB; } p;
                unsigned char query[48] __attribute__((aligned(16)));
            } u;
            Vec4 direction;
            Vec4 position;
        } state_27;
        struct {
            Vec4 reference_position;
            Vec4 particle_position; /* later the path position */
            Vec4 particle_velocity; /* later the path difference */
        } state_71;
        struct {
            Vec4 contact;           /* first vector of a 64-byte contact record */
            Vec4 contact_rest[3];
            Vec4 side;
            Vec4 candidate;
            Vec4 direction;
        } state_19;
        struct {
            Vec4 rotation;
        } state_06;
        struct {
            Vec4 origin;
            Vec4 endpoint;          /* also the push force */
        } state_07;
        struct {
            Vec4 difference;
        } state_62;
        struct {
            Vec4 difference;
        } state_63;
        struct {
            Vec4 middle;
            Vec4 first;
            Vec4 second;
        } state_4d;
        struct {
            Vec4 hitPosition;       /* first vector of a 64-byte contact record */
            Vec4 hit_rest[3];
            Vec4 side;
            Vec4 candidate;
            Vec4 line;
        } state_49;
        struct {
            Vec4 effect_position;
            Probe48 probe;
            Vec4 local_offset;
            Vec4 midpoint;
        } state_5d;
        struct {
            Vec4 effect_position;
        } state_5e;
        struct {
            Vec4 effect_position;
        } state_58;
        struct {
            Vec4 effect_position;
        } state_57;
        struct {
            Vec4 effect_position;
        } state_59;
        struct { Vec s00, s10, s20, s30, s40, s50, s60; } mine;
        struct { Vec a, b, m1[4], e, m2[4], vB0, vC0, vD0; } mine2b;
    } workspace;

    /* 0x1B8 is probably the number of frames spent in the current state. */
    switch (H(u32, 0x2294)) {
/* Hand reconstruction of the first state groups; offsets are in D_00189E20. */
case 0: case 1: case 3: case 4: case 28: case 29: case 30:
case 57: case 109: case 111: case 125:
{
    float step;
    if (H(u8, 0x22B9)) part_spawn_jittered_after_delay(15, 30);
    if (H(u8, 0x1492)) hero_build_move_impulse(0.7f, 0.0f);
    else hero_build_move_impulse(0.5f, 0.033333335f);
    hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
    hero_resolve_stick_direction(1.0f, 0);
    if ((H(u32, 0x2294) == 1 || H(u32, 0x2294) == 29) && H(u8, 0x22B5)) {

        *(U128 *)&workspace.state_00.forward = 0; workspace.state_00.forward.x = 1.0f;
        matrix_mul_vec3(HP(0x190), &workspace.state_00.forward, &FLD(g_hero_l22_state_block, u8, 0x370));
        H(float, 0x1A0) = FLD(g_hero_l22_state_block, float, 0x158);
        hero_steer_heading(0, 1.0f, 0.0f, 2.9088826f);
        if (H(u8, 0x22BB) && H(int, 0x1B8) == 120) {
            stat_bump(&g_progress_statistics, 18);
        }
    }
    if (H(u32, 0x2294) == 3 && hero_try_start_grab()) goto finish;
    if (H(u32, 0x2294) == 4 &&
        (H(float, 0x24B8) > 0.2f || H(u8 *, 0x2290)[0x43] == 14 || H(u8 *, 0x2290)[0x43] == 15)) {
        if (H(u32, 0x2294) == 4) hero_steer_heading(0, 0.002f, 0.07f, 0.1163553f);
        if (math_fabs(H(float, 0x1A4)) > 0.0058177654f) {
            int anim = H(float, 0x1A4) < 0.0f;
            anim += 14;
            if (H(u8 *, 0x2290)[0x43] != anim)
                set_hero_animation(anim, 0, 5.0f);
            H(float, 0xC20) = math_fabs(H(float, 0x1A4)) * 18.093401f;
            if (H(float, 0xC20) < 0.55f) H(float, 0xC20) = 0.55f;
            if (H(float, 0xC20) > 2.5f) H(float, 0xC20) = 2.5f;
        } else if (H(float, 0x1A4) == 0.0f && H(u8 *, 0x2290)[0x43] != 13) {
            set_hero_animation(13, 0, 7.0f);
        }
    }
    H(float, 0x1B0) = 0.0f;
    if (H(u32, 0x2294) == 3) {
        float rate = H(float, 0x17C) + 1.0f;
        if (rate > 1.0f) rate = 1.0f;
        step = rate * 0.0075000003f;
        H(float, 0x24AC) = step;
        if (H(u8 *, 0x2290)[0x42] == H(u8 *, 0x2290)[0x43]) {
            shared_rate = H(float, 0x174) / step;
            if (shared_rate > 5.0f && (float)H(u8 *, 0x2290)[0x41] < 5.5f) {
                AdjustHeroAnimationSpeedForTargetFrame(13.0f, shared_rate, 0.5f, -1.0f);
                if (H(float, 0xC20) > 1.1f) H(float, 0xC20) = 1.1f;
            } else if ((float)H(u8 *, 0x2290)[0x41] > 6.5f) H(float, 0xC20) = 1.0f;
        }
    } else if (H(u32, 0x2294) == 4) {
        step = H(u8, 0x1492) ? 0.00047222225f : 0.0075000003f;
    } else step = 0.004916667f;
    hero_approach_speed(0.0f, step);
    vec_clear_128(HP(0xF0));
    hero_shrink_vector_by_amount(step);
    if (H(u8, 0x1497) && g_status_flag_b[3]) {
        if (H(float, 0x31C) > 0.2f) { hero_apply_mode_transform(HP(0xF0),HP(0x120),0.0061111115f); goto finish; }
        hero_apply_mode_transform(HP(0xF0), HP(0xF0), 0.015000001f);
        if (H(int, 0x33C)) {
            qcopy(&H(U128, 0x80), &H(U128, 0x2D0));
            H(s16, 0x34E) = 0;
            H(float, 0x31C) = 0.0f;
        }
        goto finish;
    }
    hero_slide_along_walls(0);
    if (H(s16, 0x34E)) { hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0x130), 0.0069444445f); hero_cancel_velocity_into_wall(); }
    else hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0xf0), 0.0150000006f);
    goto finish;
}


    /* Spawns a moby of class 0x52A once, fades it in and keeps it on the hero. */
    case 0x7C:
    {
        u8 *hero = g_hero_state;
        if (FLD(hero, Moby *, 0x7A4) == 0) {
            Moby *m = CreateMoby(0x52A);
            FLD(hero, Moby *, 0x7A4) = m;
            if (FLD(hero, Moby *, 0x7A4) != 0) {
                qcopy(&m->pos, &FLD(hero, Vec, 0x80));
                qcopy(&m->rot, &FLD(hero, Vec, 0x90));
                m->f32 = 0x40;
                FLD(hero, Moby *, 0x7A4)->f31 = 1;
                FLD(hero, Moby *, 0x7A4)->f30 = 0;
                FLD(hero, Moby *, 0x7A4)->alpha = 0;
                FLD(hero, Moby *, 0x7A4)->f34 |= 0x800;
                func_002A0F48(FLD(hero, Moby *, 0x7A4));
                PlayMobySound(0, 0, FLD(hero, Moby *, 0x7A4));
            }
        }
        if (FLD(hero, Moby *, 0x7A4)) {
            Moby *source, *effect;
            FLD(hero, Moby *, 0x7A4)->alpha += FloatToInt(5.0f);
            if (FLD(hero, Moby *, 0x7A4)->alpha > 0x80) FLD(hero, Moby *, 0x7A4)->alpha = 0x80;
            effect = FLD(hero, Moby *, 0x7A4);
            source = FLD(hero, Moby *, 0x2290);
            qcopy(&effect->pos, &source->pos);
            qcopy(&effect->rot, &source->rot);
            func_002A0F48(effect);
        }
        H(float, 0xF8) = 0.0f;
        func_L00_002EE4D8(&H(Vec, 0xF0), &H(Vec, 0xF0), vec_length_xy(&H(Vec, 0xF0)) * 0.92f);
        hero_update_height_offset();
        goto finish;
    }

/* Probably swimming: Cross and Square pressure pitch the hero up and down, and bubbles and water
   ripples are emitted. */
case 0x32: case 0x33: case 0x34:
{
    float oldPitch,steer,minimumSteer,pitchChange,controllerScale,rate,maximumInput,steeringLimit;
    if (H(u32,0x2294)==0x34) {
        if (H(s32,0x1B8)>70) g_hero_state_machine_word=65535;
        snd_update_slot_object(5,H(void*,0x2290),15);actuator_play_pattern(22);
    } else {
        int slot=H(s32,0x2440);
        if (slot!=-1 && FLD(g_sound_state+slot*0x70, void *, 0x88)==H(void*,0x2290) &&
            FLD(g_sound_state+slot*0x70, u8, 0x74)) snd_stop_voice(slot);
        H(s32,0x2440)=-1;
    }
    if (H(s16,0xA4A)) {
        int count;
        FastDecTimer(HP(0xA4A));count=(s16)H(u16,0xA4A)>>2;
        if (count>8) count=8;
        EmitHeroRandomizedMotionEffects(count,0,0);
    }
    if (H(u32,0x2294)==0x32 && !H(s32,0xC2C) && H(float,0xC38)>0.0f && H(float,0xC38)<10.0f)
        EmitHeroRandomizedMotionEffects(4,1,0);
    if (H(u32,0x2294)==0x33 && H(s32,0x22A0)==0x34 && H(s32,0x1B8)<15)
        EmitHeroRandomizedMotionEffects((20-H(s32,0x1B8))/3+1,1,0);
    if (H(s32,0x2298)==1) {
        if (H(s32,0x1B8)==1) {
            part_emit_hero_dust_and_debris(3,16,0);
            if (g_water_surface)
                RippleDisturb(g_water_surface,g_water_l22_ripple_state,0,H(float,0x80),H(float,0x84),0.4f,-0.3f);
            H(u16,0xA4A)=70;
        }
        ++H(s32,0xA20);
        if (H(s32,0xA20)>40) H(s32,0x2298)=0;
    }
    {
        float horizontal=FLD(g_pad_state, float, 0x128), vertical=FLD(g_pad_state, float, 0x12C);
        maximumInput=horizontal<vertical?vertical:horizontal;
    }
    steeringLimit=0.011635531f;steeringLimit+=maximumInput*0.008726647f; /* retail max.s, not float-to-int/OR */
    steer=0.0f;
    minimumSteer=0.2f;
    if ((FLD(g_pad_state, u64, 0x1A0)&0xC0)==0x80 || H(s32,0x2298)==1) {
        steer=FLD(g_pad_state, float, 0x12C)*1.5f;
        if (steer>1.0f) steer=1.0f;
        if (steer<minimumSteer) steer=minimumSteer;
        if (FLD(g_pad_state, s32, 0x1DC)!=0x79) {
            ++H(s16,0xA42);H(s16,0xA40)=0;
            steer=(float)H(s16,0xA42)*0.025f+0.5f;
            if (steer>1.0f) steer=1.0f;
        }
        if (H(s32,0x2298)==1 && steer<0.35f) steer=0.35f;
        steer*=1.361357f;
    } else if (FLD(g_pad_state, u32, 0x1A0)&0x40) {
        steer=FLD(g_pad_state, float, 0x128)*1.5f;
        if (steer>1.0f) steer=1.0f;
        if (steer<minimumSteer) steer=minimumSteer;
        if (FLD(g_pad_state, s32, 0x1DC)!=0x79) {
            H(s16,0xA42)=0;++H(s16,0xA40);
            steer=(float)H(s16,0xA40)*0.025f+0.5f;
            if (steer>1.0f) steer=1.0f;
        }
        if ((float)H(s32,0x24C0)<1500.0f) steer=1.0f;
        steer*= -1.361357f;
    } else {
        H(s16,0xA40)=0;H(s16,0xA42)=0;
    }
    if (FLD(g_pad_state, u32, 0x1A0)&0x40) {
        ++H(s16,0xA4E);
        if (FLD(g_pad_state, float, 0x128)>0.75f) {
            if (++H(s16,0xA4C)>90) {
                if (g_progress_statistics.records[11].count < 0xFFFF) g_progress_statistics.records[11].count++;
            }
            {
                u32 clock = g_frame_counter;
                if (g_progress_statistics.records[11].time < clock) g_progress_statistics.records[11].time = clock;
                g_progress_statistics.records[11].levels = (g_progress_statistics.records[11].levels | (1 << g_current_map_index)) | 0x80000000;
            }
        } else H(s16,0xA4C)=0;
    } else {H(s16,0xA4E)=0;H(s16,0xA4C)=0;}

    if (FLD(g_pad_state, u32, 0x1A4)&0x40) {
        hero_ptr=(u8 *)g_hero_state;
        if ((s32)(g_frame_l22_counter-FLD(hero_ptr,u32,0xA54))<70) ++FLD(hero_ptr,s32,0xA50);
        FLD(hero_ptr,u32,0xA54)=g_frame_l22_counter;
    }
    if (H(s16,0xA4E)>70) H(s32,0xA50)=0;
    if (FLD(g_pad_state, u32, 0x1A0)&0x80) H(s32,0xA50)=0;
    if (H(u32,0x2294)==0x33) steer=0.0f;
    oldPitch=H(float,0x94);
    math_approach_with_velocity(HP(0x94),steer,HP(0xA28),0.015f,0.2f,steeringLimit, 0);
    pitchChange=fast_subtract_rotations(H(float,0x94),oldPitch);
    hero_resolve_stick_direction(1.0f, 0);hero_steer_heading(0,0.007f,0.08f,0.087266475f);
    H(float,0xA2C)=H(float,0x1A4);math_fast_float_d(HP(0xA34));
    if (H(s32,0x2298)==1) H(float,0x1B0)=0.10000001f;
    else if (H(u32,0x2294)==0x34) {
        if (FLD(g_pad_state, u32, 0x1A0)&10) H(float,0x1B0)=0.116666675f;
        else H(float,0x1B0)=0.04666667f;
    }
    else H(float,0x1B0)=0.050000004f;
    controllerScale=H(float,0x24B8);
    if (((FLD(g_pad_state, u32, 0x1A0)&0xC0) || H(s32,0x2298)==1) && H(float,0x24B8)<1.0f) controllerScale=1.0f;
    if (H(float,0x24B8)>0.15f) {
        float minimum=H(u32,0x2294)==0x34?0.4f:0.35f;
        if (controllerScale<minimum) controllerScale=minimum;
    }
    if (H(u32,0x2294)!=0x34 || !(FLD(g_pad_state, u32, 0x1A0)&10)) H(float,0x1B0)*=controllerScale;
    if (math_fast_float_d(HP(0xA30))) {

        int low,high,roll_percent;
        moby_transform_joint_to_world(H(void*,0x2290),4,&workspace.state_32.position);
        *(U128 *)&workspace.state_32.lateral = 0; workspace.state_32.lateral.x = 0.4f;
        matrix_mul_vec3(&workspace.state_32.lateral,&workspace.state_32.lateral,H(u8*,0x2290)+0xC0);
        FastVecAdd(&workspace.state_32.position,&workspace.state_32.position,&workspace.state_32.lateral);
        qcopy(&workspace.state_32.velocity, &H(Vec4,0x110));
        vec_scale_to_length(&workspace.state_32.lateral,&workspace.state_32.lateral,0.025000002f);
        FastVecAdd(&workspace.state_32.velocity,&workspace.state_32.velocity,&workspace.state_32.lateral);workspace.state_32.velocity.z+=0.033333335f;
        part_spawn_bubble(&workspace.state_32.position,&workspace.state_32.velocity,25200.0f,-1.0f);
        roll_percent=math_random_int_below(100);
        if ((float)roll_percent<40.0f) H(s32,0xA30)=math_random_int_range(4,11);
        else H(s32,0xA30)=math_random_int_range(40,90);
    }
    if (H(u32,0x2294)==0x34) {
        u8 *attachment;
        if (FastDecTimer(HP(0xA38)) && (attachment=H(u8*,0x1310)) && *(s16*)(attachment+0xAA)==0x261 /* moby class 609 */) {
            int i;
            for(i=0;i<4;++i) {

                float bubble_size;
                moby_transform_joint_to_world(attachment,i%2,&workspace.state_32.position);
                *(U128 *)&workspace.state_32.lateral = 0; workspace.state_32.lateral.x = -0.15f;
                matrix_mul_vec3(&workspace.state_32.lateral,&workspace.state_32.lateral,H(u8*,0x2290)+0xC0);
                FastVecAdd(&workspace.state_32.position,&workspace.state_32.position,&workspace.state_32.lateral);
                workspace.state_32.position.x+=math_random_float_range(0.0f,0.03f);
                workspace.state_32.position.y+=math_random_float_range(0.0f,0.03f);
                workspace.state_32.position.z+=math_random_float_range(0.0f,0.03f);
                qcopy(&workspace.state_32.velocity, &H(Vec4,0x110));
                vec_add_offset(&workspace.state_32.velocity,&workspace.state_32.velocity,-0.012500001f,H(float,0x98),H(float,0x94));
                H(s16,0xA38)=FloatToInt((0.116666675f-H(float,0x1B4))*42.85714f);
                bubble_size=math_random_float_range(6300.0f,9450.0f);
                part_spawn_bubble(&workspace.state_32.position,&workspace.state_32.velocity,bubble_size,-1.0f);
            }
        }
    }
    if (H(u32,0x2294)==0x34) hero_approach_speed(0.003611111f,0.0022222223f);
    else hero_approach_speed(0.0019444445f,0.0011111111f);
    {
        float angle=FastAddRotations(-H(float,0x94),0.0f);
        if (H(u32,0x2294)==0x34) vec_build_spherical_offset(HP(0xF0),H(float,0x1B4),H(float,0x98),angle);
        else if (H(u32,0x2294)==0x32) {
            float speed=H(float,0x1B4)*math_blend_table_entries_by_clock(g_hero_speed_blend_table,30)*5.0f;
            if (H(s32,0x22A0)==0x34 && H(s32,0x1B8)<15 && speed<0.075f) speed=0.075f;
            vec_build_spherical_offset(HP(0xF0),speed,H(float,0x98),angle);
        } else if (H(u32,0x2294)==0x33) {
            float speed=FastVecLength(HP(0x160));
            if (H(s32,0x22A0)==0x34) ApproachValue(&speed,0.0f,0.0022222223f);
            else ApproachValue(&speed,0.0f,0.0011111111f);
            vec_scale_to_length(HP(0x160),HP(0x160),speed);qcopy(&H(Vec4,0xF0), &H(Vec4,0x160));
        }
        hero_slide_along_walls(0);
        rate=H(float,0xA2C)*math_fast_sin_or_cos_a(angle)*-7.0f;
    }
    math_approach_with_velocity(HP(0x90),rate,HP(0xA24),0.007f,0.17f,0.020362178f, 0);
    cam_set_limits_second(0.009f,0.22f);cam_set_limits_third(0.04f,0.2f);cam_set_limits_fourth(0.02f,0.2f);
    FLD(g_hero_tuning_block, float, 0x114)=pitchChange*47.0f;FLD(g_hero_tuning_block, float, 0x118)=rate*1.5f;FLD(g_hero_tuning_block, float, 0x110)=rate*1.4f;
    if (FLD(g_hero_tuning_block, float, 0x114)>0.8726647f) FLD(g_hero_tuning_block, float, 0x114)=0.8726647f;
    else if (FLD(g_hero_tuning_block, float, 0x114)< -0.8726647f) FLD(g_hero_tuning_block, float, 0x114)=-0.8726647f;
    FLD(g_hero_tuning_block, float, 0x364)=0.03f;FLD(g_hero_tuning_block, float, 0x368)=0.22f;
    FLD(g_hero_tuning_block, float, 0x324)=pitchChange*40.0f;FLD(g_hero_tuning_block, float, 0x328)=rate*1.1f;
    FLD(g_hero_tuning_block, float, 0x3D8)=rate*1.1f;FLD(g_hero_tuning_block, float, 0x3D4)=pitchChange*40.0f;
    FLD(g_hero_tuning_block, float, 0x414)=0.03f;FLD(g_hero_tuning_block, float, 0x418)=0.22f;
    goto finish;
}


case 0x73:
{
    s32 amount = 10 - H(s32, 0x1b8) / 3;
    float speed;
    if (8 < amount) amount = 8;
    EmitHeroRandomizedMotionEffects(amount, 0, 0);
    H(float, 0xf8) = 0.0f;
    speed = vec_length_xy(&H(Vec4, 0xf0));
    func_L00_002EE4D8(&H(Vec4, 0xf0), &H(Vec4, 0xf0), speed * 0.920000017f);
    hero_slide_along_walls(0);
    goto finish;
}



case 0x72:
{
    float speed;
    part_spawn_jittered_after_delay(15, 30);
    H(float, 0xf8) = 0.0f;
    speed = vec_length_xy(&H(Vec4, 0xf0));
    func_L00_002EE4D8(&H(Vec4, 0xf0), &H(Vec4, 0xf0), speed * 0.920000017f);
    hero_slide_along_walls(0);
    hero_update_height_offset();
    goto finish;
}



case 0x67:
case 0x7f:
{

    float speed = FastVecLength(&H(Vec4, 0x160));
    ApproachValue(&speed, 0.0f, 0.00111111114f);
    vec_scale_to_length(&H(Vec4, 0x160), &H(Vec4, 0x160), speed);
    qcopy(&H(Vec4, 0xf0), &H(Vec4, 0x160));
    if (math_fast_float_d(&H(s32, 0xa30)) == 2) {
        moby_transform_joint_to_world(H(u8 *, 0x2290), 4, &workspace.state_67.joint_position);
        *(U128 *)&workspace.state_67.offset = 0;
        workspace.state_67.offset.x = 0.400000006f;
        matrix_mul_vec3(&workspace.state_67.offset, &workspace.state_67.offset, H(u8 *, 0x2290) + 0xc0);
        FastVecAdd(&workspace.state_67.joint_position, &workspace.state_67.joint_position, &workspace.state_67.offset);
        qcopy(&workspace.state_67.projected_position, &H(Vec4, 0x110));
        vec_scale_to_length(&workspace.state_67.offset, &workspace.state_67.offset, 0.0250000022f);
        FastVecAdd(&workspace.state_67.projected_position, &workspace.state_67.projected_position, &workspace.state_67.offset);
        workspace.state_67.projected_position.z = workspace.state_67.projected_position.z + 0.0333333351f;
        part_spawn_bubble(&workspace.state_67.joint_position, &workspace.state_67.projected_position, 25200.0f, -1.0f);
        if (H(s32, 0x1b8) < 40) {
            H(s32, 0xa30) = math_random_int_range(2, 5);
            H(s32, 0xa30) = H(s32, 0xa30) + H(s32, 0x1b8) / 5;
        } else if (70 < H(s32, 0x1b8)) {
            H(s32, 0xa30) = math_random_int_range(10, 20);
        }
    }
    if (0.0f < H(float, 0xa3c)) H(float, 0xa3c) = 0.0f;
    ApproachValue(&H(float, 0xa3c), -0.0250000022f, 0.000416666677f);
    H(float, 0xf8) = H(float, 0xa3c);
    goto finish;
}



case 0x35: case 0x36:
{
    if (H(u32,0x2294)==0x36) part_spawn_jittered_after_delay(15,30);
    if (H(float,0x174)>0.025000002f) part_emit_hero_trail_spark(4,12);
    if (H(u32,0x2294)==0x35 && H(float,0x174)>0.016666668f) part_emit_hero_side_particles(0,1);
    if (H(s16,0xA4A)) {
        int count;
        --H(u16,0xA4A);count=(s16)H(u16,0xA4A)>>3;
        if (count>6) count=6;
        EmitHeroRandomizedMotionEffects(count,0,0);
    }
    H(float,0xC20)=0.6f;hero_resolve_stick_direction(0.050000004f, 0);
    if (!FLD(g_pad_state, int, 0x1D4) && H(float,0x1B0)<0.025000002f) H(float,0x1B0)=0.025000002f;
    hero_steer_heading(0,0.007f,0.08f,0.087266475f);math_fast_float_d(HP(0x798));
    if (H(u32,0x2294)==0x35) {
        float speed;
        if (FLD(g_pad_state, int, 0x1D4) && H(s32,0x798)) H(float,0x1B0)=0.050000004f;
        if (math_fabs(H(float,0x1A8))>0.78539824f) H(float,0x1B0)=0.0f;
        hero_approach_speed(0.0011111111f,0.0013888889f);
        speed=H(float,0x1B4)*math_blend_table_entries_by_clock(g_hero_speed_blend_table,30)*5.5f;
        H(float,0xF0)=math_fast_sin_or_cos_a(H(float,0x98))*speed;
        H(float,0xF4)=math_fast_sin_or_cos_b(H(float,0x98))*speed;H(float,0xF8)=0.0f;
    } else {H(float,0x1B4)=0.0f;vec_clear_128(HP(0xF0));}
    if (H(u32,0x2294)==0x35 && !H(s32,0xC2C) && H(float,0xC38)>0.0f && H(float,0xC38)<10.0f)
        EmitHeroRandomizedMotionEffects(4,1,0);
    hero_shrink_vector_by_amount(0.0011666666f);
    hero_slide_along_walls(0);hero_update_height_offset();
    goto finish;
}


case 0x85:
{
    u8 *attached = H(u8 *, 0x1830);
    qcopy(&H(Vec4, 0x80), (Vec4 *)(attached + 0x10));
    qcopy(&H(Vec4, 0x90), (Vec4 *)(attached + 0xf0));
    goto finish;
}



    case 0x86: {
        f32 t;
        FastVecScale(&workspace.mine.s00, &H(Vec, 0x2C0), -1.0f);
        t = 0.0f;
        if (H(float, 0x24B8) > 0.2f) t = -H(float, 0x1FB4) * 0.75f;
        math_spring_float_to_goal(&H(float, 0x7C0), &H(float, 0x7C4), t, 0.007f, 0.3f, 0.03f);
        FastVecScale(&workspace.mine.s10, &H(Vec, 0x0), H(float, 0x7C0));
        FastVecAdd(&workspace.mine.s00, &workspace.mine.s00, &workspace.mine.s10);
        vec_scale_to_length(&workspace.mine.s00, &workspace.mine.s00, 1.0f);
        hero_apply_reference_tilt_rotation(&workspace.mine.s00, &workspace.mine.s30, 0, 0.025f, 0.4f, 0.0f);
        H(float, 0x1B4) = 0.21666668f;
        vec_scale_to_length(&H(Vec, 0xF0), &H(Vec, 0x0), H(float, 0x1B4));
        cam_set_view_space_height(&H(Vec, 0xF0), &H(Vec, 0xF0), 0.0f);
        vec_clear_128(&workspace.mine.s00);
        workspace.mine.s00.f[1] = -H(float, 0x1FB0);
        matrix_mul_vec3(&H(Vec, 0x190), &workspace.mine.s00, &FLD(g_hero_l22_state_block, u8, 0x370));
        hero_steer_heading(0, 0.02f, 0.3f, 0.034906592f);
        goto finish;
    }

    case 0x2F: {
        s32 r = -1;
        s32 z = 0;
        if (H(u8, 0x1492)) hero_build_move_impulse(0.7f, 0.0f);
        else hero_build_move_impulse(0.5f, 0.033333335f);
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        hero_approach_speed(0.004916667f, 0.004916667f);
        vec_clear_128(&H(Vec, 0xF0));
        hero_shrink_vector_by_amount(0.004916667f);
        if (H(s16, 0x34E)) {
            hero_apply_mode_transform(&H(Vec, 0xF0), &H(Vec, 0x110), 0.0069444445f);
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform(&H(Vec, 0xF0), &H(Vec, 0xF0), 0.015000001f);
        }
        if (r != -1 && H(Moby *, 0x2290)->f42 != 0x36) {
            set_hero_animation(r, 0, (f32)z);
        } else if (H(Moby *, 0x2290)->f60 & 2) {
            if (H(Moby *, 0x2290)->f42 == 0x36) set_hero_animation(shop_get_entry_for_state(0), 0, 5.0f);
        }
        goto finish;
    }

    case 0x8A: case 0x8B:
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        H(float, 0x1B0) = 0.0f;
        hero_approach_speed(0.004916667f, 0.004916667f);
        vec_clear_128(&H(Vec, 0xF0));
        hero_shrink_vector_by_amount(0.004916667f);
        if (H(s16, 0x34E)) {
            hero_apply_mode_transform(&H(Vec, 0xF0), &H(Vec, 0x120), 0.0061111115f);
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform(&H(Vec, 0xF0), &H(Vec, 0xF0), 0.015000001f);
        }
        if (H(Moby *, 0xB10)) {
            H(float, 0x1A0) = mat_fast_helper_a(H(Moby *, 0xB10)->pos.f[0] - *(float *)(hero_moby + 0x10), H(Moby *, 0xB10)->pos.f[1] - *(float *)(hero_moby + 0x14));
            hero_steer_heading(0, 0.02f, 0.15f, 0.10471977f);
        }
        goto finish;

case 0x23:
{
    hero_try_surface_push_response(3.7f,0.0f,0.35f);
    H(float,0x1B0)=0.0f;
    hero_approach_speed(0.004916667f,0.004916667f);
    vec_clear_128(HP(0xF0));
    hero_shrink_vector_by_amount(0.004916667f);
    if (H(s16,0x34E)) {
        hero_apply_mode_transform(HP(0xF0),HP(0x120),0.0061111115f);
        hero_cancel_velocity_into_wall();
    } else hero_apply_mode_transform(HP(0xF0),HP(0xF0),0.015000001f);
    target_moby=H(u8*,0xAA4);
    { if (target_moby != 0) {
        H(float, 0x1a0) = mat_fast_helper_a(*(float *)(target_moby + 0x10) - *(float *)(hero_moby + 0x10),
                                     *(float *)(target_moby + 0x14) - *(float *)(hero_moby + 0x14));
        hero_steer_heading(0, 0.0199999996f, 0.150000006f, 0.104719773f);
    } goto finish; }
}


/* Probably being pulled to a grapple point: solves for the number of frames until the hero is
   1.9 units from the target. */
case 0x24:
{

    float bearing,firstRoot,secondRoot;
    qcopy(&workspace.state_24.targetPosition, H(u8*,0xAA4)+0x10);
    H(float,0xAB0)=fast_vec_dist(HP(0x80),&workspace.state_24.targetPosition);
    H(float,0xAAC)=60.0f;
    if (H(float,0xAA0)>0.0f) H(float,0xAAC)=H(float,0xAB0)/H(float,0x170);
    if (H(s32,0x2298)==0) {
        ApproachValue(HP(0xAA0),0.45000002f,0.022222223f);
        bearing=mat_fast_helper_a(*(float*)(H(u8*,0xAA4)+0x10)-*(float*)(hero_moby+0x10),
                              *(float*)(H(u8*,0xAA4)+0x14)-*(float*)(hero_moby+0x14));
        if (H(s32,0x3A0) && FastDiffRots(H(float,0x98),bearing)>1.5707964f)
            bearing=FastAddRotations(bearing,3.1415927f);
        H(float,0x1A0)=bearing;
        hero_steer_heading(0,0.03f,0.15f,0.12217307f);
    } else if (H(s32,0x2298)==1) ApproachValue(HP(0xAA0),0.0f,0.011666667f);
    if (math_solve_quadratic(&firstRoot,&secondRoot,-0.0058333334f,H(float,0xAA0),1.9f-H(float,0xAB0))>0 && firstRoot>0.0f) {
        H(s32,0x2298)=1;
        H(float,0xAAC)=firstRoot;
    }
    H(u16,0x226)=3;
    if (H(float,0xAAC)<20.0f) H(s32,0xAB4)=1;
    if (H(s32,0xAB4)) StepAngleTowardTarget(HP(0x94),0,0.0f,0.063995413f);
    else {
        float horizontal=vec_distance_xy(HP(0x80),&workspace.state_24.targetPosition);
        bearing=mat_fast_helper_a(horizontal,workspace.state_24.targetPosition.z-H(float,0x88));
        bearing=FastAddRotations(-bearing,1.5707965f);
        StepAngleTowardTarget(HP(0x94),0,bearing,0.10762865f);
    }
    bearing=FastAddRotations(H(float,0x98),-1.5707965f);
    workspace.state_24.offset.x=math_fast_sin_or_cos_a(bearing)*-0.57f;
    bearing=FastAddRotations(H(float,0x98),-1.5707965f);
    workspace.state_24.offset.y=math_fast_sin_or_cos_b(bearing)*-0.57f;
    workspace.state_24.offset.z=0.0f;
    FastVecAdd(&workspace.state_24.offset,&workspace.state_24.offset,HP(0x80));
    FastVecSub(&workspace.state_24.desired,H(u8*,0xAA4)+0x10,&workspace.state_24.offset);
    vec_scale_to_length(HP(0xF0),&workspace.state_24.desired,H(float,0xAA0));
    if (H(float,0xAAC)<30.0f) H(float,0xF8)-=(30.0f-H(float,0xAAC))*0.008055556f;
    goto finish;
}


    case 0x25:
        ApproachValue(&H(float, 0xABC), H(float, 0xAC0), 0.16666667f);
        qcopy(&H(Vec, 0xF0), &H(Vec, 0x110));
        FastVecScale(&H(Vec, 0xF0), &H(Vec, 0xF0), 0.9f);
        H(float, 0xF8) -= 0.004166667f;
        qcopy(&workspace.mine.s00, &H(Moby *, 0xAA4)->pos);
        H(float, 0xAB0) = fast_vec_dist(&H(Vec, 0x80), &workspace.mine.s00);
        FastVecAdd(&workspace.mine.s10, &H(Vec, 0x80), &H(Vec, 0xF0));
        FastVecSub(&workspace.mine.s30, &workspace.mine.s10, &workspace.mine.s00);
        vec_scale_to_length(&workspace.mine.s30, &workspace.mine.s30, H(float, 0xABC));
        FastVecAdd(&workspace.mine.s20, &workspace.mine.s00, &workspace.mine.s30);
        FastVecSub(&H(Vec, 0xF0), &workspace.mine.s20, &H(Vec, 0x80));
        goto finish;

    /* Probably swinging from a grapple point: the rope length is spring-driven, and half a
       pendulum period times the swing animation. */
    case 0x2B: {
        s32 below_anchor;
        f32 prev_vertical_velocity, yaw;

        if ((H(s32, 0xC28) & 2) && hero_moby[0x43] == 0x34) {
            set_hero_animation(0x35, 0xA, 12.0f);
            H(float, 0xC20) = 0.3f;
        }
        prev_vertical_velocity = H(float, 0xF8);
        if (H(Moby *, 0xAD4) && H(Moby *, 0xAD4)->pvars && *(s32 *)(H(Moby *, 0xAD4)->pvars + 0x34)) {
            yaw = H(Moby *, 0xAD4)->rot.f[2];
            if (FastDiffRots(yaw, H(float, 0x98)) > 90.0f) yaw = FastAddRotations(yaw, 3.1415927f);
            math_approach_with_velocity(&H(float, 0xAEC), yaw, &H(float, 0xAF8), 0.02f, 0.3f, 0.0f, 0);
        }
        H(float, 0x1A0) = H(float, 0xAEC);
        hero_steer_heading(0, 0.02f, 0.3f, 0.078539826f);
        FastVecSub(&workspace.mine2b.a, &H(Moby *, 0xAD4)->pos, &H(Vec, 0x80));
        vec_scale_to_length(&workspace.mine2b.a, &workspace.mine2b.a, 1.0f);
        if (workspace.mine2b.a.f[2] < 0.23f) workspace.mine2b.a.f[2] = 0.23f;
        vec_clear_128(&workspace.mine2b.e);
        workspace.mine2b.e.f[2] = H(float, 0x98);
        euler_to_matrix(workspace.mine2b.m1, &workspace.mine2b.e);
        matrix_from_basis_rows(workspace.mine2b.m2, workspace.mine2b.m1);
        transform_vector(&workspace.mine2b.a, &workspace.mine2b.a, workspace.mine2b.m2);
        workspace.mine2b.b.f[0] = -mat_fast_helper_a(square_root(workspace.mine2b.a.f[0] * workspace.mine2b.a.f[0] + workspace.mine2b.a.f[2] * workspace.mine2b.a.f[2]), workspace.mine2b.a.f[1]);
        workspace.mine2b.b.f[1] = mat_fast_helper_a(workspace.mine2b.a.f[2], workspace.mine2b.a.f[0]);
        math_approach_with_velocity(&H(float, 0x94), workspace.mine2b.b.f[1], &H(float, 0xA4), 0.04f, 0.2f, 0.15998854f, 0);
        math_approach_with_velocity(&H(float, 0x90), workspace.mine2b.b.f[0], &H(float, 0xA0), 0.04f, 0.2f, 0.15998854f, 0);
        below_anchor = H(float, 0x88) < H(Moby *, 0xAD4)->pos.f[2];

        if (H(s16, 0xADC)) {
            if (below_anchor && H(s32, 0x1B8) > 0x28 && H(float, 0x24B8) > 0.25f) {
                f32 push;
                hero_resolve_stick_direction(1.0f, 0);
                push = H(float, 0x24B8) * 0.0035f;
                if (push > 0.083333336f) push = 0.083333336f;
                workspace.mine2b.vB0.f[0] = math_fast_sin_or_cos_a(H(float, 0x1A0)) * push;
                workspace.mine2b.vB0.f[1] = math_fast_sin_or_cos_b(H(float, 0x1A0)) * push;
                workspace.mine2b.vB0.f[2] = 0.0f;
                FastVecAdd(&H(Vec, 0xF0), &H(Vec, 0xF0), &workspace.mine2b.vB0);
            }
            if (H(s16, 0xADC)) {
                if (vec_distance_xy(&H(Vec, 0x80), &H(Moby *, 0xAD4)->pos) < H(float, 0xAE0) * 1.57f || H(float, 0x31C) > 1.5f) {
                    hero_apply_mode_transform(&H(Vec, 0xF0), &H(Vec, 0x110), 0.011111111f);
                    if (H(s16, 0xAFE) && cam_get_view_space_height(&H(Vec, 0xF0)) > 0.0f) {
                        FastVecSub(&workspace.mine2b.vB0, &H(Vec, 0x80), &H(Moby *, 0xAD4)->pos);
                        hero_apply_mode_transform(&H(Vec, 0xF0), &H(Vec, 0xF0), 0.015833333f);
                    }
                }
                {
                f32 drag = FastVecLength(&H(Vec, 0xF0)) * 0.00025f;
                FastVecScale(&workspace.mine2b.vB0, &H(Vec, 0xF0), -1.0f);
                vec_scale_to_length(&workspace.mine2b.vB0, &workspace.mine2b.vB0, drag);
                }
                FastVecAdd(&H(Vec, 0xF0), &H(Vec, 0xF0), &workspace.mine2b.vB0);
            }
        }
        if (H(Moby *, 0xAD4) && H(Moby *, 0xAD4)->pvars) {
            f32 *limits = (f32 *)H(Moby *, 0xAD4)->pvars;
            f32 sp = FastVecLength(&H(Vec, 0xF0));
            if (limits[3] < sp) {
                ApproachValue(&sp, limits[3], 0.004166667f);

                vec_scale_to_length(&H(Vec, 0xF0), &H(Vec, 0xF0), sp);
            }
        }
        {
        f32 side = FastAddRotations(H(float, 0x98), -1.5707965f);
        workspace.mine2b.vD0.f[0] = math_fast_sin_or_cos_a(side) * 0.15f;
        workspace.mine2b.vD0.f[1] = math_fast_sin_or_cos_b(side) * 0.15f;
        }
        workspace.mine2b.vD0.f[2] = 0.0f;
        FastVecAdd(&workspace.mine2b.vD0, &workspace.mine2b.vD0, &H(Vec, 0x80));
        FastVecAdd(&workspace.mine2b.vB0, &workspace.mine2b.vD0, &H(Vec, 0xF0));
        FastVecSub(&workspace.mine2b.vC0, &workspace.mine2b.vB0, &H(Moby *, 0xAD4)->pos);
        vec_scale_to_length(&workspace.mine2b.vC0, &workspace.mine2b.vC0, H(float, 0xAE4));
        FastVecAdd(&workspace.mine2b.vB0, &H(Moby *, 0xAD4)->pos, &workspace.mine2b.vC0);
        FastVecSub(&H(Vec, 0xF0), &workspace.mine2b.vB0, &workspace.mine2b.vD0);
        {
        f32 previous = H(float, 0xAE4), change;
        math_spring_float_to_goal(&H(float, 0xAE4), &H(float, 0xAE8), H(float, 0xAE0), H(float, 0xB04), H(float, 0xB08), H(float, 0xB0C));
        change = H(float, 0xAE4) - previous;
        if (H(float, 0xAE4) < FastVecLength(&workspace.mine2b.vC0)) {
            vec_scale_to_length(&workspace.mine2b.vC0, &workspace.mine2b.vC0, change);
            FastVecAdd(&H(Vec, 0x80), &H(Vec, 0x80), &workspace.mine2b.vC0);
        }
        }
        if (H(s16, 0xAFE) && below_anchor) {
            f32 target = 0.23333335f;
            f32 sp = vec_length_xy(&H(Vec, 0xF0));
            if (sp < target) {
                math_spring_float_to_goal(&sp, &H(float, 0xAF4), target, 0.047f, 0.3f, 0.0f);

                workspace.mine2b.vB0.f[0] = math_fast_sin_or_cos_a(H(float, 0xAEC)) * H(float, 0xAF4);
                workspace.mine2b.vB0.f[1] = math_fast_sin_or_cos_b(H(float, 0xAEC)) * H(float, 0xAF4);
                workspace.mine2b.vB0.f[2] = 0.0f;
                FastVecAdd(&H(Vec, 0xF0), &H(Vec, 0xF0), &workspace.mine2b.vB0);
            }
        }
        if (H(s16, 0xADC) && H(s16, 0x34E)) {
            if ((prev_vertical_velocity < 0.0f && H(float, 0xF8) > 0.0f) || H(s16, 0xAFC)) {
                s32 c;
                f32 s;
                H(s16, 0xAFE) = 0;
                s = square_root(H(float, 0xAE0) / H(float, 0xAF0)) * 3.1415927f;
                if (H(s16, 0xAFC)) {
                    c = H(s16, 0xAFC) == 1;
                } else {
                    workspace.mine2b.vB0.q = H(U128, 0x110);

                    c = hero_get_speed_along_forward(&workspace.mine2b.vB0) > 0.0f;
                }
                if (c) {
                    if (hero_moby[0x43] != 0x35) {
                        set_hero_animation(0x35, 6, 17.0f);
                        H(s16, 0xAFC) = 1;
                        goto finish;
                    }
                    if (H(Moby *, 0x2290)->f42 == H(Moby *, 0x2290)->f43) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, s, 0.5f, -1.0f);
                        H(s16, 0xAFC) = 0;
                    }
                } else {
                    if (hero_moby[0x43] != 0x35) {
                        set_hero_animation(0x35, 0x15, 9.0f);
                        H(s16, 0xAFC) = 2;
                        goto finish;
                    }
                    if (H(Moby *, 0x2290)->f42 == H(Moby *, 0x2290)->f43) {
                        AdjustHeroAnimationSpeedForTargetFrame(12.0f, s, 0.5f, -1.0f);
                        H(s16, 0xAFC) = 0;
                    }
                }
            }
        }
        goto finish;
    }

case 20:
{
    float distance, limit, magnitude;
    int accelerate, settle;
    if (H(int, 0xC2C) || H(float, 0xC38) < (float)g_hero_anim_records[H(s16, 0xBFC)].f[6]) H(u8, 0x1239) = 2;
    H(float, 0x1B0) = 0.0f;
    if (H(u8, 0x1492)) {
        if (H(void *, 0xBE4)) {
            float range = vec_distance_xy(HP(0x80), H(u8 *, 0xBE4) + 16);
            int boost = H(u8, 0x1496) || H(u8, 0x149B) || H(u8, 0x1495);
            if ((range > 2.0f && range < 5.0f) || boost) H(float, 0x1B0) = 0.075f;
            hero_approach_speed(0.0011111111f, 0.0011111111f);
            H(float, 0xF0) = math_fast_sin_or_cos_a(H(float, 0x98)) * H(float, 0x1B4);
            H(float, 0xF4) = math_fast_sin_or_cos_b(H(float, 0x98)) * H(float, 0x1B4);
        } else {
            hero_approach_speed(0.00055555557f, 0.00055555557f);
            cam_set_view_space_vector_length(HP(0xF0), HP(0xF0), H(float, 0x1B4));
        }
    } else {
        accelerate = (H(u64, 0x1490) & 0x00FFFF0000000000ULL) || H(u8, 0x149B) || H(float, 0x31C) > 4.0f;
        if (H(void *, 0xBE4)) {
            FastVecSub(&workspace.state_14.delta, H(u8 *, 0xBE4) + 16, HP(0x80));
            distance = cam_get_view_space_vector_length(&workspace.state_14.delta);
            if ((distance > 2.0f && distance < 5.0f) || accelerate) H(float, 0x1B0) = 0.075f;
            hero_approach_speed(0.0069444445f, 0.0069444445f);
            vec_scale_to_length(&workspace.state_14.u.movement, HP(0x0), H(float, 0x1B4));
            cam_set_view_space_vector_length(HP(0xF0), HP(0xF0), 0.0f);
            FastVecAdd(HP(0xF0), HP(0xF0), &workspace.state_14.u.movement);
        } else {
            if (accelerate && H(int, 0x1B8) < 70) H(float, 0x1B0) = 0.075f;
            hero_approach_speed(0.004166667f, 0.004166667f);
            cam_set_view_space_vector_length(HP(0xF0), HP(0xF0), H(float, 0x1B4));
        }
    }
    if (H(int, 0xBE8) || H(void *, 0xBE4)) {
        H(float, 0x1A0) = H(float, 0xBEC);
        qcopy(&H(Vec4, 0x190), &H(Vec4, 0xBC0));
        hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
    } else if (H(float, 0xC38) < 25.0f) hero_l00_select_aim_target(8.0f, 1.0471977f, 1.0471977f);
    limit = 0.12833333f;
    if (H(float, 0x31C) > 2.25f) limit = 0.064166665f;
    else if (H(float, 0x31C) > 1.8f) limit = 0.0898333266f;
    if (!H(int, 0xC2C) && H(float, 0xC38) > 23.5f && H(float, 0x118) < 0.0f && H(s16, 0x34E)) {


        qcopy(&workspace.state_14.delta, &H(Vec4, 0x80));
        hero_apply_mode_transform_reversed(&workspace.state_14.delta, &workspace.state_14.delta, -0.5f);
        vec_scale_to_length(&workspace.state_14.force, HP(0x0), 2.0f);
        make_hit_descriptor(workspace.state_14.u.contact, H(void *, 0x2290), 0x10000, 2.0f, &workspace.state_14.force);
        *(float *)(workspace.state_14.u.contact + 12) = 5627.9248f;
        workspace.state_14.u.contact[24] = 0;
        workspace.state_14.u.contact[25] = 1;
        *(u16 *)(workspace.state_14.u.contact + 26) = 71;
        coll_process_hit(&workspace.state_14.delta, 0x10, 0.4f, H(void *, 0x2290), workspace.state_14.u.contact);
    }
    if (math_is_below_plane_within_depth(25.7f)) {
        actuator_play_pattern(25);
        H(u16, 0x1FA) = 50;
        if (g_hero_override_flag) {
            FLD(g_hero_l22_state_block, float, 0x180) = 0.1f;
            FLD(g_hero_l22_state_block, int, 0x188) = 30;
            H(u16, 0x224) = 35;
            FLD(g_hero_l22_state_block, int, 0x16C) = 0;
        }
    }
    settle = 14;
    if (H(int, 0x1B8) < 9) {
        magnitude = cam_get_view_space_height(HP(0xF0));
        ApproachValue(&magnitude, limit, 0.041666668f);
        cam_set_view_space_height(HP(0xF0), HP(0xF0), magnitude);
    } else if (H(int, 0x1B8) > settle) {
        float speed;
        hero_apply_mode_transform(HP(0xF0), HP(0xF0), 0.036111113f);
        if (cam_get_view_space_height(HP(0xF0)) < 0.0f) H(float, 0xC00) = 1.0f;
        shared_speed = -0.6166667f;
        if (g_hero_flag_a) shared_speed = -1.1666667f;
        if (cam_get_view_space_height(HP(0xF0)) < shared_speed) cam_set_view_space_height(HP(0xF0), HP(0xF0), shared_speed);
    }
    goto finish;

}


case 21: case 131:
{
    float angle, correction, speed, heading;
    int steer, locked;
    H(float, 0x1B0) = 0.0f;
    if (H(int, 0xC2C) || H(float, 0xC38) < (float)g_hero_anim_records[H(s16, 0xBFC)].f[6]) H(u8, 0x1239) = 2;
    locked = H(int, 0x22A0) == 1 && H(int, 0x22A8) >= 21;
    if (!locked) {
        if (H(int, 0xBE8) || H(void *, 0xBE4)) {
            int sharp = 0;
            if (H(u8, 0x22C3)) {
                angle = hero_get_direction_angle_delta(HP(0xBC0), 0);
                correction = hero_get_direction_angle_delta(HP(0xBC0), 1);
            } else {
                angle = fast_subtract_rotations(H(float, 0xBEC), H(float, 0x98));
                correction = math_shortest_angle_delta(H(float, 0xBEC), 1, H(float, 0x98));
            }
            if (correction < 4.3633237f) sharp = 1;

            if (angle > 0.0f) H(float, 0xC20) = 1.0f / (correction + 1.0f);
            H(float, 0x1A0) = H(float, 0xBEC);
            qcopy(&H(Vec4, 0x190), &H(Vec4, 0xBC0));
            if (sharp) hero_steer_heading(1, 0.057f, 0.2f, 0.2821616f);
            else hero_steer_heading(0, 0.057f, 0.2f, 0.2821616f);

        } else {
            steer = 1;
            if (H(u32, 0x2294) == 131 && H(int, 0x1B8) > 11) steer = 0;
            else if (!H(int, 0xC2C) && H(float, 0xC38) > 6.0f) steer = 0;
            if (steer) {
                if (H(u32, 0x2294) == 21) hero_l00_select_aim_target(14.0f, 0.52359885f, 0.78539824f);
                else UpdateHeroAimTarget(64.0f, 0.17453295f, 0.3490659f);
            }
        }
    }
    if (!H(int, 0xC2C) && H(u8 *, 0x2290)[0x43] == 26 && math_is_below_plane_within_depth(33.0f)) {
        if (H(u8, 0x1492) && H(float, 0x170) < 0.033333335f) {
            H(float, 0xF0) += math_fast_sin_or_cos_a(H(float, 0x98)) * 0.021666666f;
            H(float, 0xF4) += math_fast_sin_or_cos_b(H(float, 0x98)) * 0.021666666f;
            qcopy(&H(Vec4, 0x140), &H(Vec4, 0xF0));
        }
        if (H(u32, 0x2294) == 21) hero_setup_attached_object_transform();
    }
    if (H(u8, 0x1492)) {
        if (math_is_below_plane_within_depth(84.0f)) {
            speed = 0.041666668f;
            heading = FastAddRotations(H(float, 0x98), 3.1415927f);
            if (g_pad_pressed_flags & 8) speed = 0.050000004f;
            H(float, 0xF0) += math_fast_sin_or_cos_a(heading) * speed;
            H(float, 0xF4) += math_fast_sin_or_cos_b(heading) * speed;
            qcopy(&H(Vec4, 0x140), &H(Vec4, 0xF0));
        }
        { hero_steer_reference_point(); goto finish; }
    }
    hero_approach_speed(0.010277778f, 0.007777778f);
    hero_compute_push_direction(99999.0f);
    if (H(s16, 0x34E)) {
        hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0x130), 0.0069444445f);
    } else hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0xf0), 0.0150000006f);
    goto finish;
}


case 19:
{
    unsigned char *animation;
    int steer;
    float distance, excess, scaled, radius, limit, angle, magnitude, rate, offset;
    if (H(int, 0xC2C) || H(float, 0xC38) < (float)g_hero_anim_records[H(s16, 0xBFC)].f[8]) H(u8, 0x1239) = 2;
    if (H(u8, 0x1492)) { hero_steer_reference_point(); goto finish; }
    animation = (unsigned char *)&g_hero_anim_records[H(s16, 0xBFC)];
    H(float, 0x1B0) = 0.0f;
    if (H(void *, 0xBE4) && H(int, 0x1B8) < 4) {
        distance = vec_distance_xy(H(u8 *, 0xBE4) + 16, HP(0x80));
        if (g_hero_flag_a) distance = fast_vec_dist(H(u8 *, 0xBE4) + 16, HP(0x80));
        distance -= 0.5f;
        if (distance < 0.0f) distance = 0.0f;
        if (*(int *)(animation + 4) == 0) { offset = 0.75f; radius = 0.8f; limit = 4.0f; }
        else if (*(int *)(animation + 4) == 1) { offset = 0.6f; radius = 1.7f; limit = 4.0f; }
        else { offset = 1.3f; radius = 1.7f; limit = 1.9f; }
        excess = distance - offset;
        if (math_fabs(excess) < radius + 3.0f) {
            scaled = excess * 1.1111112f;
            if (scaled > limit) scaled = limit;
            if (scaled > 1.0f) H(float, 0xBF4) = scaled;
        }
    }
    switch (*(int *)(animation + 4)) {
    case 0:
        if (H(float, 0xC38) < 18.0f) H(float, 0x1B0) = H(float, 0xBF4) * 0.07333334f;
        break;
    case 1:
        if (H(int, 0xC2C) || H(float, 0xC38) < 9.0f) {
            if (H(float, 0xC38) > 8.0f) H(float, 0x1B0) = H(float, 0xBF4) * 0.050000004f;
            else if (H(float, 0xC38) > 7.0f) H(float, 0x1B0) = H(float, 0xBF4) * 0.075f;
            else H(float, 0x1B0) = H(float, 0xBF4) * 0.095f;
        }
        break;
    case 2:
        if (H(int, 0xC2C) || H(float, 0xC38) < 12.0f) H(float, 0x1B0) = H(float, 0xBF4) * 0.06166667f;
        break;
    }
    ApproachValue(HP(0xC20), 1.0f, 0.2f);
    if (H(int, 0xBE8) || H(void *, 0xBE4)) {
        if (H(u8, 0x22C3)) angle = hero_get_direction_angle_delta(HP(0xBC0), 0);
        else angle = fast_subtract_rotations(H(float, 0xBEC), H(float, 0x98));
        magnitude = math_fabs(angle);
        if (*(int *)(animation + 4) == 1 && angle > 0.0f) H(float, 0xC20) = 1.0f / (magnitude + 1.0f);
        H(float, 0x1A0) = H(float, 0xBEC);
        qcopy(&H(Vec4, 0x190), &H(Vec4, 0xBC0));
        hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
    } else {
        steer = 1;
        if (*(int *)(animation + 4) == 1 && !H(int, 0xC2C) && H(float, 0xC38) > 7.0f) steer = 0;
        if (steer) hero_l00_select_aim_target(5.0f, 0.78539824f, 0.78539824f);
    }
    hero_approach_speed(0.010277778f, 0.007777778f);
    if (H(int, 0xBE8)) {
        if (H(u8, 0x22C3)) hero_set_push_direction(HP(0xBC0));
        else hero_compute_push_direction(H(float, 0xBEC));
    } else hero_compute_push_direction(99999.0f);
    if (H(s16, 0x34E)) hero_apply_mode_transform(HP(0xF0), HP(0x130), 0.0069444445f);
    else hero_apply_mode_transform(HP(0xF0), HP(0xF0), 0.015000001f);
    hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
    goto finish;
}


case 0x77:
    ApproachValue(&H(float, 0x1b4), 0.0f, 0.00666666683f);
    if (g_hero_flag_a) {
        vec_scale_to_length(&H(Vec4, 0xf0), &H(Vec4, 0xbd0), H(float, 0x1b4));
        if (0.0f < H(float, 0x31c))
            hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0x130), 0.0069444445f);
        else cam_set_view_space_height(&H(Vec4, 0xf0), &H(Vec4, 0xf0), 0.0f);
        FastVecScale(&H(Vec4, 0x190), &H(Vec4, 0xbd0), -1.0f);
    } else {
        H(float, 0xf0) = math_fast_sin_or_cos_a(H(float, 0xbf0)) * H(float, 0x1b4);
        H(float, 0xf4) = math_fast_sin_or_cos_b(H(float, 0xbf0)) * H(float, 0x1b4);
        if (0.0f < H(float, 0x31c)) H(float, 0xf8) = H(float, 0x128) - 0.0069444445f;
        else H(float, 0xf8) = 0.0f;
        H(float, 0x1a0) = FastAddRotations(H(float, 0xbf0), 3.14159274f);
    }
    hero_steer_heading(0, 0.0500000007f, 0.200000003f, 0.282161593f);
    goto finish;



case 0x1F:
{
    s32 start, fade, mode;
    if (H(s32,0xBE8) || H(s32,0xBE4)) {
        H(float,0x1A0)=H(float,0xBEC);
        hero_steer_heading(0,0.05f,0.2f,0.28216159f);
    } else if (H(s32,0x1B8)<4) hero_l00_select_aim_target(11.0f,0.87266469f,-1.0f);
    H(float,0x1B0)=0.0f;
    start = 10;
    fade = 18;
    if (H(s32,0x1B8)>start && H(s32,0x1B8)<18) H(float,0x1B0)=0.3f;
    if (H(s32,0x1B8)==8 && H(float,0x184)<0.33333334f) {
        level_init_pending_slot(H(void*,0x2290),HP(0x18E0));
        level_append_record_to_table(HP(0x18E0),48,2,0.0f);
        level_append_record_to_table(HP(0x18E0),23,4,0.0f);
        level_append_record_to_table(HP(0x18E0),12,6,0.0f);
    }
    mode = H(s32,0x1B8)>fade?5:0;
    moby_update_transform_history_followers(HP(0x18E0),mode);
    if (H(u8,0x1492)) {
        if (H(s32,0x1B8)>start && H(s32,0x1B8)<17 && H(float,0x178)<0.14166668f) {
            H(float,0xF0)+=math_fast_sin_or_cos_a(H(float,0x98))*0.020000001f;
            H(float,0xF4)+=math_fast_sin_or_cos_b(H(float,0x98))*0.020000001f;
            qcopy(&H(Vec4,0x140), &H(Vec4,0xF0));
        }
        hero_steer_reference_point();
    } else {
        if (H(s32,0x1B8)>start) hero_approach_speed(0.052777778f,0.025f);
        if (H(s32,0xBE8)) hero_compute_push_direction(H(float,0xBEC));
        else hero_compute_push_direction(99999.0f);
    }
    {
        u8 *target;
        if (H(u32,0x2294)==0x1F && H(s32,0x1B8)>start && H(s32,0x1B8)<22 && (target=H(u8*,0x1220))) {


            float angle;
            int hit;
            workspace.state_1f.impulse.x=math_fast_sin_or_cos_a(H(float,0x98))*2.0f;
            workspace.state_1f.impulse.y=math_fast_sin_or_cos_b(H(float,0x98))*2.0f;
            workspace.state_1f.impulse.z=1.3f;
            make_hit_descriptor(workspace.state_1f.query,H(void*,0x2290),0x30000,3.0f,&workspace.state_1f.impulse);
            *(float*)(workspace.state_1f.query+12)=5627.9248f;
            workspace.state_1f.query[25]=3;
            workspace.state_1f.query[24]=0;
            angle=H(float,0x98);
            *(u16*)(workspace.state_1f.query+26)=*(u16*)(target+0xAA);
            workspace.state_1f.point.x=math_fast_sin_or_cos_a(angle)*0.8f;
            workspace.state_1f.point.y=math_fast_sin_or_cos_b(angle)*0.8f;
            workspace.state_1f.point.z=0.55f;
            FastVecAdd(&workspace.state_1f.point,&workspace.state_1f.point,HP(0x80));
            hit=coll_process_hit(&workspace.state_1f.point,0,0.8f,target,workspace.state_1f.query);
            part_emit_effects_at_nearby_mobys(target,hit);
            angle=FastAddRotations(H(float,0x98),-0.87266469f);
            workspace.state_1f.point.x=math_fast_sin_or_cos_a(angle)*0.8f;
            workspace.state_1f.point.y=math_fast_sin_or_cos_b(angle)*0.8f;
            workspace.state_1f.point.z=0.55f;
            FastVecAdd(&workspace.state_1f.point,&workspace.state_1f.point,HP(0x80));
            hit=coll_process_hit(&workspace.state_1f.point,0,0.8f,H(void*,0x2290),workspace.state_1f.query);
            part_emit_effects_at_nearby_mobys(target,hit);
            angle=FastAddRotations(H(float,0x98),0.87266469f);
            workspace.state_1f.point.x=math_fast_sin_or_cos_a(angle)*0.8f;
            workspace.state_1f.point.y=math_fast_sin_or_cos_b(angle)*0.8f;
            workspace.state_1f.point.z=0.55f;
            FastVecAdd(&workspace.state_1f.point,&workspace.state_1f.point,HP(0x80));
            hit=coll_process_hit(&workspace.state_1f.point,0,0.8f,target,workspace.state_1f.query);
            part_emit_effects_at_nearby_mobys(target,hit);
        }
    }
    if (H(s32,0x1B8)>10) hero_try_surface_push_response(3.7f,0.0f,0.35f);
    hero_slide_along_walls(1);
    if (H(s16,0x34E)) { hero_apply_mode_transform(&H(Vec4, 0xf0), HP(0x120), 0.0061111115f); hero_cancel_velocity_into_wall(); goto finish; }
    hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0xf0), 0.0150000006f); goto finish;
}


case 0x22:
{
    H(float,0x1B0)=0.0f;
    if (H(s32,0xBE8)) {
        H(float,0x1A0)=H(float,0xBEC);
        qcopy(&H(Vec4,0x190), &H(Vec4,0xBC0));
        hero_steer_heading(0,0.04f,0.2f,0.28216159f);
    } else hero_l00_select_aim_target(11.0f,0.87266469f,-1.0f);
    hero_approach_speed(0.008333334f,0.009722223f);
    hero_compute_push_direction(99999.0f);
    if (H(s16, 0x34E)) { hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0x110), 0.015000001f); hero_cancel_velocity_into_wall(); goto finish; }
    hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0xf0), 0.0150000006f); goto finish;
}


    /* Probably running on the ground, including skids and sharp turns. */
    case 2: case 0x70: {
        s32 c = 0;
        f32 k, lim, m, heading;
        if (H(u8, 0x1494) && H(float, 0x24C4) < 0.25f) c = 1;
        if (H(u8, 0x22B9) || c) {
            if (H(float, 0x174) > 0.016666668f) part_emit_hero_side_particles(0, 2);
            if (H(float, 0x174) > 0.008333334f) part_emit_hero_trail_spark(2, 4);
            EmitHeroRandomizedMotionEffects(5, 2, 0);
        }
        if (H(s16, 0x1454) == 0) {
            if (H(float, 0x174) < 0.028333336f) {
                H(u8, 0x40C) = 1;
                if (math_fabs(H(float, 0x1A8)) > 2.0943954f && H(float, 0x24B8) == 1.0f) H(u8, 0x40F) = 1;
            }
            heading = ReadPadFloatHistory(1);
            if (FastDiffRots(heading, ReadPadFloatHistory(7)) > 1.9198624f && math_fabs(H(float, 0x1A8)) > 1.2217306f && H(float, 0x24B8) == 1.0f) {
                H(u8, 0x40F) = 1;
                H(u8, 0x40C) = 1;
            }
            if (math_fabs(H(float, 0x1A8)) < 0.087266475f) H(u8, 0x40C) = 0;
        }
        if (H(u8, 0x40F) && math_fabs(H(float, 0x1A8)) < 0.06981318f) H(u8, 0x40F) = 0;
        if (H(float, 0x24B8) < 0.2f) {
            if (H(s32, 0x410)) H(u8, 0x40F) = 1;
            H(float, 0x1B0) = 0.0f;
            qcopy(&H(Vec, 0x190), &H(Vec, 0x3F0));
            H(float, 0x1A0) = H(float, 0x408);
        } else {
            hero_update_target_speed();
            if (hero_slot_item_id(0) == 10 && (H(float, 0x24BC) == 1.0f || H(s32, 0x410)) && !H(u8, 0x22BA)) {
                qcopy(&H(Vec, 0x3F0), &H(Vec, 0x190));
                H(s32, 0x410) = 1;
                H(float, 0x408) = H(float, 0x1A0);
            } else {
                qcopy(&H(Vec, 0x3F0), &H(Vec, 0x0));
                H(float, 0x408) = H(float, 0x98);
            }
        }
        if (H(float, 0xA70) > 0.0f) {
            Vec *impulse = &H(Vec, 0xA60);
            hero_build_move_impulse(0.7f, 0.0f);
            workspace.mine.s00.q = impulse->q;
            H(float, 0x1B0) += hero_get_speed_along_forward(&workspace.mine.s00);
            if (H(float, 0x1B0) < 0.011666667f) H(float, 0x1B0) = 0.011666667f;
            vec_clear_128(impulse);

        }
        k = 1.0f;
        if (H(s16, 0x1454)) {
            hero_update_turn_from_anim();
        } else {
            H(float, 0x1458) = H(float, 0x98);
            qcopy(&H(Vec, 0x1440), &H(Vec, 0x0));
            if (H(s32, 0x2298) == 1 && !H(u8, 0x40F) && !H(u8, 0x22BA)) {
                hero_steer_heading(0, 0.02f, 0.17f, 0.16580631f);
            } else {
                f32 turn = math_fabs(H(float, 0x1A8));
                if ((H(float, 0x24B8) < 0.9f || (H(u8, 0x22BA) && !H(u8, 0x40F))) && turn > 0.78539824f) k = 0.0f;
                hero_set_turn_rates();
            }
        }
        hero_apply_mode_pose_offsets();
        UpdateHeroLeanAndSwayParameters();
        if (H(u8, 0x40F)) {
            f32 cap = 0.09916667f - math_fabs(H(float, 0x1A8)) * 0.029178405f;
            if (cap < 0.0f) cap = 0.0f;
            if (cap < H(float, 0x1B0)) H(float, 0x1B0) = cap;
        }
        m = k * 0.005f;
        lim = 0.0055555557f;
        if (H(u8, 0x40F)) {
            f32 scale = 2.617994f - H(float, 0x1A8);
            if (scale > 1.0f) scale = 1.0f;
            if (scale < 0.2f) scale = 0.2f;
            H(float, 0x1B0) *= scale;
            lim = 0.004722222f;
        }
        {
        f32 angle = math_fabs(H(float, 0x1A8));
        if (H(float, 0x24B8) < 0.75f && angle > 0.6108653f) {
            f32 slow = 1.0f - angle * 0.4f;
            if (slow < 0.0f) slow = 0.0f;
            H(float, 0x1B0) *= slow;
        }
        }
        hero_approach_speed(m, lim);
        if (H(u8, 0x40C) || H(s16, 0x1454)) {
            if (!H(u8, 0x22C3)) {
                if (H(s16, 0x1454)) hero_compute_push_direction(H(float, 0x1458));
                else hero_compute_push_direction(H(float, 0x1A0));
            } else {
                if (H(s16, 0x1454)) hero_set_push_direction(&H(Vec, 0x1440));
                else hero_set_push_direction(&H(Vec, 0x190));
            }
        } else {
            hero_compute_push_direction(99999.0f);
        }
        hero_slide_along_walls(1);
        if (H(s16, 0x214)) hero_try_surface_push_response(5.0f, 0.2f, 0.35f);
        if (H(s16, 0x34E)) {
            hero_apply_mode_transform(&H(Vec, 0xF0), &H(Vec, 0x130), 0.0069444445f);
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform(&H(Vec, 0xF0), &H(Vec, 0xF0), 0.015000001f);
        }
        goto finish;
    }

case 0x7b:
{

    float turn, lean;
    s32 hits, i;
    snd_update_slot_object(4, H(u8 *, 0x2290), 13);
    hero_resolve_stick_direction(1.0f, 0);
    H(float, 0x1b0) = 0.191666678f;
    pad_clamp_stick_to_unit_range(&workspace.state_7b.local, &H(Vec4, 0x9f0), 0.170000002f);
    { float t = workspace.state_7b.local.x * 0.0203621779f; turn = H(float, 0x24b8) * t; }
    if (g_hero_flag_a == 0 && H(s32, 0x1b8) < 60) {
        turn = turn * 0.100000001f;
        H(float, 0x1b0) = 0.5f;
    }
    if (0.200000003f < H(float, 0x24b8)) hero_rotate_matrix(0.0f, 0.0f, turn);
    hero_approach_speed(0.027777778f, 0.00416666688f);
    hero_compute_push_direction(99999.0f);
    if (g_hero_flag_a) {
        qcopy(&workspace.state_7b.target_position, &H(Vec4, 0x2d0));
        hero_apply_mode_transform_reversed(&workspace.state_7b.target_position, &workspace.state_7b.target_position, 0.170000002f);
        vec_spring_to_target(&H(Vec4, 0x80), &workspace.state_7b.target_position, &H(float, 0xa00),
                     0.0399999991f, 0.300000012f, 0.125f);
    } else {
        math_spring_float_to_goal(&H(float, 0x88), &H(float, 0xa00), H(float, 0x318) + 0.170000002f,
                     0.0399999991f, 0.300000012f, 0.125f);
    }
    FastVecScale(&workspace.state_7b.target_position, &H(Vec4, 0x110), 3.0f);
    FastVecAdd(&workspace.state_7b.target_position, &workspace.state_7b.target_position, &H(Vec4, 0xe0));
    hits = coll_process_hit(&workspace.state_7b.target_position, 0, 0.569999993f, H(u8 *, 0x2290), 0);
    if (hits != 0) {
        FastVecScale(&workspace.state_7b.impulse, &H(Vec4, 0x110), 7.0f);
        for (i = 0; i < hits; ++i) {
            if (moby_is_in_special_class_range(g_hit_l22_moby_list[i]) != 0)
                part_queue_impact_effect(g_hit_l22_moby_list[i], H(u8 *, 0x2290), 0x10000,
                             &H(Vec4, 0x80), &workspace.state_7b.impulse, 1.0f);
        }
    }
    cam_set_limits_first(0.0170000009f, 0.300000012f);
    cam_set_limits_third(0.0250000004f, 0.300000012f);
    cam_set_limits_fourth(0.0299999993f, 0.270000011f);
    lean = turn * 27.0f;
    if (1.70000005f < lean) lean = 1.70000005f;
    else if (lean < -1.70000005f) lean = -1.70000005f;
    FLD(g_hero_tuning_block, float, 0x60) = -lean;
    FLD(g_hero_tuning_block, float, 0x278) = lean * 0.5f;
    FLD(g_hero_tuning_block, float, 0x1C8) = lean * 0.5f;
    goto finish;
}



    case 0x2E:
        hero_steer_reference_point();
        cam_set_limits_first(0.04f, 0.2f);
        cam_set_limits_second(0.04f, 0.2f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        if (hero_moby[0x43] == 0x37) {
            f32 t = H(float, 0x1A8);
            if (t > 1.4f) t = 1.4f;
            else if (t < -1.4f) t = -1.4f;
            FLD(g_hero_tuning_block, float, 0x60) = t * -0.14f;
            FLD(g_hero_tuning_block, float, 0x118) = t * 0.3f;
            FLD(g_hero_tuning_block, float, 0x1C0) = t * -0.22f;
            FLD(g_hero_tuning_block, float, 0x278) = t * 0.4f;
            FLD(g_hero_tuning_block, float, 0x274) = math_fabs(t) * -0.09f;
            FLD(g_hero_tuning_block, float, 0x270) = math_fabs(t) * 0.08f;
        } else if (hero_moby[0x43] == 0x66) {
            f32 dir = FastAddRotations(fast_subtract_rotations(mat_fast_helper_a(H(float, 0x110), H(float, 0x114)), H(float, 0x98)), 3.1415927f);
            f32 k = H(float, 0x174) * 6.9813175f;
            if (k > 0.43633235f) k = 0.43633235f;
            {
            f32 forward = math_fast_sin_or_cos_a(dir) * k;
            f32 side = -math_fast_sin_or_cos_b(dir) * k;
            FLD(g_hero_tuning_block, float, 0x114) = forward;
            FLD(g_hero_tuning_block, float, 0x110) = side;
            }
        }
        if (H(s16, 0x34E)) {
            hero_apply_mode_transform(&H(Vec, 0xF0), &H(Vec, 0x110), 0.0069444445f);
        } else {
            H(float, 0xF8) = 0.0f;
            hero_apply_mode_transform(&H(Vec, 0xF0), &H(Vec, 0xF0), 0.041666668f);
        }
        goto finish;

    case 0x30: {
        f32 prev_yaw, d, t;
        if (g_current_map_index == 0) snd_update_slot_object(2, H(Moby *, 0x2290), 0x13);
        else if (g_current_map_index != 1) snd_update_slot_object(2, H(Moby *, 0x2290), 6);
        if ((u32)g_current_map_index < 2) {
            EmitHeroRandomizedMotionEffects(4, 2, 1);
        } else {
            EmitHeroRandomizedMotionEffects(4, 2, 0);
            workspace.mine.s00.f[0] = H(float, 0x80) + math_random_float_range(-0.25f, 0.25f);
            workspace.mine.s00.f[1] = H(float, 0x84) + math_random_float_range(-0.25f, 0.25f);
            workspace.mine.s00.f[2] = H(float, 0x88) + math_random_float_range(-0.1f, 0.4f);
            FastVecScale(&workspace.mine.s10, &H(Vec, 0x110), 0.9f);
            workspace.mine.s10.f[0] += math_random_float_range(-0.011666667f, 0.011666667f);
            workspace.mine.s10.f[1] += math_random_float_range(-0.011666667f, 0.011666667f);
            workspace.mine.s10.f[2] += math_random_float_range(0.016666668f, 0.033333335f);
            part_spawn_two_point_effect(&workspace.mine.s00, &workspace.mine.s10, math_random_float_range(37800.0f, 75600.0f));
        }
        H(float, 0x1A0) = H(float, 0xB40);
        prev_yaw = H(float, 0x98);
        hero_steer_heading(0, 0.033f, 0.3f, 0.069813184f);
        d = FastDiffRots(H(float, 0x98), prev_yaw);
        vec_clear_128(&H(Vec, 0xF0));
        hero_shrink_vector_by_amount(0.0019444445f);
        H(float, 0xF8) = H(float, 0x118) - 0.013888889f;
        if (H(float, 0xF8) > -0.011111111f) H(float, 0xF8) = -0.011111111f;
        if (d > 0.023271061f) d = 0.023271061f;
        t = d * 9.0f;
        math_approach_with_velocity(&H(float, 0x90), t * 0.5f, &H(float, 0xB54), 0.007f, 0.17f, 0.020362178f, 0);
        math_approach_with_velocity(&H(float, 0x94), -H(float, 0xB44), &H(float, 0xB58), 0.035f, 0.3f, 0.031997707f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        FLD(g_hero_tuning_block, float, 0x118) = t * 2.1f;
        FLD(g_hero_tuning_block, float, 0x110) = t * 3.5f;
        goto finish;
    }

/* Probably grinding on a rail: follows a spline, optionally blending across to a second one. */
case 0x27: case 0x28: case 0x29: case 0x2A: case 0x3E:
{

    int typeAllowsPose,poseAvailable,heightJump,configuration;
    if ((u32)(H(u32,0x2294)-0x28)>=2U && H(u32,0x2294)!=0x3E) snd_update_slot_object(0,H(void*,0x2290),0);
    else {
        int slot=H(s32,0x242C);
        if (slot!=-1 && FLD(g_sound_state+slot*0x70, void *, 0x88)==H(void*,0x2290) &&
            FLD(g_sound_state+slot*0x70, u8, 0x74)) snd_stop_voice(slot);
        H(s32,0x242C)=-1;
    }
    if (H(u32,0x2294)==0x27 || H(u32,0x2294)==0x2A) {

        float angle;
        float magnitude;
        qcopy(&workspace.state_27.first, &H(Vec4,0x80));
        angle=math_random_signed_float_range(0.0f,0.52359885f);
        angle=FastAddRotations(H(float,0x64C),angle);
        magnitude=math_random_float_range(0.06666667f,0.116666675f);
        workspace.state_27.second.x=math_fast_sin_or_cos_a(angle)*magnitude;
        workspace.state_27.second.y=math_fast_sin_or_cos_b(angle)*magnitude;
        workspace.state_27.second.z=0.0f;
        workspace.state_27.second.z=math_random_float_range(0.050000004f,0.083333336f);
        workspace.state_27.second.w=-0.008333334f;
        part_spawn_white_flash(&workspace.state_27.first,&workspace.state_27.second,0,-1.0f);
    }
    configuration=FLD(g_weapon_l22_table+g_item_slot_to_record[H(s32,0x1248)]*0xE0, s32, 0x1C);
    typeAllowsPose=configuration!=0;
    if (H(s32,0x1248)==13) typeAllowsPose=0;
    poseAvailable=0;
    if (typeAllowsPose) poseAvailable=H(u8,0x22BA)!=0;
    find_nearest_path_point(H(void*,0x630),HP(0x80),HP(0x5D0),HP(0x634),HP(0x638),H(s32,0x654),999.0f,2.0f,2.5f);
    if (H(s32,0x660))
        find_nearest_path_point(H(void*,0x664),HP(0x80),HP(0x610),HP(0x668),HP(0x66C),H(s32,0x670),999.0f,2.0f,2.5f);
    heightJump=0;
    if (H(float,0x31C)>1.0699999f && H(u32,0x2294)!=0x28 && H(u32,0x2294)!=0x3E && !H(s32,0x660))
        heightJump=H(s32,0x1BC)>30;
    if (heightJump) ++H(s32,0x6C8); else H(s32,0x6C8)=0;
    if ((H(s32,0x640) && ++H(s32,0x640)) || heightJump) {
        qcopy(&H(Vec4,0xF0), &H(Vec4,0x120));
        if ((u32)(H(u32,0x2294)-0x28)<2U) { ApplyHeroGravityAndJumpMotion();goto finish; }
        H(float,0xF8)-=0.0061111115f;

        goto finish;
    } else {
        float pathStep=(float)H(s32,0x648);
        float pathSpeed=H(float,0x644)*pathStep;
        if (H(u32,0x2294)==0x3E) pathSpeed=H(float,0x69C)*pathStep;
        Spline_AdvanceByDistance(H(void*,0x630),&workspace.state_27.first,HP(0x634),HP(0x638),pathSpeed,H(s32,0x654));
        if (H(s32,0x660))
            Spline_AdvanceByDistance(H(void*,0x664),&workspace.state_27.second,HP(0x668),HP(0x66C),pathSpeed,H(s32,0x670));
        if (H(s32,0x1BC)>90) {
            int segment,hitA,hitB;
            float weight,heading;
            pathSpeed=H(float,0x170);pathSpeed*=30.0f;
            qcopy(&workspace.state_27.u.p.probeA, &H(Vec4,0x80));
            segment=H(s32,0x634);weight=H(float,0x638);
            hitA=Spline_AdvanceByDistance(H(void*,0x630),&workspace.state_27.u.p.probeA,&segment,&weight,pathSpeed,H(s32,0x654));
            qcopy(&workspace.state_27.u.p.probeB, &H(Vec4,0x80));
            segment=H(s32,0x634);weight=H(float,0x638);
            hitB=Spline_AdvanceByDistance(H(void*,0x630),&workspace.state_27.u.p.probeB,&segment,&weight,pathSpeed+0.1f,H(s32,0x654));
            if ((!(hitA | hitB) || H(s32,0x654)) && H(u32,0x2294)==0x27) {
                heading=mat_fast_helper_a(workspace.state_27.u.p.probeB.x-workspace.state_27.u.p.probeA.x,workspace.state_27.u.p.probeB.y-workspace.state_27.u.p.probeA.y);
                heading=fast_subtract_rotations(H(float,0x64C),heading)*0.47f;
                if (heading>0.78539824f) heading=0.78539824f;
                if (heading< -0.78539824f) heading=-0.78539824f;
                cam_set_limits_first(0.03f,0.2f);
                if (H(s32,0x65C)) FLD(g_hero_tuning_block, float, 0x64)=-heading;
                else FLD(g_hero_tuning_block, float, 0x64)=heading;
            }
        }
        if (H(u32,0x2294)!=0x28 && H(u32,0x2294)!=0x3E && H(u32,0x2294)!=0x29) {
            float horizontal=vec_length_xy(HP(0x110));
            FLD(g_hero_tuning_block, float, 0x60)=mat_fast_helper_a(horizontal,H(float,0x118));
        }
        if (typeAllowsPose) {
            u8 *pose_hero=g_hero_state;
            float poseScale=0.3f;
            cam_set_limits_fourth(0.017f,0.3f);
            cam_set_limits_second(0.027f,poseScale);
            cam_set_limits_third(0.027f,poseScale);
            if (FLD(pose_hero,void*,0x6A8)) {
                float angle,sideScale;
                FastVecSub(&workspace.state_27.u.d.displacement,FLD(pose_hero,u8*,0x6A8)+0x10,&FLD(pose_hero,u8,0x80));
                matrix_mul_vec3(&workspace.state_27.u.d.displacement,&workspace.state_27.u.d.displacement,&FLD(pose_hero,u8,0x40));
                angle=mat_fast_helper_a(workspace.state_27.u.d.displacement.x,workspace.state_27.u.d.displacement.y);
                if (FLD(pose_hero,u8*,0x2290)[0x42]==0x31) {
                    angle=fast_subtract_rotations(angle,1.5707965f);sideScale=0.2f;
                } else {
                    angle=fast_subtract_rotations(angle,-1.5707965f);sideScale=0.5f;
                }
                FLD(g_hero_tuning_block, float, 0x1C8)=angle*sideScale;
                FLD(g_hero_tuning_block, float, 0x278)=angle*poseScale;
            } else {
                u8 action=FLD(pose_hero,u8*,0x2290)[0x43];
                float angularBase,pose;
                if (action!=0x31 && FLD(pose_hero,u8*,0x2290)[0x43]==0x48) {

                    poseScale=0.5f;
                    pose=FastAddRotations(0.13962635f,FLD(pose_hero,float,0x6A0));
                    angularBase=-0.06981318f;
                    FLD(g_hero_tuning_block, float, 0x278)=pose;
                    FLD(g_hero_tuning_block, float, 0x118)=FastAddRotations(angularBase,FLD(pose_hero,float,0x6A0)*poseScale);
                    FLD(g_hero_tuning_block, float, 0x1C8)=FastAddRotations(angularBase,FLD(pose_hero,float,0x6A0)*poseScale);
                } else if (action==0x31 || action==0x47) {
                    poseScale=0.58823526f;
                    pose=FastAddRotations(-0.8203048f,FLD(pose_hero,float,0x6A0));
                    angularBase=0.73303837f;
                    FLD(g_hero_tuning_block, float, 0x278)=pose;
                    FLD(g_hero_tuning_block, float, 0x118)=FastAddRotations(angularBase,FLD(pose_hero,float,0x6A0)*poseScale);
                    FLD(g_hero_tuning_block, float, 0x1C8)=FastAddRotations(angularBase,FLD(pose_hero,float,0x6A0)*poseScale);
                }
            }
        }
        {
            int nextIndex=path_advance_index(H(void*,0x630),H(s32,0x634),H(s32,0x648),H(s32,0x654));
            float distance;
            FastVecSub(&workspace.state_27.u.d.displacement,(u8*)H(void*,0x630)+(nextIndex*16+16),&workspace.state_27.first);
            distance=FastVecLength(&workspace.state_27.u.d.displacement);
            if (distance<0.001f) {
                if (H(s32,0x634)==nextIndex) { H(s32,0x640)=1;goto finish; }
            } else {
                H(float,0x64C)=mat_fast_helper_a(workspace.state_27.u.d.displacement.x,workspace.state_27.u.d.displacement.y);
                H(float,0x650)=mat_fast_helper_a(vec_length_xy(&workspace.state_27.u.d.displacement),workspace.state_27.u.d.displacement.z);
            }
        }
        H(float,0x1A0)=FastAddRotations(H(float,0x64C),H(float,0x658));
        hero_steer_heading(0,0.015f,0.15f,0.10471977f);
        if (((u32)(H(u32,0x2294)-0x28)<2U && !H(u8,0x49C)) || H(u32,0x2294)==0x3E) {
            if (H(s32,0x694)) {
                float desired=mat_fast_helper_a(H(float,0x620)-H(float,0x80),H(float,0x624)-H(float,0x84));
                if (FastDiffRots(H(float,0x98),desired)<1.5707965f) {
                    H(float,0x1A0)=desired;
                    hero_steer_heading(0,0.04f,0.2f,0.10471977f);
                }
            }
            if (H(s32,0x660) && H(s32,0x678)<49) {
                float fraction;
                FastVecSub(&workspace.state_27.u.d.displacement,&workspace.state_27.first,&workspace.state_27.second);
                ++H(s32,0x678);
                fraction=(float)H(s32,0x678)*0.020833334f;
                FastVecScale(&workspace.state_27.u.d.displacement,&workspace.state_27.u.d.displacement,fraction);
                fraction=(float)(H(s32,0x678)-1)*0.020833334f;
                FastVecSub(&workspace.state_27.u.d.previousStep,&workspace.state_27.first,&workspace.state_27.second);
                FastVecScale(&workspace.state_27.u.d.previousStep,&workspace.state_27.u.d.previousStep,fraction);
                H(float,0x88)+=workspace.state_27.u.d.displacement.z-workspace.state_27.u.d.previousStep.z;
                FastVecAdd(&workspace.state_27.u.d.previousStep,&workspace.state_27.second,&workspace.state_27.u.d.displacement);
                FastVecSub(&workspace.state_27.u.d.displacement,&workspace.state_27.u.d.previousStep,HP(0x80));
                H(float,0xF0)=workspace.state_27.u.d.displacement.x;H(float,0xF4)=workspace.state_27.u.d.displacement.y;
                FastVecSub(&workspace.state_27.u.d.displacement,&workspace.state_27.first,HP(0x5D0));
                H(float,0x88)+=workspace.state_27.u.d.displacement.z;
                if (H(float,0x88)<H(float,0x5D8) && H(s32,0x678)<49 && H(float,0x88)<H(float,0x5D8)) H(float,0x88)=H(float,0x5D8);
            } else {
                FastVecSub(&workspace.state_27.u.d.displacement,&workspace.state_27.first,HP(0x5D0));
                H(float,0xF0)=workspace.state_27.u.d.displacement.x;
                H(float,0x88)+=workspace.state_27.u.d.displacement.z;
                H(float,0xF4)=workspace.state_27.u.d.displacement.y;
                FastVecSub(&workspace.state_27.u.d.previousStep,HP(0x5D0),HP(0x80));
                workspace.state_27.u.d.previousStep.z=0.0f;
                if (FastVecLength(&workspace.state_27.u.d.previousStep)>0.016666668f)
                    vec_scale_to_length(&workspace.state_27.u.d.previousStep,&workspace.state_27.u.d.previousStep,0.016666668f);
                H(float,0x80)+=workspace.state_27.u.d.previousStep.x;
                H(float,0x84)+=workspace.state_27.u.d.previousStep.y;
            }
            if (H(u32,0x2294)==0x3E) H(float,0xF8)-=0.006388889f;
            else ApplyHeroGravityAndJumpMotion();
        } else {
            float steering,slope,speedAdjustment,negativeDistance,distance;
            int segment;float weight;
            H(s32,0x660)=0;
            steering=0.0f;
            if (H(float,0x24B8)>0.2f && poseAvailable) {
                hero_resolve_stick_direction(1.0f, 0);
                steering=fast_subtract_rotations(H(float,0x1A0),H(float,0x64C));
                if (steering>0.78539824f) steering=0.78539824f;
                else if (steering< -0.78539824f) steering=-0.78539824f;
            }

            math_approach_with_velocity(HP(0x6A0),steering,HP(0x6A4),0.015f,0.3f,0.0f, 0);
            ApproachValue(HP(0x680),0.20000002f,0.004166667f);
            segment=H(s32,0x634);weight=H(float,0x638);
            qcopy(&workspace.state_27.u.p.probeA, &H(Vec4,0x80));
            Spline_AdvanceByDistance(H(void*,0x630),&workspace.state_27.u.p.probeA,&segment,&weight,0.3f,H(s32,0x654));
            slope=mat_fast_helper_a(vec_distance_xy(HP(0x5D0),&workspace.state_27.u.p.probeA),workspace.state_27.u.p.probeA.z-H(float,0x5D8));
            if (slope>0.0f) {
                speedAdjustment=slope*-0.07957746f;
                if (slope>0.26179942f) H(s32,0x67C)=0;
                else if (slope<0.13962635f && H(s32,0x67C)==0) H(s32,0x67C)=-1;
            } else {
                speedAdjustment=-slope*0.38197184f;
                if (slope< -0.19198623f) H(s32,0x67C)=1;
                else if (slope> -0.122173056f && H(s32,0x67C)==1) H(s32,0x67C)=-1;
            }
            if (H(float,0x674)<speedAdjustment) ApproachValue(HP(0x674),speedAdjustment,0.0022222223f);
            else ApproachValue(HP(0x674),speedAdjustment,0.00055555557f);
            if (H(float,0x674)>0.20000002f) H(float,0x674)=0.20000002f;
            if (H(float,0x674)< -0.041666668f) H(float,0x674)=-0.041666668f;
            H(float,0x644)=H(float,0x680)+H(float,0x674);
            if (H(float,0x644)<0.0f) H(float,0x644)=0.0f;
            FastVecSub(HP(0xF0),&workspace.state_27.first,HP(0x5D0));
            FastVecSub(&workspace.state_27.u.d.displacement,HP(0x5D0),HP(0x80));
            negativeDistance=-FastVecLength(&workspace.state_27.u.d.displacement);
            math_spring_float_to_goal(&negativeDistance,HP(0x6AC),0.0f,0.03f,0.3f,0.116666675f);
            distance=FastVecLength(&workspace.state_27.u.d.displacement);
            if (distance<H(float,0x6AC)) H(float,0x6AC)=distance;
            if (H(float,0x6AC)<distance) vec_scale_to_length(&workspace.state_27.u.d.displacement,&workspace.state_27.u.d.displacement,H(float,0x6AC));
            FastVecAdd(HP(0x80),HP(0x80),&workspace.state_27.u.d.displacement);
            if (H(float,0x88)<H(float,0x5D8) && H(float,0x31C)<1.0f && H(float,0x88)<H(float,0x5D8))
                H(float,0x88)=H(float,0x5D8);
        }
        if (H(u32,0x2294)==0x2A && H(s32,0x1B8)<20) {


            float angle=math_random_signed_float_range(0.3490659f,0.6108653f);
            angle=FastAddRotations(H(float,0x64C),angle);
            workspace.state_27.direction.x=math_fast_sin_or_cos_a(angle);workspace.state_27.direction.y=math_fast_sin_or_cos_b(angle);workspace.state_27.direction.z=0.0f;
            make_hit_descriptor(workspace.state_27.u.query,H(void*,0x2290),0x10000,1.0f,&workspace.state_27.direction);
            qcopy(&workspace.state_27.position, &H(Vec4,0x80));workspace.state_27.position.z+=0.6f;
            coll_process_hit(&workspace.state_27.position,0x10,1.0f,H(void*,0x2290),workspace.state_27.u.query);
        }
        goto finish;
    }
}


case 0x71:
{

    float angle, radius, distance, vertical_error;
    s32 next_index;
    hero_get_offset_vector(&workspace.state_71.reference_position);
    if (*(u8 *)(H(u8 *, 0x2290) + 0x43) == 0x5f) {
        snd_update_slot_object(0, H(u8 *, 0x2290), 0);
        if ((g_frame_l22_counter & 1) != 0) {
            qcopy(&workspace.state_71.particle_position, &workspace.state_71.reference_position); /* lq/sq at 002C524C */
            FastVecScale(&workspace.state_71.particle_velocity, &H(Vec4, 0x110), 0.400000006f);
            angle = math_random_signed_float_range(0.0f, 0.52359885f);
            angle = FastAddRotations(H(float, 0x700), angle);
            radius = math_random_float_range(0.0f, 0.0666666701f);
            workspace.state_71.particle_velocity.x = workspace.state_71.particle_velocity.x + math_fast_sin_or_cos_a(angle) * radius;
            workspace.state_71.particle_velocity.y = workspace.state_71.particle_velocity.y + math_fast_sin_or_cos_b(angle) * radius;
            workspace.state_71.particle_velocity.z = math_random_float_range(0.0500000045f, 0.0833333358f);
            workspace.state_71.particle_velocity.w = -0.00972222257f;
            part_spawn_white_flash(&workspace.state_71.particle_position, &workspace.state_71.particle_velocity, 0, -1.0f);
        }
    }
    find_nearest_path_point(H(void *, 0x6e0), &workspace.state_71.reference_position, &H(Vec4, 0x6d0),
                       &H(s32, 0x6e4), &H(float, 0x6e8), H(s32, 0x6fc),
                       999.0f, 8.0f, 2.5f);
    if (H(s32, 0x6f0) != 0) {
        qcopy_nc(&H(Vec4, 0xf0), &H(Vec4, 0x120));
        H(s32, 0x6f0) = H(s32, 0x6f0) + 1;
        H(float, 0xf8) = H(float, 0xf8) - 0.00611111149f;
        goto finish;
    }
    Spline_AdvanceByDistance(H(void *, 0x6e0), &workspace.state_71.particle_position, &H(s32, 0x6e4),
                       &H(float, 0x6e8), H(float, 0x6f4), H(s32, 0x6fc));
    next_index = path_advance_index(H(void *, 0x6e0), H(s32, 0x6e4), 1, H(s32, 0x6fc));
    FastVecSub(&workspace.state_71.particle_velocity, H(u8 *, 0x6e0) + 0x10 + next_index * 0x10, &workspace.state_71.particle_position);
    if (FastVecLength(&workspace.state_71.particle_velocity) < 0.00100000005f) {
        if (H(s32, 0x6e4) == next_index) {
            H(s32, 0x6f0) = 1;
            goto finish;
        }
    } else {
        H(float, 0x700) = mat_fast_helper_a(workspace.state_71.particle_velocity.x, workspace.state_71.particle_velocity.y);
        distance = vec_length_xy(&workspace.state_71.particle_velocity);
        H(float, 0x704) = mat_fast_helper_a(distance, workspace.state_71.particle_velocity.z);
    }
    H(float, 0x1a0) = H(float, 0x700);
    hero_steer_heading(0, 0.0179999992f, 0.200000003f, 0.107628651f);
    ApproachValue(&H(float, 0x6f4), 0.233333349f, 0.00249999994f);
    FastVecSub(&H(Vec4, 0xf0), &workspace.state_71.particle_position, &H(Vec4, 0x6d0));
    FastVecSub(&workspace.state_71.particle_velocity, &H(Vec4, 0x6d0), &workspace.state_71.reference_position);
    vertical_error = -FastVecLength(&workspace.state_71.particle_velocity);
    math_spring_float_to_goal(&vertical_error, &H(float, 0x708), 0.0f,
                 0.0500000007f, 0.300000012f, 0.166666672f);
    distance = FastVecLength(&workspace.state_71.particle_velocity);
    if (distance < H(float, 0x708)) H(float, 0x708) = distance;
    if (H(float, 0x708) < distance)
        vec_scale_to_length(&workspace.state_71.particle_velocity, &workspace.state_71.particle_velocity, H(float, 0x708));
    FastVecAdd(&H(Vec4, 0x80), &H(Vec4, 0x80), &workspace.state_71.particle_velocity);
    goto finish;
}



case 23: case 24:
    FastVecSub(HP(0x190), HP(0x560), HP(0x550));
    H(float, 0x1A0) = mat_fast_helper_a(H(float, 0x190), H(float, 0x194));
    hero_steer_heading(0, 0.04f, 0.2f, 0.10471977f);
    if (H(u8, 0x22C3) != 2) StepAngleTowardTarget(HP(0x94), 0, 0.0f, 0.078539826f);
    FastVecSub(HP(0xF0), HP(0x550), HP(0x80));
    vec_clamp_length(HP(0xF0), 0.06666667f);
    ApproachValue(HP(0x580),H(float,0x88),0.050000004f);
    goto finish;


case 0x46: case 0x47:
    FastVecSub(HP(0x190),HP(0x560),HP(0x550));
    H(float,0x1A0)=mat_fast_helper_a(H(float,0x190),H(float,0x194));
    hero_steer_heading(0,0.02f,0.2f,0.078539826f);
    FastVecSub(HP(0xF0),HP(0x550),HP(0x80));vec_clamp_length(HP(0xF0),0.028333336f);
    ApproachValue(HP(0x580),H(float,0x88),0.050000004f);
    goto finish;


    /* Probably shimmying along a ledge, one state for each direction: it moves only while a
       ledge is found to that side. */
    case 0x19: case 0x1A:
        FastVecSub(&H(Vec, 0x190), &H(Vec, 0x560), &H(Vec, 0x550));
        H(float, 0x1A0) = mat_fast_helper_a(H(float, 0x190), H(float, 0x194));
        hero_steer_heading(0, 0.02f, 0.2f, 0.078539826f);
        FastVecSub(&workspace.mine.s60, &H(Vec, 0x560), &H(Vec, 0x550));
        vec_clear_128(&H(Vec, 0xF0));
        if (H(s32, 0x2294) == 0x19) FastVecCross(&workspace.mine.s40, &H(Vec, 0x2C0), &workspace.mine.s60);
        else FastVecCross(&workspace.mine.s40, &workspace.mine.s60, &H(Vec, 0x2C0));
        vec_scale_to_length(&workspace.mine.s40, &workspace.mine.s40, 0.2f);
        FastVecAdd(&workspace.mine.s50, &H(Vec, 0x80), &workspace.mine.s40);
        if (!hero_find_ledge_grab(&H(Vec, 0x80), &H(Vec, 0x90), 0)) goto finish;
        if (!hero_find_ledge_grab(&workspace.mine.s50, &H(Vec, 0x90), &workspace.mine.s00)) goto finish;
        FastVecSub(&H(Vec, 0xF0), &workspace.mine.s00, &H(Vec, 0x80));
        vec_scale_to_length(&H(Vec, 0xF0), &H(Vec, 0xF0), g_hero_l22_speed_scale_table[FloatToInt(H(float, 0xC38))] * 0.5f);
        goto finish;

case 0x76:
    H(float, 0x1a0) = H(float, 0x32c);
    H(float, 0x1b0) = 0.0916666687f;
    ApproachHeroVelocity(0.0069444445f);
    hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0x130), 0.00499999989f);
    goto finish;



case 6: case 44:
{
    if (H(u32, 0x2294) == 44) {

        float target = H(float, 0x31C) > 4.0f ? 0.43633235f : 0.0f;
        qcopy(&workspace.state_06.rotation, &H(Vec4, 0x90));
        math_approach_with_velocity(&workspace.state_06.rotation.y, target, HP(0xA4), 0.02f, 0.3f, 0.043633237f, 0);
        math_approach_with_velocity(&workspace.state_06.rotation.x, 0.0f, HP(0xA0), 0.02f, 0.3f, 0.043633237f, 0);
        hero_start_pose_offset(H(float, 0xA0), H(float, 0xA4), 0);
        if (H(float, 0x31C) > 1.0f) H(int, 0x2298) = 1;
    }
    hero_update_target_speed();
    if (!H(s16, 0x1E0)) hero_update_airborne_steering();
    hero_apply_mode_pose_offsets();
    hero_build_move_impulse(0.7f, 0.0f);
    hero_apply_mode_transform(HP(0xF0), HP(0xF0), H(float, 0xA80));
    if (cam_get_view_space_height(HP(0xF0)) < -0.833333373f) {
        shared_speed = -0.833333373f;
        { cam_set_view_space_height(&H(Vec4, 0xf0), &H(Vec4, 0xf0), shared_speed); goto finish; }
    }
    goto finish;
}


case 0x74:
{
    float speed;
    H(u8, 0x22bc) = 1;
    ApproachValue(&H(float, 0xa88), H(float, 0xa90), 0.00242406875f);
    ApproachValue(&H(float, 0xa8c), H(float, 0xa94), 0.00242406875f);
    hero_start_pose_offset(H(float, 0xa88), H(float, 0xa8c), 0.0f);
    speed = vec_length_xy(&H(Vec4, 0xf0));
    func_L00_002EE4D8(&H(Vec4, 0xf0), &H(Vec4, 0xf0), speed * 0.899999976f);
    hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0xf0), H(float, 0xa80));
    speed = cam_get_view_space_height(&H(Vec4, 0xf0));
    if (speed < -0.833333373f) {
        shared_speed = -0.833333373f;
        { cam_set_view_space_height(&H(Vec4, 0xf0), &H(Vec4, 0xf0), shared_speed); goto finish; }
    }
    goto finish;
}



/* Shows a gauge popup; holding Cross thrusts while the value at 0x5B0 lasts. */
case 0x82:
{
    s32 pulse_degrees, color;
    u32 thrusting;
    float elevation, factor, step;
    snd_update_slot_object(4, H(u8 *, 0x2290), 13);
    pulse_degrees = math_lerp_int(720, 180, H(float, 0x5b0) * 0.0199999996f);
    color = math_update_angle_and_blend(&H(float, 0x5a0), 0x60ffffff, 0x40ffc0a0,
                             (float)pulse_degrees * 0.000290888245f);
    gauge_popup_show(2, color, 0, 1.0f - H(float, 0x5b0) * 0.0199999996f);
    thrusting = FLD(g_pad_state, u32, 0x1A0) & 0x40;
    if (H(float, 0x5b0) == 0.0f) thrusting = 0;
    if (thrusting != 0) {
        ApproachValue(&H(float, 0x5b0), 0.0f, 0.100000001f);
        cam_offset_point_in_view_space(&H(Vec4, 0xf0), &H(Vec4, 0xf0), 0.0250000004f);
    } else ApproachValue(&H(float, 0x5b0), 0.0f, 0.0199999996f);
    if ((FLD(g_pad_state, u32, 0x1A4) & 0x40) != 0) ApproachValue(&H(float, 0x5b0), 0.0f, 0.5f);
    hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0xf0), 0.0075000003f);
    elevation = cam_get_view_space_height(&H(Vec4, 0xf0));
    if (0.100000009f < elevation)
        cam_set_view_space_height(&H(Vec4, 0xf0), &H(Vec4, 0xf0), 0.100000009f);
    elevation = cam_get_view_space_height(&H(Vec4, 0xf0));
    if (elevation < -0.200000018f)
        cam_set_view_space_height(&H(Vec4, 0xf0), &H(Vec4, 0xf0), -0.200000018f);
    elevation = cam_get_view_space_height(&H(Vec4, 0xf0));
    if (25.0f < H(float, 0x5b0) && H(short, 0x5be) < 90 && elevation < 0.0f && H(float, 0x31c) < 1.20000005f) {
        factor = (H(float, 0x31c) - 0.25f) * 1.0526315f;
        H(u16, 0x5be) = H(u16, 0x5be) + 1;
        if (factor < 0.0f) factor = 0.0f;
        cam_set_view_space_height(&H(Vec4, 0xf0), &H(Vec4, 0xf0), elevation * factor);
        if (H(float, 0x31c) < 0.25f)
            math_spring_float_to_goal(&H(float, 0x88), &H(float, 0x5b4), H(float, 0x318) + 0.25f,
                         0.0270000007f, 0.300000012f, 0.0833333358f);
    } else if (0.0f < elevation) H(short, 0x5be) = 0;
    FLD(g_hero_l22_state_block, float, 0x3C8) = cam_get_view_space_height(&H(Vec4, 0xf0));
    hero_apply_mode_pose_offsets();
    hero_resolve_stick_direction(H(float, 0x24b8) * 0.200000018f, 0);
    if (H(float, 0x24b8) < 0.200000003f) H(float, 0x1a0) = H(float, 0x98);
    hero_steer_heading(0, 0.0270000007f, 0.300000012f, H(float, 0x24b8) * 0.087266475f);
    step = 0.00138888892f;
    if (H(float, 0x24b8) < 0.200000003f) step = 0.000555555569f;
    ApproachHeroVelocity(step);
    goto finish;
}



    case 8: {
        f32 k;
        if (hero_slot_item_id(3) == 2) {
            s32 voice_slot = H(s32, 0x243C);
            if (voice_slot != -1) {
                char *e = g_sound_state + voice_slot * 0x70;
                if (*(Moby **)(e + 0x88) == H(Moby *, 0x2290) && *(u8 *)(e + 0x74)) snd_stop_voice(voice_slot);
            }
            H(s32, 0x243C) = -1;
            snd_update_slot_object(3, H(Moby *, 0x2290), 2);
        } else {
            s32 voice_slot = H(s32, 0x2438);
            if (voice_slot != -1) {
                char *e = g_sound_state + voice_slot * 0x70;
                if (*(Moby **)(e + 0x88) == H(Moby *, 0x2290) && *(u8 *)(e + 0x74)) snd_stop_voice(voice_slot);
            }
            H(s32, 0x2438) = -1;
            snd_update_slot_object(4, H(Moby *, 0x2290), 0xD);
        }
        shared_limit = 0.050000004f;
        if (H(s32, 0x1338) == 3) shared_limit = 0.083333336f;
        k = 0.72f;
        if (H(u8, 0x24EF)) {
            shared_limit = 0.12833333f;
            k = 0.98640007f;
        }
        if (H(float, 0x24C8) != 0.0f) k = H(float, 0x24C8);
        {
            f32 v = cam_get_view_space_height(&H(Vec, 0xF0));
            hero_resolve_stick_direction(shared_limit, 0);
            hero_steer_heading(0, 0.025f, 0.3f, 0.20943955f);
            hero_approach_speed(0.004166667f, 0.0019444445f);
            hero_compute_push_direction(99999.0f);
            hero_apply_mode_pose_offsets();
            cam_project_vector_onto_view_plane(&H(Vec, 0xF0), &H(Vec, 0xF0));
            math_spring_float_to_goal(&v, &H(float, 0xA98), -shared_limit * k, 0.025f, 0.3f, 0.28333336f);
            hero_apply_mode_transform(&H(Vec, 0xF0), &H(Vec, 0xF0), -v);
        }
        if (H(float, 0x88) < H(float, 0x490)) ApproachValue(&H(float, 0x490), H(float, 0x88), 0.06666667f);
        ProbeHeroAirborneWallContact();
        goto finish;
    }

case 7: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
case 16: case 17: case 18: case 27: case 56: case 69: case 72:
case 91: case 102: case 110: case 129: case 137: case 146:
{
    float magnitude, saved_speed;
    int state_frames, takeoff_frame;
    if (H(u32, 0x2294) == 27 && !H(s16, 0x24FC) && H(int, 0x1338) == 3 && math_is_below_plane_within_depth(10.0f))
        hero_play_sound(4, 0);
    if (H(s16, 0x528) && H(u8, 0x1492)) H(float, 0x1B0) = H(float, 0x1B4);
    else {
        if (H(u8, 0x49C)) hero_resolve_stick_direction(0.09916667f, 0);
        hero_resolve_stick_direction(H(float, 0x4A4), 0);
    }
    if (H(u32, 0x2294) == 18) {
        if (H(int, 0x1B8) == 20) {
            part_emit_hero_dust_and_debris(3, 16, 1);
            if (g_water_surface)
                RippleDisturb(g_water_surface, g_water_l22_ripple_state, 0,
                              H(float, 0x80), H(float, 0x84), 0.4f, 0.35f);
        }
        if (H(float, 0xC38) >= 4.0f && H(float, 0xC38) <= 7.0f) EmitHeroRandomizedMotionEffects(7, 0, 0);
    }
    takeoff_frame = H(s16, 0x4AC); state_frames = H(int, 0x1B8);
    if (state_frames == takeoff_frame) qcopy(&H(Vec4, 0x460), &H(Vec4, 0x80));
    if (H(u8, 0x49C) || (state_frames < takeoff_frame &&
        H(u32, 0x2294) != 11 && H(u32, 0x2294) != 16 && H(u32, 0x2294) != 12 &&
        H(u32, 0x2294) != 17 && H(u32, 0x2294) != 27 && H(u32, 0x2294) != 137 && H(u32, 0x2294) != 72)) {
        if (H(s16, 0x528)) {
            hero_steer_reference_point();
            if (H(u32, 0x2294) == 10 && H(int, 0x1B8) < 10 && H(float, 0x178) < 0.116666675f) {
                H(float, 0xF0) += math_fast_sin_or_cos_a(H(float, 0x98)) * 0.011666667f;
                H(float, 0xF4) += math_fast_sin_or_cos_b(H(float, 0x98)) * 0.011666667f;
                qcopy(&H(Vec4, 0x140), &H(Vec4, 0xF0));
            }
        } else {
            hero_steer_heading(0, 0.015f, 0.2f, 0.2501639f);
            saved_speed = H(float, 0x1B4);
            if (H(u8, 0x49C) > 1) H(float, 0x1B4) *= 0.4f;
            if (H(s16, 0x1454)) hero_compute_push_direction(H(float, 0x1458));
            else hero_compute_push_direction(99999.0f);
            H(float, 0x1B4) = saved_speed;
            if (H(u8, 0x49C) != 1) hero_approach_speed(H(float, 0x500), H(float, 0x504));
            if (H(u8, 0x49C)) {
                if (FLD(g_pad_state, int, 0x1D4) && H(s16, 0x34A)) H(float, 0x1B4) = 0.0f;
                if (H(u8, 0x49C)) hero_shrink_vector_by_amount(H(float, 0x504));
            }
            hero_build_move_impulse(0.5f, 0.033333335f);
            if (H(u32, 0x2294) == 9 && H(int, 0x1B8) < H(s16, 0x4AC) + 4)
                cam_offset_point_by_side_direction(HP(0xF0), HP(0xF0), H(int, 0x1B8) * 0.0044444446f);
            if (H(u32, 0x2294) == 10 && H(int, 0x1B8) < 34)
                cam_offset_point_by_side_direction(HP(0xF0), HP(0xF0), H(int, 0x1B8) * 0.014722222f);
            if (H(int, 0x1B8) < 10 && H(float, 0x24B8) > 0.2f) {

                qcopy(&workspace.state_07.origin, &H(Vec4, 0x80));
                cam_offset_point_in_view_space(&workspace.state_07.origin, &workspace.state_07.origin, 0.5f);
                cam_offset_point_by_side_direction(&workspace.state_07.endpoint, &workspace.state_07.origin, 0.95f);
                if (CollLine(&workspace.state_07.origin, &workspace.state_07.endpoint, 4, H(void *, 0x2290), 0)) H(s16, 0x524) = 1;
            }
        }
    } else {
        hero_update_airborne_steering();
        if (H(u32, 0x2294) == 18) {
            magnitude = vec_length_xy(HP(0xF0));
            if (magnitude > 0.06166667f) magnitude = 0.06166667f;
            vec_fast_normalize_helper(HP(0xF0), HP(0xF0), magnitude);
        }
    }
    if (H(float, 0x318) > H(float, 0x490)) {
        H(float, 0x490) += 0.10000001f;
        if (H(float, 0x490) > H(float, 0x318)) H(float, 0x490) = H(float, 0x318);
    }
    if (H(float, 0x490) > H(float, 0x88)) H(float, 0x490) = H(float, 0x88);
    if (H(int, 0x1B8) > H(s16, 0x4AC) && cam_get_view_space_height(HP(0xF0)) < 0.001f &&
        (!H(u8, 0x49D) || H(int, 0x1B8) > H(int, 0x434)) &&
        (H(u32, 0x2294) != 14 || H(int, 0x1B8) > 17)) {
        H(u8, 0x49E) = 1;
        if (H(float, 0x458) != 0.0f) H(float, 0x520) = H(float, 0x458);
    }
    if (!H(u8, 0x22B4)) hero_apply_mode_pose_offsets();
    if (H(u8, 0x22B4) == 1) UpdateHeroMotionResponseParameters();
    if (H(u32, 0x2294) == 16 || H(u32, 0x2294) == 13)
        moby_update_transform_history_followers(HP(0x18E0), H(int, 0x1B8) < 13 ? 0 : 2);
    if (H(u32, 0x2294) == 129)
        moby_update_transform_history_followers(HP(0x18E0), H(int, 0x1B8) < 14 ? 0 : 2);
    if (H(u32, 0x2294) == 16 && H(int, 0x1B8) > 8 && H(float, 0xC38) < 28.0f) {

        int count, i;
        hero_build_relative_point(&workspace.state_07.origin, 1, 0.8f, 0.0f, 0.3f);
        count = coll_process_hit(&workspace.state_07.origin, 0, 0.9f, H(void *, 0x2290), 0);
        if (count) {
            FastVecScale(&workspace.state_07.endpoint, HP(0x110), 7.0f);
            for (i = 0; i < count; i++) {
                if (moby_is_in_special_class_range(g_hit_l22_moby_list[i]))
                    part_queue_impact_effect(g_hit_l22_moby_list[i], H(void *, 0x2290), 0x10000, HP(0x80), &workspace.state_07.endpoint, 1.0f);
            }
        }
    }
    if (H(u32, 0x2294) == 56 && !H(u8, 0x49E) && H(float, 0xF8) > 0.025000002f)
        EmitHeroTimedEffects();
    ApplyHeroGravityAndJumpMotion();
    ProbeHeroAirborneWallContact();
    goto finish;
}


case 22:
{
    float speed = cam_get_view_space_vector_length(HP(0xF0));
    if (!H(s16, 0x34E) && H(int, 0x1B8) >= 11) speed -= 0.0027777778f;
    else speed -= 0.0011111111f;
    if (speed < 0.0f) speed = 0.0f;
    if (H(u8, 0x1497)) hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
    cam_set_view_space_vector_length(HP(0xF0), HP(0xF0), speed);
    shared_scale = 0.004f;
    { hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0xf0), shared_scale); goto finish; }
}


    case 0x8C:
        qzero(g_drive_velocity_view);
        H(float, 0xF8) = -0.38333336f;
        goto finish;

case 0x62:
{

    float distance;
    u8 mode;
    float weight;
    FastVecSub(&workspace.state_62.difference, &H(Vec4, 0x18a0), &H(Vec4, 0x80));
    H(float, 0x1a0) = mat_fast_helper_a(workspace.state_62.difference.x, workspace.state_62.difference.y);
    distance = vec_length_xy(&workspace.state_62.difference);
    if (0.200000003f < distance) {
        hero_ptr = (u8 *)g_hero_state;
        FLD(hero_ptr, float, 0x24b8) = 1.0f;
        H(float, 0x1a0) = mat_fast_helper_a(workspace.state_62.difference.x, workspace.state_62.difference.y);
        H(float, 0x1b0) = distance; /* store in ordinary branch delay slot */
        if (distance < g_hero_distance_params[0][2]) H(float, 0x1b0) = g_hero_distance_params[0][1] * 0.0166666675f;
        else H(float, 0x1b0) = g_hero_distance_params[1][1] * 0.0166666675f;
        if (H(u8, 0x22b4) == 1) H(float, 0x1b0) = 0.0150000006f;
    } else {
        H(float, 0x24b8) = 1.0f;
        H(float, 0x1a0) = H(float, 0x18ac);
        H(float, 0x1b0) = 0.0f;
    }
    weight = 1.0f;
    mode = H(u8, 0x22b4);
    if (mode == 3) hero_steer_heading(0, 0.0299999993f, 0.300000012f, 0.0930842459f);
    else if (mode == 1) hero_steer_heading(0, 0.0299999993f, 0.300000012f, 0.130899712f);
    else if (mode == 0) hero_steer_heading(0, 0.0299999993f, 0.300000012f, 0.130899712f);
    else goto turn_done;
    if (H(u8, 0x22b4) == 0) hero_apply_mode_pose_offsets();
turn_done:
    hero_approach_speed(weight * 0.00499999989f, 0.00555555569f);
    hero_compute_push_direction(99999.0f);
    if (H(u8, 0x22b4) == 0) hero_slide_along_walls(1);
    if (H(s16, 0x34E)) { hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0x110), 0.0069444445f); hero_cancel_velocity_into_wall(); goto finish; }
    hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0xf0), 0.0150000006f); goto finish;
}



case 0x63:
{

    FastVecSub(&workspace.state_63.difference, &H(Vec4, 0x18a0), &H(Vec4, 0x80));
    if (FastVecDot(&workspace.state_63.difference, &H(Vec4, 0x160)) < 0.0f)
        vec_clear_128(&H(Vec4, 0x160));
    vec_clear_128(&H(Vec4, 0xf0));
    hero_shrink_vector_by_amount(0.0075000003f);
    hero_slide_along_walls(0);
    if (H(s16, 0x34E)) { hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0x110), 0.0069444445f); hero_cancel_velocity_into_wall(); goto finish; }
    hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0xf0), 0.0150000006f); goto finish;
}



case 0x3C: case 100:
    vec_clear_128(HP(0xF0));goto finish;


case 0x65:
    vec_clear_128(&H(Vec4, 0xf0));
    if ((float)H(s32, 0x18c0) * 0.5f < H(float, 0x334) - H(float, 0x88))
        H(float, 0xf8) = -0.00416666688f;
    else H(float, 0xf8) = -0.0166666675f;
    goto finish;



case 0x79:
    part_emit_hero_radial_particles();
    /* fall through */


case 0x78:
    vec_clear_128(&H(Vec4, 0xf0));
    H(float, 0xf8) = -0.0166666675f;
    goto finish;



case 0x7a:
    vec_clear_128(&H(Vec4, 0xf0));
    H(float, 0xf8) = -0.00583333336f;
    goto finish;



case 0x3F: case 0x43:
    hero_try_surface_push_response(3.7f,0.0f,0.35f);hero_resolve_stick_direction(1.0f, 0);H(float,0x1B0)=0.0f;
    hero_approach_speed(0.0f,0.0035f);vec_clear_128(HP(0xF0));hero_slide_along_walls(0);
    if (H(s16, 0x34E)) { hero_apply_mode_transform(&H(Vec4, 0xf0), HP(0x130), 0.0069444445f); hero_cancel_velocity_into_wall(); goto finish; }
    hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0xf0), 0.0150000006f); goto finish;


    case 0x4D: {
        char *t = (char *)&g_hero_anim_records[H(s16, 0xBFC)];
        H(float, 0x1B0) = 0.0f;
        if ((FLD(t, s32, 0x04) == 0 || FLD(t, s32, 0x04) == 1) && H(float, 0xC38) < 5.5f) H(float, 0x1B0) = 0.058333337f;
        if (H(s32, 0xC2C) == 0 && (f32)FLD(t, s32, 0x1C) <= H(float, 0xC38) && H(float, 0xC38) <= (f32)FLD(t, s32, 0x20)) {
            s32 side = 2;
            if (FLD(t, s32, 0x04) == 1) side = 0;
            moby_transform_joint_to_world(H(Moby *, 0x2290), side, &workspace.mine.s10);
            moby_transform_joint_to_world(H(Moby *, 0x2290), side | 1, &workspace.mine.s20);
            FastVecAdd(&workspace.mine.s00, &workspace.mine.s10, &workspace.mine.s20);
            FastVecScale(&workspace.mine.s00, &workspace.mine.s00, 0.5f);
            coll_sweep_from_object(H(Moby *, 0x2290), &workspace.mine.s00, 0x10000, 0.25f, 1.0f, 1.0f, 0, 1, 0);
        }
        ApproachValue(&H(float, 0xC20), 1.0f, 0.2f);
        if (H(s32, 0xBE8) || H(Moby *, 0xBE4)) {
            H(float, 0x1A0) = H(float, 0xBEC);
            hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
        } else {
            hero_l00_select_aim_target(5.0f, 0.78539824f, 0.78539824f);
        }
        hero_approach_speed(0.010277778f, 0.007777778f);
        if (H(s32, 0xBE8)) {
            if (H(u8, 0x22C3) == 2) hero_set_push_direction(&H(Vec, 0xBC0));
            else hero_compute_push_direction(H(float, 0xBEC));
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (H(s16, 0x34E)) {
            H(float, 0xF8) = H(float, 0x118) - 0.0069444445f;
            hero_cancel_velocity_into_wall();
        } else {
            H(float, 0xF8) -= 0.015000001f;
        }
        hero_try_surface_push_response(0.7f, 0.0f, 0.3f);
        goto finish;
    }

case 0x4B:
    hero_resolve_stick_direction(0.033333335f, 0);hero_steer_heading(0,0.04f,0.2f,0.14544412f);
    hero_approach_speed(0.004166667f,0.0019444445f);hero_compute_push_direction(99999.0f);
    cam_project_vector_onto_view_plane(HP(0xF0),HP(0xF0));shared_scale=0.024000002f;{ hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0xf0), shared_scale); goto finish; }


case 0x4E:
    H(float,0x1A0)=H(float,0x32C);H(float,0x1B0)=0.09166667f;
    ApproachHeroVelocity(0.0069444445f);
    hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0x130), 0.005f); goto finish;




case 0x41:
    hero_resolve_stick_direction(0.050000004f, 0);
    if (!H(s16,0x1E0)) hero_update_airborne_steering();
    hero_apply_mode_transform(HP(0xF0),HP(0xF0),0.0033333334f);
    if (H(float,0xF8)< -0.16666667f) H(float,0xF8)=-0.16666667f;
    goto finish;


case 0x44:
    if (H(float,0xF8)>0.0f) hero_start_pose_offset(0.0f,0.20943955f,0.0f);
    shared_scale=0.0055555557f;{ hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0xf0), shared_scale); goto finish; }


case 0x40: case 0x4C:
{
    float acceleration,maximum,turn;
    hero_resolve_stick_direction(0.050000004f, 0);
    maximum=0.16580631f;acceleration=0.033f;
    if (H(u8,0x40F)) {maximum=0.19489513f;acceleration=0.037f;}
    hero_steer_heading(0,acceleration,0.15f,maximum);hero_approach_speed(0.005f,0.0055555557f);
    if (H(float,0x174)<0.011666667f) {
        H(u8,0x40C)=1;
        if (math_fabs(H(float,0x1A8))>1.7453294f && H(float,0x24B8)>0.8f) H(u8,0x40F)=1;
    }
    {
        float firstAngle=ReadPadFloatHistory(0),secondAngle=ReadPadFloatHistory(2);
        if (FastDiffRots(firstAngle,secondAngle)>2.617994f &&
            math_fabs(H(float,0x1A8))>1.2217306f && H(float,0x24B8)>0.8f) {
            H(u8,0x40F)=1;H(u8,0x40C)=1;
        }
    }
    if (math_fabs(H(float,0x1A8))<0.087266475f) H(u8,0x40C)=0;
    if (H(u8,0x40F)) {
        if (math_fabs(H(float,0x1A8))<0.06981318f) H(u8,0x40F)=0;
        if (H(u8,0x40F)) {
            turn=0.050000004f-math_fabs(H(float,0x1A8))*0.02122066f;
            if (turn<0.0f) turn=0.0f;
            if (turn<H(float,0x1B0)) H(float,0x1B0)=turn;
        }
    }
    if (H(u8,0x40C)) hero_compute_push_direction(H(float,0x1A0));
    else hero_compute_push_direction(99999.0f);
    shared_mode=1;
    { hero_slide_along_walls(shared_mode); if (H(s16, 0x34E)) { hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0x130), 0.0069444445f); hero_cancel_velocity_into_wall(); } else hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0xf0), 0.0150000006f); goto finish; }
}


case 0x42:
{
    float speed=vec_length_xy(HP(0xF0));
    if (H(s16,0x34E)) speed*=0.99f; else speed*=0.92f;
    func_L00_002EE4D8(HP(0xF0),HP(0xF0),speed);
    H(float,0xF8)=0.0f;

    if (H(s16,0x34E)) { hero_apply_mode_transform(HP(0xF0),HP(0x120),0.0061111115f); goto finish; }
    shared_scale=0.004f;{ hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0xf0), shared_scale); goto finish; }
}


case 0x49: case 0x4A:
{

    H(float,0xC20)=1.3f;
    FastVecSub(HP(0x190),HP(0x560),HP(0x550));
    H(float,0x1A0)=mat_fast_helper_a(H(float,0x190),H(float,0x194));
    hero_steer_heading(0,0.02f,0.2f,0.078539826f);
    FastVecSub(&workspace.state_49.line,HP(0x560),HP(0x550));vec_clear_128(HP(0xF0));
    if (H(u32,0x2294)==0x49) FastVecCross(&workspace.state_49.side,HP(0x2C0),&workspace.state_49.line);
    else FastVecCross(&workspace.state_49.side,&workspace.state_49.line,HP(0x2C0));
    vec_scale_to_length(&workspace.state_49.side,&workspace.state_49.side,0.2f);FastVecAdd(&workspace.state_49.candidate,HP(0x80),&workspace.state_49.side);
    if (hero_find_ledge_grab(HP(0x80),HP(0x90),0) && hero_find_ledge_grab(&workspace.state_49.candidate,HP(0x90),&workspace.state_49.hitPosition)) {
        FastVecSub(HP(0xF0),&workspace.state_49.hitPosition,HP(0x80));
        shared_index=FloatToInt(H(float,0xC38));shared_table=g_hero_shared_table;
        { vec_scale_to_length(HP(0xF0), HP(0xF0), shared_table[shared_index] * 0.5f); goto finish; }
    }
    goto finish;
}


case 0x56:
case 0x5f:
    hero_try_surface_push_response(3.70000005f, 0.0f, 0.349999994f);
    hero_resolve_stick_direction(1.0f, 0);
    H(float, 0x1b0) = 0.0f;
    hero_approach_speed(0.0f, 0.00491666701f);
    vec_clear_128(&H(Vec4, 0xf0));
    hero_shrink_vector_by_amount(0.00491666701f);
    hero_slide_along_walls(0);
    if (H(s16, 0x34E)) { hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0x130), 0.0069444445f); hero_cancel_velocity_into_wall(); goto finish; }
    hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0xf0), 0.0150000006f); goto finish;



case 0x5d:
{


    s32 mode;
    int range = 50;
    hero_resolve_stick_direction(1.0f, 0);
    hero_steer_heading(0, 0.0199999996f, 0.200000003f, 0.0319977067f);
    H(float, 0x1b0) = 0.0f;
    vec_clear_128(&H(Vec4, 0xf0));
    hero_shrink_vector_by_amount(0.00491666701f);
    if (H(s32, 0xc2c) == 0) {
        {
            float offset = 1.5f;
            if (H(short, 0xbfc) == 2) offset = 5.5f;
            hero_build_relative_point(&workspace.state_5d.local_offset, 0, offset, 0.0f, 0.0f);
        }
        make_hit_descriptor(&workspace.state_5d.probe, H(u8 *, 0x2290), 0xb0000, range, &workspace.state_5d.local_offset);
        workspace.state_5d.probe.vector.w = 5627.9248f; /* exact bits 0x45afdf66 */
        workspace.state_5d.probe.type = 7;
        workspace.state_5d.probe.kind = 1;
        workspace.state_5d.probe.id = *(u16 *)(H(u8 *, 0x2290) + 0xaa);
        switch (H(short, 0xbfc)) {
        case 0:
            if (7.0f < H(float, 0xc38) && H(float, 0xc38) < 14.0f) {
                moby_transform_joint_to_world(H(u8 *, 0x2290), 3, &workspace.state_5d.effect_position);
                coll_process_hit(&workspace.state_5d.effect_position, 0x10, 2.70000005f, H(u8 *, 0x2290), &workspace.state_5d.probe);
            }
            break;
        case 1:
            if (7.0f < H(float, 0xc38) && H(float, 0xc38) < 14.0f) {
                moby_transform_joint_to_world(H(u8 *, 0x2290), 4, &workspace.state_5d.effect_position);
                coll_process_hit(&workspace.state_5d.effect_position, 0x10, 2.70000005f, H(u8 *, 0x2290), &workspace.state_5d.probe);
            }
            break;
        case 2:
            if (14.0f < H(float, 0xc38) && H(float, 0xc38) < 21.0f) {
                moby_transform_joint_to_world(H(u8 *, 0x2290), 3, &workspace.state_5d.effect_position);
                moby_transform_joint_to_world(H(u8 *, 0x2290), 4, &workspace.state_5d.midpoint);
                FastVecAdd(&workspace.state_5d.midpoint, &workspace.state_5d.effect_position, &workspace.state_5d.midpoint);
                FastVecScale(&workspace.state_5d.midpoint, &workspace.state_5d.midpoint, 0.5f);
                coll_process_hit(&workspace.state_5d.midpoint, 0x10, 2.70000005f, H(u8 *, 0x2290), &workspace.state_5d.probe);
            }
            break;
        }
    }
    switch (H(short, 0xbfc)) {
    case 0: case 1:
        if (H(s32, 0xc2c) == 0 && 7.0f <= H(float, 0xc38) && H(float, 0xc38) < 15.6999998f)
            H(float, 0x1b0) = 0.400000036f;
        hero_approach_speed(0.0500000007f, 0.0388888903f);
        hero_compute_push_direction(99999.0f);
        break;
    case 2:
        if (H(s32, 0xc2c) == 0 && 11.0f <= H(float, 0xc38) && H(float, 0xc38) < 20.0f)
            H(float, 0x1b0) = 0.5f;
        hero_approach_speed(0.0416666679f, 0.0333333351f);
        hero_compute_push_direction(99999.0f);
        break;
    }
    hero_slide_along_walls(1);
    if (H(s16, 0x34E)) { hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0x130), 0.0069444445f); goto finish; }
    hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0xf0), 0.0150000006f); goto finish;
}



case 0x5e:
{

    H(float, 0x1b0) = 0.0f;
    hero_approach_speed(0.0f, 0.00491666701f);
    vec_clear_128(&H(Vec4, 0xf0));
    hero_shrink_vector_by_amount(0.00491666701f);
    if (H(s32, 0xc2c) == 0) {
        /* Ordered FP comparisons matter: retain the retail NaN fallthrough. */
        if (22.0f < H(float, 0xc38) && H(float, 0xc38) < 55.0f) {
            H(float, 0xc20) = 1.0f;
        } else if (H(s32, 0xc2c) == 0 && H(float, 0xc38) <= 22.0f) {
            moby_transform_joint_to_world(H(u8 *, 0x2290), 4, &workspace.state_5e.effect_position);
            keyed_object_place(hero_moby, &workspace.state_5e.effect_position, 1);
            H(float, 0xc20) = 1.0f;
        }
    }
    { if (H(s16, 0x34E)) { hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0x130), 0.0069444445f); hero_cancel_velocity_into_wall(); goto finish; } hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0xf0), 0.0150000006f); goto finish; }
}



case 0x58:
{

    hero_resolve_stick_direction(0.216666684f, 0);
    hero_build_relative_point(&workspace.state_58.effect_position, 1, 0.0f, 0.0f, -1.0f);
    coll_sweep_from_object(H(u8 *, 0x2290), &workspace.state_58.effect_position, 0x30000,
                 3.5f, 2.0f, 1.0f, 0, 1, 0);
    if (H(short, 0x1e0) == 0) hero_update_airborne_steering();
    hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0xf0), 0.0102777779f);
    if (cam_get_view_space_height(&H(Vec4, 0xf0)) < -0.950000048f) {
        shared_speed = -0.950000048f;
        { cam_set_view_space_height(&H(Vec4, 0xf0), &H(Vec4, 0xf0), shared_speed); goto finish; }
    }
    goto finish;
}



case 0x57:
{

    float first_angle, second_angle, turn;
    s32 i;
    FastDiffRots(H(float, 0x98), H(float, 0x1a0));
    for (i = 0; i < 3; ++i) {
        float angle = FastAddRotations(-0.785398245f, (float)i * 0.785398245f);
        hero_build_relative_offset(&workspace.state_57.effect_position, 1, 1.79999995f, angle, 1.39999998f);
        coll_sweep_from_object(H(u8 *, 0x2290), &workspace.state_57.effect_position, 0x04000000,
                     2.70000005f, 2.0f, 1.0f, 0, 1, 0);
    }
    shared_limit = 0.078539826f;
    hero_resolve_stick_direction(0.216666684f, 0);
    if (H(s32, 0x1b8) < 3) {
        H(u8, 0x40c) = 1;
        if (1.74532938f < math_fabs(H(float, 0x1a8)) &&
            0.800000012f < H(float, 0x24b8)) H(u8, 0x40f) = 1;
    }
    first_angle = ReadPadFloatHistory(0);
    second_angle = ReadPadFloatHistory(2);
    if (2.61799407f < FastDiffRots(first_angle, second_angle) &&
        1.22173059f < math_fabs(H(float, 0x1a8)) &&
        0.800000012f < H(float, 0x24b8)) {
        H(u8, 0x40f) = 1;
        H(u8, 0x40c) = 1;
    }
    if (math_fabs(H(float, 0x1a8)) < 0.087266475f) H(u8, 0x40c) = 0;
    do {
    if (H(u8, 0x40f) != 0) {
        if (math_fabs(H(float, 0x1a8)) < 0.069813177f) H(u8, 0x40f) = 0;
        if (H(u8, 0x40f) != 0) shared_limit = 0.107628651f;
    }
    shared_rate = 0.300000012f;
    } while (0);
    if (H(short, 0x1454) != 0) {
        hero_update_turn_from_anim();
    } else {
        H(float, 0x1458) = H(float, 0x98);
        qcopy(&H(Vec4, 0x1440), &H(Vec4, 0x0));
        hero_steer_heading(0, 0.0274999999f, shared_rate, shared_limit);
    }
    hero_approach_speed(0.0102777779f, 0.00555555569f);
    if (H(short, 0x1454) == 0) {
        turn = H(float, 0x1a4) * 17.0f;
        if (1.89999998f < turn) turn = 1.89999998f;
        else if (turn < -1.89999998f) turn = -1.89999998f;
        FLD(g_hero_tuning_block, float, 0x1494) = 0.0240000002f;
        FLD(g_hero_tuning_block, float, 0x1334) = 0.0270000007f;
        FLD(g_hero_tuning_block, float, 0x13E4) = 0.0199999996f;
        FLD(g_hero_tuning_block, float, 0x1498) = 0.300000012f;
        FLD(g_hero_tuning_block, float, 0x1338) = 0.300000012f;
        FLD(g_hero_tuning_block, float, 0x13E8) = 0.300000012f;
        FLD(g_hero_tuning_block, float, 0x12F0) = -turn * 0.200000003f;
        FLD(g_hero_tuning_block, float, 0x12F8) = turn * 0.370000005f;
        FLD(g_hero_tuning_block, float, 0x13A8) = turn * 0.569999993f;
    }
    if (H(u8, 0x40c) || H(short, 0x1454)) {
        if (H(short, 0x1454)) hero_set_push_direction(&H(Vec4, 0x1440));
        else hero_set_push_direction(&H(Vec4, 0x190));
    } else hero_compute_push_direction(99999.0f);
    hero_slide_along_walls(1);
    if (H(s16, 0x34E)) {
        hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0x130), 0.0069444445f); hero_cancel_velocity_into_wall();
    } else hero_apply_mode_transform(&H(Vec4, 0xf0), &H(Vec4, 0xf0), 0.0150000006f);
    goto finish;
}



case 0x59:
case 0x5a:
{

    float length, elevation;
    vec_scale_to_length(&workspace.state_59.effect_position, &H(Vec4, 0xf0), 3.5f);
    vec_add_transformed_point(H(u8 *, 0x2290), &workspace.state_59.effect_position, 0.0f, 0.0f, 2.0f);
    FastVecAdd(&workspace.state_59.effect_position, &workspace.state_59.effect_position, &H(Vec4, 0x80));
    coll_sweep_from_object(H(u8 *, 0x2290), &workspace.state_59.effect_position, 0xb0000,
                 5.0f, 100.0f, 1.0f, 0, 1, 0);
    length = cam_get_view_space_vector_length(&H(Vec4, 0xf0));
    if (0.0833333358f < length) {
        FastVecScale(&H(Vec4, 0x190), &H(Vec4, 0xf0), -1.0f);
        hero_steer_heading(0, 0.0500000007f, 0.200000003f, 12.833334f);
    }
    if (H(short, 0x34e)) ApproachValue(&length, 0.0f, 0.0194444451f);
    else length = length * 0.899999976f;
    elevation = cam_get_view_space_height(&H(Vec4, 0xf0));
    cam_set_view_space_vector_length(&H(Vec4, 0xf0), &H(Vec4, 0xf0), length);
    shared_speed = elevation - 0.0152777778f;
    if (0.183333337f < shared_speed) shared_speed = 0.183333337f;
    { cam_set_view_space_height(&H(Vec4, 0xf0), &H(Vec4, 0xf0), shared_speed); goto finish; }
}



case 0x37:
    if (H(u8*,0x2290)[0x43]==0x44) hero_steer_heading(0,0.137f,0.25f,0.20362177f);
    else hero_steer_heading(0,1.0f,0.1f,0.40724355f);
    goto finish;


case 0x60:
case 0x61:
    vec_clear_128(&H(Vec4, 0xf0));
    goto finish;

    default: goto finish;
    }


finish:
    /* A new sub-state or animation restarts its frame counter. */
    if (entry_substate != H(int, 0x2298)) H(int, 0x1C0) = 0;
    if (entry_anim != hero_moby[0x43]) H(int, 0x1C4) = 0;
}
