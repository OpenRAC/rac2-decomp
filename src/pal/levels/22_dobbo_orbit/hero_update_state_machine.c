#include "include_asm.h"

#include "common.h"
#include "structs/vector.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "enums/item_id.h"
typedef unsigned int U128 __attribute__((mode(TI)));
extern unsigned char g_drive_velocity_view[];
#define FLD(base, type, offset) (((struct { u8 pad[offset]; type v; } *)(base))->v)
extern SoundVoices g_sound_state;
extern unsigned char g_hero_tuning_block[];
extern unsigned char g_camera_l22_state[];
typedef struct { u16 count; u16 pad; u32 time; u32 levels; } StatRecord;
typedef struct { StatRecord records[32]; } StatTable;
extern StatTable g_progress_statistics;
extern unsigned int g_frame_counter __attribute__((sda));
extern unsigned int g_current_map_index __attribute__((sda));
extern PadState g_pad_state;
extern u32 g_pad_pressed_flags;
extern u16 g_hero_state_machine_word;
static __inline__ void stat_bump(StatTable *table, int index)
{
    u32 clock;
    if (table->records[index].count < 0xFFFF) table->records[index].count++;
    clock = g_frame_counter;
    if (table->records[index].time < ((s32)clock * 5 + 2) / 6) table->records[index].time = ((s32)clock * 5 + 2) / 6;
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
extern void part_emit_hero_side_particles_pal(int, int);
extern void part_emit_hero_trail_spark_pal(int, int);
extern void EmitHeroRandomizedMotionEffects_pal(int, int, int);
extern void part_emit_hero_dust_and_debris_pal(int, int, int);
extern void EmitHeroTimedEffects_pal(void);
extern float AdjustHeroAnimationSpeedForTargetFrame(float, float, float, float);
extern void hero_start_pose_offset(float, float, float);
extern int hero_slot_item_id(int);
extern int hero_find_ledge_grab_pal(void *, void *, void *);
extern void ProbeHeroAirborneWallContact_pal(void);
extern void hero_update_turn_from_anim_pal(void);
extern int math_is_below_plane_within_depth(float);
extern void hero_resolve_stick_direction(float, int);
extern void hero_update_target_speed_pal(void);
extern void hero_steer_heading(int, float, float, float);
extern void hero_set_turn_rates_pal(void);
extern void hero_approach_speed(float, float);
extern void hero_compute_push_direction(float);
extern void hero_set_push_direction(void *);
extern void hero_build_move_impulse(float, float);
extern float hero_get_speed_along_forward(void *);
extern void ApplyHeroGravityAndJumpMotion_pal(void);
extern void hero_update_airborne_steering_pal(void);
extern void hero_l00_select_aim_target(float, float, float);
extern void hero_apply_mode_pose_offsets_pal(void);
extern void UpdateHeroMotionResponseParameters_pal(void);
extern void UpdateHeroLeanAndSwayParameters(void);
extern void hero_shrink_vector_by_amount(float);
extern void hero_steer_reference_point_pal(void);
extern float hero_get_direction_angle_delta(void *, int);
extern int hero_play_sound(int index, int flags);
extern void snd_update_slot_object(int, void *, int);
extern void hero_try_surface_push_response(float, float, float);
extern void hero_setup_attached_object_transform_pal(void);
extern int hero_try_start_grab_pal(void);
extern void set_hero_animation_pal(int, int, float);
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
extern void hero_slide_along_walls_pal(int);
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
extern void vec_set_length_xy(void *, void *, float);
extern void matrix_mul_vec3(void *, void *, void *);
extern float FastCos(float);
extern float FastSin(float);
extern float fast_arc_tan(float, float);
extern float FastAddRotations(float, float);
extern float fast_subtract_rotations(float, float);
extern float FastDiffRots(float, float);
extern int FloatToInt(float);
extern void make_hit_descriptor(void *, void *, int, float, void *);
extern void moby_queue_hit(void *, void *, int, void *, void *, float);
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
extern int fast_dec_word_timer(void *);
extern float FastVecDot(void *, void *);
extern float FastVecLength(void *);
extern void gauge_popup_show(int, int, int, float);
extern void *CreateMoby(int);
extern void func_002A0F48(void *);
extern int math_random_int_range(int, int);
extern float math_random_float_range(float, float);
extern float math_random_signed_float_range(float, float);
extern float vec_spring_to_target(void *, void *, void *, float, float, float);
extern void part_spawn_white_flash_pal(void *, void *, int, float);
extern int PlayMobySound(int, int, void *);
extern void pad_clamp_stick_to_unit_range(void *, void *, float);
extern void cam_set_limits_first(float, float);
extern void cam_set_limits_third(float, float);
extern void cam_set_limits_fourth(float, float);
extern void hero_get_offset_vector(void *);
extern void hero_rotate_matrix(float, float, float);
extern void hero_cancel_velocity_into_wall_pal(void);
extern void ApproachHeroVelocity_pal(float);
extern void part_emit_hero_radial_particles_pal(void);
extern void hero_update_height_offset_pal(void);
extern void hero_build_relative_offset(void *, int, float, float, float);
extern void cam_set_view_space_height(void *, void *, float);
extern s32 func_L00_002EE4D8(void *, void *, float);
extern int math_lerp_int(int, int, float);
extern int path_advance_index(void *, int, int, int);
extern u8 g_item_slot_to_record[];
extern u32 g_frame_l22_counter __attribute__((sda));
extern float g_hero_speed_blend_table[], g_hero_shared_table[];
extern WeaponRow g_weapon_l22_table[];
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
extern void part_emit_effects_at_nearby_mobys_pal(void *,int);
extern void level_init_pending_slot(void *,void *);
extern void level_append_record_to_table(void *,int,int,float);
extern void vec_add_offset(void *,void *,float,float,float);
extern void *part_spawn_two_point_effect(void *,void *,float);
extern int shop_get_entry_for_state(int);
extern float g_hero_distance_params[][4] __attribute__((sda));
extern s32 coll_sweep_from_object(u8 *object, const Vec4A *position, s32 mask,
                        float radius, float strength, float direction_scale, s32 type, s32 kind, s32 last);
extern void keyed_object_place(u8 *object, const Vec4A *position, s32 alternate);
extern void moby_transform_joint_to_world(u8 *object, s32 joint_index, Vec4A *out);
extern void vec_add_transformed_point(u8 *object, Vec4A *out, float x, float y, float z);
extern s32 math_update_angle_and_blend(float *angle, s32 first_color, s32 second_color, float step);
extern s32 Spline_AdvanceByDistance(void *path, Vec4A *out, s32 *index, float *fraction, float step, s32 wrap);
extern s32 find_nearest_path_point(void *path, Vec4A *position, Vec4A *state, s32 *index, float *fraction,
                            s32 wrap, float max_distance, float first, float second);
extern void hero_apply_reference_tilt_rotation(const Vec4A *input, Vec4A output_matrix[4], s32 mode,
                            float first, float second, float third);
extern u8 *part_spawn_bubble_pal(const Vec4A *from, const Vec4A *to, float radius, float floor);
typedef struct Probe48 {
    Vec4A vector;             
    u32 unused10;
    u32 unused14;
    u8 type;                 
    u8 kind;                 
    u16 id;                  
    u32 unused1c[5];
} Probe48;
typedef union Vec { U128 q; f32 f[4]; } Vec;
typedef struct Moby {
    u8 pad0[0x10];
      Vec pos;
    u8 pad20[0x3];
      u8 f23;
    u8 pad24[0xC];
      u8 f30;
      u8 f31;
      u16 f32;
      u16 f34;
    u8 pad36[0xB];
      u8 f41;
      u8 f42;
      u8 f43;
    u8 pad44[0x1C];
      u8 f60;
    u8 pad61[0x7];
      u8* f68;
    u8 pad6C[0x3E];
      s16 fAA;
    u8 padAC[0x14];
      Vec fC0[3];
      Vec rot;
} Moby;
extern s32 PH_D1;
extern float PH_G1(void *);
extern void PH_G2(void *, float, float);
extern float PH_G3(float);
extern float PH_G4(float);
extern char PH_D2[] MACRO_ADDR;
extern void moby_l00_raise_state_to_8();
extern void moby_raise_state_to_eight_copy();

/* Per-frame state switch for the hero in this level (PAL): runs the movement, animation and effects of the hero's current state. */
void hero_l22_update_state_machine_pal(void)
{
    u8 *entry_object = g_hero.moby;
    int entry_substate = g_hero.state.step;
    u8 entry_animation = entry_object[0x43];
    float shared_scale, shared_speed;
    float shared_rate;
    float shared_limit;
    int shared_mode, shared_index;
    float *shared_table;
    u8 *hero_bytes;
    u8 *shared_object;

    /* Only one state arm runs per invocation. Its temporary vectors and probe
     * records share storage; every pointer passed to a common tail is resident. */
    union {
        struct {
            Vec4A forward;
        } state_00;
        struct {
            Vec4A position;
            Vec4A velocity;
            Vec4A lateral;
        } state_32;
        struct {
            Vec4A joint_position;
            Vec4A projected_position;
            Vec4A offset;
        } state_67;
        struct {
            Vec4A local;
            Vec4A impulse;
            Vec4A output_matrix[4];
        } state_86;
        struct {
            Vec4A target_position;
            Vec4A desired;
            Vec4A offset;
        } state_24;
        struct {
            Vec4A target_position;
            Vec4A relative;
            Vec4A scaled;
            Vec4A delta;
        } state_25;
        struct {
            Vec4A direction;
            Vec4A angles;
            Vec4A matrices[4];
            Vec4A rotation;
            Vec4A inverse[4];
            Vec4A lateral;
            Vec4A relative;
            Vec4A point;
        } state_2b;
        struct {
            Vec4A delta;             /* also the contact origin */
            union {
                Vec4A movement;
                unsigned char contact[48] __attribute__((aligned(16)));
            } u;
            Vec4A force;
        } state_14;
        struct {
            unsigned char query[48] __attribute__((aligned(16)));
            Vec4A impulse;
            Vec4A point;
        } state_1f;
        struct {
            Vec4A impulse;
        } state_02;
        struct {
            Vec4A local;
            Vec4A target_position;
            Vec4A impulse;
        } state_7b;
        struct {
            Vec4A position;
            Vec4A velocity;
        } state_30;
        struct {
            Vec4A first;             /* path sample, or the spawned debris origin */
            Vec4A second;            /* second path sample, or the debris velocity */
            union {
                struct { Vec4A displacement; Vec4A previous_step; } d;
                struct { Vec4A probe_a; Vec4A probe_b; } p;
                unsigned char query[48] __attribute__((aligned(16)));
            } u;
            Vec4A direction;
            Vec4A position;
        } state_27;
        struct {
            Vec4A reference_position;
            Vec4A particle_position; /* later the path position */
            Vec4A particle_velocity; /* later the path difference */
        } state_71;
        struct {
            Vec4A contact;           /* first vector of a 64-byte contact record */
            Vec4A contact_rest[3];
            Vec4A side;
            Vec4A candidate;
            Vec4A direction;
        } state_19;
        struct {
            Vec4A rotation;
        } state_06;
        struct {
            Vec4A origin;
            Vec4A endpoint;          /* also the push force */
        } state_07;
        struct {
            Vec4A difference;
        } state_62;
        struct {
            Vec4A difference;
        } state_63;
        struct {
            Vec4A middle;
            Vec4A first;
            Vec4A second;
        } state_4d;
        struct {
            Vec4A hit_position;       /* first vector of a 64-byte contact record */
            Vec4A hit_rest[3];
            Vec4A side;
            Vec4A candidate;
            Vec4A line;
        } state_49;
        struct {
            Vec4A effect_position;
            Probe48 probe;
            Vec4A local_offset;
            Vec4A midpoint;
        } state_5d;
        struct {
            Vec4A effect_position;
        } state_5e;
        struct {
            Vec4A effect_position;
        } state_58;
        struct {
            Vec4A effect_position;
        } state_57;
        struct {
            Vec4A effect_position;
        } state_59;
        struct { Vec s00, s10, s20, s30, s40, s50, s60; } mine;
        struct { Vec a, b, m1[4], e, m2[4], vB0, vC0, vD0; } mine2b;
    } workspace;

    switch (g_hero.state.current) {
/* Hand reconstruction of the first state groups; offsets are in g_hero. */
case HERO_STATE_IDLE: case HERO_STATE_LOOK: case HERO_STATE_STOP: case HERO_STATE_CROUCH: case HERO_STATE_VISIBOMB: case HERO_STATE_LOOK_WITH_WEAPON: case HERO_STATE_STAND_STILL_30:
case HERO_STATE_DYING: case HERO_STATE_MAGNET_ATTACK: case HERO_STATE_STAND_STILL: case HERO_STATE_ELECTRIC_DEATH:
{
    float step;
    if (g_hero.wading) part_spawn_jittered_after_delay(15, 30);
    if (g_hero.on_ice_ground) hero_build_move_impulse(0.7f, 0.0f);
    else hero_build_move_impulse(0.5f, 0.040000003f);
    hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
    hero_resolve_stick_direction(1.0f, 0);
    if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) && g_hero.hide_hero) {

        *(U128 *)&workspace.state_00.forward = 0; workspace.state_00.forward.x = 1.0f;
        matrix_mul_vec3(((void *)&*(u8 *)g_hero.motion.move_dir), &workspace.state_00.forward, &FLD(g_camera_l22_state, u8, 0x370));
        g_hero.motion.move_yaw = FLD(g_camera_l22_state, float, 0x158);
        hero_steer_heading(0, 1.44f, 0.0f, 3.4906592f);
        if (g_hero.item_hands && g_hero.state_timer == 100) {
            stat_bump(&g_progress_statistics, 18);
        }
    }
    if (g_hero.state.current == HERO_STATE_STOP && hero_try_start_grab_pal()) goto finish;
    if (g_hero.state.current == HERO_STATE_CROUCH &&
        (g_hero.stick_magnitude > 0.2f || (((u8 *)g_hero.moby))[0x43] == 14 || (((u8 *)g_hero.moby))[0x43] == 15)) {
        if (g_hero.state.current == HERO_STATE_CROUCH) hero_steer_heading(0, 0.0028800003f, 0.10080001f, 0.13962635f);
        if (math_fabs(g_hero.motion.yaw_rate) > 0.0069813184f) {
            int anim = g_hero.motion.yaw_rate < 0.0f;
            anim += 14;
            if ((((u8 *)g_hero.moby))[0x43] != anim)
                set_hero_animation_pal(anim, 0, 4.0f);
            g_hero.anim_speed = math_fabs(g_hero.motion.yaw_rate) * 12.564863f;
            if (g_hero.anim_speed < 0.55f) g_hero.anim_speed = 0.55f;
            if (g_hero.anim_speed > 2.5f) g_hero.anim_speed = 2.5f;
        } else if (g_hero.motion.yaw_rate == 0.0f && (((u8 *)g_hero.moby))[0x43] != 13) {
            set_hero_animation_pal(13, 0, 6.0f);
        }
    }
    g_hero.target_speed = 0.0f;
    if (g_hero.state.current == HERO_STATE_STOP) {
        float rate = g_hero.motion.move_slope + 1.0f;
        if (rate > 1.0f) rate = 1.0f;
        step = rate * 0.0108f;
        g_hero.stop_decel = step;
        if ((((u8 *)g_hero.moby))[0x42] == (((u8 *)g_hero.moby))[0x43]) {
            shared_rate = g_hero.motion.flat_speed / step;
            if (shared_rate > 4.0f && (float)(((u8 *)g_hero.moby))[0x41] < 5.5f) {
                AdjustHeroAnimationSpeedForTargetFrame(13.0f, shared_rate, 0.5f, -1.0f);
                if (g_hero.anim_speed > 1.1f) g_hero.anim_speed = 1.1f;
            } else if ((float)(((u8 *)g_hero.moby))[0x41] > 6.5f) g_hero.anim_speed = 1.0f;
        }
    } else if (g_hero.state.current == HERO_STATE_CROUCH) {
        step = g_hero.on_ice_ground ? 0.00068000006f : 0.0108f;
    } else step = 0.007080001f;
    hero_approach_speed(0.0f, step);
    vec_clear_128(((void *)&*(u8 *)g_hero.motion.velocity));
    hero_shrink_vector_by_amount(step);
    if (g_hero.on_magnet_ground && g_status_flag_b[3]) {
        if (g_hero.ground_distance > 0.2f) { hero_apply_mode_transform(((void *)&*(u8 *)g_hero.motion.velocity),((void *)&*(u8 *)g_hero.motion.resolved_velocity),0.0088f); goto finish; }
        hero_apply_mode_transform(((void *)&*(u8 *)g_hero.motion.velocity), ((void *)&*(u8 *)g_hero.motion.velocity), 0.0216f);
        if ((int)g_hero.ground_moby) {
            qcopy(&*(U128 *)&g_hero.motion, &*(U128 *)g_hero.ground_point);
            g_hero.air_frames = 0;
            g_hero.ground_distance = 0.0f;
        }
        goto finish;
    }
    hero_slide_along_walls_pal(0);
    if (g_hero.air_frames) { hero_apply_mode_transform(&*(Vec4A *)g_hero.motion.velocity, &*(Vec4A *)g_hero.motion.resolved_velocity_z, 0.010000001f); hero_cancel_velocity_into_wall_pal(); }
    else hero_apply_mode_transform(&*(Vec4A *)g_hero.motion.velocity, &*(Vec4A *)g_hero.motion.velocity, 0.0216f);
    goto finish;
}


    case HERO_STATE_FREEZE_IN_WATER:
    {
        u8 *hero = &g_hero;
        if (FLD(hero, Moby *, 0x7A4) == 0) {
            Moby *m = CreateMoby(0x52A);
            FLD(hero, Moby *, 0x7A4) = m;
            if (FLD(hero, Moby *, 0x7A4) != 0) {
                qcopy(&m->pos, &FLD(hero, Vec, 0x80));
                qcopy(&m->rot, &FLD(hero, Vec, 0x90));
                m->f32 = 0x40;
                FLD(hero, Moby *, 0x7A4)->f31 = 1;
                FLD(hero, Moby *, 0x7A4)->f30 = 0;
                FLD(hero, Moby *, 0x7A4)->f23 = 0;
                FLD(hero, Moby *, 0x7A4)->f34 |= 0x800;
                func_002A0F48(FLD(hero, Moby *, 0x7A4));
                PlayMobySound(0, 0, FLD(hero, Moby *, 0x7A4));
            }
        }
        if (FLD(hero, Moby *, 0x7A4)) {
            Moby *source, *effect;
            FLD(hero, Moby *, 0x7A4)->f23 += FloatToInt(6.0f);
            if (FLD(hero, Moby *, 0x7A4)->f23 > 0x80) FLD(hero, Moby *, 0x7A4)->f23 = 0x80;
            effect = FLD(hero, Moby *, 0x7A4);
            source = FLD(hero, Moby *, 0x2290);
            qcopy(&effect->pos, &source->pos);
            qcopy(&effect->rot, &source->rot);
            func_002A0F48(effect);
        }
        g_hero.motion.velocity[2] = 0.0f;
        func_L00_002EE4D8(&*(Vec *)g_hero.motion.velocity, &*(Vec *)g_hero.motion.velocity, vec_length_xy(&*(Vec *)g_hero.motion.velocity) * 0.90400004f);
        hero_update_height_offset_pal();
        goto finish;
    }

case HERO_STATE_SWIM: case HERO_STATE_SWIM_IDLE: case HERO_STATE_HYDRO_PACK_DASH:
{
    float old_pitch,steer,minimum_steer,pitch_change,controller_scale,rate,maximum_input,steering_limit;
    if (g_hero.state.current==HERO_STATE_HYDRO_PACK_DASH) {
        if (g_hero.state_timer>58) g_hero_state_machine_word=65535;
        snd_update_slot_object(5,g_hero.moby,15);actuator_play_pattern(22);
    } else {
        int slot=g_hero.sound_slots[5];
        if (slot!=-1 && (void *)g_sound_state.voices[slot].moby==g_hero.moby &&
            g_sound_state.voices[slot].state) snd_stop_voice(slot);
        g_hero.sound_slots[5]=-1;
    }
    if (g_hero.splash_effect_timer) {
        int count;
        FastDecTimer(((void *)&*(u8 *)&g_hero.splash_effect_timer));count=(s16)(u16)g_hero.splash_effect_timer>>2;
        if (count>8) count=8;
        EmitHeroRandomizedMotionEffects_pal(count,0,0);
    }
    if (g_hero.state.current==HERO_STATE_SWIM && !g_hero.anim_changing && g_hero.anim_frame>0.0f && g_hero.anim_frame<10.0f)
        EmitHeroRandomizedMotionEffects_pal(4,1,0);
    if (g_hero.state.current==HERO_STATE_SWIM_IDLE && g_hero.state.prev==HERO_STATE_HYDRO_PACK_DASH && g_hero.state_timer<12)
        EmitHeroRandomizedMotionEffects_pal((17-g_hero.state_timer)/3+1,1,0);
    if (g_hero.state.step==1) {
        if (g_hero.state_timer==1) {
            part_emit_hero_dust_and_debris_pal(3,16,0);
            if (g_water_surface)
                RippleDisturb(g_water_surface,g_water_l22_ripple_state,0,g_hero.motion.pos[0],g_hero.motion.pos[1],0.4f,-0.3f);
            g_hero.splash_effect_timer=58;
        }
        ++g_hero.swim_enter_frames;
        if (g_hero.swim_enter_frames>33) g_hero.state.step=0;
    }
    {
        float horizontal=g_pad_state.analog[10], vertical=g_pad_state.analog[11];
        maximum_input=horizontal<vertical?vertical:horizontal;
    }
    steering_limit=0.013962637f;steering_limit+=maximum_input*0.010471976f; /* retail max.s, not float-to-int/OR */
    steer=0.0f;
    
    if ((*(u64 *)&g_pad_state.held&(PAD_CROSS | PAD_SQUARE))==0x80 || g_hero.state.step==1) {
        steer=g_pad_state.analog[11]*1.5f;
        if (steer>1.0f) steer=1.0f;
        if (steer<0.2f) steer=0.2f;
        if (g_pad_state.model!=0x79) {
            ++(s16)g_hero.swim_square_hold_frames;g_hero.swim_cross_hold_frames=0;
            steer=(float)(s16)g_hero.swim_square_hold_frames*0.029411765f+0.5f;
            if (steer>1.0f) steer=1.0f;
        }
        if (g_hero.state.step==1 && steer<0.35f) steer=0.35f;
        steer*=1.361357f;
    } else if ((u32)g_pad_state.held&PAD_CROSS) {
        steer=g_pad_state.analog[10]*1.5f;
        if (steer>1.0f) steer=1.0f;
        if (steer<0.2f) steer=0.2f;
        if (g_pad_state.model!=0x79) {
            g_hero.swim_square_hold_frames=0;++(s16)g_hero.swim_cross_hold_frames;
            steer=(float)(s16)g_hero.swim_cross_hold_frames*0.029411765f+0.5f;
            if (steer>1.0f) steer=1.0f;
        }
        if ((float)g_hero.underwater_air<1500.0f) steer=1.0f;
        steer*= -1.361357f;
    } else {
        g_hero.swim_cross_hold_frames=0;g_hero.swim_square_hold_frames=0;
    }
    if ((u32)g_pad_state.held&PAD_CROSS) {
        ++(s16)g_hero.jump_button_frames;
        if (g_pad_state.analog[10]>0.75f) {
            if (++(s16)g_hero.swim_hard_press_frames>75) {
                if (g_progress_statistics.records[11].count < 0xFFFF) g_progress_statistics.records[11].count++;
            }
            {
                u32 clock = g_frame_counter;
                if (g_progress_statistics.records[11].time < ((s32)clock * 5 + 2) / 6) g_progress_statistics.records[11].time = ((s32)clock * 5 + 2) / 6;
                g_progress_statistics.records[11].levels = (g_progress_statistics.records[11].levels | (1 << g_current_map_index)) | 0x80000000;
            }
        } else g_hero.swim_hard_press_frames=0;
    } else {g_hero.jump_button_frames=0;g_hero.swim_hard_press_frames=0;}

    if ((u32)g_pad_state.pressed&PAD_CROSS) {
        hero_bytes=(u8 *)&g_hero;
        if ((s32)(g_frame_l22_counter-FLD(hero_bytes, u32, 0xA54))<58) ++FLD(hero_bytes, s32, 0xA50);
        FLD(hero_bytes, u32, 0xA54)=g_frame_l22_counter;
    }
    if ((s16)g_hero.jump_button_frames>58) g_hero.swim_cross_tap_count=0;
    if ((u32)g_pad_state.held&PAD_SQUARE) g_hero.swim_cross_tap_count=0;
    if (g_hero.state.current==HERO_STATE_SWIM_IDLE) steer=0.0f;
    old_pitch=g_hero.motion.rot[1];
    math_approach_with_velocity(((void *)&*(u8 *)&g_hero.motion.rot[1]),steer,((void *)&*(u8 *)((char *)&g_hero + 0xA28)),0.0216f,0.28800002f,steering_limit, 0);
    pitch_change=fast_subtract_rotations(g_hero.motion.rot[1],old_pitch);
    hero_resolve_stick_direction(1.0f, 0);hero_steer_heading(0,0.01008f,0.115200005f,0.10471977f);
    g_hero.swim_yaw_rate=g_hero.motion.yaw_rate;fast_dec_word_timer(((void *)&*(u8 *)&g_hero.swim_enter_timer));
    if (g_hero.state.step==1) g_hero.target_speed=0.120000005f;
    else if (g_hero.state.current==HERO_STATE_HYDRO_PACK_DASH) {
        if ((u32)g_pad_state.held&(PAD_R2 | PAD_R1)) g_hero.target_speed=0.14000002f;
        else g_hero.target_speed=0.056000005f;
    }
    else g_hero.target_speed=0.060000002f;
    controller_scale=g_hero.stick_magnitude;
    if ((((u32)g_pad_state.held&(PAD_CROSS | PAD_SQUARE)) || g_hero.state.step==1) && g_hero.stick_magnitude<1.0f) controller_scale=1.0f;
    if (g_hero.stick_magnitude>0.15f) {
        float minimum=g_hero.state.current==HERO_STATE_HYDRO_PACK_DASH?0.4f:0.35f;
        if (controller_scale<minimum) controller_scale=minimum;
    }
    if (g_hero.state.current!=HERO_STATE_HYDRO_PACK_DASH || !((u32)g_pad_state.held&(PAD_R2 | PAD_R1))) g_hero.target_speed*=controller_scale;
    if (fast_dec_word_timer(((void *)&*(u8 *)&g_hero.puff_timer))) {

        int low,high,choice;
        moby_transform_joint_to_world(g_hero.moby,4,&workspace.state_32.position);
        *(U128 *)&workspace.state_32.lateral = 0; workspace.state_32.lateral.x = 0.4f;
        matrix_mul_vec3(&workspace.state_32.lateral,&workspace.state_32.lateral,((u8 *)g_hero.moby)+0xC0);
        FastVecAdd(&workspace.state_32.position,&workspace.state_32.position,&workspace.state_32.lateral);
        qcopy(&workspace.state_32.velocity, &*(Vec4A *)g_hero.motion.displacement);
        vec_scale_to_length(&workspace.state_32.lateral,&workspace.state_32.lateral,0.030000001f);
        FastVecAdd(&workspace.state_32.velocity,&workspace.state_32.velocity,&workspace.state_32.lateral);workspace.state_32.velocity.z+=0.040000003f;
        part_spawn_bubble_pal(&workspace.state_32.position,&workspace.state_32.velocity,25200.0f,-1.0f);
        choice=math_random_int_below(100);
        if ((float)choice<40.0f) g_hero.puff_timer=math_random_int_range(3,9);
        else g_hero.puff_timer=math_random_int_range(33,75);
    }
    if (g_hero.state.current==HERO_STATE_HYDRO_PACK_DASH) {
        u8 *attachment;
        if (FastDecTimer(((void *)&*(u8 *)&g_hero.pack_particle_timer)) && (attachment=g_hero.items[3].moby) && *(s16*)(attachment+0xAA)==0x261) {
            int i;
            for(i=0;i<4;++i) {

                float energy;
                moby_transform_joint_to_world(attachment,i%2,&workspace.state_32.position);
                *(U128 *)&workspace.state_32.lateral = 0; workspace.state_32.lateral.x = -0.15f;
                matrix_mul_vec3(&workspace.state_32.lateral,&workspace.state_32.lateral,((u8 *)g_hero.moby)+0xC0);
                FastVecAdd(&workspace.state_32.position,&workspace.state_32.position,&workspace.state_32.lateral);
                workspace.state_32.position.x+=math_random_float_range(0.0f,0.03f);
                workspace.state_32.position.y+=math_random_float_range(0.0f,0.03f);
                workspace.state_32.position.z+=math_random_float_range(0.0f,0.03f);
                qcopy(&workspace.state_32.velocity, &*(Vec4A *)g_hero.motion.displacement);
                vec_add_offset(&workspace.state_32.velocity,&workspace.state_32.velocity,-0.015000001f,g_hero.motion.rot[2],g_hero.motion.rot[1]);
                g_hero.pack_particle_timer=FloatToInt((0.14000002f-g_hero.ground_speed)*28.571424f);
                energy=math_random_float_range(6300.0f,9450.0f);
                part_spawn_bubble_pal(&workspace.state_32.position,&workspace.state_32.velocity,energy,-1.0f);
            }
        }
    }
    if (g_hero.state.current==HERO_STATE_HYDRO_PACK_DASH) hero_approach_speed(0.0052000005f,0.0032000002f);
    else hero_approach_speed(0.0028000001f,0.0016000001f);
    {
        float angle=FastAddRotations(-g_hero.motion.rot[1],0.0f);
        if (g_hero.state.current==HERO_STATE_HYDRO_PACK_DASH) vec_build_spherical_offset(((void *)&*(u8 *)g_hero.motion.velocity),g_hero.ground_speed,g_hero.motion.rot[2],angle);
        else if (g_hero.state.current==HERO_STATE_SWIM) {
            float speed=g_hero.ground_speed*math_blend_table_entries_by_clock(g_hero_speed_blend_table,30)*5.0f;
            if (g_hero.state.prev==HERO_STATE_HYDRO_PACK_DASH && g_hero.state_timer<12 && speed<0.09f) speed=0.09f;
            vec_build_spherical_offset(((void *)&*(u8 *)g_hero.motion.velocity),speed,g_hero.motion.rot[2],angle);
        } else if (g_hero.state.current==HERO_STATE_SWIM_IDLE) {
            float speed=FastVecLength(((void *)&*(u8 *)g_hero.motion.momentum));
            if (g_hero.state.prev==HERO_STATE_HYDRO_PACK_DASH) ApproachValue(&speed,0.0f,0.0032000002f);
            else ApproachValue(&speed,0.0f,0.0016000001f);
            vec_scale_to_length(((void *)&*(u8 *)g_hero.motion.momentum),((void *)&*(u8 *)g_hero.motion.momentum),speed);qcopy(&*(Vec4A *)g_hero.motion.velocity, &*(Vec4A *)g_hero.motion.momentum);
        }
        hero_slide_along_walls_pal(0);
        rate=g_hero.swim_yaw_rate*FastCos(angle)*-7.0f;
    }
    math_approach_with_velocity(((void *)&*(u8 *)g_hero.motion.rot),rate,((void *)&*(u8 *)((char *)&g_hero + 0xA24)),0.007f,0.17f,0.024434613f, 0);
    cam_set_limits_second(0.009f,0.22f);cam_set_limits_third(0.04f,0.2f);cam_set_limits_fourth(0.02f,0.2f);
    FLD(g_hero_tuning_block, float, 0x114)=pitch_change*47.0f;FLD(g_hero_tuning_block, float, 0x118)=rate*1.5f;FLD(g_hero_tuning_block, float, 0x110)=rate*1.4f;
    if (FLD(g_hero_tuning_block, float, 0x114)>0.8726647f) FLD(g_hero_tuning_block, float, 0x114)=0.8726647f;
    else if (FLD(g_hero_tuning_block, float, 0x114)< -0.8726647f) FLD(g_hero_tuning_block, float, 0x114)=-0.8726647f;
    FLD(g_hero_tuning_block, float, 0x364)=0.03f;FLD(g_hero_tuning_block, float, 0x368)=0.22f;
    FLD(g_hero_tuning_block, float, 0x324)=pitch_change*40.0f;FLD(g_hero_tuning_block, float, 0x328)=rate*1.1f;
    FLD(g_hero_tuning_block, float, 0x3D8)=rate*1.1f;FLD(g_hero_tuning_block, float, 0x3D4)=pitch_change*40.0f;
    FLD(g_hero_tuning_block, float, 0x414)=0.03f;FLD(g_hero_tuning_block, float, 0x418)=0.22f;
    goto finish;
}


case HERO_STATE_SWIM_HURT:
{
    s32 amount = 10 - g_hero.state_timer / 3;
    float speed;
    if (8 < amount) amount = 8;
    EmitHeroRandomizedMotionEffects_pal(amount, 0, 0);
    g_hero.motion.velocity[2] = 0.0f;
    speed = vec_length_xy(&*(Vec4A *)g_hero.motion.velocity);
    func_L00_002EE4D8(&*(Vec4A *)g_hero.motion.velocity, &*(Vec4A *)g_hero.motion.velocity, speed * 0.90400004f);
    hero_slide_along_walls_pal(0);
    goto finish;
}



case HERO_STATE_WATER_SURFACE_HURT:
{
    float speed;
    part_spawn_jittered_after_delay(15, 30);
    g_hero.motion.velocity[2] = 0.0f;
    speed = vec_length_xy(&*(Vec4A *)g_hero.motion.velocity);
    func_L00_002EE4D8(&*(Vec4A *)g_hero.motion.velocity, &*(Vec4A *)g_hero.motion.velocity, speed * 0.90400004f);
    hero_slide_along_walls_pal(0);
    hero_update_height_offset_pal();
    goto finish;
}



case HERO_STATE_DROWN:
case HERO_STATE_DYING_UNDERWATER:
{

    float speed = FastVecLength(&*(Vec4A *)g_hero.motion.momentum);
    ApproachValue(&speed, 0.0f, 0.0016000001f);
    vec_scale_to_length(&*(Vec4A *)g_hero.motion.momentum, &*(Vec4A *)g_hero.motion.momentum, speed);
    qcopy(&*(Vec4A *)g_hero.motion.velocity, &*(Vec4A *)g_hero.motion.momentum);
    if (fast_dec_word_timer(&g_hero.puff_timer) == 2) {
        moby_transform_joint_to_world(g_hero.moby, 4, &workspace.state_67.joint_position);
        *(U128 *)&workspace.state_67.offset = 0;
        workspace.state_67.offset.x = 0.400000006f;
        matrix_mul_vec3(&workspace.state_67.offset, &workspace.state_67.offset, ((u8 *)g_hero.moby) + 0xc0);
        FastVecAdd(&workspace.state_67.joint_position, &workspace.state_67.joint_position, &workspace.state_67.offset);
        qcopy(&workspace.state_67.projected_position, &*(Vec4A *)g_hero.motion.displacement);
        vec_scale_to_length(&workspace.state_67.offset, &workspace.state_67.offset, 0.030000001f);
        FastVecAdd(&workspace.state_67.projected_position, &workspace.state_67.projected_position, &workspace.state_67.offset);
        workspace.state_67.projected_position.z = workspace.state_67.projected_position.z + 0.040000003f;
        part_spawn_bubble_pal(&workspace.state_67.joint_position, &workspace.state_67.projected_position, 25200.0f, -1.0f);
        if (g_hero.state_timer < 33) {
            g_hero.puff_timer = math_random_int_range(2, 4);
            g_hero.puff_timer = g_hero.puff_timer + g_hero.state_timer / 5;
        } else if (58 < g_hero.state_timer) {
            g_hero.puff_timer = math_random_int_range(8, 17);
        }
    }
    if (0.0f < g_hero.water_spring_vel) g_hero.water_spring_vel = 0.0f;
    ApproachValue(&g_hero.water_spring_vel, -0.030000001f, 0.0006f);
    g_hero.motion.velocity[2] = g_hero.water_spring_vel;
    goto finish;
}



case HERO_STATE_WATER_SURFACE_MOVE: case HERO_STATE_WATER_SURFACE_ENTRY:
{
    if (g_hero.state.current==HERO_STATE_WATER_SURFACE_ENTRY) part_spawn_jittered_after_delay(15,30);
    if (g_hero.motion.flat_speed>0.030000001f) part_emit_hero_trail_spark_pal(4,12);
    if (g_hero.state.current==HERO_STATE_WATER_SURFACE_MOVE && g_hero.motion.flat_speed>0.020000001f) part_emit_hero_side_particles_pal(0,1);
    if (g_hero.splash_effect_timer) {
        int count;
        --(u16)g_hero.splash_effect_timer;count=(s16)(u16)g_hero.splash_effect_timer>>3;
        if (count>6) count=6;
        EmitHeroRandomizedMotionEffects_pal(count,0,0);
    }
    g_hero.anim_speed=0.6f;hero_resolve_stick_direction(0.060000002f, 0);
    if (!g_pad_state.no_direction && g_hero.target_speed<0.030000001f) g_hero.target_speed=0.030000001f;
    hero_steer_heading(0,0.01008f,0.115200005f,0.10471977f);fast_dec_word_timer(((void *)&*(u8 *)&g_hero.surface_still_timer));
    if (g_hero.state.current==HERO_STATE_WATER_SURFACE_MOVE) {
        float speed;
        if (g_pad_state.no_direction && g_hero.surface_still_timer) g_hero.target_speed=0.060000002f;
        if (math_fabs(g_hero.motion.yaw_error)>0.78539824f) g_hero.target_speed=0.0f;
        hero_approach_speed(0.0016000001f,0.002f);
        speed=g_hero.ground_speed*math_blend_table_entries_by_clock(g_hero_speed_blend_table,30)*5.5f;
        g_hero.motion.velocity[0]=FastCos(g_hero.motion.rot[2])*speed;
        g_hero.motion.velocity[1]=FastSin(g_hero.motion.rot[2])*speed;g_hero.motion.velocity[2]=0.0f;
    } else {g_hero.ground_speed=0.0f;vec_clear_128(((void *)&*(u8 *)g_hero.motion.velocity));}
    if (g_hero.state.current==HERO_STATE_WATER_SURFACE_MOVE && !g_hero.anim_changing && g_hero.anim_frame>0.0f && g_hero.anim_frame<10.0f)
        EmitHeroRandomizedMotionEffects_pal(4,1,0);
    hero_shrink_vector_by_amount(0.00168f);
    hero_slide_along_walls_pal(0);hero_update_height_offset_pal();
    goto finish;
}


case HERO_STATE_BIKE_85:
{
    u8 *attached = g_hero.ship_moby;
    qcopy(&*(Vec4A *)&g_hero.motion, (Vec4A *)(attached + 0x10));
    qcopy(&*(Vec4A *)g_hero.motion.rot, (Vec4A *)(attached + 0xf0));
    goto finish;
}



    case HERO_STATE_BIKE_RACE: {
        f32 t;
        FastVecScale(&workspace.mine.s00, &*(Vec *)g_hero.gravity_dir, -1.0f);
        t = 0.0f;
        if (g_hero.stick_magnitude > 0.2f) t = -g_hero.stick_y * 0.75f;
        math_spring_float_to_goal(&g_hero.slip_lean, &g_hero.slip_lean_vel, t, 0.01008f, 0.43200004f, 0.036000002f);
        FastVecScale(&workspace.mine.s10, &*(Vec *)g_hero.rot_matrix, g_hero.slip_lean);
        FastVecAdd(&workspace.mine.s00, &workspace.mine.s00, &workspace.mine.s10);
        vec_scale_to_length(&workspace.mine.s00, &workspace.mine.s00, 1.0f);
        hero_apply_reference_tilt_rotation(&workspace.mine.s00, &workspace.mine.s30, 0, 0.036000002f, 0.57600003f, 0.0f);
        g_hero.ground_speed = 0.26000002f;
        vec_scale_to_length(&*(Vec *)g_hero.motion.velocity, &*(Vec *)g_hero.rot_matrix, g_hero.ground_speed);
        cam_set_view_space_height(&*(Vec *)g_hero.motion.velocity, &*(Vec *)g_hero.motion.velocity, 0.0f);
        vec_clear_128(&workspace.mine.s00);
        workspace.mine.s00.f[1] = -g_hero.stick_x;
        matrix_mul_vec3(&*(Vec *)g_hero.motion.move_dir, &workspace.mine.s00, &FLD(g_camera_l22_state, u8, 0x370));
        hero_steer_heading(0, 0.028800001f, 0.43200004f, 0.04188791f);
        goto finish;
    }

    case HERO_STATE_WAIT_FOR_ITEM_RELEASE_THEN_IDLE: {
        s32 r = -1;
        s32 z = 0;
        if (g_hero.on_ice_ground) hero_build_move_impulse(0.7f, 0.0f);
        else hero_build_move_impulse(0.5f, 0.040000003f);
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        hero_approach_speed(0.007080001f, 0.007080001f);
        vec_clear_128(&*(Vec *)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.007080001f);
        if (g_hero.air_frames) {
            hero_apply_mode_transform(&*(Vec *)g_hero.motion.velocity, &*(Vec *)g_hero.motion.displacement, 0.010000001f);
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform(&*(Vec *)g_hero.motion.velocity, &*(Vec *)g_hero.motion.velocity, 0.0216f);
        }
        if (r != -1 && (g_hero.moby)->f42 != 0x36) {
            set_hero_animation_pal(r, 0, (f32)z);
        } else if ((g_hero.moby)->f60 & 2) {
            if ((g_hero.moby)->f42 == 0x36) set_hero_animation_pal(shop_get_entry_for_state(0), 0, 4.0f);
        }
        goto finish;
    }

    case HERO_STATE_PULL_SHOOT: case HERO_STATE_PULL:
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        g_hero.target_speed = 0.0f;
        hero_approach_speed(0.007080001f, 0.007080001f);
        vec_clear_128(&*(Vec *)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.007080001f);
        if (g_hero.air_frames) {
            hero_apply_mode_transform(&*(Vec *)g_hero.motion.velocity, &*(Vec *)g_hero.motion.resolved_velocity, 0.0088f);
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform(&*(Vec *)g_hero.motion.velocity, &*(Vec *)g_hero.motion.velocity, 0.0216f);
        }
        if (g_hero.pull_target) {
            g_hero.motion.move_yaw = fast_arc_tan((g_hero.pull_target)->pos.f[0] - *(float *)(entry_object + 0x10), (g_hero.pull_target)->pos.f[1] - *(float *)(entry_object + 0x14));
            hero_steer_heading(0, 0.028800001f, 0.21600002f, 0.12566373f);
        }
        goto finish;

case HERO_STATE_GRAPPLE_SHOOT:
{
    hero_try_surface_push_response(3.7f,0.0f,0.35f);
    g_hero.target_speed=0.0f;
    hero_approach_speed(0.007080001f,0.007080001f);
    vec_clear_128(((void *)&*(u8 *)g_hero.motion.velocity));
    hero_shrink_vector_by_amount(0.007080001f);
    if (g_hero.air_frames) {
        hero_apply_mode_transform(((void *)&*(u8 *)g_hero.motion.velocity),((void *)&*(u8 *)g_hero.motion.resolved_velocity),0.0088f);
        hero_cancel_velocity_into_wall_pal();
    } else hero_apply_mode_transform(((void *)&*(u8 *)g_hero.motion.velocity),((void *)&*(u8 *)g_hero.motion.velocity),0.0216f);
    shared_object=g_hero.grapple_target;
    { if (shared_object != 0) {
        g_hero.motion.move_yaw = fast_arc_tan(*(float *)(shared_object + 0x10) - *(float *)(entry_object + 0x10),
                                     *(float *)(shared_object + 0x14) - *(float *)(entry_object + 0x14));
        hero_steer_heading(0, 0.028800001f, 0.21600002f, 0.12566373f);
    } goto finish; }
}


case HERO_STATE_GRAPPLE_PULL:
{

    float bearing,first_root,second_root;
    qcopy(&workspace.state_24.target_position, ((u8 *)g_hero.grapple_target)+0x10);
    g_hero.grapple_distance=fast_vec_dist(((void *)&*(u8 *)g_hero.motion.pos),&workspace.state_24.target_position);
    g_hero.target_arrival_frames=5e1f;
    if (g_hero.grapple_pull_speed>0.0f) g_hero.target_arrival_frames=g_hero.grapple_distance/FLD((char *)&g_hero, float, 0x170);
    if (FLD((char *)&g_hero, s32, 0x2298)==0) {
        ApproachValue(((void *)&FLD((char *)&g_hero, u8, 0xAA0)),0.54f,0.032f);
        bearing=fast_arc_tan(*(float*)(FLD((char *)&g_hero, u8 *, 0xAA4)+0x10)-*(float*)(entry_object+0x10),
                              *(float*)(FLD((char *)&g_hero, u8 *, 0xAA4)+0x14)-*(float*)(entry_object+0x14));
        if (FLD((char *)&g_hero, s32, 0x3A0) && FastDiffRots(FLD((char *)&g_hero, float, 0x98),bearing)>1.5707964f)
            bearing=FastAddRotations(bearing,3.1415927f);
        FLD((char *)&g_hero, float, 0x1A0)=bearing;
        hero_steer_heading(0,0.0432f,0.21600002f,0.14660768f);
    } else if (FLD((char *)&g_hero, s32, 0x2298)==1) ApproachValue(((void *)&FLD((char *)&g_hero, u8, 0xAA0)),0.0f,0.016800001f);
    if (math_solve_quadratic(&first_root,&second_root,-0.008400001f,FLD((char *)&g_hero, float, 0xAA0),1.9f-FLD((char *)&g_hero, float, 0xAB0))>0 && first_root>0.0f) {
        FLD((char *)&g_hero, s32, 0x2298)=1;
        FLD((char *)&g_hero, float, 0xAAC)=first_root;
    }
    FLD((char *)&g_hero, u16, 0x226)=3;
    if (FLD((char *)&g_hero, float, 0xAAC)<17.0f) FLD((char *)&g_hero, s32, 0xAB4)=1;
    if (FLD((char *)&g_hero, s32, 0xAB4)) StepAngleTowardTarget(((void *)&FLD((char *)&g_hero, u8, 0x94)),0,0.0f,0.0767945f);
    else {
        float horizontal=vec_distance_xy(((void *)&FLD((char *)&g_hero, u8, 0x80)),&workspace.state_24.target_position);
        bearing=fast_arc_tan(horizontal,workspace.state_24.target_position.z-FLD((char *)&g_hero, float, 0x88));
        bearing=FastAddRotations(-bearing,1.5707965f);
        StepAngleTowardTarget(((void *)&FLD((char *)&g_hero, u8, 0x94)),0,bearing,0.12915438f);
    }
    bearing=FastAddRotations(FLD((char *)&g_hero, float, 0x98),-1.5707965f);
    workspace.state_24.offset.x=FastCos(bearing)*-0.57f;
    bearing=FastAddRotations(FLD((char *)&g_hero, float, 0x98),-1.5707965f);
    workspace.state_24.offset.y=FastSin(bearing)*-0.57f;
    workspace.state_24.offset.z=0.0f;
    FastVecAdd(&workspace.state_24.offset,&workspace.state_24.offset,((void *)&FLD((char *)&g_hero, u8, 0x80)));
    FastVecSub(&workspace.state_24.desired,FLD((char *)&g_hero, u8 *, 0xAA4)+0x10,&workspace.state_24.offset);
    vec_scale_to_length(((void *)&FLD((char *)&g_hero, u8, 0xF0)),&workspace.state_24.desired,FLD((char *)&g_hero, float, 0xAA0));
    if (FLD((char *)&g_hero, float, 0xAAC)<25.0f) FLD((char *)&g_hero, float, 0xF8)-=(25.0f-FLD((char *)&g_hero, float, 0xAAC))*0.011600001f;
    goto finish;
}


    case HERO_STATE_GRAPPLE_HANG:
        ApproachValue(&FLD((char *)&g_hero, float, 0xABC), FLD((char *)&g_hero, float, 0xAC0), 0.20000002f);
        qcopy(&FLD((char *)&g_hero, Vec, 0xF0), &FLD((char *)&g_hero, Vec, 0x110));
        FastVecScale(&FLD((char *)&g_hero, Vec, 0xF0), &FLD((char *)&g_hero, Vec, 0xF0), 0.9f);
        FLD((char *)&g_hero, float, 0xF8) -= 0.006f;
        qcopy(&workspace.mine.s00, &(FLD((char *)&g_hero, Moby *, 0xAA4))->pos);
        FLD((char *)&g_hero, float, 0xAB0) = fast_vec_dist(&FLD((char *)&g_hero, Vec, 0x80), &workspace.mine.s00);
        FastVecAdd(&workspace.mine.s10, &FLD((char *)&g_hero, Vec, 0x80), &FLD((char *)&g_hero, Vec, 0xF0));
        FastVecSub(&workspace.mine.s30, &workspace.mine.s10, &workspace.mine.s00);
        vec_scale_to_length(&workspace.mine.s30, &workspace.mine.s30, FLD((char *)&g_hero, float, 0xABC));
        FastVecAdd(&workspace.mine.s20, &workspace.mine.s00, &workspace.mine.s30);
        FastVecSub(&FLD((char *)&g_hero, Vec, 0xF0), &workspace.mine.s20, &FLD((char *)&g_hero, Vec, 0x80));
        goto finish;

    case HERO_STATE_GRAPPLE_SWING: {
        s32 above;
        f32 vz, yaw;

        if ((FLD((char *)&g_hero, s32, 0xC28) & 2) && entry_object[0x43] == 0x34) {
            set_hero_animation_pal(0x35, 0xA, 1e1f);
            FLD((char *)&g_hero, float, 0xC20) = 0.3f;
        }
        vz = FLD((char *)&g_hero, float, 0xF8);
        if (FLD((char *)&g_hero, Moby *, 0xAD4) && (FLD((char *)&g_hero, Moby *, 0xAD4))->f68 && *(s32 *)((FLD((char *)&g_hero, Moby *, 0xAD4))->f68 + 0x34)) {
            yaw = (FLD((char *)&g_hero, Moby *, 0xAD4))->rot.f[2];
            if (FastDiffRots(yaw, FLD((char *)&g_hero, float, 0x98)) > 90.0f) yaw = FastAddRotations(yaw, 3.1415927f);
            math_approach_with_velocity(&FLD((char *)&g_hero, float, 0xAEC), yaw, &FLD((char *)&g_hero, float, 0xAF8), 0.028800001f, 0.43200004f, 0.0f, 0);
        }
        FLD((char *)&g_hero, float, 0x1A0) = FLD((char *)&g_hero, float, 0xAEC);
        hero_steer_heading(0, 0.028800001f, 0.43200004f, 0.094247796f);
        FastVecSub(&workspace.mine2b.a, &(FLD((char *)&g_hero, Moby *, 0xAD4))->pos, &FLD((char *)&g_hero, Vec, 0x80));
        vec_scale_to_length(&workspace.mine2b.a, &workspace.mine2b.a, 1.0f);
        if (workspace.mine2b.a.f[2] < 0.23f) workspace.mine2b.a.f[2] = 0.23f;
        vec_clear_128(&workspace.mine2b.e);
        workspace.mine2b.e.f[2] = FLD((char *)&g_hero, float, 0x98);
        euler_to_matrix(workspace.mine2b.m1, &workspace.mine2b.e);
        matrix_from_basis_rows(workspace.mine2b.m2, workspace.mine2b.m1);
        transform_vector(&workspace.mine2b.a, &workspace.mine2b.a, workspace.mine2b.m2);
        workspace.mine2b.b.f[0] = -fast_arc_tan(square_root(workspace.mine2b.a.f[0] * workspace.mine2b.a.f[0] + workspace.mine2b.a.f[2] * workspace.mine2b.a.f[2]), workspace.mine2b.a.f[1]);
        workspace.mine2b.b.f[1] = fast_arc_tan(workspace.mine2b.a.f[2], workspace.mine2b.a.f[0]);
        math_approach_with_velocity(&FLD((char *)&g_hero, float, 0x94), workspace.mine2b.b.f[1], &FLD((char *)&g_hero, float, 0xA4), 0.057600003f, 0.28800002f, 0.19198625f, 0);
        math_approach_with_velocity(&FLD((char *)&g_hero, float, 0x90), workspace.mine2b.b.f[0], &FLD((char *)&g_hero, float, 0xA0), 0.057600003f, 0.28800002f, 0.19198625f, 0);
        above = FLD((char *)&g_hero, float, 0x88) < (FLD((char *)&g_hero, Moby *, 0xAD4))->pos.f[2];

        if (FLD((char *)&g_hero, s16, 0xADC)) {
            if (above && FLD((char *)&g_hero, s32, 0x1B8) > 0x21 && FLD((char *)&g_hero, float, 0x24B8) > 0.25f) {
                f32 push;
                hero_resolve_stick_direction(1.0f, 0);
                push = FLD((char *)&g_hero, float, 0x24B8) * 0.0042000003f;
                if (push > 0.10000001f) push = 0.10000001f;
                workspace.mine2b.vB0.f[0] = FastCos(FLD((char *)&g_hero, float, 0x1A0)) * push;
                workspace.mine2b.vB0.f[1] = FastSin(FLD((char *)&g_hero, float, 0x1A0)) * push;
                workspace.mine2b.vB0.f[2] = 0.0f;
                FastVecAdd(&FLD((char *)&g_hero, Vec, 0xF0), &FLD((char *)&g_hero, Vec, 0xF0), &workspace.mine2b.vB0);
            }
            if (FLD((char *)&g_hero, s16, 0xADC)) {
                if (vec_distance_xy(&FLD((char *)&g_hero, Vec, 0x80), &(FLD((char *)&g_hero, Moby *, 0xAD4))->pos) < FLD((char *)&g_hero, float, 0xAE0) * 1.57f || FLD((char *)&g_hero, float, 0x31C) > 1.5f) {
                    hero_apply_mode_transform(&FLD((char *)&g_hero, Vec, 0xF0), &FLD((char *)&g_hero, Vec, 0x110), 0.016f);
                    if (FLD((char *)&g_hero, s16, 0xAFE) && cam_get_view_space_height(&FLD((char *)&g_hero, Vec, 0xF0)) > 0.0f) {
                        FastVecSub(&workspace.mine2b.vB0, &FLD((char *)&g_hero, Vec, 0x80), &(FLD((char *)&g_hero, Moby *, 0xAD4))->pos);
                        hero_apply_mode_transform(&FLD((char *)&g_hero, Vec, 0xF0), &FLD((char *)&g_hero, Vec, 0xF0), 0.0228f);
                    }
                }
                {
                f32 drag = FastVecLength(&FLD((char *)&g_hero, Vec, 0xF0)) * 0.0003f;
                FastVecScale(&workspace.mine2b.vB0, &FLD((char *)&g_hero, Vec, 0xF0), -1.0f);
                vec_scale_to_length(&workspace.mine2b.vB0, &workspace.mine2b.vB0, drag);
                }
                FastVecAdd(&FLD((char *)&g_hero, Vec, 0xF0), &FLD((char *)&g_hero, Vec, 0xF0), &workspace.mine2b.vB0);
            }
        }
        if (FLD((char *)&g_hero, Moby *, 0xAD4) && (FLD((char *)&g_hero, Moby *, 0xAD4))->f68) {
            f32 *limits = (f32 *)(FLD((char *)&g_hero, Moby *, 0xAD4))->f68;
            f32 sp = FastVecLength(&FLD((char *)&g_hero, Vec, 0xF0));
            if (limits[3] < sp) {
                ApproachValue(&sp, limits[3], 0.006f);

                vec_scale_to_length(&FLD((char *)&g_hero, Vec, 0xF0), &FLD((char *)&g_hero, Vec, 0xF0), sp);
            }
        }
        {
        f32 side = FastAddRotations(FLD((char *)&g_hero, float, 0x98), -1.5707965f);
        workspace.mine2b.vD0.f[0] = FastCos(side) * 0.15f;
        workspace.mine2b.vD0.f[1] = FastSin(side) * 0.15f;
        }
        workspace.mine2b.vD0.f[2] = 0.0f;
        FastVecAdd(&workspace.mine2b.vD0, &workspace.mine2b.vD0, &FLD((char *)&g_hero, Vec, 0x80));
        FastVecAdd(&workspace.mine2b.vB0, &workspace.mine2b.vD0, &FLD((char *)&g_hero, Vec, 0xF0));
        FastVecSub(&workspace.mine2b.vC0, &workspace.mine2b.vB0, &(FLD((char *)&g_hero, Moby *, 0xAD4))->pos);
        vec_scale_to_length(&workspace.mine2b.vC0, &workspace.mine2b.vC0, FLD((char *)&g_hero, float, 0xAE4));
        FastVecAdd(&workspace.mine2b.vB0, &(FLD((char *)&g_hero, Moby *, 0xAD4))->pos, &workspace.mine2b.vC0);
        FastVecSub(&FLD((char *)&g_hero, Vec, 0xF0), &workspace.mine2b.vB0, &workspace.mine2b.vD0);
        {
        f32 previous = FLD((char *)&g_hero, float, 0xAE4), change;
        math_spring_float_to_goal(&FLD((char *)&g_hero, float, 0xAE4), &FLD((char *)&g_hero, float, 0xAE8), FLD((char *)&g_hero, float, 0xAE0), FLD((char *)&g_hero, float, 0xB04), FLD((char *)&g_hero, float, 0xB08), FLD((char *)&g_hero, float, 0xB0C));
        change = FLD((char *)&g_hero, float, 0xAE4) - previous;
        if (FLD((char *)&g_hero, float, 0xAE4) < FastVecLength(&workspace.mine2b.vC0)) {
            vec_scale_to_length(&workspace.mine2b.vC0, &workspace.mine2b.vC0, change);
            FastVecAdd(&FLD((char *)&g_hero, Vec, 0x80), &FLD((char *)&g_hero, Vec, 0x80), &workspace.mine2b.vC0);
        }
        }
        if (FLD((char *)&g_hero, s16, 0xAFE) && above) {
            f32 target = 0.28000003f;
            f32 sp = vec_length_xy(&FLD((char *)&g_hero, Vec, 0xF0));
            if (sp < target) {
                math_spring_float_to_goal(&sp, &FLD((char *)&g_hero, float, 0xAF4), target, 0.06768f, 0.43200004f, 0.0f);

                workspace.mine2b.vB0.f[0] = FastCos(FLD((char *)&g_hero, float, 0xAEC)) * FLD((char *)&g_hero, float, 0xAF4);
                workspace.mine2b.vB0.f[1] = FastSin(FLD((char *)&g_hero, float, 0xAEC)) * FLD((char *)&g_hero, float, 0xAF4);
                workspace.mine2b.vB0.f[2] = 0.0f;
                FastVecAdd(&FLD((char *)&g_hero, Vec, 0xF0), &FLD((char *)&g_hero, Vec, 0xF0), &workspace.mine2b.vB0);
            }
        }
        if (FLD((char *)&g_hero, s16, 0xADC) && FLD((char *)&g_hero, s16, 0x34E)) {
            if ((vz < 0.0f && FLD((char *)&g_hero, float, 0xF8) > 0.0f) || FLD((char *)&g_hero, s16, 0xAFC)) {
                s32 c;
                f32 s;
                FLD((char *)&g_hero, s16, 0xAFE) = 0;
                s = square_root(FLD((char *)&g_hero, float, 0xAE0) / FLD((char *)&g_hero, float, 0xAF0)) * 3.1415927f;
                if (FLD((char *)&g_hero, s16, 0xAFC)) {
                    c = FLD((char *)&g_hero, s16, 0xAFC) == 1;
                } else {
                    workspace.mine2b.vB0.q = FLD((char *)&g_hero, U128, 0x110);

                    c = hero_get_speed_along_forward(&workspace.mine2b.vB0) > 0.0f;
                }
                if (c) {
                    if (entry_object[0x43] != 0x35) {
                        set_hero_animation_pal(0x35, 6, 14.0f);
                        FLD((char *)&g_hero, s16, 0xAFC) = 1;
                        goto finish;
                    }
                    if ((FLD((char *)&g_hero, Moby *, 0x2290))->f42 == (FLD((char *)&g_hero, Moby *, 0x2290))->f43) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, s, 0.5f, -1.0f);
                        FLD((char *)&g_hero, s16, 0xAFC) = 0;
                    }
                } else {
                    if (entry_object[0x43] != 0x35) {
                        set_hero_animation_pal(0x35, 0x15, 7.0f);
                        FLD((char *)&g_hero, s16, 0xAFC) = 2;
                        goto finish;
                    }
                    if ((FLD((char *)&g_hero, Moby *, 0x2290))->f42 == (FLD((char *)&g_hero, Moby *, 0x2290))->f43) {
                        AdjustHeroAnimationSpeedForTargetFrame(12.0f, s, 0.5f, -1.0f);
                        FLD((char *)&g_hero, s16, 0xAFC) = 0;
                    }
                }
            }
        }
        goto finish;
    }

case HERO_STATE_WRENCH_SLAM:
{
    float distance, limit, magnitude;
    int accelerate, settle;
    if (FLD((char *)&g_hero, int, 0xC2C) || FLD((char *)&g_hero, float, 0xC38) < (float)g_hero_anim_records[FLD((char *)&g_hero, s16, 0xBFC)].f[6]) FLD((char *)&g_hero, u8, 0x1239) = 2;
    FLD((char *)&g_hero, float, 0x1B0) = 0.0f;
    if (FLD((char *)&g_hero, u8, 0x1492)) {
        if (FLD((char *)&g_hero, void *, 0xBE4)) {
            float range = vec_distance_xy(((void *)&FLD((char *)&g_hero, u8, 0x80)), FLD((char *)&g_hero, u8 *, 0xBE4) + 16);
            int boost = FLD((char *)&g_hero, u8, 0x1496) || FLD((char *)&g_hero, u8, 0x149B) || FLD((char *)&g_hero, u8, 0x1495);
            if ((range > 2.0f && range < 5.0f) || boost) FLD((char *)&g_hero, float, 0x1B0) = 0.09f;
            hero_approach_speed(0.0016000001f, 0.0016000001f);
            FLD((char *)&g_hero, float, 0xF0) = FastCos(FLD((char *)&g_hero, float, 0x98)) * FLD((char *)&g_hero, float, 0x1B4);
            FLD((char *)&g_hero, float, 0xF4) = FastSin(FLD((char *)&g_hero, float, 0x98)) * FLD((char *)&g_hero, float, 0x1B4);
        } else {
            hero_approach_speed(0.00080000004f, 0.00080000004f);
            cam_set_view_space_vector_length(((void *)&FLD((char *)&g_hero, u8, 0xF0)), ((void *)&FLD((char *)&g_hero, u8, 0xF0)), FLD((char *)&g_hero, float, 0x1B4));
        }
    } else {
        accelerate = (FLD((char *)&g_hero, u64, 0x1490) & 0x00FFFF0000000000ULL) || FLD((char *)&g_hero, u8, 0x149B) || FLD((char *)&g_hero, float, 0x31C) > 4.0f;
        if (FLD((char *)&g_hero, void *, 0xBE4)) {
            FastVecSub(&workspace.state_14.delta, FLD((char *)&g_hero, u8 *, 0xBE4) + 16, ((void *)&FLD((char *)&g_hero, u8, 0x80)));
            distance = cam_get_view_space_vector_length(&workspace.state_14.delta);
            if ((distance > 2.0f && distance < 5.0f) || accelerate) FLD((char *)&g_hero, float, 0x1B0) = 0.09f;
            hero_approach_speed(0.010000001f, 0.010000001f);
            vec_scale_to_length(&workspace.state_14.u.movement, ((void *)&FLD((char *)&g_hero, u8, 0x0)), FLD((char *)&g_hero, float, 0x1B4));
            cam_set_view_space_vector_length(((void *)&FLD((char *)&g_hero, u8, 0xF0)), ((void *)&FLD((char *)&g_hero, u8, 0xF0)), 0.0f);
            FastVecAdd(((void *)&FLD((char *)&g_hero, u8, 0xF0)), ((void *)&FLD((char *)&g_hero, u8, 0xF0)), &workspace.state_14.u.movement);
        } else {
            if (accelerate && FLD((char *)&g_hero, int, 0x1B8) < 58) FLD((char *)&g_hero, float, 0x1B0) = 0.09f;
            hero_approach_speed(0.006f, 0.006f);
            cam_set_view_space_vector_length(((void *)&FLD((char *)&g_hero, u8, 0xF0)), ((void *)&FLD((char *)&g_hero, u8, 0xF0)), FLD((char *)&g_hero, float, 0x1B4));
        }
    }
    if (FLD((char *)&g_hero, int, 0xBE8) || FLD((char *)&g_hero, void *, 0xBE4)) {
        FLD((char *)&g_hero, float, 0x1A0) = FLD((char *)&g_hero, float, 0xBEC);
        qcopy(&FLD((char *)&g_hero, Vec4A, 0x190), &FLD((char *)&g_hero, Vec4A, 0xBC0));
        hero_steer_heading(0, 0.072000004f, 0.28800002f, 0.33859393f);
    } else if (FLD((char *)&g_hero, float, 0xC38) < 25.0f) hero_l00_select_aim_target(8.0f, 1.0471977f, 1.0471977f);
    limit = 0.15400001f;
    if (FLD((char *)&g_hero, float, 0x31C) > 2.25f) limit = 0.07700001f;
    else if (FLD((char *)&g_hero, float, 0x31C) > 1.8f) limit = 0.10780001f;
    if (!FLD((char *)&g_hero, int, 0xC2C) && FLD((char *)&g_hero, float, 0xC38) > 23.5f && FLD((char *)&g_hero, float, 0x118) < 0.0f && FLD((char *)&g_hero, s16, 0x34E)) {


        qcopy(&workspace.state_14.delta, &FLD((char *)&g_hero, Vec4A, 0x80));
        hero_apply_mode_transform_reversed(&workspace.state_14.delta, &workspace.state_14.delta, -0.5f);
        vec_scale_to_length(&workspace.state_14.force, ((void *)&FLD((char *)&g_hero, u8, 0x0)), 2.0f);
        make_hit_descriptor(workspace.state_14.u.contact, FLD((char *)&g_hero, void *, 0x2290), 0x10000, 2.0f, &workspace.state_14.force);
        *(float *)(workspace.state_14.u.contact + 12) = 5627.9248f;
        workspace.state_14.u.contact[24] = 0;
        workspace.state_14.u.contact[25] = 1;
        *(u16 *)(workspace.state_14.u.contact + 26) = 71;
        coll_process_hit(&workspace.state_14.delta, 0x10, 0.4f, FLD((char *)&g_hero, void *, 0x2290), workspace.state_14.u.contact);
    }
    if (math_is_below_plane_within_depth(25.7f)) {
        actuator_play_pattern(25);
        FLD((char *)&g_hero, u16, 0x1FA) = 42;
        if (g_hero_override_flag) {
            FLD(g_camera_l22_state, float, 0x180) = 0.1f;
            FLD(g_camera_l22_state, int, 0x188) = 25;
            FLD((char *)&g_hero, u16, 0x224) = 29;
            FLD(g_camera_l22_state, int, 0x16C) = 0;
        }
    }
    settle = 12;
    if (FLD((char *)&g_hero, int, 0x1B8) < 7) {
        magnitude = cam_get_view_space_height(((void *)&FLD((char *)&g_hero, u8, 0xF0)));
        ApproachValue(&magnitude, limit, 0.060000002f);
        cam_set_view_space_height(((void *)&FLD((char *)&g_hero, u8, 0xF0)), ((void *)&FLD((char *)&g_hero, u8, 0xF0)), magnitude);
    } else if (FLD((char *)&g_hero, int, 0x1B8) > settle) {
        float speed;
        hero_apply_mode_transform(((void *)&FLD((char *)&g_hero, u8, 0xF0)), ((void *)&FLD((char *)&g_hero, u8, 0xF0)), 0.052f);
        if (cam_get_view_space_height(((void *)&FLD((char *)&g_hero, u8, 0xF0))) < 0.0f) FLD((char *)&g_hero, float, 0xC00) = 1.0f;
        shared_speed = -0.74000007f;
        if (g_hero_flag_a) shared_speed = -1.4000001f;
        if (cam_get_view_space_height(((void *)&FLD((char *)&g_hero, u8, 0xF0))) < shared_speed) cam_set_view_space_height(((void *)&FLD((char *)&g_hero, u8, 0xF0)), ((void *)&FLD((char *)&g_hero, u8, 0xF0)), shared_speed);
    }
    goto finish;

}


case HERO_STATE_WRENCH_THROW: case HERO_STATE_AIMED_ATTACK:
{
    float angle, correction, speed, heading;
    int steer, locked;
    FLD((char *)&g_hero, float, 0x1B0) = 0.0f;
    if (FLD((char *)&g_hero, int, 0xC2C) || FLD((char *)&g_hero, float, 0xC38) < (float)g_hero_anim_records[FLD((char *)&g_hero, s16, 0xBFC)].f[6]) FLD((char *)&g_hero, u8, 0x1239) = 2;
    locked = FLD((char *)&g_hero, int, 0x22A0) == 1 && FLD((char *)&g_hero, int, 0x22A8) >= 18;
    if (!locked) {
        if (FLD((char *)&g_hero, int, 0xBE8) || FLD((char *)&g_hero, void *, 0xBE4)) {
            int sharp = 0;
            if (FLD((char *)&g_hero, u8, 0x22C3)) {
                angle = hero_get_direction_angle_delta(((void *)&FLD((char *)&g_hero, u8, 0xBC0)), 0);
                correction = hero_get_direction_angle_delta(((void *)&FLD((char *)&g_hero, u8, 0xBC0)), 1);
            } else {
                angle = fast_subtract_rotations(FLD((char *)&g_hero, float, 0xBEC), FLD((char *)&g_hero, float, 0x98));
                correction = math_shortest_angle_delta(FLD((char *)&g_hero, float, 0xBEC), 1, FLD((char *)&g_hero, float, 0x98));
            }
            if (correction < 4.3633237f) sharp = 1;

            if (angle > 0.0f) FLD((char *)&g_hero, float, 0xC20) = 1.0f / (correction + 1.0f);
            FLD((char *)&g_hero, float, 0x1A0) = FLD((char *)&g_hero, float, 0xBEC);
            qcopy(&FLD((char *)&g_hero, Vec4A, 0x190), &FLD((char *)&g_hero, Vec4A, 0xBC0));
            if (sharp) hero_steer_heading(1, 0.08208001f, 0.28800002f, 0.33859393f);
            else hero_steer_heading(0, 0.08208001f, 0.28800002f, 0.33859393f);

        } else {
            steer = 1;
            if (FLD((char *)&g_hero, u32, 0x2294) == 131 && FLD((char *)&g_hero, int, 0x1B8) > 9) steer = 0;
            else if (!FLD((char *)&g_hero, int, 0xC2C) && FLD((char *)&g_hero, float, 0xC38) > 6.0f) steer = 0;
            if (steer) {
                if (FLD((char *)&g_hero, u32, 0x2294) == 21) hero_l00_select_aim_target(14.0f, 0.52359885f, 0.78539824f);
                else UpdateHeroAimTarget(64.0f, 0.17453295f, 0.3490659f);
            }
        }
    }
    if (!FLD((char *)&g_hero, int, 0xC2C) && (FLD((char *)&g_hero, u8 *, 0x2290))[0x43] == 26 && math_is_below_plane_within_depth(33.0f)) {
        if (FLD((char *)&g_hero, u8, 0x1492) && FLD((char *)&g_hero, float, 0x170) < 0.040000003f) {
            FLD((char *)&g_hero, float, 0xF0) += FastCos(FLD((char *)&g_hero, float, 0x98)) * 0.026f;
            FLD((char *)&g_hero, float, 0xF4) += FastSin(FLD((char *)&g_hero, float, 0x98)) * 0.026f;
            qcopy(&FLD((char *)&g_hero, Vec4A, 0x140), &FLD((char *)&g_hero, Vec4A, 0xF0));
        }
        if (FLD((char *)&g_hero, u32, 0x2294) == 21) hero_setup_attached_object_transform_pal();
    }
    if (FLD((char *)&g_hero, u8, 0x1492)) {
        if (math_is_below_plane_within_depth(84.0f)) {
            speed = 0.050000004f;
            heading = FastAddRotations(FLD((char *)&g_hero, float, 0x98), 3.1415927f);
            if (g_pad_pressed_flags & 8) speed = 0.060000002f;
            FLD((char *)&g_hero, float, 0xF0) += FastCos(heading) * speed;
            FLD((char *)&g_hero, float, 0xF4) += FastSin(heading) * speed;
            qcopy(&FLD((char *)&g_hero, Vec4A, 0x140), &FLD((char *)&g_hero, Vec4A, 0xF0));
        }
        { hero_steer_reference_point_pal(); goto finish; }
    }
    hero_approach_speed(0.014800001f, 0.0112000005f);
    hero_compute_push_direction(99999.0f);
    if (FLD((char *)&g_hero, s16, 0x34E)) {
        hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0x130), 0.010000001f);
    } else hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), 0.0216f);
    goto finish;
}


case HERO_STATE_WRENCH_COMBO:
{
    unsigned char *animation;
    int steer;
    float distance, excess, scaled, radius, limit, angle, magnitude, rate, offset;
    if (FLD((char *)&g_hero, int, 0xC2C) || FLD((char *)&g_hero, float, 0xC38) < (float)g_hero_anim_records[FLD((char *)&g_hero, s16, 0xBFC)].f[8]) FLD((char *)&g_hero, u8, 0x1239) = 2;
    if (FLD((char *)&g_hero, u8, 0x1492)) { hero_steer_reference_point_pal(); goto finish; }
    animation = (unsigned char *)&g_hero_anim_records[FLD((char *)&g_hero, s16, 0xBFC)];
    FLD((char *)&g_hero, float, 0x1B0) = 0.0f;
    if (FLD((char *)&g_hero, void *, 0xBE4) && FLD((char *)&g_hero, int, 0x1B8) < 3) {
        distance = vec_distance_xy(FLD((char *)&g_hero, u8 *, 0xBE4) + 16, ((void *)&FLD((char *)&g_hero, u8, 0x80)));
        if (g_hero_flag_a) distance = fast_vec_dist(FLD((char *)&g_hero, u8 *, 0xBE4) + 16, ((void *)&FLD((char *)&g_hero, u8, 0x80)));
        distance -= 0.5f;
        if (distance < 0.0f) distance = 0.0f;
        if (*(int *)(animation + 4) == 0) { offset = 0.75f; radius = 0.8f; limit = 4.0f; }
        else if (*(int *)(animation + 4) == 1) { offset = 0.6f; radius = 1.7f; limit = 4.0f; }
        else { offset = 1.3f; radius = 1.7f; limit = 1.9f; }
        excess = distance - offset;
        if (math_fabs(excess) < radius + 3.0f) {
            scaled = excess * 1.1111112f;
            if (scaled > limit) scaled = limit;
            if (scaled > 1.0f) FLD((char *)&g_hero, float, 0xBF4) = scaled;
        }
    }
    switch (*(int *)(animation + 4)) {
    case 0:
        if (FLD((char *)&g_hero, float, 0xC38) < 18.0f) FLD((char *)&g_hero, float, 0x1B0) = FLD((char *)&g_hero, float, 0xBF4) * 0.08800001f;
        break;
    case 1:
        if (FLD((char *)&g_hero, int, 0xC2C) || FLD((char *)&g_hero, float, 0xC38) < 9.0f) {
            if (FLD((char *)&g_hero, float, 0xC38) > 8.0f) FLD((char *)&g_hero, float, 0x1B0) = FLD((char *)&g_hero, float, 0xBF4) * 0.060000002f;
            else if (FLD((char *)&g_hero, float, 0xC38) > 7.0f) FLD((char *)&g_hero, float, 0x1B0) = FLD((char *)&g_hero, float, 0xBF4) * 0.09f;
            else FLD((char *)&g_hero, float, 0x1B0) = FLD((char *)&g_hero, float, 0xBF4) * 0.11400001f;
        }
        break;
    case 2:
        if (FLD((char *)&g_hero, int, 0xC2C) || FLD((char *)&g_hero, float, 0xC38) < 12.0f) FLD((char *)&g_hero, float, 0x1B0) = FLD((char *)&g_hero, float, 0xBF4) * 0.07400001f;
        break;
    }
    ApproachValue(((void *)&FLD((char *)&g_hero, u8, 0xC20)), 1.0f, 0.2f);
    if (FLD((char *)&g_hero, int, 0xBE8) || FLD((char *)&g_hero, void *, 0xBE4)) {
        if (FLD((char *)&g_hero, u8, 0x22C3)) angle = hero_get_direction_angle_delta(((void *)&FLD((char *)&g_hero, u8, 0xBC0)), 0);
        else angle = fast_subtract_rotations(FLD((char *)&g_hero, float, 0xBEC), FLD((char *)&g_hero, float, 0x98));
        magnitude = math_fabs(angle);
        if (*(int *)(animation + 4) == 1 && angle > 0.0f) FLD((char *)&g_hero, float, 0xC20) = 1.0f / (magnitude + 1.0f);
        FLD((char *)&g_hero, float, 0x1A0) = FLD((char *)&g_hero, float, 0xBEC);
        qcopy(&FLD((char *)&g_hero, Vec4A, 0x190), &FLD((char *)&g_hero, Vec4A, 0xBC0));
        hero_steer_heading(0, 0.072000004f, 0.28800002f, 0.33859393f);
    } else {
        steer = 1;
        if (*(int *)(animation + 4) == 1 && !FLD((char *)&g_hero, int, 0xC2C) && FLD((char *)&g_hero, float, 0xC38) > 7.0f) steer = 0;
        if (steer) hero_l00_select_aim_target(5.0f, 0.78539824f, 0.78539824f);
    }
    hero_approach_speed(0.014800001f, 0.0112000005f);
    if (FLD((char *)&g_hero, int, 0xBE8)) {
        if (FLD((char *)&g_hero, u8, 0x22C3)) hero_set_push_direction(((void *)&FLD((char *)&g_hero, u8, 0xBC0)));
        else hero_compute_push_direction(FLD((char *)&g_hero, float, 0xBEC));
    } else hero_compute_push_direction(99999.0f);
    if (FLD((char *)&g_hero, s16, 0x34E)) hero_apply_mode_transform(((void *)&FLD((char *)&g_hero, u8, 0xF0)), ((void *)&FLD((char *)&g_hero, u8, 0x130)), 0.010000001f);
    else hero_apply_mode_transform(((void *)&FLD((char *)&g_hero, u8, 0xF0)), ((void *)&FLD((char *)&g_hero, u8, 0xF0)), 0.0216f);
    hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
    goto finish;
}


case HERO_STATE_WALL_BONK:
    ApproachValue(&FLD((char *)&g_hero, float, 0x1B4), 0.0f, 0.0096f);
    if (g_hero_flag_a) {
        vec_scale_to_length(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xBD0), FLD((char *)&g_hero, float, 0x1B4));
        if (0.0f < FLD((char *)&g_hero, float, 0x31C))
            hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0x130), 0.010000001f);
        else cam_set_view_space_height(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), 0.0f);
        FastVecScale(&FLD((char *)&g_hero, Vec4A, 0x190), &FLD((char *)&g_hero, Vec4A, 0xBD0), -1.0f);
    } else {
        FLD((char *)&g_hero, float, 0xF0) = FastCos(FLD((char *)&g_hero, float, 0xBF0)) * FLD((char *)&g_hero, float, 0x1B4);
        FLD((char *)&g_hero, float, 0xF4) = FastSin(FLD((char *)&g_hero, float, 0xBF0)) * FLD((char *)&g_hero, float, 0x1B4);
        if (0.0f < FLD((char *)&g_hero, float, 0x31C)) FLD((char *)&g_hero, float, 0xF8) = FLD((char *)&g_hero, float, 0x128) - 0.010000001f;
        else FLD((char *)&g_hero, float, 0xF8) = 0.0f;
        FLD((char *)&g_hero, float, 0x1A0) = FastAddRotations(FLD((char *)&g_hero, float, 0xBF0), 3.14159274f);
    }
    hero_steer_heading(0, 0.072000004f, 0.28800002f, 0.33859393f);
    goto finish;



case HERO_STATE_WALLOPER_ATTACK:
{
    s32 start, fade, mode;
    if (FLD((char *)&g_hero, s32, 0xBE8) || FLD((char *)&g_hero, s32, 0xBE4)) {
        FLD((char *)&g_hero, float, 0x1A0)=FLD((char *)&g_hero, float, 0xBEC);
        hero_steer_heading(0,0.072000004f,0.28800002f,0.33859393f);
    } else if (FLD((char *)&g_hero, s32, 0x1B8)<3) hero_l00_select_aim_target(11.0f,0.87266469f,-1.0f);
    FLD((char *)&g_hero, float, 0x1B0)=0.0f;
    start = 8;
    fade=15;
    if (FLD((char *)&g_hero, s32, 0x1B8)>start && FLD((char *)&g_hero, s32, 0x1B8)<15) FLD((char *)&g_hero, float, 0x1B0)=0.36f;
    if (FLD((char *)&g_hero, s32, 0x1B8)==7 && FLD((char *)&g_hero, float, 0x184)<0.40000004f) {
        level_init_pending_slot(FLD((char *)&g_hero, void *, 0x2290),((void *)&FLD((char *)&g_hero, u8, 0x18E0)));
        level_append_record_to_table(((void *)&FLD((char *)&g_hero, u8, 0x18E0)),48,2,0.0f);
        level_append_record_to_table(((void *)&FLD((char *)&g_hero, u8, 0x18E0)),23,4,0.0f);
        level_append_record_to_table(((void *)&FLD((char *)&g_hero, u8, 0x18E0)),12,6,0.0f);
    }
    mode = FLD((char *)&g_hero, s32, 0x1B8)>fade?5:0;
    moby_update_transform_history_followers(((void *)&FLD((char *)&g_hero, u8, 0x18E0)),mode);
    if (FLD((char *)&g_hero, u8, 0x1492)) {
        if (FLD((char *)&g_hero, s32, 0x1B8)>start && FLD((char *)&g_hero, s32, 0x1B8)<14 && FLD((char *)&g_hero, float, 0x178)<0.17000002f) {
            FLD((char *)&g_hero, float, 0xF0)+=FastCos(FLD((char *)&g_hero, float, 0x98))*0.024000002f;
            FLD((char *)&g_hero, float, 0xF4)+=FastSin(FLD((char *)&g_hero, float, 0x98))*0.024000002f;
            qcopy(&FLD((char *)&g_hero, Vec4A, 0x140), &FLD((char *)&g_hero, Vec4A, 0xF0));
        }
        hero_steer_reference_point_pal();
    } else {
        if (FLD((char *)&g_hero, s32, 0x1B8)>start) hero_approach_speed(0.076000005f,0.036000002f);
        if (FLD((char *)&g_hero, s32, 0xBE8)) hero_compute_push_direction(FLD((char *)&g_hero, float, 0xBEC));
        else hero_compute_push_direction(99999.0f);
    }
    {
        u8 *target;
        if (FLD((char *)&g_hero, u32, 0x2294)==0x1F && FLD((char *)&g_hero, s32, 0x1B8)>start && FLD((char *)&g_hero, s32, 0x1B8)<18 && (target=FLD((char *)&g_hero, u8 *, 0x1220))) {


            float angle;
            int hit;
            workspace.state_1f.impulse.x=FastCos(FLD((char *)&g_hero, float, 0x98))*2.0f;
            workspace.state_1f.impulse.y=FastSin(FLD((char *)&g_hero, float, 0x98))*2.0f;
            workspace.state_1f.impulse.z=1.3f;
            make_hit_descriptor(workspace.state_1f.query,FLD((char *)&g_hero, void *, 0x2290),0x30000,3.0f,&workspace.state_1f.impulse);
            *(float*)(workspace.state_1f.query+12)=5627.9248f;
            workspace.state_1f.query[25]=3;
            workspace.state_1f.query[24]=0;
            angle=FLD((char *)&g_hero, float, 0x98);
            *(u16*)(workspace.state_1f.query+26)=*(u16*)(target+0xAA);
            workspace.state_1f.point.x=FastCos(angle)*0.8f;
            workspace.state_1f.point.y=FastSin(angle)*0.8f;
            workspace.state_1f.point.z=0.55f;
            FastVecAdd(&workspace.state_1f.point,&workspace.state_1f.point,((void *)&FLD((char *)&g_hero, u8, 0x80)));
            hit=coll_process_hit(&workspace.state_1f.point,0,0.8f,target,workspace.state_1f.query);
            part_emit_effects_at_nearby_mobys_pal(target,hit);
            angle=FastAddRotations(FLD((char *)&g_hero, float, 0x98),-0.87266469f);
            workspace.state_1f.point.x=FastCos(angle)*0.8f;
            workspace.state_1f.point.y=FastSin(angle)*0.8f;
            workspace.state_1f.point.z=0.55f;
            FastVecAdd(&workspace.state_1f.point,&workspace.state_1f.point,((void *)&FLD((char *)&g_hero, u8, 0x80)));
            hit=coll_process_hit(&workspace.state_1f.point,0,0.8f,FLD((char *)&g_hero, void *, 0x2290),workspace.state_1f.query);
            part_emit_effects_at_nearby_mobys_pal(target,hit);
            angle=FastAddRotations(FLD((char *)&g_hero, float, 0x98),0.87266469f);
            workspace.state_1f.point.x=FastCos(angle)*0.8f;
            workspace.state_1f.point.y=FastSin(angle)*0.8f;
            workspace.state_1f.point.z=0.55f;
            FastVecAdd(&workspace.state_1f.point,&workspace.state_1f.point,((void *)&FLD((char *)&g_hero, u8, 0x80)));
            hit=coll_process_hit(&workspace.state_1f.point,0,0.8f,target,workspace.state_1f.query);
            part_emit_effects_at_nearby_mobys_pal(target,hit);
        }
    }
    if (FLD((char *)&g_hero, s32, 0x1B8)>8) hero_try_surface_push_response(3.7f,0.0f,0.35f);
    hero_slide_along_walls_pal(1);
    if (FLD((char *)&g_hero, s16, 0x34E)) { hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), ((void *)&FLD((char *)&g_hero, u8, 0x120)), 0.0088f); hero_cancel_velocity_into_wall_pal(); goto finish; }
    hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), 0.0216f); goto finish;
}


case HERO_STATE_GLOVE_THROW:
{
    FLD((char *)&g_hero, float, 0x1B0)=0.0f;
    if (FLD((char *)&g_hero, s32, 0xBE8)) {
        FLD((char *)&g_hero, float, 0x1A0)=FLD((char *)&g_hero, float, 0xBEC);
        qcopy(&FLD((char *)&g_hero, Vec4A, 0x190), &FLD((char *)&g_hero, Vec4A, 0xBC0));
        hero_steer_heading(0,0.057600003f,0.28800002f,0.33859393f);
    } else hero_l00_select_aim_target(11.0f,0.87266469f,-1.0f);
    hero_approach_speed(0.012f,0.014f);
    hero_compute_push_direction(99999.0f);
    if (FLD((char *)&g_hero, s16, 0x34E)) { hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0x110), 0.0216f); hero_cancel_velocity_into_wall_pal(); goto finish; }
    hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), 0.0216f); goto finish;
}


    case HERO_STATE_RUN: case HERO_STATE_WADE: {
        s32 c = 0;
        f32 k, lim, m, heading;
        if (FLD((char *)&g_hero, u8, 0x1494) && FLD((char *)&g_hero, float, 0x24C4) < 0.25f) c = 1;
        if (FLD((char *)&g_hero, u8, 0x22B9) || c) {
            if (FLD((char *)&g_hero, float, 0x174) > 0.020000001f) part_emit_hero_side_particles_pal(0, 2);
            if (FLD((char *)&g_hero, float, 0x174) > 0.010000001f) part_emit_hero_trail_spark_pal(2, 4);
            EmitHeroRandomizedMotionEffects_pal(5, 2, 0);
        }
        if (FLD((char *)&g_hero, s16, 0x1454) == 0) {
            if (FLD((char *)&g_hero, float, 0x174) < 0.034f) {
                FLD((char *)&g_hero, u8, 0x40C) = 1;
                if (math_fabs(FLD((char *)&g_hero, float, 0x1A8)) > 2.0943954f && FLD((char *)&g_hero, float, 0x24B8) == 1.0f) FLD((char *)&g_hero, u8, 0x40F) = 1;
            }
            heading = ReadPadFloatHistory(1);
            if (FastDiffRots(heading, ReadPadFloatHistory(7)) > 1.9198624f && math_fabs(FLD((char *)&g_hero, float, 0x1A8)) > 1.2217306f && FLD((char *)&g_hero, float, 0x24B8) == 1.0f) {
                FLD((char *)&g_hero, u8, 0x40F) = 1;
                FLD((char *)&g_hero, u8, 0x40C) = 1;
            }
            if (math_fabs(FLD((char *)&g_hero, float, 0x1A8)) < 0.087266475f) FLD((char *)&g_hero, u8, 0x40C) = 0;
        }
        if (FLD((char *)&g_hero, u8, 0x40F) && math_fabs(FLD((char *)&g_hero, float, 0x1A8)) < 0.06981318f) FLD((char *)&g_hero, u8, 0x40F) = 0;
        if (FLD((char *)&g_hero, float, 0x24B8) < 0.2f) {
            if (FLD((char *)&g_hero, s32, 0x410)) FLD((char *)&g_hero, u8, 0x40F) = 1;
            FLD((char *)&g_hero, float, 0x1B0) = 0.0f;
            qcopy(&FLD((char *)&g_hero, Vec, 0x190), &FLD((char *)&g_hero, Vec, 0x3F0));
            FLD((char *)&g_hero, float, 0x1A0) = FLD((char *)&g_hero, float, 0x408);
        } else {
            hero_update_target_speed_pal();
            if (hero_slot_item_id(0) == ITEM_WRENCH && (FLD((char *)&g_hero, float, 0x24BC) == 1.0f || FLD((char *)&g_hero, s32, 0x410)) && !FLD((char *)&g_hero, u8, 0x22BA)) {
                qcopy(&FLD((char *)&g_hero, Vec, 0x3F0), &FLD((char *)&g_hero, Vec, 0x190));
                FLD((char *)&g_hero, s32, 0x410) = 1;
                FLD((char *)&g_hero, float, 0x408) = FLD((char *)&g_hero, float, 0x1A0);
            } else {
                qcopy(&FLD((char *)&g_hero, Vec, 0x3F0), &FLD((char *)&g_hero, Vec, 0x0));
                FLD((char *)&g_hero, float, 0x408) = FLD((char *)&g_hero, float, 0x98);
            }
        }
        if (FLD((char *)&g_hero, float, 0xA70) > 0.0f) {
            Vec *impulse = &FLD((char *)&g_hero, Vec, 0xA60);
            hero_build_move_impulse(0.7f, 0.0f);
            workspace.mine.s00.q = impulse->q;
            FLD((char *)&g_hero, float, 0x1B0) += hero_get_speed_along_forward(&workspace.mine.s00);
            if (FLD((char *)&g_hero, float, 0x1B0) < 0.014f) FLD((char *)&g_hero, float, 0x1B0) = 0.014f;
            vec_clear_128(impulse);

        }
        k = 1.0f;
        if (FLD((char *)&g_hero, s16, 0x1454)) {
            hero_update_turn_from_anim_pal();
        } else {
            FLD((char *)&g_hero, float, 0x1458) = FLD((char *)&g_hero, float, 0x98);
            qcopy(&FLD((char *)&g_hero, Vec, 0x1440), &FLD((char *)&g_hero, Vec, 0x0));
            if (FLD((char *)&g_hero, s32, 0x2298) == 1 && !FLD((char *)&g_hero, u8, 0x40F) && !FLD((char *)&g_hero, u8, 0x22BA)) {
                hero_steer_heading(0, 0.028800001f, 0.24480002f, 0.19896756f);
            } else {
                f32 turn = math_fabs(FLD((char *)&g_hero, float, 0x1A8));
                if ((FLD((char *)&g_hero, float, 0x24B8) < 0.9f || (FLD((char *)&g_hero, u8, 0x22BA) && !FLD((char *)&g_hero, u8, 0x40F))) && turn > 0.78539824f) k = 0.0f;
                hero_set_turn_rates_pal();
            }
        }
        hero_apply_mode_pose_offsets_pal();
        UpdateHeroLeanAndSwayParameters();
        if (FLD((char *)&g_hero, u8, 0x40F)) {
            f32 cap = 0.119f - math_fabs(FLD((char *)&g_hero, float, 0x1A8)) * 0.03501409f;
            if (cap < 0.0f) cap = 0.0f;
            if (cap < FLD((char *)&g_hero, float, 0x1B0)) FLD((char *)&g_hero, float, 0x1B0) = cap;
        }
        m = k * 0.0072000003f;
        lim = 0.008f;
        if (FLD((char *)&g_hero, u8, 0x40F)) {
            f32 scale = 2.617994f - FLD((char *)&g_hero, float, 0x1A8);
            if (scale > 1.0f) scale = 1.0f;
            if (scale < 0.2f) scale = 0.2f;
            FLD((char *)&g_hero, float, 0x1B0) *= scale;
            lim = 0.0068000006f;
        }
        {
        f32 angle = math_fabs(FLD((char *)&g_hero, float, 0x1A8));
        if (FLD((char *)&g_hero, float, 0x24B8) < 0.75f && angle > 0.6108653f) {
            f32 slow = 1.0f - angle * 0.4f;
            if (slow < 0.0f) slow = 0.0f;
            FLD((char *)&g_hero, float, 0x1B0) *= slow;
        }
        }
        hero_approach_speed(m, lim);
        if (FLD((char *)&g_hero, u8, 0x40C) || FLD((char *)&g_hero, s16, 0x1454)) {
            if (!FLD((char *)&g_hero, u8, 0x22C3)) {
                if (FLD((char *)&g_hero, s16, 0x1454)) hero_compute_push_direction(FLD((char *)&g_hero, float, 0x1458));
                else hero_compute_push_direction(FLD((char *)&g_hero, float, 0x1A0));
            } else {
                if (FLD((char *)&g_hero, s16, 0x1454)) hero_set_push_direction(&FLD((char *)&g_hero, Vec, 0x1440));
                else hero_set_push_direction(&FLD((char *)&g_hero, Vec, 0x190));
            }
        } else {
            hero_compute_push_direction(99999.0f);
        }
        hero_slide_along_walls_pal(1);
        if (FLD((char *)&g_hero, s16, 0x214)) hero_try_surface_push_response(5.0f, 0.2f, 0.35f);
        if (FLD((char *)&g_hero, s16, 0x34E)) {
            hero_apply_mode_transform(&FLD((char *)&g_hero, Vec, 0xF0), &FLD((char *)&g_hero, Vec, 0x130), 0.010000001f);
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform(&FLD((char *)&g_hero, Vec, 0xF0), &FLD((char *)&g_hero, Vec, 0xF0), 0.0216f);
        }
        goto finish;
    }

case HERO_STATE_CHARGE_BOOTS:
{

    float turn, shape;
    s32 hits, i;
    snd_update_slot_object(4, FLD((char *)&g_hero, u8 *, 0x2290), 13);
    hero_resolve_stick_direction(1.0f, 0);
    FLD((char *)&g_hero, float, 0x1B0) = 0.23000002f;
    pad_clamp_stick_to_unit_range(&workspace.state_7b.local, &FLD((char *)&g_hero, Vec4A, 0x9F0), 0.24480002f);
    { float t = workspace.state_7b.local.x * 0.024434613f; turn = FLD((char *)&g_hero, float, 0x24B8) * t; }
    if (g_hero_flag_a == 0 && FLD((char *)&g_hero, s32, 0x1B8) < 50) {
        turn = turn * 0.100000001f;
        FLD((char *)&g_hero, float, 0x1B0) = 0.6f;
    }
    if (0.200000003f < FLD((char *)&g_hero, float, 0x24B8)) hero_rotate_matrix(0.0f, 0.0f, turn);
    hero_approach_speed(0.040000003f, 0.006f);
    hero_compute_push_direction(99999.0f);
    if (g_hero_flag_a) {
        qcopy(&workspace.state_7b.target_position, &FLD((char *)&g_hero, Vec4A, 0x2D0));
        hero_apply_mode_transform_reversed(&workspace.state_7b.target_position, &workspace.state_7b.target_position, 0.170000002f);
        vec_spring_to_target(&FLD((char *)&g_hero, Vec4A, 0x80), &workspace.state_7b.target_position, &FLD((char *)&g_hero, float, 0xA00),
                     0.057600003f, 0.43200004f, 0.15f);
    } else {
        math_spring_float_to_goal(&FLD((char *)&g_hero, float, 0x88), &FLD((char *)&g_hero, float, 0xA00), FLD((char *)&g_hero, float, 0x318) + 0.170000002f,
                     0.057600003f, 0.43200004f, 0.15f);
    }
    FastVecScale(&workspace.state_7b.target_position, &FLD((char *)&g_hero, Vec4A, 0x110), 3.0f);
    FastVecAdd(&workspace.state_7b.target_position, &workspace.state_7b.target_position, &FLD((char *)&g_hero, Vec4A, 0xE0));
    hits = coll_process_hit(&workspace.state_7b.target_position, 0, 0.569999993f, FLD((char *)&g_hero, u8 *, 0x2290), 0);
    if (hits != 0) {
        FastVecScale(&workspace.state_7b.impulse, &FLD((char *)&g_hero, Vec4A, 0x110), 7.0f);
        for (i = 0; i < hits; ++i) {
            if (moby_is_in_special_class_range(g_hit_l22_moby_list[i]) != 0)
                moby_queue_hit(g_hit_l22_moby_list[i], FLD((char *)&g_hero, u8 *, 0x2290), 0x10000,
                             &FLD((char *)&g_hero, Vec4A, 0x80), &workspace.state_7b.impulse, 1.0f);
        }
    }
    cam_set_limits_first(0.024480002f, 0.43200004f);
    cam_set_limits_third(0.036000002f, 0.43200004f);
    cam_set_limits_fourth(0.0432f, 0.38880002f);
    shape = turn * 27.0f;
    if (1.70000005f < shape) shape = 1.70000005f;
    else if (shape < -1.70000005f) shape = -1.70000005f;
    FLD(g_hero_tuning_block, float, 0x60) = -shape;
    FLD(g_hero_tuning_block, float, 0x278) = shape * 0.5f;
    FLD(g_hero_tuning_block, float, 0x1C8) = shape * 0.5f;
    goto finish;
}



    case HERO_STATE_ICE_RUN:
        hero_steer_reference_point_pal();
        cam_set_limits_first(0.04f, 0.2f);
        cam_set_limits_second(0.04f, 0.2f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        if (entry_object[0x43] == 0x37) {
            f32 t = FLD((char *)&g_hero, float, 0x1A8);
            if (t > 1.4f) t = 1.4f;
            else if (t < -1.4f) t = -1.4f;
            FLD(g_hero_tuning_block, float, 0x60) = t * -0.14f;
            FLD(g_hero_tuning_block, float, 0x118) = t * 0.3f;
            FLD(g_hero_tuning_block, float, 0x1C0) = t * -0.22f;
            FLD(g_hero_tuning_block, float, 0x278) = t * 0.4f;
            FLD(g_hero_tuning_block, float, 0x274) = math_fabs(t) * -0.09f;
            FLD(g_hero_tuning_block, float, 0x270) = math_fabs(t) * 0.08f;
        } else if (entry_object[0x43] == 0x66) {
            f32 dir = FastAddRotations(fast_subtract_rotations(fast_arc_tan(FLD((char *)&g_hero, float, 0x110), FLD((char *)&g_hero, float, 0x114)), FLD((char *)&g_hero, float, 0x98)), 3.1415927f);
            f32 k = FLD((char *)&g_hero, float, 0x174) * 5.8177648f;
            if (k > 0.43633235f) k = 0.43633235f;
            {
            f32 forward = FastCos(dir) * k;
            f32 side = -FastSin(dir) * k;
            FLD(g_hero_tuning_block, float, 0x114) = forward;
            FLD(g_hero_tuning_block, float, 0x110) = side;
            }
        }
        if (FLD((char *)&g_hero, s16, 0x34E)) {
            hero_apply_mode_transform(&FLD((char *)&g_hero, Vec, 0xF0), &FLD((char *)&g_hero, Vec, 0x110), 0.010000001f);
        } else {
            FLD((char *)&g_hero, float, 0xF8) = 0.0f;
            hero_apply_mode_transform(&FLD((char *)&g_hero, Vec, 0xF0), &FLD((char *)&g_hero, Vec, 0xF0), 0.060000002f);
        }
        goto finish;

    case HERO_STATE_SLIDE: {
        f32 prev, d, t;
        if (g_current_map_index == 0 || (g_current_map_index == 1 && PH_D1 == 0)) snd_update_slot_object(2, FLD((char *)&g_hero, Moby *, 0x2290), 0x13);
        if ((u32)g_current_map_index < 2) {
            EmitHeroRandomizedMotionEffects_pal(4, 2, 1);
        } else {
            EmitHeroRandomizedMotionEffects_pal(4, 2, 0);
            workspace.mine.s00.f[0] = FLD((char *)&g_hero, float, 0x80) + math_random_float_range(-0.25f, 0.25f);
            workspace.mine.s00.f[1] = FLD((char *)&g_hero, float, 0x84) + math_random_float_range(-0.25f, 0.25f);
            workspace.mine.s00.f[2] = FLD((char *)&g_hero, float, 0x88) + math_random_float_range(-0.1f, 0.4f);
            FastVecScale(&workspace.mine.s10, &FLD((char *)&g_hero, Vec, 0x110), 0.9f);
            workspace.mine.s10.f[0] += math_random_float_range(-0.014f, 0.014f);
            workspace.mine.s10.f[1] += math_random_float_range(-0.014f, 0.014f);
            workspace.mine.s10.f[2] += math_random_float_range(0.020000001f, 0.040000003f);
            part_spawn_two_point_effect(&workspace.mine.s00, &workspace.mine.s10, math_random_float_range(37800.0f, 75600.0f));
        }
        FLD((char *)&g_hero, float, 0x1A0) = FLD((char *)&g_hero, float, 0xB40);
        prev = FLD((char *)&g_hero, float, 0x98);
        hero_steer_heading(0, 0.04752f, 0.43200004f, 0.08377582f);
        d = FastDiffRots(FLD((char *)&g_hero, float, 0x98), prev);
        vec_clear_128(&FLD((char *)&g_hero, Vec, 0xF0));
        hero_shrink_vector_by_amount(0.0028000001f);
        FLD((char *)&g_hero, float, 0xF8) = FLD((char *)&g_hero, float, 0x118) - 0.020000001f;
        if (FLD((char *)&g_hero, float, 0xF8) > -0.016f) FLD((char *)&g_hero, float, 0xF8) = -0.016f;
        if (d > 0.027925273f) d = 0.027925273f;
        t = d * 9.0f;
        math_approach_with_velocity(&FLD((char *)&g_hero, float, 0x90), t * 0.5f, &FLD((char *)&g_hero, float, 0xB54), 0.007f, 0.17f, 0.024434613f, 0);
        math_approach_with_velocity(&FLD((char *)&g_hero, float, 0x94), -FLD((char *)&g_hero, float, 0xB44), &FLD((char *)&g_hero, float, 0xB58), 0.050400004f, 0.43200004f, 0.03839725f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        FLD(g_hero_tuning_block, float, 0x118) = t * 2.1f;
        FLD(g_hero_tuning_block, float, 0x110) = t * 3.5f;
        goto finish;
    }

case HERO_STATE_GRIND: case HERO_STATE_GRIND_JUMP: case HERO_STATE_GRIND_RAIL_TRANSFER: case HERO_STATE_GRIND_ATTACK: case HERO_STATE_GRIND_HURT:
{

    int type_allows_pose,pose_available,height_jump,configuration;
    if ((u32)(FLD((char *)&g_hero, u32, 0x2294)-0x28)>=2U && FLD((char *)&g_hero, u32, 0x2294)!=0x3E) snd_update_slot_object(0,FLD((char *)&g_hero, void *, 0x2290),0);
    else {
        int slot=FLD((char *)&g_hero, s32, 0x242C);
        if (slot!=-1 && (void *)g_sound_state.voices[slot].moby==FLD((char *)&g_hero, void *, 0x2290) &&
            g_sound_state.voices[slot].state) snd_stop_voice(slot);
        FLD((char *)&g_hero, s32, 0x242C)=-1;
    }
    if (FLD((char *)&g_hero, u32, 0x2294)==0x27 || FLD((char *)&g_hero, u32, 0x2294)==0x2A) {

        float angle;
        float magnitude;
        qcopy(&workspace.state_27.first, &FLD((char *)&g_hero, Vec4A, 0x80));
        angle=math_random_signed_float_range(0.0f,0.52359885f);
        angle=FastAddRotations(FLD((char *)&g_hero, float, 0x64C),angle);
        magnitude=math_random_float_range(0.080000006f,0.14000002f);
        workspace.state_27.second.x=FastCos(angle)*magnitude;
        workspace.state_27.second.y=FastSin(angle)*magnitude;
        workspace.state_27.second.z=0.0f;
        workspace.state_27.second.z=math_random_float_range(0.060000002f,0.10000001f);
        workspace.state_27.second.w=-0.012f;
        part_spawn_white_flash_pal(&workspace.state_27.first,&workspace.state_27.second,0,-1.0f);
    }
    configuration=(&g_weapon_l22_table[g_item_slot_to_record[FLD((char *)&g_hero, s32, 0x1248)]])->hold_type;
    type_allows_pose=configuration!=0;
    if (FLD((char *)&g_hero, s32, 0x1248)==13) type_allows_pose=0;
    pose_available=0;
    if (type_allows_pose) pose_available=FLD((char *)&g_hero, u8, 0x22BA)!=0;
    find_nearest_path_point(FLD((char *)&g_hero, void *, 0x630),((void *)&FLD((char *)&g_hero, u8, 0x80)),((void *)&FLD((char *)&g_hero, u8, 0x5D0)),((void *)&FLD((char *)&g_hero, u8, 0x634)),((void *)&FLD((char *)&g_hero, u8, 0x638)),FLD((char *)&g_hero, s32, 0x654),999.0f,2.0f,2.5f);
    if (FLD((char *)&g_hero, s32, 0x660))
        find_nearest_path_point(FLD((char *)&g_hero, void *, 0x664),((void *)&FLD((char *)&g_hero, u8, 0x80)),((void *)&FLD((char *)&g_hero, u8, 0x610)),((void *)&FLD((char *)&g_hero, u8, 0x668)),((void *)&FLD((char *)&g_hero, u8, 0x66C)),FLD((char *)&g_hero, s32, 0x670),999.0f,2.0f,2.5f);
    height_jump=0;
    if (FLD((char *)&g_hero, float, 0x31C)>1.0699999f && FLD((char *)&g_hero, u32, 0x2294)!=0x28 && FLD((char *)&g_hero, u32, 0x2294)!=0x3E && !FLD((char *)&g_hero, s32, 0x660))
        height_jump=FLD((char *)&g_hero, s32, 0x1BC)>25;
    if (height_jump) ++FLD((char *)&g_hero, s32, 0x6C8); else FLD((char *)&g_hero, s32, 0x6C8)=0;
    if ((FLD((char *)&g_hero, s32, 0x640) && ++FLD((char *)&g_hero, s32, 0x640)) || height_jump) {
        qcopy(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0x120));
        if ((u32)(FLD((char *)&g_hero, u32, 0x2294)-0x28)<2U) { ApplyHeroGravityAndJumpMotion_pal();goto finish; }
        if (PH_G1(((void *)&FLD((char *)&g_hero, u8, 0xF0))) < 0.050000004f) {
            PH_G2(((void *)&FLD((char *)&g_hero, u8, 0x1B4)), 0.080000006f, 0.016f);
            FLD((char *)&g_hero, float, 0xF0)=PH_G3(FLD((char *)&g_hero, float, 0x64C))*FLD((char *)&g_hero, float, 0x1B4);
            FLD((char *)&g_hero, float, 0xF4)=PH_G4(FLD((char *)&g_hero, float, 0x64C))*FLD((char *)&g_hero, float, 0x1B4);
        }
        FLD((char *)&g_hero, float, 0xF8)-=0.0088f;

        goto finish;
    } else {
        float path_step=(float)FLD((char *)&g_hero, s32, 0x648);
        float path_speed=FLD((char *)&g_hero, float, 0x644)*path_step;
        if (FLD((char *)&g_hero, u32, 0x2294)==0x3E) path_speed=FLD((char *)&g_hero, float, 0x69C)*path_step;
        Spline_AdvanceByDistance(FLD((char *)&g_hero, void *, 0x630),&workspace.state_27.first,((void *)&FLD((char *)&g_hero, u8, 0x634)),((void *)&FLD((char *)&g_hero, u8, 0x638)),path_speed,FLD((char *)&g_hero, s32, 0x654));
        if (FLD((char *)&g_hero, s32, 0x660))
            Spline_AdvanceByDistance(FLD((char *)&g_hero, void *, 0x664),&workspace.state_27.second,((void *)&FLD((char *)&g_hero, u8, 0x668)),((void *)&FLD((char *)&g_hero, u8, 0x66C)),path_speed,FLD((char *)&g_hero, s32, 0x670));
        if (FLD((char *)&g_hero, s32, 0x1BC)>75) {
            int segment,hit_a,hit_b;
            float weight,heading;
            path_speed=FLD((char *)&g_hero, float, 0x170);path_speed*=25.333334f;
            qcopy(&workspace.state_27.u.p.probe_a, &FLD((char *)&g_hero, Vec4A, 0x80));
            segment=FLD((char *)&g_hero, s32, 0x634);weight=FLD((char *)&g_hero, float, 0x638);
            hit_a=Spline_AdvanceByDistance(FLD((char *)&g_hero, void *, 0x630),&workspace.state_27.u.p.probe_a,&segment,&weight,path_speed,FLD((char *)&g_hero, s32, 0x654));
            qcopy(&workspace.state_27.u.p.probe_b, &FLD((char *)&g_hero, Vec4A, 0x80));
            segment=FLD((char *)&g_hero, s32, 0x634);weight=FLD((char *)&g_hero, float, 0x638);
            hit_b=Spline_AdvanceByDistance(FLD((char *)&g_hero, void *, 0x630),&workspace.state_27.u.p.probe_b,&segment,&weight,path_speed+0.1f,FLD((char *)&g_hero, s32, 0x654));
            if ((!(hit_a | hit_b) || FLD((char *)&g_hero, s32, 0x654)) && FLD((char *)&g_hero, u32, 0x2294)==0x27) {
                heading=fast_arc_tan(workspace.state_27.u.p.probe_b.x-workspace.state_27.u.p.probe_a.x,workspace.state_27.u.p.probe_b.y-workspace.state_27.u.p.probe_a.y);
                heading=fast_subtract_rotations(FLD((char *)&g_hero, float, 0x64C),heading)*0.47f;
                if (heading>0.78539824f) heading=0.78539824f;
                if (heading< -0.78539824f) heading=-0.78539824f;
                cam_set_limits_first(0.03f,0.2f);
                if (FLD((char *)&g_hero, s32, 0x65C)) FLD(g_hero_tuning_block, float, 0x64)=-heading;
                else FLD(g_hero_tuning_block, float, 0x64)=heading;
            }
        }
        if (FLD((char *)&g_hero, u32, 0x2294)!=0x28 && FLD((char *)&g_hero, u32, 0x2294)!=0x3E && FLD((char *)&g_hero, u32, 0x2294)!=0x29) {
            float horizontal=vec_length_xy(((void *)&FLD((char *)&g_hero, u8, 0x110)));
            FLD(g_hero_tuning_block, float, 0x60)=fast_arc_tan(horizontal,FLD((char *)&g_hero, float, 0x118));
        }
        if (type_allows_pose) {
            u8 *pose_hero=&g_hero;
            float pose_scale=0.43200004f;
            cam_set_limits_fourth(0.024480002f,0.43200004f);
            cam_set_limits_second(0.03888f,pose_scale);
            cam_set_limits_third(0.03888f,pose_scale);
            if (FLD(pose_hero, void*, 0x6A8)) {
                float angle;
                FastVecSub(&workspace.state_27.u.d.displacement,FLD(pose_hero, u8*, 0x6A8)+0x10,&FLD(pose_hero, u8, 0x80));
                matrix_mul_vec3(&workspace.state_27.u.d.displacement,&workspace.state_27.u.d.displacement,&FLD(pose_hero, u8, 0x40));
                angle=fast_arc_tan(workspace.state_27.u.d.displacement.x,workspace.state_27.u.d.displacement.y);
                if (FLD(pose_hero, u8*, 0x2290)[0x42]==0x31) {
                    angle=fast_subtract_rotations(angle,1.5707965f);
                    FLD(g_hero_tuning_block, float, 0x278)=angle*0.3f;
                    FLD(g_hero_tuning_block, float, 0x1C8)=angle*0.2f;
                } else {
                    angle=fast_subtract_rotations(angle,-1.5707965f);
                    FLD(g_hero_tuning_block, float, 0x278)=angle*0.3f;
                    FLD(g_hero_tuning_block, float, 0x1C8)=angle*0.5f;
                }
            } else {
                u8 action=FLD(pose_hero, u8*, 0x2290)[0x43];
                float angular_base,pose,body_scale;
                if (action!=0x31 && FLD(pose_hero, u8*, 0x2290)[0x43]==0x48) {

                    body_scale=0.5f;
                    pose=FastAddRotations(0.13962635f,FLD(pose_hero, float, 0x6A0));
                    angular_base=-0.06981318f;
                    FLD(g_hero_tuning_block, float, 0x278)=pose;
                    FLD(g_hero_tuning_block, float, 0x118)=FastAddRotations(angular_base,FLD(pose_hero, float, 0x6A0)*body_scale);
                    FLD(g_hero_tuning_block, float, 0x1C8)=FastAddRotations(angular_base,FLD(pose_hero, float, 0x6A0)*body_scale);
                } else if (action==0x31 || action==0x47) {
                    body_scale=0.58823526f;
                    pose=FastAddRotations(-0.8203048f,FLD(pose_hero, float, 0x6A0));
                    angular_base=0.73303837f;
                    FLD(g_hero_tuning_block, float, 0x278)=pose;
                    FLD(g_hero_tuning_block, float, 0x118)=FastAddRotations(angular_base,FLD(pose_hero, float, 0x6A0)*body_scale);
                    FLD(g_hero_tuning_block, float, 0x1C8)=FastAddRotations(angular_base,FLD(pose_hero, float, 0x6A0)*body_scale);
                }
            }
        }
        {
            int next_index=path_advance_index(FLD((char *)&g_hero, void *, 0x630),FLD((char *)&g_hero, s32, 0x634),FLD((char *)&g_hero, s32, 0x648),FLD((char *)&g_hero, s32, 0x654));
            float distance;
            FastVecSub(&workspace.state_27.u.d.displacement,(u8*)FLD((char *)&g_hero, void *, 0x630)+(next_index*16+16),&workspace.state_27.first);
            distance=FastVecLength(&workspace.state_27.u.d.displacement);
            if (distance<0.001f) {
                if (FLD((char *)&g_hero, s32, 0x634)==next_index) { FLD((char *)&g_hero, s32, 0x640)=1;goto finish; }
            } else {
                FLD((char *)&g_hero, float, 0x64C)=fast_arc_tan(workspace.state_27.u.d.displacement.x,workspace.state_27.u.d.displacement.y);
                FLD((char *)&g_hero, float, 0x650)=fast_arc_tan(vec_length_xy(&workspace.state_27.u.d.displacement),workspace.state_27.u.d.displacement.z);
            }
        }
        FLD((char *)&g_hero, float, 0x1A0)=FastAddRotations(FLD((char *)&g_hero, float, 0x64C),FLD((char *)&g_hero, float, 0x658));
        hero_steer_heading(0,0.0216f,0.21600002f,0.12566373f);
        if (((u32)(FLD((char *)&g_hero, u32, 0x2294)-0x28)<2U && !FLD((char *)&g_hero, u8, 0x49C)) || FLD((char *)&g_hero, u32, 0x2294)==0x3E) {
            if (FLD((char *)&g_hero, s32, 0x694)) {
                float desired=fast_arc_tan(FLD((char *)&g_hero, float, 0x620)-FLD((char *)&g_hero, float, 0x80),FLD((char *)&g_hero, float, 0x624)-FLD((char *)&g_hero, float, 0x84));
                if (FastDiffRots(FLD((char *)&g_hero, float, 0x98),desired)<1.5707965f) {
                    FLD((char *)&g_hero, float, 0x1A0)=desired;
                    hero_steer_heading(0,0.057600003f,0.28800002f,0.12566373f);
                }
            }
            if (FLD((char *)&g_hero, s32, 0x660) && FLD((char *)&g_hero, s32, 0x678)<41) {
                float fraction;
                FastVecSub(&workspace.state_27.u.d.displacement,&workspace.state_27.first,&workspace.state_27.second);
                ++FLD((char *)&g_hero, s32, 0x678);
                fraction=(float)FLD((char *)&g_hero, s32, 0x678)*0.025f;
                FastVecScale(&workspace.state_27.u.d.displacement,&workspace.state_27.u.d.displacement,fraction);
                fraction=(float)(FLD((char *)&g_hero, s32, 0x678)-1)*0.025f;
                FastVecSub(&workspace.state_27.u.d.previous_step,&workspace.state_27.first,&workspace.state_27.second);
                FastVecScale(&workspace.state_27.u.d.previous_step,&workspace.state_27.u.d.previous_step,fraction);
                FLD((char *)&g_hero, float, 0x88)+=workspace.state_27.u.d.displacement.z-workspace.state_27.u.d.previous_step.z;
                FastVecAdd(&workspace.state_27.u.d.previous_step,&workspace.state_27.second,&workspace.state_27.u.d.displacement);
                FastVecSub(&workspace.state_27.u.d.displacement,&workspace.state_27.u.d.previous_step,((void *)&FLD((char *)&g_hero, u8, 0x80)));
                FLD((char *)&g_hero, float, 0xF0)=workspace.state_27.u.d.displacement.x;FLD((char *)&g_hero, float, 0xF4)=workspace.state_27.u.d.displacement.y;
                FastVecSub(&workspace.state_27.u.d.displacement,&workspace.state_27.first,((void *)&FLD((char *)&g_hero, u8, 0x5D0)));
                FLD((char *)&g_hero, float, 0x88)+=workspace.state_27.u.d.displacement.z;
                if (FLD((char *)&g_hero, float, 0x88)<FLD((char *)&g_hero, float, 0x5D8) && FLD((char *)&g_hero, s32, 0x678)<41 && FLD((char *)&g_hero, float, 0x88)<FLD((char *)&g_hero, float, 0x5D8)) FLD((char *)&g_hero, float, 0x88)=FLD((char *)&g_hero, float, 0x5D8);
            } else {
                FastVecSub(&workspace.state_27.u.d.displacement,&workspace.state_27.first,((void *)&FLD((char *)&g_hero, u8, 0x5D0)));
                FLD((char *)&g_hero, float, 0xF0)=workspace.state_27.u.d.displacement.x;
                FLD((char *)&g_hero, float, 0x88)+=workspace.state_27.u.d.displacement.z;
                FLD((char *)&g_hero, float, 0xF4)=workspace.state_27.u.d.displacement.y;
                FastVecSub(&workspace.state_27.u.d.previous_step,((void *)&FLD((char *)&g_hero, u8, 0x5D0)),((void *)&FLD((char *)&g_hero, u8, 0x80)));
                workspace.state_27.u.d.previous_step.z=0.0f;
                if (FastVecLength(&workspace.state_27.u.d.previous_step)>0.020000001f)
                    vec_scale_to_length(&workspace.state_27.u.d.previous_step,&workspace.state_27.u.d.previous_step,0.020000001f);
                FLD((char *)&g_hero, float, 0x80)+=workspace.state_27.u.d.previous_step.x;
                FLD((char *)&g_hero, float, 0x84)+=workspace.state_27.u.d.previous_step.y;
            }
            if (FLD((char *)&g_hero, u32, 0x2294)==0x3E) FLD((char *)&g_hero, float, 0xF8)-=0.0092f;
            else ApplyHeroGravityAndJumpMotion_pal();
        } else {
            float steering,slope,speed_adjustment,negative_distance,distance;
            int segment;float weight;
            FLD((char *)&g_hero, s32, 0x660)=0;
            steering=0.0f;
            if (FLD((char *)&g_hero, float, 0x24B8)>0.2f && pose_available) {
                hero_resolve_stick_direction(1.0f, 0);
                steering=fast_subtract_rotations(FLD((char *)&g_hero, float, 0x1A0),FLD((char *)&g_hero, float, 0x64C));
                if (steering>0.78539824f) steering=0.78539824f;
                else if (steering< -0.78539824f) steering=-0.78539824f;
            }

            math_approach_with_velocity(((void *)&FLD((char *)&g_hero, u8, 0x6A0)),steering,((void *)&FLD((char *)&g_hero, u8, 0x6A4)),0.0216f,0.43200004f,0.0f, 0);
            ApproachValue(((void *)&FLD((char *)&g_hero, u8, 0x680)),0.24000001f,0.006f);
            segment=FLD((char *)&g_hero, s32, 0x634);weight=FLD((char *)&g_hero, float, 0x638);
            { float speed=0.3f;
            qcopy(&workspace.state_27.u.p.probe_a, &FLD((char *)&g_hero, Vec4A, 0x80));
            Spline_AdvanceByDistance(FLD((char *)&g_hero, void *, 0x630),&workspace.state_27.u.p.probe_a,&segment,&weight,speed,FLD((char *)&g_hero, s32, 0x654)); }
            slope=fast_arc_tan(vec_distance_xy(((void *)&FLD((char *)&g_hero, u8, 0x5D0)),&workspace.state_27.u.p.probe_a),workspace.state_27.u.p.probe_a.z-FLD((char *)&g_hero, float, 0x5D8));
            if (slope>0.0f) {
                speed_adjustment=slope*-0.09549296f;
                if (slope>0.26179942f) FLD((char *)&g_hero, s32, 0x67C)=0;
                else if (slope<0.13962635f && FLD((char *)&g_hero, s32, 0x67C)==0) FLD((char *)&g_hero, s32, 0x67C)=-1;
            } else {
                speed_adjustment=-slope*0.4583662f;
                if (slope< -0.19198623f) FLD((char *)&g_hero, s32, 0x67C)=1;
                else if (slope> -0.122173056f && FLD((char *)&g_hero, s32, 0x67C)==1) FLD((char *)&g_hero, s32, 0x67C)=-1;
            }
            if (FLD((char *)&g_hero, float, 0x674)<speed_adjustment) ApproachValue(((void *)&FLD((char *)&g_hero, u8, 0x674)),speed_adjustment,0.0032000002f);
            else ApproachValue(((void *)&FLD((char *)&g_hero, u8, 0x674)),speed_adjustment,0.00080000004f);
            if (FLD((char *)&g_hero, float, 0x674)>0.24000001f) FLD((char *)&g_hero, float, 0x674)=0.24000001f;
            if (FLD((char *)&g_hero, float, 0x674)< -0.050000004f) FLD((char *)&g_hero, float, 0x674)=-0.050000004f;
            FLD((char *)&g_hero, float, 0x644)=FLD((char *)&g_hero, float, 0x680)+FLD((char *)&g_hero, float, 0x674);
            if (FLD((char *)&g_hero, float, 0x644)<0.0f) FLD((char *)&g_hero, float, 0x644)=0.0f;
            FastVecSub(((void *)&FLD((char *)&g_hero, u8, 0xF0)),&workspace.state_27.first,((void *)&FLD((char *)&g_hero, u8, 0x5D0)));
            FastVecSub(&workspace.state_27.u.d.displacement,((void *)&FLD((char *)&g_hero, u8, 0x5D0)),((void *)&FLD((char *)&g_hero, u8, 0x80)));
            negative_distance=-FastVecLength(&workspace.state_27.u.d.displacement);
            math_spring_float_to_goal(&negative_distance,((void *)&FLD((char *)&g_hero, u8, 0x6AC)),0.0f,0.0432f,0.43200004f,0.14000002f);
            distance=FastVecLength(&workspace.state_27.u.d.displacement);
            if (distance<FLD((char *)&g_hero, float, 0x6AC)) FLD((char *)&g_hero, float, 0x6AC)=distance;
            if (FLD((char *)&g_hero, float, 0x6AC)<distance) vec_scale_to_length(&workspace.state_27.u.d.displacement,&workspace.state_27.u.d.displacement,FLD((char *)&g_hero, float, 0x6AC));
            FastVecAdd(((void *)&FLD((char *)&g_hero, u8, 0x80)),((void *)&FLD((char *)&g_hero, u8, 0x80)),&workspace.state_27.u.d.displacement);
            if (FLD((char *)&g_hero, float, 0x88)<FLD((char *)&g_hero, float, 0x5D8) && FLD((char *)&g_hero, float, 0x31C)<1.0f && FLD((char *)&g_hero, float, 0x88)<FLD((char *)&g_hero, float, 0x5D8))
                FLD((char *)&g_hero, float, 0x88)=FLD((char *)&g_hero, float, 0x5D8);
        }
        if (FLD((char *)&g_hero, u32, 0x2294)==0x2A && FLD((char *)&g_hero, s32, 0x1B8)<17) {


            float angle=math_random_signed_float_range(0.3490659f,0.6108653f);
            angle=FastAddRotations(FLD((char *)&g_hero, float, 0x64C),angle);
            workspace.state_27.direction.x=FastCos(angle);workspace.state_27.direction.y=FastSin(angle);workspace.state_27.direction.z=0.0f;
            make_hit_descriptor(workspace.state_27.u.query,FLD((char *)&g_hero, void *, 0x2290),0x10000,1.0f,&workspace.state_27.direction);
            qcopy(&workspace.state_27.position, &FLD((char *)&g_hero, Vec4A, 0x80));workspace.state_27.position.z+=0.6f;
            coll_process_hit(&workspace.state_27.position,0x10,1.0f,FLD((char *)&g_hero, void *, 0x2290),workspace.state_27.u.query);
        }
        goto finish;
    }
}


case HERO_STATE_ZIPLINE:
{

    float angle, radius, distance, vertical_error;
    s32 next_index;
    hero_get_offset_vector(&workspace.state_71.reference_position);
    if (*(u8 *)(FLD((char *)&g_hero, u8 *, 0x2290) + 0x43) == 0x5f) {
        snd_update_slot_object(0, FLD((char *)&g_hero, u8 *, 0x2290), 0);
        if ((g_frame_l22_counter & 1) != 0) {
            qcopy(&workspace.state_71.particle_position, &workspace.state_71.reference_position); /* lq/sq at 002C524C */
            FastVecScale(&workspace.state_71.particle_velocity, &*(Vec4A *)g_hero.motion.displacement, 0.400000006f);
            angle = math_random_signed_float_range(0.0f, 0.52359885f);
            angle = FastAddRotations(g_hero.grab_rail_yaw, angle);
            radius = math_random_float_range(0.0f, 0.080000006f);
            workspace.state_71.particle_velocity.x = workspace.state_71.particle_velocity.x + FastCos(angle) * radius;
            workspace.state_71.particle_velocity.y = workspace.state_71.particle_velocity.y + FastSin(angle) * radius;
            workspace.state_71.particle_velocity.z = math_random_float_range(0.060000002f, 0.10000001f);
            workspace.state_71.particle_velocity.w = -0.014f;
            part_spawn_white_flash_pal(&workspace.state_71.particle_position, &workspace.state_71.particle_velocity, 0, -1.0f);
        }
    }
    find_nearest_path_point(g_hero.zipline_spline, &workspace.state_71.reference_position, &*(Vec4A *)g_hero.grab_rail_point,
                       &g_hero.zipline_segment, &g_hero.zipline_seg_frac, g_hero.zipline_loops,
                       999.0f, 8.0f, 2.5f);
    if (g_hero.zipline_end_frames != 0) {
        qcopy_nc(&*(Vec4A *)g_hero.motion.velocity, &*(Vec4A *)g_hero.motion.resolved_velocity);
        g_hero.zipline_end_frames = g_hero.zipline_end_frames + 1;
        g_hero.motion.velocity[2] = g_hero.motion.velocity[2] - 0.0088f;
        goto finish;
    }
    Spline_AdvanceByDistance(g_hero.zipline_spline, &workspace.state_71.particle_position, &g_hero.zipline_segment,
                       &g_hero.zipline_seg_frac, g_hero.zipline_speed, g_hero.zipline_loops);
    next_index = path_advance_index(g_hero.zipline_spline, g_hero.zipline_segment, 1, g_hero.zipline_loops);
    FastVecSub(&workspace.state_71.particle_velocity, ((u8 *)g_hero.zipline_spline) + 0x10 + next_index * 0x10, &workspace.state_71.particle_position);
    if (FastVecLength(&workspace.state_71.particle_velocity) < 0.00100000005f) {
        if (g_hero.zipline_segment == next_index) {
            g_hero.zipline_end_frames = 1;
            goto finish;
        }
    } else {
        g_hero.grab_rail_yaw = fast_arc_tan(workspace.state_71.particle_velocity.x, workspace.state_71.particle_velocity.y);
        distance = vec_length_xy(&workspace.state_71.particle_velocity);
        g_hero.zipline_pitch = fast_arc_tan(distance, workspace.state_71.particle_velocity.z);
    }
    g_hero.motion.move_yaw = g_hero.grab_rail_yaw;
    hero_steer_heading(0, 0.02592f, 0.28800002f, 0.12915438f);
    ApproachValue(&g_hero.zipline_speed, 0.28000003f, 0.0036000002f);
    FastVecSub(&*(Vec4A *)g_hero.motion.velocity, &workspace.state_71.particle_position, &*(Vec4A *)g_hero.grab_rail_point);
    FastVecSub(&workspace.state_71.particle_velocity, &*(Vec4A *)g_hero.grab_rail_point, &workspace.state_71.reference_position);
    vertical_error = -FastVecLength(&workspace.state_71.particle_velocity);
    math_spring_float_to_goal(&vertical_error, &g_hero.zipline_pull_speed, 0.0f,
                 0.072000004f, 0.43200004f, 0.20000002f);
    distance = FastVecLength(&workspace.state_71.particle_velocity);
    if (distance < g_hero.zipline_pull_speed) g_hero.zipline_pull_speed = distance;
    if (g_hero.zipline_pull_speed < distance)
        vec_scale_to_length(&workspace.state_71.particle_velocity, &workspace.state_71.particle_velocity, g_hero.zipline_pull_speed);
    FastVecAdd(&*(Vec4A *)&g_hero.motion, &*(Vec4A *)&g_hero.motion, &workspace.state_71.particle_velocity);
    goto finish;
}



case HERO_STATE_LEDGE_HANG_ENTRY: case HERO_STATE_LEDGE_HANG:
    FastVecSub(((void *)&FLD((char *)&g_hero, u8, 0x190)), ((void *)&FLD((char *)&g_hero, u8, 0x560)), ((void *)&FLD((char *)&g_hero, u8, 0x550)));
    FLD((char *)&g_hero, float, 0x1A0) = fast_arc_tan(FLD((char *)&g_hero, float, 0x190), FLD((char *)&g_hero, float, 0x194));
    hero_steer_heading(0, 0.057600003f, 0.28800002f, 0.12566373f);
    if (FLD((char *)&g_hero, u8, 0x22C3) != 2) StepAngleTowardTarget(((void *)&FLD((char *)&g_hero, u8, 0x94)), 0, 0.0f, 0.094247796f);
    FastVecSub(((void *)&FLD((char *)&g_hero, u8, 0xF0)), ((void *)&FLD((char *)&g_hero, u8, 0x550)), ((void *)&FLD((char *)&g_hero, u8, 0x80)));
    vec_clamp_length(((void *)&FLD((char *)&g_hero, u8, 0xF0)), 0.080000006f);
    ApproachValue(((void *)&FLD((char *)&g_hero, u8, 0x580)),FLD((char *)&g_hero, float, 0x88),0.060000002f);
    goto finish;


case HERO_STATE_CLANK_LEDGE_HANG_ENTRY: case HERO_STATE_CLANK_LEDGE_HANG:
    FastVecSub(((void *)&FLD((char *)&g_hero, u8, 0x190)),((void *)&FLD((char *)&g_hero, u8, 0x560)),((void *)&FLD((char *)&g_hero, u8, 0x550)));
    FLD((char *)&g_hero, float, 0x1A0)=fast_arc_tan(FLD((char *)&g_hero, float, 0x190),FLD((char *)&g_hero, float, 0x194));
    hero_steer_heading(0,0.028800001f,0.28800002f,0.094247796f);
    FastVecSub(((void *)&FLD((char *)&g_hero, u8, 0xF0)),((void *)&FLD((char *)&g_hero, u8, 0x550)),((void *)&FLD((char *)&g_hero, u8, 0x80)));vec_clamp_length(((void *)&FLD((char *)&g_hero, u8, 0xF0)),0.034f);
    ApproachValue(((void *)&FLD((char *)&g_hero, u8, 0x580)),FLD((char *)&g_hero, float, 0x88),0.060000002f);
    goto finish;


    case HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW: case HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW:
        FastVecSub(&FLD((char *)&g_hero, Vec, 0x190), &FLD((char *)&g_hero, Vec, 0x560), &FLD((char *)&g_hero, Vec, 0x550));
        FLD((char *)&g_hero, float, 0x1A0) = fast_arc_tan(FLD((char *)&g_hero, float, 0x190), FLD((char *)&g_hero, float, 0x194));
        hero_steer_heading(0, 0.028800001f, 0.28800002f, 0.094247796f);
        FastVecSub(&workspace.mine.s60, &FLD((char *)&g_hero, Vec, 0x560), &FLD((char *)&g_hero, Vec, 0x550));
        vec_clear_128(&FLD((char *)&g_hero, Vec, 0xF0));
        if (FLD((char *)&g_hero, s32, 0x2294) == 0x19) FastVecCross(&workspace.mine.s40, &FLD((char *)&g_hero, Vec, 0x2C0), &workspace.mine.s60);
        else FastVecCross(&workspace.mine.s40, &workspace.mine.s60, &FLD((char *)&g_hero, Vec, 0x2C0));
        vec_scale_to_length(&workspace.mine.s40, &workspace.mine.s40, 0.2f);
        FastVecAdd(&workspace.mine.s50, &FLD((char *)&g_hero, Vec, 0x80), &workspace.mine.s40);
        if (!hero_find_ledge_grab_pal(&FLD((char *)&g_hero, Vec, 0x80), &FLD((char *)&g_hero, Vec, 0x90), 0)) goto finish;
        if (!hero_find_ledge_grab_pal(&workspace.mine.s50, &FLD((char *)&g_hero, Vec, 0x90), &workspace.mine.s00)) goto finish;
        FastVecSub(&FLD((char *)&g_hero, Vec, 0xF0), &workspace.mine.s00, &FLD((char *)&g_hero, Vec, 0x80));
        vec_scale_to_length(&FLD((char *)&g_hero, Vec, 0xF0), &FLD((char *)&g_hero, Vec, 0xF0), g_hero_l22_speed_scale_table[FloatToInt(FLD((char *)&g_hero, float, 0xC38))] * 0.5f);
        goto finish;

case HERO_STATE_SLIP:
    FLD((char *)&g_hero, float, 0x1A0) = FLD((char *)&g_hero, float, 0x32C);
    FLD((char *)&g_hero, float, 0x1B0) = 0.11000001f;
    ApproachHeroVelocity_pal(0.010000001f);
    hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0x130), 0.0072000003f);
    goto finish;



case HERO_STATE_FALL: case HERO_STATE_GRAPPLE_SWING_FALL:
{
    if (FLD((char *)&g_hero, u32, 0x2294) == 44) {

        float target = FLD((char *)&g_hero, float, 0x31C) > 4.0f ? 0.43633235f : 0.0f;
        qcopy(&workspace.state_06.rotation, &FLD((char *)&g_hero, Vec4A, 0x90));
        math_approach_with_velocity(&workspace.state_06.rotation.y, target, ((void *)&FLD((char *)&g_hero, u8, 0xA4)), 0.028800001f, 0.43200004f, 0.052359886f, 0);
        math_approach_with_velocity(&workspace.state_06.rotation.x, 0.0f, ((void *)&FLD((char *)&g_hero, u8, 0xA0)), 0.028800001f, 0.43200004f, 0.052359886f, 0);
        hero_start_pose_offset(FLD((char *)&g_hero, float, 0xA0), FLD((char *)&g_hero, float, 0xA4), 0);
        if (FLD((char *)&g_hero, float, 0x31C) > 1.0f) FLD((char *)&g_hero, int, 0x2298) = 1;
    }
    hero_update_target_speed_pal();
    if (!FLD((char *)&g_hero, s16, 0x1E0)) hero_update_airborne_steering_pal();
    hero_apply_mode_pose_offsets_pal();
    hero_build_move_impulse(0.7f, 0.0f);
    hero_apply_mode_transform(((void *)&FLD((char *)&g_hero, u8, 0xF0)), ((void *)&FLD((char *)&g_hero, u8, 0xF0)), FLD((char *)&g_hero, float, 0xA80));
    if (cam_get_view_space_height(((void *)&FLD((char *)&g_hero, u8, 0xF0))) < -1.0000001f) {
        shared_speed = -1.0000001f;
        { cam_set_view_space_height(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), shared_speed); goto finish; }
    }
    goto finish;
}


case HERO_STATE_FATAL_FALL:
{
    float speed;
    FLD((char *)&g_hero, u8, 0x22BC) = 1;
    ApproachValue(&FLD((char *)&g_hero, float, 0xA88), FLD((char *)&g_hero, float, 0xA90), 0.0034906592f);
    ApproachValue(&FLD((char *)&g_hero, float, 0xA8C), FLD((char *)&g_hero, float, 0xA94), 0.0034906592f);
    hero_start_pose_offset(FLD((char *)&g_hero, float, 0xA88), FLD((char *)&g_hero, float, 0xA8C), 0.0f);
    speed = vec_length_xy(&FLD((char *)&g_hero, Vec4A, 0xF0));
    func_L00_002EE4D8(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), speed * 0.88f);
    hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), FLD((char *)&g_hero, float, 0xA80));
    speed = cam_get_view_space_height(&FLD((char *)&g_hero, Vec4A, 0xF0));
    if (speed < -1.0000001f) {
        shared_speed = -1.0000001f;
        { cam_set_view_space_height(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), shared_speed); goto finish; }
    }
    goto finish;
}



case HERO_STATE_LEVITATOR:
{
    s32 phase, color;
    u32 held;
    float elevation, factor, step;
    snd_update_slot_object(4, FLD((char *)&g_hero, u8 *, 0x2290), 13);
    phase = math_lerp_int(720, 180, FLD((char *)&g_hero, float, 0x5B0) * 0.0199999996f);
    color = math_update_angle_and_blend(&FLD((char *)&g_hero, float, 0x5A0), 0x60ffffff, 0x40ffc0a0,
                             (float)phase * 0.0003490659f);
    gauge_popup_show(2, color, 0, 1.0f - FLD((char *)&g_hero, float, 0x5B0) * 0.0199999996f);
    held = g_pad_state.held & PAD_CROSS;
    if (FLD((char *)&g_hero, float, 0x5B0) == 0.0f) held = 0;
    if (held != 0) {
        ApproachValue(&FLD((char *)&g_hero, float, 0x5B0), 0.0f, 0.120000005f);
        cam_offset_point_in_view_space(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), 0.036000002f);
    } else ApproachValue(&FLD((char *)&g_hero, float, 0x5B0), 0.0f, 0.024f);
    if ((g_pad_state.pressed & PAD_CROSS) != 0) ApproachValue(&FLD((char *)&g_hero, float, 0x5B0), 0.0f, 0.6f);
    hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), 0.0108f);
    elevation = cam_get_view_space_height(&FLD((char *)&g_hero, Vec4A, 0xF0));
    if (0.120000005f < elevation)
        cam_set_view_space_height(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), 0.120000005f);
    elevation = cam_get_view_space_height(&FLD((char *)&g_hero, Vec4A, 0xF0));
    if (elevation < -0.24000001f)
        cam_set_view_space_height(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), -0.24000001f);
    elevation = cam_get_view_space_height(&FLD((char *)&g_hero, Vec4A, 0xF0));
    if (25.0f < FLD((char *)&g_hero, float, 0x5B0) && FLD((char *)&g_hero, short, 0x5BE) < 75 && elevation < 0.0f && FLD((char *)&g_hero, float, 0x31C) < 1.20000005f) {
        factor = (FLD((char *)&g_hero, float, 0x31C) - 0.25f) * 1.0526315f;
        FLD((char *)&g_hero, u16, 0x5BE) = FLD((char *)&g_hero, u16, 0x5BE) + 1;
        if (factor < 0.0f) factor = 0.0f;
        cam_set_view_space_height(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), elevation * factor);
        if (FLD((char *)&g_hero, float, 0x31C) < 0.25f)
            math_spring_float_to_goal(&FLD((char *)&g_hero, float, 0x88), &FLD((char *)&g_hero, float, 0x5B4), FLD((char *)&g_hero, float, 0x318) + 0.25f,
                         0.03888f, 0.43200004f, 0.10000001f);
    } else if (0.0f < elevation) FLD((char *)&g_hero, short, 0x5BE) = 0;
    FLD(g_camera_l22_state, float, 0x3C8) = cam_get_view_space_height(&FLD((char *)&g_hero, Vec4A, 0xF0));
    hero_apply_mode_pose_offsets_pal();
    hero_resolve_stick_direction(FLD((char *)&g_hero, float, 0x24B8) * 0.24000001f, 0);
    if (FLD((char *)&g_hero, float, 0x24B8) < 0.200000003f) FLD((char *)&g_hero, float, 0x1A0) = FLD((char *)&g_hero, float, 0x98);
    hero_steer_heading(0, 0.03888f, 0.43200004f, FLD((char *)&g_hero, float, 0x24B8) * 0.10471977f);
    step = 0.002f;
    if (FLD((char *)&g_hero, float, 0x24B8) < 0.200000003f) step = 0.00080000004f;
    ApproachHeroVelocity_pal(step);
    goto finish;
}



    case HERO_STATE_PACK_GLIDE: {
        f32 k;
        if (hero_slot_item_id(3) == ITEM_HELI_PACK) {
            s32 idx = FLD((char *)&g_hero, s32, 0x243C);
            if (idx != -1) {
                VoicePoolRow *e = VOICE_ROW(idx);
                if (e->voice.moby == FLD((char *)&g_hero, Moby *, 0x2290) && e->voice.state) snd_stop_voice(idx);
            }
            FLD((char *)&g_hero, s32, 0x243C) = -1;
            snd_update_slot_object(3, FLD((char *)&g_hero, Moby *, 0x2290), 2);
        } else {
            s32 idx = FLD((char *)&g_hero, s32, 0x2438);
            if (idx != -1) {
                VoicePoolRow *e = VOICE_ROW(idx);
                if (e->voice.moby == FLD((char *)&g_hero, Moby *, 0x2290) && e->voice.state) snd_stop_voice(idx);
            }
            FLD((char *)&g_hero, s32, 0x2438) = -1;
            snd_update_slot_object(4, FLD((char *)&g_hero, Moby *, 0x2290), 0xD);
        }
        shared_limit = 0.060000002f;
        if (FLD((char *)&g_hero, s32, 0x1338) == 3) shared_limit = 0.10000001f;
        k = 0.72f;
        if (FLD((char *)&g_hero, u8, 0x24EF)) {
            shared_limit = 0.15400001f;
            k = 0.98640007f;
        }
        if (FLD((char *)&g_hero, float, 0x24C8) != 0.0f) k = FLD((char *)&g_hero, float, 0x24C8);
        {
            f32 v = cam_get_view_space_height(&FLD((char *)&g_hero, Vec, 0xF0));
            hero_resolve_stick_direction(shared_limit, 0);
            hero_steer_heading(0, 0.036000002f, 0.43200004f, 0.25132746f);
            hero_approach_speed(0.006f, 0.0028000001f);
            hero_compute_push_direction(99999.0f);
            hero_apply_mode_pose_offsets_pal();
            cam_project_vector_onto_view_plane(&FLD((char *)&g_hero, Vec, 0xF0), &FLD((char *)&g_hero, Vec, 0xF0));
            math_spring_float_to_goal(&v, &FLD((char *)&g_hero, float, 0xA98), -shared_limit * k, 0.036000002f, 0.43200004f, 0.34000003f);
            hero_apply_mode_transform(&FLD((char *)&g_hero, Vec, 0xF0), &FLD((char *)&g_hero, Vec, 0xF0), -v);
        }
        if (FLD((char *)&g_hero, float, 0x88) < FLD((char *)&g_hero, float, 0x490)) ApproachValue(&FLD((char *)&g_hero, float, 0x490), FLD((char *)&g_hero, float, 0x88), 0.080000006f);
        ProbeHeroAirborneWallContact_pal();
        goto finish;
    }

case HERO_STATE_JUMP: case HERO_STATE_RUN_JUMP: case HERO_STATE_PACK_JUMP: case HERO_STATE_HIGH_JUMP: case HERO_STATE_JUMP_12: case HERO_STATE_THRUSTER_JUMP: case HERO_STATE_DOUBLE_JUMP: case HERO_STATE_HELI_JUMP:
case HERO_STATE_PACK_LONG_JUMP: case HERO_STATE_WALL_JUMP: case HERO_STATE_WATER_JUMP: case HERO_STATE_LEDGE_JUMP: case HERO_STATE_BURN_JUMP: case HERO_STATE_CLANK_JUMP: case HERO_STATE_CLANK_LEDGE_JUMP:
case HERO_STATE_GIANT_CLANK_JUMP: case HERO_STATE_QUICKSAND_JUMP: case HERO_STATE_MAGNET_JUMP: case HERO_STATE_BOUNCE_JUMP: case HERO_STATE_JUMP_137: case HERO_STATE_JUMP_146:
{
    float magnitude, saved_speed;
    int frame, mark;
    if (FLD((char *)&g_hero, u32, 0x2294) == 27 && !FLD((char *)&g_hero, s16, 0x24FC) && FLD((char *)&g_hero, int, 0x1338) == 3 && math_is_below_plane_within_depth(10.0f))
        hero_play_sound(4, 0);
    if (FLD((char *)&g_hero, s16, 0x528) && FLD((char *)&g_hero, u8, 0x1492)) FLD((char *)&g_hero, float, 0x1B0) = FLD((char *)&g_hero, float, 0x1B4);
    else {
        if (FLD((char *)&g_hero, u8, 0x49C)) hero_resolve_stick_direction(0.119f, 0);
        hero_resolve_stick_direction(FLD((char *)&g_hero, float, 0x4A4), 0);
    }
    if (FLD((char *)&g_hero, u32, 0x2294) == 18) {
        if (FLD((char *)&g_hero, int, 0x1B8) == 17) {
            part_emit_hero_dust_and_debris_pal(3, 16, 1);
            if (g_water_surface)
                RippleDisturb(g_water_surface, g_water_l22_ripple_state, 0,
                              FLD((char *)&g_hero, float, 0x80), FLD((char *)&g_hero, float, 0x84), 0.4f, 0.35f);
        }
        if (FLD((char *)&g_hero, float, 0xC38) >= 4.0f && FLD((char *)&g_hero, float, 0xC38) <= 7.0f) EmitHeroRandomizedMotionEffects_pal(7, 0, 0);
    }
    mark = FLD((char *)&g_hero, s16, 0x4AC); frame = FLD((char *)&g_hero, int, 0x1B8);
    if (frame == mark) qcopy(&FLD((char *)&g_hero, Vec4A, 0x460), &FLD((char *)&g_hero, Vec4A, 0x80));
    if (FLD((char *)&g_hero, u8, 0x49C) || (frame < mark &&
        FLD((char *)&g_hero, u32, 0x2294) != 11 && FLD((char *)&g_hero, u32, 0x2294) != 16 && FLD((char *)&g_hero, u32, 0x2294) != 12 &&
        FLD((char *)&g_hero, u32, 0x2294) != 17 && FLD((char *)&g_hero, u32, 0x2294) != 27 && FLD((char *)&g_hero, u32, 0x2294) != 137 && FLD((char *)&g_hero, u32, 0x2294) != 72)) {
        if (FLD((char *)&g_hero, s16, 0x528)) {
            hero_steer_reference_point_pal();
            if (FLD((char *)&g_hero, u32, 0x2294) == 10 && FLD((char *)&g_hero, int, 0x1B8) < 8 && FLD((char *)&g_hero, float, 0x178) < 0.14000002f) {
                FLD((char *)&g_hero, float, 0xF0) += FastCos(FLD((char *)&g_hero, float, 0x98)) * 0.014f;
                FLD((char *)&g_hero, float, 0xF4) += FastSin(FLD((char *)&g_hero, float, 0x98)) * 0.014f;
                qcopy(&FLD((char *)&g_hero, Vec4A, 0x140), &FLD((char *)&g_hero, Vec4A, 0xF0));
            }
        } else {
            hero_steer_heading(0, 0.0216f, 0.28800002f, 0.30019668f);
            saved_speed = FLD((char *)&g_hero, float, 0x1B4);
            if (FLD((char *)&g_hero, u8, 0x49C) > 1) FLD((char *)&g_hero, float, 0x1B4) *= 0.4f;
            if (FLD((char *)&g_hero, s16, 0x1454)) hero_compute_push_direction(FLD((char *)&g_hero, float, 0x1458));
            else hero_compute_push_direction(99999.0f);
            FLD((char *)&g_hero, float, 0x1B4) = saved_speed;
            if (FLD((char *)&g_hero, u8, 0x49C) != 1) hero_approach_speed(FLD((char *)&g_hero, float, 0x500), FLD((char *)&g_hero, float, 0x504));
            if (FLD((char *)&g_hero, u8, 0x49C)) {
                if (g_pad_state.no_direction && FLD((char *)&g_hero, s16, 0x34A)) FLD((char *)&g_hero, float, 0x1B4) = 0.0f;
                if (FLD((char *)&g_hero, u8, 0x49C)) hero_shrink_vector_by_amount(FLD((char *)&g_hero, float, 0x504));
            }
            hero_build_move_impulse(0.5f, 0.040000003f);
            if (FLD((char *)&g_hero, u32, 0x2294) == 9 && FLD((char *)&g_hero, int, 0x1B8) < FLD((char *)&g_hero, s16, 0x4AC) + 3)
                cam_offset_point_by_side_direction(((void *)&FLD((char *)&g_hero, u8, 0xF0)), ((void *)&FLD((char *)&g_hero, u8, 0xF0)), FLD((char *)&g_hero, int, 0x1B8) * 0.0064000003f);
            if (FLD((char *)&g_hero, u32, 0x2294) == 10 && FLD((char *)&g_hero, int, 0x1B8) < 28)
                cam_offset_point_by_side_direction(((void *)&FLD((char *)&g_hero, u8, 0xF0)), ((void *)&FLD((char *)&g_hero, u8, 0xF0)), FLD((char *)&g_hero, int, 0x1B8) * 0.021200001f);
            if (FLD((char *)&g_hero, int, 0x1B8) < 8 && FLD((char *)&g_hero, float, 0x24B8) > 0.2f) {

                qcopy(&workspace.state_07.origin, &FLD((char *)&g_hero, Vec4A, 0x80));
                cam_offset_point_in_view_space(&workspace.state_07.origin, &workspace.state_07.origin, 0.5f);
                cam_offset_point_by_side_direction(&workspace.state_07.endpoint, &workspace.state_07.origin, 0.95f);
                if (CollLine(&workspace.state_07.origin, &workspace.state_07.endpoint, 4, FLD((char *)&g_hero, void *, 0x2290), 0)) FLD((char *)&g_hero, s16, 0x524) = 1;
            }
        }
    } else {
        hero_update_airborne_steering_pal();
        if (FLD((char *)&g_hero, u32, 0x2294) == 18) {
            magnitude = vec_length_xy(((void *)&FLD((char *)&g_hero, u8, 0xF0)));
            if (magnitude > 0.07400001f) magnitude = 0.07400001f;
            vec_set_length_xy(((void *)&FLD((char *)&g_hero, u8, 0xF0)), ((void *)&FLD((char *)&g_hero, u8, 0xF0)), magnitude);
        }
    }
    if (FLD((char *)&g_hero, float, 0x318) > FLD((char *)&g_hero, float, 0x490)) {
        FLD((char *)&g_hero, float, 0x490) += 0.120000005f;
        if (FLD((char *)&g_hero, float, 0x490) > FLD((char *)&g_hero, float, 0x318)) FLD((char *)&g_hero, float, 0x490) = FLD((char *)&g_hero, float, 0x318);
    }
    if (FLD((char *)&g_hero, float, 0x490) > FLD((char *)&g_hero, float, 0x88)) FLD((char *)&g_hero, float, 0x490) = FLD((char *)&g_hero, float, 0x88);
    if (FLD((char *)&g_hero, int, 0x1B8) > FLD((char *)&g_hero, s16, 0x4AC) && cam_get_view_space_height(((void *)&FLD((char *)&g_hero, u8, 0xF0))) < 0.001f &&
        (!FLD((char *)&g_hero, u8, 0x49D) || FLD((char *)&g_hero, int, 0x1B8) > FLD((char *)&g_hero, int, 0x434)) &&
        (FLD((char *)&g_hero, u32, 0x2294) != 14 || FLD((char *)&g_hero, int, 0x1B8) > 14)) {
        FLD((char *)&g_hero, u8, 0x49E) = 1;
        if (FLD((char *)&g_hero, float, 0x458) != 0.0f) FLD((char *)&g_hero, float, 0x520) = FLD((char *)&g_hero, float, 0x458);
    }
    if (!FLD((char *)&g_hero, u8, 0x22B4)) hero_apply_mode_pose_offsets_pal();
    if (FLD((char *)&g_hero, u8, 0x22B4) == 1) UpdateHeroMotionResponseParameters_pal();
    if (FLD((char *)&g_hero, u32, 0x2294) == 16 || FLD((char *)&g_hero, u32, 0x2294) == 13)
        moby_update_transform_history_followers(((void *)&FLD((char *)&g_hero, u8, 0x18E0)), FLD((char *)&g_hero, int, 0x1B8) < 11 ? 0 : 2);
    if (FLD((char *)&g_hero, u32, 0x2294) == 129)
        moby_update_transform_history_followers(((void *)&FLD((char *)&g_hero, u8, 0x18E0)), FLD((char *)&g_hero, int, 0x1B8) < 12 ? 0 : 2);
    if (FLD((char *)&g_hero, u32, 0x2294) == 16 && FLD((char *)&g_hero, int, 0x1B8) > 7 && FLD((char *)&g_hero, float, 0xC38) < 28.0f) {

        int count, i;
        hero_build_relative_point(&workspace.state_07.origin, 1, 0.8f, 0.0f, 0.3f);
        count = coll_process_hit(&workspace.state_07.origin, 0, 0.9f, FLD((char *)&g_hero, void *, 0x2290), 0);
        if (count) {
            FastVecScale(&workspace.state_07.endpoint, ((void *)&FLD((char *)&g_hero, u8, 0x110)), 7.0f);
            for (i = 0; i < count; i++) {
                if (moby_is_in_special_class_range(g_hit_l22_moby_list[i]))
                    moby_queue_hit(g_hit_l22_moby_list[i], FLD((char *)&g_hero, void *, 0x2290), 0x10000, ((void *)&FLD((char *)&g_hero, u8, 0x80)), &workspace.state_07.endpoint, 1.0f);
            }
        }
    }
    if (FLD((char *)&g_hero, u32, 0x2294) == 56 && !FLD((char *)&g_hero, u8, 0x49E) && FLD((char *)&g_hero, float, 0xF8) > 0.030000001f)
        EmitHeroTimedEffects_pal();
    ApplyHeroGravityAndJumpMotion_pal();
    ProbeHeroAirborneWallContact_pal();
    goto finish;
}


case HERO_STATE_HURT:
{
    float speed = cam_get_view_space_vector_length(((void *)&FLD((char *)&g_hero, u8, 0xF0)));
    if (!FLD((char *)&g_hero, s16, 0x34E) && FLD((char *)&g_hero, int, 0x1B8) >= 9) speed -= 0.004f;
    else speed -= 0.0016000001f;
    if (speed < 0.0f) speed = 0.0f;
    if (FLD((char *)&g_hero, u8, 0x1497)) hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
    cam_set_view_space_vector_length(((void *)&FLD((char *)&g_hero, u8, 0xF0)), ((void *)&FLD((char *)&g_hero, u8, 0xF0)), speed);
    shared_scale = 0.004f;
    { hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), shared_scale); goto finish; }
}


    case HERO_STATE_SURFACE_HURT:
        qzero(g_drive_velocity_view);
        FLD((char *)&g_hero, float, 0xF8) = -0.46000004f;
        goto finish;

case HERO_STATE_APPROACH_TARGET_POSE:
{

    float distance;
    u8 mode;
    float weight;
    FastVecSub(&workspace.state_62.difference, &FLD((char *)&g_hero, Vec4A, 0x18A0), &FLD((char *)&g_hero, Vec4A, 0x80));
    FLD((char *)&g_hero, float, 0x1A0) = fast_arc_tan(workspace.state_62.difference.x, workspace.state_62.difference.y);
    distance = vec_length_xy(&workspace.state_62.difference);
    if (0.200000003f < distance) {
        hero_bytes = (u8 *)&g_hero;
        FLD(hero_bytes, float, 0x24b8) = 1.0f;
        FLD((char *)&g_hero, float, 0x1A0) = fast_arc_tan(workspace.state_62.difference.x, workspace.state_62.difference.y);
        FLD((char *)&g_hero, float, 0x1B0) = distance; /* store in ordinary branch delay slot */
        if (distance < g_hero_distance_params[0][2]) FLD((char *)&g_hero, float, 0x1B0) = g_hero_distance_params[0][1] * 0.020000001f;
        else FLD((char *)&g_hero, float, 0x1B0) = g_hero_distance_params[1][1] * 0.020000001f;
        if (FLD((char *)&g_hero, u8, 0x22B4) == 1) FLD((char *)&g_hero, float, 0x1B0) = 0.018000001f;
    } else {
        FLD((char *)&g_hero, float, 0x24B8) = 1.0f;
        FLD((char *)&g_hero, float, 0x1A0) = FLD((char *)&g_hero, float, 0x18AC);
        FLD((char *)&g_hero, float, 0x1B0) = 0.0f;
    }
    weight = 1.0f;
    mode = FLD((char *)&g_hero, u8, 0x22B4);
    if (mode == 3) hero_steer_heading(0, 0.0432f, 0.43200004f, 0.11170109f);
    else if (mode == 1) hero_steer_heading(0, 0.0432f, 0.43200004f, 0.15707967f);
    else if (mode == 0) hero_steer_heading(0, 0.0432f, 0.43200004f, 0.15707967f);
    else goto turn_done;
    if (FLD((char *)&g_hero, u8, 0x22B4) == 0) hero_apply_mode_pose_offsets_pal();
turn_done:
    hero_approach_speed(weight * 0.0072000003f, 0.008f);
    hero_compute_push_direction(99999.0f);
    if (FLD((char *)&g_hero, u8, 0x22B4) == 0) hero_slide_along_walls_pal(1);
    if (FLD((char *)&g_hero, s16, 0x34E)) { hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0x110), 0.010000001f); hero_cancel_velocity_into_wall_pal(); }
    else hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), 0.0216f);
    {
        s32 found, k;
        u8 *m;
        qcopy(&workspace.state_07.endpoint, &FLD((char *)&g_hero, Vec4A, 0xE0));
        found = coll_process_hit(&workspace.state_07.endpoint, 0, FLD((char *)&g_hero, float, 0x264) + 0.2f, FLD((char *)&g_hero, void *, 0x2290), 0);
        for (k = 0; k < found; k++) {
            m = (u8 *)g_hit_l22_moby_list[k];
            if (m) {
                switch (*(s16 *)(m + 0xAA)) {
                case 0xCB:
                    moby_queue_hit(m, FLD((char *)&g_hero, void *, 0x2290), 0x10000, ((void *)&FLD((char *)&g_hero, u8, 0xE0)), PH_D2, 100.0f);
                    break;
                case 0x1366:
                    moby_l00_raise_state_to_8();
                    break;
                case 0x1367:
                    moby_raise_state_to_eight_copy();
                    break;
                }
            }
        }
    }
    goto finish;
}



case HERO_STATE_BRAKE_AT_TARGET_POSITION:
{

    FastVecSub(&workspace.state_63.difference, &FLD((char *)&g_hero, Vec4A, 0x18A0), &FLD((char *)&g_hero, Vec4A, 0x80));
    if (FastVecDot(&workspace.state_63.difference, &FLD((char *)&g_hero, Vec4A, 0x160)) < 0.0f)
        vec_clear_128(&FLD((char *)&g_hero, Vec4A, 0x160));
    vec_clear_128(&FLD((char *)&g_hero, Vec4A, 0xF0));
    hero_shrink_vector_by_amount(0.0108f);
    hero_slide_along_walls_pal(0);
    if (FLD((char *)&g_hero, s16, 0x34E)) { hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0x110), 0.010000001f); hero_cancel_velocity_into_wall_pal(); goto finish; }
    hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), 0.0216f); goto finish;
}



case HERO_STATE_FIDGET: case HERO_STATE_AT_TARGET_POSE:
    vec_clear_128(((void *)&FLD((char *)&g_hero, u8, 0xF0)));goto finish;


case HERO_STATE_QUICKSAND_STUCK:
    vec_clear_128(&FLD((char *)&g_hero, Vec4A, 0xF0));
    if ((float)FLD((char *)&g_hero, s32, 0x18C0) * 0.5f < FLD((char *)&g_hero, float, 0x334) - FLD((char *)&g_hero, float, 0x88))
        FLD((char *)&g_hero, float, 0xF8) = -0.0050000004f;
    else FLD((char *)&g_hero, float, 0xF8) = -0.020000001f;
    goto finish;



case HERO_STATE_BURN_DEATH:
    part_emit_hero_radial_particles_pal();
    /* fall through */


case HERO_STATE_DEADLY_GROUND_SINK:
    vec_clear_128(&FLD((char *)&g_hero, Vec4A, 0xF0));
    FLD((char *)&g_hero, float, 0xF8) = -0.020000001f;
    goto finish;



case HERO_STATE_CLANK_BURN_DEATH:
    vec_clear_128(&FLD((char *)&g_hero, Vec4A, 0xF0));
    FLD((char *)&g_hero, float, 0xF8) = -0.007f;
    goto finish;



case HERO_STATE_CLANK_IDLE: case HERO_STATE_CLANK_DYING:
    hero_try_surface_push_response(3.7f,0.0f,0.35f);hero_resolve_stick_direction(1.0f, 0);FLD((char *)&g_hero, float, 0x1B0)=0.0f;
    hero_approach_speed(0.0f,0.00504f);vec_clear_128(((void *)&FLD((char *)&g_hero, u8, 0xF0)));hero_slide_along_walls_pal(0);
    if (FLD((char *)&g_hero, s16, 0x34E)) { hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), ((void *)&FLD((char *)&g_hero, u8, 0x130)), 0.010000001f); hero_cancel_velocity_into_wall_pal(); goto finish; }
    hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), 0.0216f); goto finish;


    case HERO_STATE_CLANK_ATTACK: {
        char *t = (char *)&g_hero_anim_records[FLD((char *)&g_hero, s16, 0xBFC)];
        FLD((char *)&g_hero, float, 0x1B0) = 0.0f;
        if ((FLD(t, s32, 0x04) == 0 || FLD(t, s32, 0x04) == 1) && FLD((char *)&g_hero, float, 0xC38) < 5.5f) FLD((char *)&g_hero, float, 0x1B0) = 0.07000001f;
        if (FLD((char *)&g_hero, s32, 0xC2C) == 0 && (f32)FLD(t, s32, 0x1C) <= FLD((char *)&g_hero, float, 0xC38) && FLD((char *)&g_hero, float, 0xC38) <= (f32)FLD(t, s32, 0x20)) {
            s32 side = 2;
            if (FLD(t, s32, 0x04) == 1) side = 0;
            moby_transform_joint_to_world(FLD((char *)&g_hero, Moby *, 0x2290), side, &workspace.mine.s10);
            moby_transform_joint_to_world(FLD((char *)&g_hero, Moby *, 0x2290), side | 1, &workspace.mine.s20);
            FastVecAdd(&workspace.mine.s00, &workspace.mine.s10, &workspace.mine.s20);
            FastVecScale(&workspace.mine.s00, &workspace.mine.s00, 0.5f);
            coll_sweep_from_object(FLD((char *)&g_hero, Moby *, 0x2290), &workspace.mine.s00, 0x10000, 0.25f, 1.0f, 1.0f, 0, 1, 0);
        }
        ApproachValue(&FLD((char *)&g_hero, float, 0xC20), 1.0f, 0.2f);
        if (FLD((char *)&g_hero, s32, 0xBE8) || FLD((char *)&g_hero, Moby *, 0xBE4)) {
            FLD((char *)&g_hero, float, 0x1A0) = FLD((char *)&g_hero, float, 0xBEC);
            hero_steer_heading(0, 0.072000004f, 0.28800002f, 0.33859393f);
        } else {
            hero_l00_select_aim_target(5.0f, 0.78539824f, 0.78539824f);
        }
        hero_approach_speed(0.014800001f, 0.0112000005f);
        if (FLD((char *)&g_hero, s32, 0xBE8)) {
            if (FLD((char *)&g_hero, u8, 0x22C3) == 2) hero_set_push_direction(&FLD((char *)&g_hero, Vec, 0xBC0));
            else hero_compute_push_direction(FLD((char *)&g_hero, float, 0xBEC));
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (FLD((char *)&g_hero, s16, 0x34E)) {
            FLD((char *)&g_hero, float, 0xF8) = FLD((char *)&g_hero, float, 0x118) - 0.010000001f;
            hero_cancel_velocity_into_wall_pal();
        } else {
            FLD((char *)&g_hero, float, 0xF8) -= 0.0216f;
        }
        hero_try_surface_push_response(0.7f, 0.0f, 0.3f);
        goto finish;
    }

case HERO_STATE_CLANK_GLIDE:
    hero_resolve_stick_direction(0.040000003f, 0);hero_steer_heading(0,0.057600003f,0.28800002f,0.17453296f);
    hero_approach_speed(0.006f,0.0028000001f);hero_compute_push_direction(99999.0f);
    cam_project_vector_onto_view_plane(((void *)&FLD((char *)&g_hero, u8, 0xF0)),((void *)&FLD((char *)&g_hero, u8, 0xF0)));shared_scale=0.028800003f;{ hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), shared_scale); goto finish; }


case HERO_STATE_CLANK_SLIP:
    FLD((char *)&g_hero, float, 0x1A0)=FLD((char *)&g_hero, float, 0x32C);FLD((char *)&g_hero, float, 0x1B0)=0.11000001f;
    ApproachHeroVelocity_pal(0.010000001f);
    hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0x130), 0.0072000003f); goto finish;




case HERO_STATE_CLANK_FALL:
    hero_resolve_stick_direction(0.060000002f, 0);
    if (!FLD((char *)&g_hero, s16, 0x1E0)) hero_update_airborne_steering_pal();
    hero_apply_mode_transform(((void *)&FLD((char *)&g_hero, u8, 0xF0)),((void *)&FLD((char *)&g_hero, u8, 0xF0)),0.0048f);
    if (FLD((char *)&g_hero, float, 0xF8)< -0.20000002f) FLD((char *)&g_hero, float, 0xF8)=-0.20000002f;
    goto finish;


case 0x44:
    if (FLD((char *)&g_hero, float, 0xF8)>0.0f) hero_start_pose_offset(0.0f,0.25132746f,0.0f);
    shared_scale=0.008f;{ hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), shared_scale); goto finish; }


case HERO_STATE_CLANK_RUN: case 0x4C:
{
    float acceleration,maximum,turn;
    hero_resolve_stick_direction(0.060000002f, 0);
    maximum=0.19896756f;acceleration=0.04752f;
    if (FLD((char *)&g_hero, u8, 0x40F)) {maximum=0.23387417f;acceleration=0.053280003f;}
    hero_steer_heading(0,acceleration,0.21600002f,maximum);hero_approach_speed(0.0072000003f,0.008f);
    if (FLD((char *)&g_hero, float, 0x174)<0.014f) {
        FLD((char *)&g_hero, u8, 0x40C)=1;
        if (math_fabs(FLD((char *)&g_hero, float, 0x1A8))>1.7453294f && FLD((char *)&g_hero, float, 0x24B8)>0.8f) FLD((char *)&g_hero, u8, 0x40F)=1;
    }
    {
        float first_angle=ReadPadFloatHistory(0),second_angle=ReadPadFloatHistory(2);
        if (FastDiffRots(first_angle,second_angle)>2.617994f &&
            math_fabs(FLD((char *)&g_hero, float, 0x1A8))>1.2217306f && FLD((char *)&g_hero, float, 0x24B8)>0.8f) {
            FLD((char *)&g_hero, u8, 0x40F)=1;FLD((char *)&g_hero, u8, 0x40C)=1;
        }
    }
    if (math_fabs(FLD((char *)&g_hero, float, 0x1A8))<0.087266475f) FLD((char *)&g_hero, u8, 0x40C)=0;
    if (FLD((char *)&g_hero, u8, 0x40F)) {
        if (math_fabs(FLD((char *)&g_hero, float, 0x1A8))<0.06981318f) FLD((char *)&g_hero, u8, 0x40F)=0;
        if (FLD((char *)&g_hero, u8, 0x40F)) {
            turn=0.060000002f-math_fabs(FLD((char *)&g_hero, float, 0x1A8))*0.025464792f;
            if (turn<0.0f) turn=0.0f;
            if (turn<FLD((char *)&g_hero, float, 0x1B0)) FLD((char *)&g_hero, float, 0x1B0)=turn;
        }
    }
    if (FLD((char *)&g_hero, u8, 0x40C)) hero_compute_push_direction(FLD((char *)&g_hero, float, 0x1A0));
    else hero_compute_push_direction(99999.0f);
    shared_mode=1;
    { hero_slide_along_walls_pal(shared_mode); if (FLD((char *)&g_hero, s16, 0x34E)) { hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0x130), 0.010000001f); hero_cancel_velocity_into_wall_pal(); } else hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), 0.0216f); goto finish; }
}


case HERO_STATE_CLANK_HURT:
{
    float speed=vec_length_xy(((void *)&FLD((char *)&g_hero, u8, 0xF0)));
    if (FLD((char *)&g_hero, s16, 0x34E)) speed*=0.98800004f; else speed*=0.90400004f;
    func_L00_002EE4D8(((void *)&FLD((char *)&g_hero, u8, 0xF0)),((void *)&FLD((char *)&g_hero, u8, 0xF0)),speed);
    FLD((char *)&g_hero, float, 0xF8)=0.0f;

    if (FLD((char *)&g_hero, s16, 0x34E)) { hero_apply_mode_transform(((void *)&FLD((char *)&g_hero, u8, 0xF0)),((void *)&FLD((char *)&g_hero, u8, 0x120)),0.0088f); goto finish; }
    shared_scale=0.004f;{ hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), shared_scale); goto finish; }
}


case HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90: case HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_MINUS_90:
{

    FLD((char *)&g_hero, float, 0xC20)=1.3f;
    FastVecSub(((void *)&FLD((char *)&g_hero, u8, 0x190)),((void *)&FLD((char *)&g_hero, u8, 0x560)),((void *)&FLD((char *)&g_hero, u8, 0x550)));
    FLD((char *)&g_hero, float, 0x1A0)=fast_arc_tan(FLD((char *)&g_hero, float, 0x190),FLD((char *)&g_hero, float, 0x194));
    hero_steer_heading(0,0.028800001f,0.28800002f,0.094247796f);
    FastVecSub(&workspace.state_49.line,((void *)&FLD((char *)&g_hero, u8, 0x560)),((void *)&FLD((char *)&g_hero, u8, 0x550)));vec_clear_128(((void *)&FLD((char *)&g_hero, u8, 0xF0)));
    if (FLD((char *)&g_hero, u32, 0x2294)==0x49) FastVecCross(&workspace.state_49.side,((void *)&FLD((char *)&g_hero, u8, 0x2C0)),&workspace.state_49.line);
    else FastVecCross(&workspace.state_49.side,&workspace.state_49.line,((void *)&FLD((char *)&g_hero, u8, 0x2C0)));
    vec_scale_to_length(&workspace.state_49.side,&workspace.state_49.side,0.2f);FastVecAdd(&workspace.state_49.candidate,((void *)&FLD((char *)&g_hero, u8, 0x80)),&workspace.state_49.side);
    if (hero_find_ledge_grab_pal(((void *)&FLD((char *)&g_hero, u8, 0x80)),((void *)&FLD((char *)&g_hero, u8, 0x90)),0) && hero_find_ledge_grab_pal(&workspace.state_49.candidate,((void *)&FLD((char *)&g_hero, u8, 0x90)),&workspace.state_49.hit_position)) {
        FastVecSub(((void *)&FLD((char *)&g_hero, u8, 0xF0)),&workspace.state_49.hit_position,((void *)&FLD((char *)&g_hero, u8, 0x80)));
        shared_index=FloatToInt(FLD((char *)&g_hero, float, 0xC38));shared_table=g_hero_shared_table;
        { vec_scale_to_length(((void *)&FLD((char *)&g_hero, u8, 0xF0)), ((void *)&FLD((char *)&g_hero, u8, 0xF0)), shared_table[shared_index] * 0.5f); goto finish; }
    }
    goto finish;
}


case HERO_STATE_GIANT_CLANK_IDLE:
case HERO_STATE_GIANT_CLANK_DYING:
    hero_try_surface_push_response(3.70000005f, 0.0f, 0.349999994f);
    hero_resolve_stick_direction(1.0f, 0);
    FLD((char *)&g_hero, float, 0x1B0) = 0.0f;
    hero_approach_speed(0.0f, 0.007080001f);
    vec_clear_128(&FLD((char *)&g_hero, Vec4A, 0xF0));
    hero_shrink_vector_by_amount(0.007080001f);
    hero_slide_along_walls_pal(0);
    if (FLD((char *)&g_hero, s16, 0x34E)) { hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0x130), 0.010000001f); hero_cancel_velocity_into_wall_pal(); goto finish; }
    hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), 0.0216f); goto finish;



case HERO_STATE_GIANT_CLANK_PUNCH:
{


    s32 mode;
    int range = 50;
    hero_resolve_stick_direction(1.0f, 0);
    hero_steer_heading(0, 0.028800001f, 0.28800002f, 0.03839725f);
    FLD((char *)&g_hero, float, 0x1B0) = 0.0f;
    vec_clear_128(&FLD((char *)&g_hero, Vec4A, 0xF0));
    hero_shrink_vector_by_amount(0.007080001f);
    if (FLD((char *)&g_hero, s32, 0xC2C) == 0) {
        {
            float offset = 1.5f;
            if (FLD((char *)&g_hero, short, 0xBFC) == 2) offset = 5.5f;
            hero_build_relative_point(&workspace.state_5d.local_offset, 0, offset, 0.0f, 0.0f);
        }
        make_hit_descriptor(&workspace.state_5d.probe, FLD((char *)&g_hero, u8 *, 0x2290), 0xb0000, range, &workspace.state_5d.local_offset);
        workspace.state_5d.probe.vector.w = 5627.9248f; /* exact bits 0x45afdf66 */
        workspace.state_5d.probe.type = 7;
        workspace.state_5d.probe.kind = 1;
        workspace.state_5d.probe.id = *(u16 *)(FLD((char *)&g_hero, u8 *, 0x2290) + 0xaa);
        switch (FLD((char *)&g_hero, short, 0xBFC)) {
        case 0:
            if (7.0f < FLD((char *)&g_hero, float, 0xC38) && FLD((char *)&g_hero, float, 0xC38) < 14.0f) {
                moby_transform_joint_to_world(FLD((char *)&g_hero, u8 *, 0x2290), 3, &workspace.state_5d.effect_position);
                coll_process_hit(&workspace.state_5d.effect_position, 0x10, 2.70000005f, FLD((char *)&g_hero, u8 *, 0x2290), &workspace.state_5d.probe);
            }
            break;
        case 1:
            if (7.0f < FLD((char *)&g_hero, float, 0xC38) && FLD((char *)&g_hero, float, 0xC38) < 14.0f) {
                moby_transform_joint_to_world(FLD((char *)&g_hero, u8 *, 0x2290), 4, &workspace.state_5d.effect_position);
                coll_process_hit(&workspace.state_5d.effect_position, 0x10, 2.70000005f, FLD((char *)&g_hero, u8 *, 0x2290), &workspace.state_5d.probe);
            }
            break;
        case 2:
            if (14.0f < FLD((char *)&g_hero, float, 0xC38) && FLD((char *)&g_hero, float, 0xC38) < 21.0f) {
                moby_transform_joint_to_world(FLD((char *)&g_hero, u8 *, 0x2290), 3, &workspace.state_5d.effect_position);
                moby_transform_joint_to_world(FLD((char *)&g_hero, u8 *, 0x2290), 4, &workspace.state_5d.midpoint);
                FastVecAdd(&workspace.state_5d.midpoint, &workspace.state_5d.effect_position, &workspace.state_5d.midpoint);
                FastVecScale(&workspace.state_5d.midpoint, &workspace.state_5d.midpoint, 0.5f);
                coll_process_hit(&workspace.state_5d.midpoint, 0x10, 2.70000005f, FLD((char *)&g_hero, u8 *, 0x2290), &workspace.state_5d.probe);
            }
            break;
        }
    }
    switch (FLD((char *)&g_hero, short, 0xBFC)) {
    case 0: case 1:
        if (FLD((char *)&g_hero, s32, 0xC2C) == 0 && 7.0f <= FLD((char *)&g_hero, float, 0xC38) && FLD((char *)&g_hero, float, 0xC38) < 15.6999998f)
            FLD((char *)&g_hero, float, 0x1B0) = 0.48000002f;
        hero_approach_speed(0.072000004f, 0.056f);
        hero_compute_push_direction(99999.0f);
        break;
    case 2:
        if (FLD((char *)&g_hero, s32, 0xC2C) == 0 && 11.0f <= FLD((char *)&g_hero, float, 0xC38) && FLD((char *)&g_hero, float, 0xC38) < 20.0f)
            FLD((char *)&g_hero, float, 0x1B0) = 0.6f;
        hero_approach_speed(0.060000002f, 0.048f);
        hero_compute_push_direction(99999.0f);
        break;
    }
    hero_slide_along_walls_pal(1);
    if (FLD((char *)&g_hero, s16, 0x34E)) { hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0x130), 0.010000001f); goto finish; }
    hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), 0.0216f); goto finish;
}



case HERO_STATE_GIANT_CLANK_TRIANGLE_ATTACK:
{

    FLD((char *)&g_hero, float, 0x1B0) = 0.0f;
    hero_approach_speed(0.0f, 0.007080001f);
    vec_clear_128(&FLD((char *)&g_hero, Vec4A, 0xF0));
    hero_shrink_vector_by_amount(0.007080001f);
    if (FLD((char *)&g_hero, s32, 0xC2C) == 0) {
        /* Ordered FP comparisons matter: retain the retail NaN fallthrough. */
        if (22.0f < FLD((char *)&g_hero, float, 0xC38) && FLD((char *)&g_hero, float, 0xC38) < 55.0f) {
            FLD((char *)&g_hero, float, 0xC20) = 1.0f;
        } else if (FLD((char *)&g_hero, s32, 0xC2C) == 0 && FLD((char *)&g_hero, float, 0xC38) <= 22.0f) {
            moby_transform_joint_to_world(FLD((char *)&g_hero, u8 *, 0x2290), 4, &workspace.state_5e.effect_position);
            keyed_object_place(entry_object, &workspace.state_5e.effect_position, 1);
            FLD((char *)&g_hero, float, 0xC20) = 1.0f;
        }
    }
    { if (FLD((char *)&g_hero, s16, 0x34E)) { hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0x130), 0.010000001f); hero_cancel_velocity_into_wall_pal(); goto finish; } hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), 0.0216f); goto finish; }
}



case HERO_STATE_GIANT_CLANK_FALL:
{

    hero_resolve_stick_direction(0.26000002f, 0);
    hero_build_relative_point(&workspace.state_58.effect_position, 1, 0.0f, 0.0f, -1.0f);
    coll_sweep_from_object(FLD((char *)&g_hero, u8 *, 0x2290), &workspace.state_58.effect_position, 0x30000,
                 3.5f, 2.0f, 1.0f, 0, 1, 0);
    if (FLD((char *)&g_hero, short, 0x1E0) == 0) hero_update_airborne_steering_pal();
    hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), 0.014800001f);
    if (cam_get_view_space_height(&FLD((char *)&g_hero, Vec4A, 0xF0)) < -1.1400001f) {
        shared_speed = -1.1400001f;
        { cam_set_view_space_height(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), shared_speed); goto finish; }
    }
    goto finish;
}



case HERO_STATE_GIANT_CLANK_RUN:
{

    float first_angle, second_angle, turn;
    s32 i;
    FastDiffRots(FLD((char *)&g_hero, float, 0x98), FLD((char *)&g_hero, float, 0x1A0));
    for (i = 0; i < 3; ++i) {
        float angle = FastAddRotations(-0.785398245f, (float)i * 0.785398245f);
        hero_build_relative_offset(&workspace.state_57.effect_position, 1, 1.79999995f, angle, 1.39999998f);
        coll_sweep_from_object(FLD((char *)&g_hero, u8 *, 0x2290), &workspace.state_57.effect_position, 0x04000000,
                     2.70000005f, 2.0f, 1.0f, 0, 1, 0);
    }
    shared_limit = 0.094247796f;
    hero_resolve_stick_direction(0.26000002f, 0);
    if (FLD((char *)&g_hero, s32, 0x1B8) < 3) {
        FLD((char *)&g_hero, u8, 0x40C) = 1;
        if (1.74532938f < math_fabs(FLD((char *)&g_hero, float, 0x1A8)) &&
            0.800000012f < FLD((char *)&g_hero, float, 0x24B8)) FLD((char *)&g_hero, u8, 0x40F) = 1;
    }
    first_angle = ReadPadFloatHistory(0);
    second_angle = ReadPadFloatHistory(2);
    if (2.61799407f < FastDiffRots(first_angle, second_angle) &&
        1.22173059f < math_fabs(FLD((char *)&g_hero, float, 0x1A8)) &&
        0.800000012f < FLD((char *)&g_hero, float, 0x24B8)) {
        FLD((char *)&g_hero, u8, 0x40F) = 1;
        FLD((char *)&g_hero, u8, 0x40C) = 1;
    }
    if (math_fabs(FLD((char *)&g_hero, float, 0x1A8)) < 0.087266475f) FLD((char *)&g_hero, u8, 0x40C) = 0;
    if (FLD((char *)&g_hero, u8, 0x40F) != 0) {
        if (math_fabs(FLD((char *)&g_hero, float, 0x1A8)) < 0.069813177f) FLD((char *)&g_hero, u8, 0x40F) = 0;
        if (FLD((char *)&g_hero, u8, 0x40F) != 0) shared_limit = 0.12915438f;
    }
    if (FLD((char *)&g_hero, short, 0x1454) != 0) {
        hero_update_turn_from_anim_pal();
    } else {
        FLD((char *)&g_hero, float, 0x1458) = FLD((char *)&g_hero, float, 0x98);
        qcopy(&FLD((char *)&g_hero, Vec4A, 0x1440), &FLD((char *)&g_hero, Vec4A, 0x0));
        hero_steer_heading(0, 0.0396f, 0.43200004f, shared_limit);
    }
    hero_approach_speed(0.014800001f, 0.008f);
    if (FLD((char *)&g_hero, short, 0x1454) == 0) {
        turn = FLD((char *)&g_hero, float, 0x1A4) * 17.0f;
        if (1.89999998f < turn) turn = 1.89999998f;
        else if (turn < -1.89999998f) turn = -1.89999998f;
        FLD(g_hero_tuning_block, float, 0x1494) = 0.034560002f;
        FLD(g_hero_tuning_block, float, 0x1334) = 0.03888f;
        FLD(g_hero_tuning_block, float, 0x13E4) = 0.028800001f;
        FLD(g_hero_tuning_block, float, 0x1498) = 0.43200004f;
        FLD(g_hero_tuning_block, float, 0x1338) = 0.43200004f;
        FLD(g_hero_tuning_block, float, 0x13E8) = 0.43200004f;
        FLD(g_hero_tuning_block, float, 0x12F0) = -turn * 0.200000003f;
        FLD(g_hero_tuning_block, float, 0x12F8) = turn * 0.370000005f;
        FLD(g_hero_tuning_block, float, 0x13A8) = turn * 0.569999993f;
    }
    if (FLD((char *)&g_hero, u8, 0x40C) || FLD((char *)&g_hero, short, 0x1454)) {
        if (FLD((char *)&g_hero, short, 0x1454)) hero_set_push_direction(&FLD((char *)&g_hero, Vec4A, 0x1440));
        else hero_set_push_direction(&FLD((char *)&g_hero, Vec4A, 0x190));
    } else hero_compute_push_direction(99999.0f);
    hero_slide_along_walls_pal(1);
    if (FLD((char *)&g_hero, s16, 0x34E)) {
        hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0x130), 0.010000001f); hero_cancel_velocity_into_wall_pal();
    } else hero_apply_mode_transform(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), 0.0216f);
    goto finish;
}



case HERO_STATE_GIANT_CLANK_HURT:
case 0x5a:
{

    float length, elevation;
    vec_scale_to_length(&workspace.state_59.effect_position, &FLD((char *)&g_hero, Vec4A, 0xF0), 3.5f);
    vec_add_transformed_point(FLD((char *)&g_hero, u8 *, 0x2290), &workspace.state_59.effect_position, 0.0f, 0.0f, 2.0f);
    FastVecAdd(&workspace.state_59.effect_position, &workspace.state_59.effect_position, &FLD((char *)&g_hero, Vec4A, 0x80));
    coll_sweep_from_object(FLD((char *)&g_hero, u8 *, 0x2290), &workspace.state_59.effect_position, 0xb0000,
                 5.0f, 100.0f, 1.0f, 0, 1, 0);
    length = cam_get_view_space_vector_length(&FLD((char *)&g_hero, Vec4A, 0xF0));
    if (0.10000001f < length) {
        FastVecScale(&FLD((char *)&g_hero, Vec4A, 0x190), &FLD((char *)&g_hero, Vec4A, 0xF0), -1.0f);
        hero_steer_heading(0, 0.072000004f, 0.28800002f, 15.400002f);
    }
    if (FLD((char *)&g_hero, short, 0x34E)) ApproachValue(&length, 0.0f, 0.028f);
    else length = length * 0.88f;
    elevation = cam_get_view_space_height(&FLD((char *)&g_hero, Vec4A, 0xF0));
    cam_set_view_space_vector_length(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), length);
    shared_speed = elevation - 0.022000002f;
    if (0.22000001f < shared_speed) shared_speed = 0.22000001f;
    { cam_set_view_space_height(&FLD((char *)&g_hero, Vec4A, 0xF0), &FLD((char *)&g_hero, Vec4A, 0xF0), shared_speed); goto finish; }
}



case HERO_STATE_CRANK:
    if ((FLD((char *)&g_hero, u8 *, 0x2290))[0x43]==0x44) hero_steer_heading(0,0.19728f,0.36f,0.24434614f);
    else hero_steer_heading(0,1.44f,0.14400001f,0.48869228f);
    goto finish;


case 0x60:
case HERO_STATE_CUTSCENE:
    vec_clear_128(&FLD((char *)&g_hero, Vec4A, 0xF0));
    goto finish;

    default: goto finish;
    }


finish:
    if (entry_substate != FLD((char *)&g_hero, int, 0x2298)) FLD((char *)&g_hero, int, 0x1C0) = 0;
    if (entry_animation != entry_object[0x43]) FLD((char *)&g_hero, int, 0x1C4) = 0;
}
