#include "common.h"
#include "enums/level.h"
#include "moby_classes.h"
#include "enums/hero_state.h"
#include "units.h"
#include "structs/hit_info.h"
#include "enums/hero_anim.h"
#include "structs/usage_stat.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/ui.h"
#include "game/audio.h"
#include "structs/hero_attack.h"
#include "structs/vector.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "enums/item_id.h"

extern void gauge_popup_show_kr(int mode, int first, int second, float amount);

typedef struct { UsageStat records[32]; } StatTable;

extern int moby_is_in_special_class_range(struct Moby *moby);
extern void moby_trail_start(void *target, struct MobyTrail *object);
extern void moby_trail_update(int, int);

extern unsigned char g_drive_velocity_view[];
#define FLD(base, type, offset) (((struct { u8 pad[offset]; type v; } *)(base))->v)
extern HeroEase g_hero_joint_eases_l22[];
extern unsigned char g_camera_l22[];
extern UsageStat g_progress_statistics[];
extern unsigned int g_frame_counter __attribute__((sda));
extern unsigned int g_current_map_index __attribute__((sda));
extern u16 g_hero_state_machine_word;
static __inline__ void stat_bump(StatTable *table, int index)
{
    u32 clock;
    if (table->records[index].count < 0xFFFF) table->records[index].count++;
    clock = g_frame_counter;
    if (table->records[index].last_time < clock) table->records[index].last_time = clock;
    table->records[index].level_mask = (table->records[index].level_mask | (1 << g_current_map_index)) | 0x80000000;
}
extern u8 g_has_sheepinator[0x40] __attribute__((sda));
extern unsigned char g_has_box_breaker __attribute__((sda));
extern HeroAttack g_hero_anim_records[];
extern float g_hero_speed_scale_table_l22[];
extern int g_hero_flag_a __attribute__((sda));
extern void *g_water_surface __attribute__((sda));
extern void *g_water_ripple_state_l22 __attribute__((sda));
extern void *g_hit_moby_list_l22[];
extern void EmitHeroRandomizedMotionEffects(int, int, int);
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
extern void hero_select_aim_target_l00(float, float, float);
extern void hero_apply_mode_pose_offsets(void);
extern void UpdateHeroMotionResponseParameters(void);
extern void UpdateHeroLeanAndSwayParameters(void);
extern void hero_shrink_vector_by_amount(float);
extern void hero_steer_reference_point(void);
extern float hero_get_direction_angle_delta(void *, int);
extern int hero_play_sound(int index, int flags);
extern void hero_try_surface_push_response(float, float, float);
extern void hero_setup_attached_object_transform(void);
extern int hero_try_start_grab(void);
extern void set_hero_animation(int, int, float);
extern void hero_apply_mode_transform(void *, void *, float);
extern void hero_build_relative_point(void *, int, float, float, float);
extern void hero_apply_mode_transform_reversed(void *, void *, float);
extern void UpdateHeroAimTarget(float, float, float);
extern void hero_slide_along_walls(int);
extern int coll_process_hit(void *, int, float, void *, void *);
extern void vec_set_length_xy(void *, void *, float);
extern float fast_subtract_rotations(float, float);
extern float FastDiffRots(float, float);
extern void make_hit_descriptor(void *, void *, int, float, void *);
extern void moby_queue_hit(void *, void *, int, void *, void *, float);
extern float ApproachValue(void *, float, float);
extern float math_spring_float_to_goal(void *, void *, float, float, float, float);
extern float math_shortest_angle_delta(float, int, float);
extern float math_approach_with_velocity(float *position, float target, float *velocity, float acceleration,
                           float damping, float limit, int direction);
extern void vec_clamp_length(void *, float);
extern int fast_dec_word_timer(void *);
extern void refresh_moby_spatial_bounds(void *);
extern float vec_spring_to_target(void *, void *, void *, float, float, float);
extern void pad_clamp_stick_to_unit_range(void *, void *, float);
extern void hero_get_overhead_hand_pos(void *);
extern void hero_rotate_matrix(float, float, float);
extern void hero_cancel_velocity_into_wall(void);
extern void ApproachHeroVelocity(float);
extern void hero_update_height_offset(void);
extern void hero_build_relative_offset(void *, int, float, float, float);
extern s32 clamp_vec_length_xy(void *, void *, float);
extern int math_lerp_int(int, int, float);
extern u32 g_frame_counter_l22 __attribute__((sda));
extern float g_hero_speed_blend_table[], g_hero_shared_table[];
extern WeaponRow g_weapon_table_l22[];
extern int FastDecTimer(void *);
extern void euler_to_matrix(void *,void *);
extern void matrix_from_basis_rows(void *,void *);
extern int math_solve_quadratic(float *,float *,float,float,float);
extern float math_blend_table_entries_by_clock(float *,int);
extern void moby_trail_add_copy(void *,int,int,float);
extern void vec_add_offset(void *,void *,float,float,float);
extern float g_hero_distance_params[][4] __attribute__((sda));
extern s32 coll_sweep_from_object(u8 *object, const Vec4A *position, s32 mask,
                        float radius, float strength, float direction_scale, s32 type, s32 kind, s32 last);
extern void keyed_object_place(u8 *object, const Vec4A *position, s32 alternate);
extern void vec_add_transformed_point(u8 *object, Vec4A *out, float x, float y, float z);
extern s32 color_pulse(float *angle, s32 first_color, s32 second_color, float step);
extern s32 Spline_AdvanceByDistance(void *path, Vec4A *out, s32 *index, float *fraction, float step, s32 wrap);
extern void hero_apply_reference_tilt_rotation(const Vec4A *input, Vec4A output_matrix[4], s32 mode,
                            float first, float second, float third);
extern s32 PH_D1;
extern float PH_G1(void *);
extern void PH_G2(void *, float, float);
extern float PH_G3(float);
extern float PH_G4(float);
extern char PH_D2[] MACRO_ADDR;
extern void PH_F5();
extern void PH_F6();

/* Runs the hero state machine for one frame: one big switch on the hero state decides movement and animation. */
void hero_update_state_machine_l22_kr(void)
{
    Moby *entry_object = g_hero.moby;
    int entry_substate = g_hero.state.step;
    u8 entry_animation = entry_object->next_seq;
    float shared_scale, shared_speed;
    float shared_rate;
    float shared_limit;
    int shared_mode, shared_index;
    float *shared_table;
    Hero *hp32;
    Moby *shared_object;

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
            Vec4A targetPosition;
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
            HitInfo probe;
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
        struct { Vec4 s00, s10, s20, s30, s40, s50, s60; } mine;
        struct { Vec4 a, b, m1[4], e, m2[4], vB0, vC0, vD0; } mine2b;
    } workspace;

    /* 0x1B8 is probably the number of frames spent in the current state. */
    switch (g_hero.state.current) {
/* Hand reconstruction of the first state groups; offsets are in g_hero. */
case HERO_STATE_IDLE: case HERO_STATE_LOOK: case HERO_STATE_STOP: case HERO_STATE_CROUCH: case HERO_STATE_VISIBOMB: case HERO_STATE_LOOK_WITH_WEAPON: case HERO_STATE_STAND_STILL_30:
case HERO_STATE_DYING: case HERO_STATE_MAGNET_ATTACK: case HERO_STATE_STAND_STILL: case HERO_STATE_ELECTRIC_DEATH:
{
    float step;
    if (g_hero.wading) part_spawn_jittered_after_delay(15, 30);
    if (g_hero.on_ice_ground) hero_build_move_impulse(0.7f, 0.0f);
    else hero_build_move_impulse(0.5f, PER_SEC(2));
    hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
    hero_resolve_stick_direction(1.0f, 0);
    if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) && g_hero.hide_hero) {

        *(VecQuad *)&workspace.state_00.forward = 0; workspace.state_00.forward.x = 1.0f;
        matrix_mul_vec3(g_hero.motion.move_dir, &workspace.state_00.forward, &FLD(g_camera_l22, u8, 0x370));
        g_hero.motion.move_yaw = FLD(g_camera_l22, float, 0x158);
        hero_steer_heading(0, 1.0f, 0.0f, PER_SEC(DEG(10000)));
        if (g_hero.item_hands && g_hero.state_timer == 120) {
            stat_bump((StatTable *)g_progress_statistics, 18);
        }
    }
    if (g_hero.state.current == HERO_STATE_STOP && hero_try_start_grab()) break;
    if (g_hero.state.current == HERO_STATE_CROUCH &&
        (g_hero.stick_magnitude > 0.2f || g_hero.moby->next_seq == HERO_ANIM_TURN || g_hero.moby->next_seq == HERO_ANIM_TURN + 1)) {
        if (g_hero.state.current == HERO_STATE_CROUCH) hero_steer_heading(0, 0.002f, 0.07f, DEG_PER_SEC(400));
        if (math_fabs(g_hero.motion.yaw_rate) > PER_SEC(DEG(20))) {
            int anim = g_hero.motion.yaw_rate < 0.0f;
            anim += 14;
            if (g_hero.moby->next_seq != anim)
                set_hero_animation(anim, 0, 5.0f);
            g_hero.anim_speed = math_fabs(g_hero.motion.yaw_rate) * 18.093401f;
            if (g_hero.anim_speed < 0.55f) g_hero.anim_speed = 0.55f;
            if (g_hero.anim_speed > 2.5f) g_hero.anim_speed = 2.5f;
        } else if (g_hero.motion.yaw_rate == 0.0f && g_hero.moby->next_seq != HERO_ANIM_CROUCH) {
            set_hero_animation(HERO_ANIM_CROUCH, 0, 7.0f);
        }
    }
    g_hero.target_speed = 0.0f;
    if (g_hero.state.current == HERO_STATE_STOP) {
        float rate = g_hero.motion.move_slope + 1.0f;
        if (rate > 1.0f) rate = 1.0f;
        step = rate * PER_SEC_SQ(27);
        g_hero.stop_decel = step;
        if (g_hero.moby->seq == g_hero.moby->next_seq) {
            shared_rate = g_hero.motion.flat_speed / step;
            if (shared_rate > 5.0f && (float)g_hero.moby->next_frame < 5.5f) {
                AdjustHeroAnimationSpeedForTargetFrame(13.0f, shared_rate, 0.5f, -1.0f);
                if (g_hero.anim_speed > 1.1f) g_hero.anim_speed = 1.1f;
            } else if ((float)g_hero.moby->next_frame > 6.5f) g_hero.anim_speed = 1.0f;
        }
    } else if (g_hero.state.current == HERO_STATE_CROUCH) {
        step = g_hero.on_ice_ground ? 0.00047222225f : PER_SEC_SQ(27);
    } else step = PER_SEC_SQ(17.7f);
    hero_approach_speed(0.0f, step);
    vec_clear_128(g_hero.motion.velocity);
    hero_shrink_vector_by_amount(step);
    if (g_hero.on_magnet_ground && g_has_sheepinator[3]) {
        if (g_hero.ground_distance > 0.2f) { hero_apply_mode_transform(g_hero.motion.velocity,g_hero.motion.resolved_velocity,PER_SEC_SQ(22)); break; }
        hero_apply_mode_transform(g_hero.motion.velocity, g_hero.motion.velocity, PER_SEC(0.9f));
        if ((int)g_hero.ground_moby) {
            qcopy(g_hero.motion.pos, g_hero.ground_point);
            g_hero.air_frames = 0;
            g_hero.ground_distance = 0.0f;
        }
        break;
    }
    hero_slide_along_walls(0);
    if (g_hero.air_frames) { hero_apply_mode_transform(g_hero.motion.velocity, g_hero.motion.resolved_velocity_z, PER_SEC_SQ(25)); hero_cancel_velocity_into_wall(); }
    else hero_apply_mode_transform(g_hero.motion.velocity, g_hero.motion.velocity, PER_SEC(0.9f));
    break;
}

    case HERO_STATE_FREEZE_IN_WATER:
    if (g_hero.freeze_moby == 0) {
        Moby *m = CreateMoby(MOBY_CLASS_ICE_CUBE);
        g_hero.freeze_moby = m;
        if (g_hero.freeze_moby != 0) {
            qcopy(m->position, g_hero.motion.pos);
            qcopy(m->rot, g_hero.motion.rot);
            m->draw_dist = 0x40;
            g_hero.freeze_moby->in_view = 1;
            g_hero.freeze_moby->update_dist = 0;
            g_hero.freeze_moby->alpha = 0;
            g_hero.freeze_moby->flags |= 0x800;
            refresh_moby_spatial_bounds(g_hero.freeze_moby);
            PlayMobySound(0, 0, g_hero.freeze_moby);
        }
    }
    if (g_hero.freeze_moby) {
        Moby *source, *effect;
        g_hero.freeze_moby->alpha += FloatToInt(5.0f);
        if (g_hero.freeze_moby->alpha > 0x80) g_hero.freeze_moby->alpha = 0x80;
        effect = g_hero.freeze_moby;
        source = g_hero.moby;
        qcopy(effect->position, source->position);
        qcopy(effect->rot, source->rot);
        refresh_moby_spatial_bounds(effect);
    }
    g_hero.motion.velocity[2] = 0.0f;
    clamp_vec_length_xy(g_hero.motion.velocity, g_hero.motion.velocity, vec_length_xy(g_hero.motion.velocity) * 0.92f);
    hero_update_height_offset();
    break;

case HERO_STATE_SWIM: case HERO_STATE_SWIM_IDLE: case HERO_STATE_HYDRO_PACK_DASH:
{
    float old_pitch,steer,minimum_steer,pitch_change,controller_scale,rate,maximum_input,steering_limit;
    if (g_hero.state.current==HERO_STATE_HYDRO_PACK_DASH) {
        if (g_hero.state_timer>70) g_hero_state_machine_word=65535;
        snd_update_slot_object(5,g_hero.moby,15);actuator_play_pattern(22);
    } else {
        int slot=g_hero.sound_slots[5];
        if (slot!=-1 && (void *)g_sound_state.voices[slot].moby==g_hero.moby &&
            g_sound_state.voices[slot].state) snd_stop_voice(slot);
        g_hero.sound_slots[5]=-1;
    }
    if (g_hero.splash_effect_timer) {
        int count;
        FastDecTimer(((void *)&g_hero.splash_effect_timer));count=(s16)(u16)g_hero.splash_effect_timer>>2;
        if (count>8) count=8;
        EmitHeroRandomizedMotionEffects(count,0,0);
    }
    if (g_hero.state.current==HERO_STATE_SWIM && !g_hero.anim_changing && g_hero.anim_frame>0.0f && g_hero.anim_frame<10.0f)
        EmitHeroRandomizedMotionEffects(4,1,0);
    if (g_hero.state.current==HERO_STATE_SWIM_IDLE && g_hero.state.prev==HERO_STATE_HYDRO_PACK_DASH && g_hero.state_timer<15)
        EmitHeroRandomizedMotionEffects((20-g_hero.state_timer)/3+1,1,0);
    if (g_hero.state.step==1) {
        if (g_hero.state_timer==1) {
            part_emit_hero_splash(3,16,0);
            if (g_water_surface)
                RippleDisturb(g_water_surface,g_water_ripple_state_l22,0,g_hero.motion.pos[0],g_hero.motion.pos[1],0.4f,-0.3f);
            g_hero.splash_effect_timer=70;
        }
        ++g_hero.swim_enter_frames;
        if (g_hero.swim_enter_frames>40) g_hero.state.step=0;
    }
    {
        float horizontal=g_pad_state.analog[10], vertical=g_pad_state.analog[11];
        maximum_input=horizontal<vertical?vertical:horizontal;
    }
    steering_limit=PER_SEC(DEG(40));steering_limit+=maximum_input*DEG_PER_SEC(30); /* retail max.s, not float-to-int/OR */
    steer=0.0f;
    minimum_steer=0.2f;
    if ((*(u64 *)&g_pad_state.held&(PAD_CROSS | PAD_SQUARE))==0x80 || g_hero.state.step==1) {
        steer=g_pad_state.analog[11]*1.5f;
        if (steer>1.0f) steer=1.0f;
        if (steer<minimum_steer) steer=minimum_steer;
        if (g_pad_state.model!=0x79) {
            ++(s16)g_hero.swim_square_hold_frames;g_hero.swim_cross_hold_frames=0;
            steer=(float)(s16)g_hero.swim_square_hold_frames*0.025f+0.5f;
            if (steer>1.0f) steer=1.0f;
        }
        if (g_hero.state.step==1 && steer<0.35f) steer=0.35f;
        steer*=DEG(78);
    } else if ((u32)g_pad_state.held&PAD_CROSS) {
        steer=g_pad_state.analog[10]*1.5f;
        if (steer>1.0f) steer=1.0f;
        if (steer<minimum_steer) steer=minimum_steer;
        if (g_pad_state.model!=0x79) {
            g_hero.swim_square_hold_frames=0;++(s16)g_hero.swim_cross_hold_frames;
            steer=(float)(s16)g_hero.swim_cross_hold_frames*0.025f+0.5f;
            if (steer>1.0f) steer=1.0f;
        }
        if ((float)g_hero.underwater_air<1500.0f) steer=1.0f;
        steer*= -DEG(78);
    } else {
        g_hero.swim_cross_hold_frames=0;g_hero.swim_square_hold_frames=0;
    }
    if ((u32)g_pad_state.held&PAD_CROSS) {
        ++(s16)g_hero.jump_button_frames;
        if (g_pad_state.analog[10]>0.75f) {
            if (++(s16)g_hero.swim_hard_press_frames>90) {
                if (g_progress_statistics[11].count < 0xFFFF) g_progress_statistics[11].count++;
            }
            {
                u32 clock = g_frame_counter;
                if (g_progress_statistics[11].last_time < clock) g_progress_statistics[11].last_time = clock;
                g_progress_statistics[11].level_mask = (g_progress_statistics[11].level_mask | (1 << g_current_map_index)) | 0x80000000;
            }
        } else g_hero.swim_hard_press_frames=0;
    } else {g_hero.jump_button_frames=0;g_hero.swim_hard_press_frames=0;}

    if ((u32)g_pad_state.pressed&PAD_CROSS) {
        hp32=(u8 *)&g_hero;
        if ((s32)(g_frame_counter_l22-(u32)hp32->swim_last_tap_frame)<70) ++hp32->swim_cross_tap_count;
        (u32)hp32->swim_last_tap_frame=g_frame_counter_l22;
    }
    if ((s16)g_hero.jump_button_frames>70) g_hero.swim_cross_tap_count=0;
    if ((u32)g_pad_state.held&PAD_SQUARE) g_hero.swim_cross_tap_count=0;
    if (g_hero.state.current==HERO_STATE_SWIM_IDLE) steer=0.0f;
    old_pitch=g_hero.motion.rot[1];
    math_approach_with_velocity(((void *)&g_hero.motion.rot[1]),steer,((void *)&*(u8 *)((char *)&g_hero + 0xA28)),0.015f,0.2f,steering_limit, 0);
    pitch_change=fast_subtract_rotations(g_hero.motion.rot[1],old_pitch);
    hero_resolve_stick_direction(1.0f, 0);hero_steer_heading(0,0.007f,0.08f,DEG(5));
    g_hero.swim_yaw_rate=g_hero.motion.yaw_rate;fast_dec_word_timer(((void *)&g_hero.swim_enter_timer));
    if (g_hero.state.step==1) g_hero.target_speed=PER_SEC(6);
    else if (g_hero.state.current==HERO_STATE_HYDRO_PACK_DASH) {
        if ((u32)g_pad_state.held&(PAD_R2 | PAD_R1)) g_hero.target_speed=PER_SEC(7);
        else g_hero.target_speed=0.04666667f;
    }
    else g_hero.target_speed=PER_SEC(3);
    controller_scale=g_hero.stick_magnitude;
    if ((((u32)g_pad_state.held&(PAD_CROSS | PAD_SQUARE)) || g_hero.state.step==1) && g_hero.stick_magnitude<1.0f) controller_scale=1.0f;
    if (g_hero.stick_magnitude>0.15f) {
        float minimum=g_hero.state.current==HERO_STATE_HYDRO_PACK_DASH?0.4f:0.35f;
        if (controller_scale<minimum) controller_scale=minimum;
    }
    if (g_hero.state.current!=HERO_STATE_HYDRO_PACK_DASH || !((u32)g_pad_state.held&(PAD_R2 | PAD_R1))) g_hero.target_speed*=controller_scale;
    if (fast_dec_word_timer(((void *)&g_hero.puff_timer))) {

        int low,high,choice;
        moby_transform_joint_to_world(g_hero.moby,4,&workspace.state_32.position);
        *(VecQuad *)&workspace.state_32.lateral = 0; workspace.state_32.lateral.x = 0.4f;
        matrix_mul_vec3(&workspace.state_32.lateral,&workspace.state_32.lateral,g_hero.moby->rot_rows);
        FastVecAdd(&workspace.state_32.position,&workspace.state_32.position,&workspace.state_32.lateral);
        qcopy(&workspace.state_32.velocity, &*(Vec4A *)g_hero.motion.displacement);
        vec_scale_to_length(&workspace.state_32.lateral,&workspace.state_32.lateral,PER_SEC(1.5f));
        FastVecAdd(&workspace.state_32.velocity,&workspace.state_32.velocity,&workspace.state_32.lateral);workspace.state_32.velocity.z+=PER_SEC(2);
        part_spawn_bubble(&workspace.state_32.position,&workspace.state_32.velocity,25200.0f,-1.0f);
        choice=math_random_int_below(100);
        if ((float)choice<40.0f) g_hero.puff_timer=math_random_int_range(4,11);
        else g_hero.puff_timer=math_random_int_range(40,90);
    }
    if (g_hero.state.current==HERO_STATE_HYDRO_PACK_DASH) {
        u8 *attachment;
        if (FastDecTimer(((void *)&g_hero.pack_particle_timer)) && (attachment=g_hero.items[3].moby) && *(s16*)(attachment+0xAA)==0x261) {
            int i;
            for(i=0;i<4;++i) {

                float energy;
                moby_transform_joint_to_world(attachment,i%2,&workspace.state_32.position);
                *(VecQuad *)&workspace.state_32.lateral = 0; workspace.state_32.lateral.x = -0.15f;
                matrix_mul_vec3(&workspace.state_32.lateral,&workspace.state_32.lateral,g_hero.moby->rot_rows);
                FastVecAdd(&workspace.state_32.position,&workspace.state_32.position,&workspace.state_32.lateral);
                workspace.state_32.position.x+=math_random_float_range(0.0f,0.03f);
                workspace.state_32.position.y+=math_random_float_range(0.0f,0.03f);
                workspace.state_32.position.z+=math_random_float_range(0.0f,0.03f);
                qcopy(&workspace.state_32.velocity, &*(Vec4A *)g_hero.motion.displacement);
                vec_add_offset(&workspace.state_32.velocity,&workspace.state_32.velocity,-PER_SEC(0.75f),g_hero.motion.rot[2],g_hero.motion.rot[1]);
                g_hero.pack_particle_timer=FloatToInt((PER_SEC(7)-g_hero.ground_speed)*42.85714f);
                energy=math_random_float_range(6300.0f,9450.0f);
                part_spawn_bubble(&workspace.state_32.position,&workspace.state_32.velocity,energy,-1.0f);
            }
        }
    }
    if (g_hero.state.current==HERO_STATE_HYDRO_PACK_DASH) hero_approach_speed(PER_SEC_SQ(13),PER_SEC_SQ(8));
    else hero_approach_speed(PER_SEC_SQ(7),PER_SEC_SQ(4));
    {
        float angle=FastAddRotations(-g_hero.motion.rot[1],0.0f);
        if (g_hero.state.current==HERO_STATE_HYDRO_PACK_DASH) vec_build_spherical_offset(((void *)&*(u8 *)g_hero.motion.velocity),g_hero.ground_speed,g_hero.motion.rot[2],angle);
        else if (g_hero.state.current==HERO_STATE_SWIM) {
            float speed=g_hero.ground_speed*math_blend_table_entries_by_clock(g_hero_speed_blend_table,30)*5.0f;
            if (g_hero.state.prev==HERO_STATE_HYDRO_PACK_DASH && g_hero.state_timer<15 && speed<0.075f) speed=0.075f;
            vec_build_spherical_offset(((void *)&*(u8 *)g_hero.motion.velocity),speed,g_hero.motion.rot[2],angle);
        } else if (g_hero.state.current==HERO_STATE_SWIM_IDLE) {
            float speed=FastVecLength(((void *)&*(u8 *)g_hero.motion.momentum));
            if (g_hero.state.prev==HERO_STATE_HYDRO_PACK_DASH) ApproachValue(&speed,0.0f,PER_SEC_SQ(8));
            else ApproachValue(&speed,0.0f,PER_SEC_SQ(4));
            vec_scale_to_length(((void *)&*(u8 *)g_hero.motion.momentum),((void *)&*(u8 *)g_hero.motion.momentum),speed);qcopy(&*(Vec4A *)g_hero.motion.velocity, &*(Vec4A *)g_hero.motion.momentum);
        }
        hero_slide_along_walls(0);
        rate=g_hero.swim_yaw_rate*FastCos(angle)*-7.0f;
    }
    math_approach_with_velocity(((void *)&*(u8 *)g_hero.motion.rot),rate,((void *)&*(u8 *)((char *)&g_hero + 0xA24)),0.007f,0.17f,DEG_PER_SEC(70), 0);
    hero_set_neck_joint_limits(0.009f,0.22f);hero_set_head_base_joint_limits(0.04f,0.2f);hero_set_head_joint_limits(0.02f,0.2f);
    g_hero_joint_eases_l22[HERO_JOINT_NECK].rot_target.f[1]=pitch_change*47.0f;g_hero_joint_eases_l22[HERO_JOINT_NECK].rot_target.f[2]=rate*1.5f;g_hero_joint_eases_l22[HERO_JOINT_NECK].rot_target.f[0]=rate*1.4f;
    if (g_hero_joint_eases_l22[HERO_JOINT_NECK].rot_target.f[1]>DEG(50)) g_hero_joint_eases_l22[HERO_JOINT_NECK].rot_target.f[1]=DEG(50);
    else if (g_hero_joint_eases_l22[HERO_JOINT_NECK].rot_target.f[1]< -DEG(50)) g_hero_joint_eases_l22[HERO_JOINT_NECK].rot_target.f[1]=-DEG(50);
    g_hero_joint_eases_l22[HERO_JOINT_FOOT_1].accel=0.03f;g_hero_joint_eases_l22[HERO_JOINT_FOOT_1].max_speed=0.22f;
    g_hero_joint_eases_l22[HERO_JOINT_FOOT_1].rot_target.f[1]=pitch_change*40.0f;g_hero_joint_eases_l22[HERO_JOINT_FOOT_1].rot_target.f[2]=rate*1.1f;
    g_hero_joint_eases_l22[HERO_JOINT_FOOT_2].rot_target.f[2]=rate*1.1f;g_hero_joint_eases_l22[HERO_JOINT_FOOT_2].rot_target.f[1]=pitch_change*40.0f;
    g_hero_joint_eases_l22[HERO_JOINT_FOOT_2].accel=0.03f;g_hero_joint_eases_l22[HERO_JOINT_FOOT_2].max_speed=0.22f;
    break;
}

case HERO_STATE_SWIM_HURT:
{
    s32 amount = 10 - g_hero.state_timer / 3;
    float speed;
    if (8 < amount) amount = 8;
    EmitHeroRandomizedMotionEffects(amount, 0, 0);
    g_hero.motion.velocity[2] = 0.0f;
    speed = vec_length_xy(&*(Vec4A *)g_hero.motion.velocity);
    clamp_vec_length_xy(&*(Vec4A *)g_hero.motion.velocity, &*(Vec4A *)g_hero.motion.velocity, speed * 0.92f);
    hero_slide_along_walls(0);
    break;
}

case HERO_STATE_WATER_SURFACE_HURT:
{
    float speed;
    part_spawn_jittered_after_delay(15, 30);
    g_hero.motion.velocity[2] = 0.0f;
    speed = vec_length_xy(&*(Vec4A *)g_hero.motion.velocity);
    clamp_vec_length_xy(&*(Vec4A *)g_hero.motion.velocity, &*(Vec4A *)g_hero.motion.velocity, speed * 0.92f);
    hero_slide_along_walls(0);
    hero_update_height_offset();
    break;
}

case HERO_STATE_DROWN:
case HERO_STATE_DYING_UNDERWATER:
{

    float speed = FastVecLength(&*(Vec4A *)g_hero.motion.momentum);
    ApproachValue(&speed, 0.0f, PER_SEC_SQ(4));
    vec_scale_to_length(&*(Vec4A *)g_hero.motion.momentum, &*(Vec4A *)g_hero.motion.momentum, speed);
    qcopy(&*(Vec4A *)g_hero.motion.velocity, &*(Vec4A *)g_hero.motion.momentum);
    if (fast_dec_word_timer(&g_hero.puff_timer) == 2) {
        moby_transform_joint_to_world(g_hero.moby, 4, &workspace.state_67.joint_position);
        *(VecQuad *)&workspace.state_67.offset = 0;
        workspace.state_67.offset.x = 0.4f;
        matrix_mul_vec3(&workspace.state_67.offset, &workspace.state_67.offset, g_hero.moby->rot_rows);
        FastVecAdd(&workspace.state_67.joint_position, &workspace.state_67.joint_position, &workspace.state_67.offset);
        qcopy(&workspace.state_67.projected_position, &*(Vec4A *)g_hero.motion.displacement);
        vec_scale_to_length(&workspace.state_67.offset, &workspace.state_67.offset, PER_SEC(1.5f));
        FastVecAdd(&workspace.state_67.projected_position, &workspace.state_67.projected_position, &workspace.state_67.offset);
        workspace.state_67.projected_position.z = workspace.state_67.projected_position.z + PER_SEC(2);
        part_spawn_bubble(&workspace.state_67.joint_position, &workspace.state_67.projected_position, 25200.0f, -1.0f);
        if (g_hero.state_timer < 40) {
            g_hero.puff_timer = math_random_int_range(2, 5);
            g_hero.puff_timer = g_hero.puff_timer + g_hero.state_timer / 5;
        } else if (70 < g_hero.state_timer) {
            g_hero.puff_timer = math_random_int_range(10, 20);
        }
    }
    if (0.0f < g_hero.water_spring_vel) g_hero.water_spring_vel = 0.0f;
    ApproachValue(&g_hero.water_spring_vel, -PER_SEC(1.5f), PER_SEC_SQ(1.5f));
    g_hero.motion.velocity[2] = g_hero.water_spring_vel;
    break;
}

case HERO_STATE_WATER_SURFACE_MOVE: case HERO_STATE_WATER_SURFACE_ENTRY:
{
    if (g_hero.state.current==HERO_STATE_WATER_SURFACE_ENTRY) part_spawn_jittered_after_delay(15,30);
    if (g_hero.motion.flat_speed>PER_SEC(1.5f)) part_emit_hero_water_drop(4,12);
    if (g_hero.state.current==HERO_STATE_WATER_SURFACE_MOVE && g_hero.motion.flat_speed>PER_SEC(1)) part_emit_hero_bow_wave(0,1);
    if (g_hero.splash_effect_timer) {
        int count;
        --(u16)g_hero.splash_effect_timer;count=(s16)(u16)g_hero.splash_effect_timer>>3;
        if (count>6) count=6;
        EmitHeroRandomizedMotionEffects(count,0,0);
    }
    g_hero.anim_speed=0.6f;hero_resolve_stick_direction(PER_SEC(3), 0);
    if (!g_pad_state.no_direction && g_hero.target_speed<PER_SEC(1.5f)) g_hero.target_speed=PER_SEC(1.5f);
    hero_steer_heading(0,0.007f,0.08f,DEG(5));fast_dec_word_timer(((void *)&g_hero.surface_still_timer));
    if (g_hero.state.current==HERO_STATE_WATER_SURFACE_MOVE) {
        float speed;
        if (g_pad_state.no_direction && g_hero.surface_still_timer) g_hero.target_speed=PER_SEC(3);
        if (math_fabs(g_hero.motion.yaw_error)>DEG(45)) g_hero.target_speed=0.0f;
        hero_approach_speed(PER_SEC_SQ(4),PER_SEC_SQ(5));
        speed=g_hero.ground_speed*math_blend_table_entries_by_clock(g_hero_speed_blend_table,30)*5.5f;
        g_hero.motion.velocity[0]=FastCos(g_hero.motion.rot[2])*speed;
        g_hero.motion.velocity[1]=FastSin(g_hero.motion.rot[2])*speed;g_hero.motion.velocity[2]=0.0f;
    } else {g_hero.ground_speed=0.0f;vec_clear_128(((void *)&*(u8 *)g_hero.motion.velocity));}
    if (g_hero.state.current==HERO_STATE_WATER_SURFACE_MOVE && !g_hero.anim_changing && g_hero.anim_frame>0.0f && g_hero.anim_frame<10.0f)
        EmitHeroRandomizedMotionEffects(4,1,0);
    hero_shrink_vector_by_amount(0.0011666666f);
    hero_slide_along_walls(0);hero_update_height_offset();
    break;
}

case HERO_STATE_BIKE_85:
{
    u8 *attached = g_hero.ship_moby;
    qcopy(&*(Vec4A *)g_hero.motion.pos, (Vec4A *)(attached + 0x10));
    qcopy(&*(Vec4A *)g_hero.motion.rot, (Vec4A *)(attached + 0xf0));
    break;
}

    case HERO_STATE_BIKE_RACE: {
        f32 t;
        FastVecScale(&workspace.mine.s00, g_hero.gravity_dir, -1.0f);
        t = 0.0f;
        if (g_hero.stick_magnitude > 0.2f) t = -g_hero.stick_y * 0.75f;
        math_spring_float_to_goal(&g_hero.slip_lean, &g_hero.slip_lean_vel, t, 0.007f, 0.3f, 0.03f);
        FastVecScale(&workspace.mine.s10, g_hero.rot_matrix, g_hero.slip_lean);
        FastVecAdd(&workspace.mine.s00, &workspace.mine.s00, &workspace.mine.s10);
        vec_scale_to_length(&workspace.mine.s00, &workspace.mine.s00, 1.0f);
        hero_apply_reference_tilt_rotation(&workspace.mine.s00, &workspace.mine.s30, 0, 0.025f, 0.4f, 0.0f);
        g_hero.ground_speed = PER_SEC(13);
        vec_scale_to_length(g_hero.motion.velocity, g_hero.rot_matrix, g_hero.ground_speed);
        cam_set_view_space_height(g_hero.motion.velocity, g_hero.motion.velocity, 0.0f);
        vec_clear_128(&workspace.mine.s00);
        workspace.mine.s00.f[1] = -g_hero.stick_x;
        matrix_mul_vec3(g_hero.motion.move_dir, &workspace.mine.s00, &FLD(g_camera_l22, u8, 0x370));
        hero_steer_heading(0, 0.02f, 0.3f, PER_SEC(DEG(120)));
        break;
    }

    case HERO_STATE_WAIT_FOR_ITEM_RELEASE_THEN_IDLE: {
        s32 r = -1;
        s32 z = 0;
        if (g_hero.on_ice_ground) hero_build_move_impulse(0.7f, 0.0f);
        else hero_build_move_impulse(0.5f, PER_SEC(2));
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        hero_approach_speed(PER_SEC_SQ(17.7f), PER_SEC_SQ(17.7f));
        vec_clear_128(g_hero.motion.velocity);
        hero_shrink_vector_by_amount(PER_SEC_SQ(17.7f));
        if (g_hero.air_frames) {
            hero_apply_mode_transform(g_hero.motion.velocity, g_hero.motion.displacement, PER_SEC_SQ(25));
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform(g_hero.motion.velocity, g_hero.motion.velocity, PER_SEC(0.9f));
        }
        if (r != -1 && g_hero.moby->seq != HERO_ANIM_ITEM_RELEASE) {
            set_hero_animation(r, 0, (f32)z);
        } else if (g_hero.moby->anim_flags & MOBY_ANIM_ENDED) {
            if (g_hero.moby->seq == HERO_ANIM_ITEM_RELEASE) set_hero_animation(hero_get_idle_anim_l22(0), 0, 5.0f);
        }
        break;
    }

    case HERO_STATE_PULL_SHOOT: case HERO_STATE_PULL:
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        g_hero.target_speed = 0.0f;
        hero_approach_speed(PER_SEC_SQ(17.7f), PER_SEC_SQ(17.7f));
        vec_clear_128(g_hero.motion.velocity);
        hero_shrink_vector_by_amount(PER_SEC_SQ(17.7f));
        if (g_hero.air_frames) {
            hero_apply_mode_transform(g_hero.motion.velocity, g_hero.motion.resolved_velocity, PER_SEC_SQ(22));
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform(g_hero.motion.velocity, g_hero.motion.velocity, PER_SEC(0.9f));
        }
        if (g_hero.pull_target) {
            g_hero.motion.move_yaw = fast_arc_tan(g_hero.pull_target->position[0] - entry_object->position[0], g_hero.pull_target->position[1] - entry_object->position[1]);
            hero_steer_heading(0, 0.02f, 0.15f, PER_SEC(DEG(360)));
        }
        break;

case HERO_STATE_GRAPPLE_SHOOT:
{
    hero_try_surface_push_response(3.7f,0.0f,0.35f);
    g_hero.target_speed=0.0f;
    hero_approach_speed(PER_SEC_SQ(17.7f),PER_SEC_SQ(17.7f));
    vec_clear_128(((void *)&*(u8 *)g_hero.motion.velocity));
    hero_shrink_vector_by_amount(PER_SEC_SQ(17.7f));
    if (g_hero.air_frames) {
        hero_apply_mode_transform(((void *)&*(u8 *)g_hero.motion.velocity),((void *)&*(u8 *)g_hero.motion.resolved_velocity),PER_SEC_SQ(22));
        hero_cancel_velocity_into_wall();
    } else hero_apply_mode_transform(((void *)&*(u8 *)g_hero.motion.velocity),((void *)&*(u8 *)g_hero.motion.velocity),PER_SEC(0.9f));
    shared_object=g_hero.grapple_target;
    { if (shared_object != 0) {
        g_hero.motion.move_yaw = fast_arc_tan(shared_object->position[0] - entry_object->position[0],
                                     shared_object->position[1] - entry_object->position[1]);
        hero_steer_heading(0, 0.02f, 0.15f, PER_SEC(DEG(360)));
    } break; }
}

case HERO_STATE_GRAPPLE_PULL:
{

    float bearing,first_root,second_root;
    qcopy(&workspace.state_24.target_position, &g_hero.grapple_target->position);
    g_hero.grapple_distance=fast_vec_dist(((void *)&*(u8 *)g_hero.motion.pos),&workspace.state_24.target_position);
    g_hero.target_arrival_frames=60.0f;
    if (g_hero.grapple_pull_speed>0.0f) g_hero.target_arrival_frames=g_hero.grapple_distance/g_hero.motion.full_speed;
    if (g_hero.state.step==0) {
        ApproachValue(((void *)&g_hero.grapple_pull_speed),PER_SEC(27),PER_SEC_SQ(80));
        bearing=fast_arc_tan(g_hero.grapple_target->position[0]-entry_object->position[0],
                              g_hero.grapple_target->position[1]-entry_object->position[1]);
        if ((((s32)g_hero.platform_moby)) && FastDiffRots(g_hero.motion.rot[2],bearing)>(PI / 2))
            bearing=FastAddRotations(bearing,PI);
        g_hero.motion.move_yaw=bearing;
        hero_steer_heading(0,0.03f,0.15f,PER_SEC(DEG(420)));
    } else if (g_hero.state.step==1) ApproachValue(((void *)&g_hero.grapple_pull_speed),0.0f,PER_SEC_SQ(42));
    if (math_solve_quadratic(&first_root,&second_root,-PER_SEC_SQ(21),g_hero.grapple_pull_speed,1.9f-g_hero.grapple_distance)>0 && first_root>0.0f) {
        g_hero.state.step=1;
        g_hero.target_arrival_frames=first_root;
    }
    g_hero.grapple_pull_timer=3;
    if (g_hero.target_arrival_frames<20.0f) g_hero.grapple_pull_ending=1;
    if (g_hero.grapple_pull_ending) StepAngleTowardTarget(((void *)&g_hero.motion.rot[1]),0,0.0f,DEG_PER_SEC(220));
    else {
        float horizontal=vec_distance_xy(((void *)g_hero.motion.pos),&workspace.state_24.target_position);
        bearing=fast_arc_tan(horizontal,workspace.state_24.target_position.z-g_hero.motion.pos[2]);
        bearing=FastAddRotations(-bearing,DEG(90));
        StepAngleTowardTarget(((void *)&g_hero.motion.rot[1]),0,bearing,DEG_PER_SEC(370));
    }
    bearing=FastAddRotations(g_hero.motion.rot[2],-DEG(90));
    workspace.state_24.offset.x=FastCos(bearing)*-0.57f;
    bearing=FastAddRotations(g_hero.motion.rot[2],-DEG(90));
    workspace.state_24.offset.y=FastSin(bearing)*-0.57f;
    workspace.state_24.offset.z=0.0f;
    FastVecAdd(&workspace.state_24.offset,&workspace.state_24.offset,((void *)g_hero.motion.pos));
    FastVecSub(&workspace.state_24.desired,g_hero.grapple_target->position,&workspace.state_24.offset);
    vec_scale_to_length(((void *)g_hero.motion.velocity),&workspace.state_24.desired,g_hero.grapple_pull_speed);
    if (g_hero.target_arrival_frames<30.0f) g_hero.motion.velocity[2]-=(30.0f-g_hero.target_arrival_frames)*PER_SEC_SQ(29);
    break;
}

    case HERO_STATE_GRAPPLE_HANG:
        ApproachValue(&g_hero.tether_radius, g_hero.grapple_target_radius, PER_SEC(10));
        qcopy(&(*g_hero.motion.velocity), &(*g_hero.motion.displacement));
        FastVecScale(&(*g_hero.motion.velocity), &(*g_hero.motion.velocity), 0.9f);
        g_hero.motion.velocity[2] -= PER_SEC_SQ(15);
        qcopy(&workspace.mine.s00, &g_hero.grapple_target->position);
        g_hero.grapple_distance = fast_vec_dist(&(*g_hero.motion.pos), &workspace.mine.s00);
        FastVecAdd(&workspace.mine.s10, &(*g_hero.motion.pos), &(*g_hero.motion.velocity));
        FastVecSub(&workspace.mine.s30, &workspace.mine.s10, &workspace.mine.s00);
        vec_scale_to_length(&workspace.mine.s30, &workspace.mine.s30, g_hero.tether_radius);
        FastVecAdd(&workspace.mine.s20, &workspace.mine.s00, &workspace.mine.s30);
        FastVecSub(&(*g_hero.motion.velocity), &workspace.mine.s20, &(*g_hero.motion.pos));
        break;

    case HERO_STATE_GRAPPLE_SWING: {
        s32 above;
        f32 vz, yaw;

        if ((g_hero.anim_flags & MOBY_ANIM_ENDED) && entry_object->next_seq == 0x34) {
            set_hero_animation(HERO_ANIM_SWING_ON, 0xA, 12.0f);
            g_hero.anim_speed = 0.3f;
        }
        vz = g_hero.motion.velocity[2];
        if (g_hero.swing_target_moby && g_hero.swing_target_moby->pvars && *(s32 *)((g_hero.swing_target_moby)->pvars + 0x34)) {
            yaw = g_hero.swing_target_moby->rot[2];
            if (FastDiffRots(yaw, g_hero.motion.rot[2]) > 90.0f) yaw = FastAddRotations(yaw, PI);
            math_approach_with_velocity(&g_hero.swing_yaw, yaw, &g_hero.swing_yaw_vel, 0.02f, 0.3f, 0.0f, 0);
        }
        g_hero.motion.move_yaw = g_hero.swing_yaw;
        hero_steer_heading(0, 0.02f, 0.3f, DEG_PER_SEC(270));
        FastVecSub(&workspace.mine2b.a, &g_hero.swing_target_moby->position, &(*g_hero.motion.pos));
        vec_scale_to_length(&workspace.mine2b.a, &workspace.mine2b.a, 1.0f);
        if (workspace.mine2b.a.f[2] < 0.23f) workspace.mine2b.a.f[2] = 0.23f;
        vec_clear_128(&workspace.mine2b.e);
        workspace.mine2b.e.f[2] = g_hero.motion.rot[2];
        euler_to_matrix(workspace.mine2b.m1, &workspace.mine2b.e);
        matrix_from_basis_rows(workspace.mine2b.m2, workspace.mine2b.m1);
        transform_vector(&workspace.mine2b.a, &workspace.mine2b.a, workspace.mine2b.m2);
        workspace.mine2b.b.f[0] = -fast_arc_tan(square_root(workspace.mine2b.a.f[0] * workspace.mine2b.a.f[0] + workspace.mine2b.a.f[2] * workspace.mine2b.a.f[2]), workspace.mine2b.a.f[1]);
        workspace.mine2b.b.f[1] = fast_arc_tan(workspace.mine2b.a.f[2], workspace.mine2b.a.f[0]);
        math_approach_with_velocity(&g_hero.motion.rot[1], workspace.mine2b.b.f[1], &g_hero.motion.rot_spring_vel[1], 0.04f, 0.2f, DEG_PER_SEC(550), 0);
        math_approach_with_velocity(g_hero.motion.rot, workspace.mine2b.b.f[0], g_hero.motion.rot_spring_vel, 0.04f, 0.2f, DEG_PER_SEC(550), 0);
        above = g_hero.motion.pos[2] < g_hero.swing_target_moby->position[2];

        if (g_hero.swing_hooked) {
            if (above && g_hero.state_timer > 0x28 && g_hero.stick_magnitude > 0.25f) {
                f32 push;
                hero_resolve_stick_direction(1.0f, 0);
                push = g_hero.stick_magnitude * 0.0035f;
                if (push > PER_SEC(5)) push = PER_SEC(5);
                workspace.mine2b.vB0.f[0] = FastCos(g_hero.motion.move_yaw) * push;
                workspace.mine2b.vB0.f[1] = FastSin(g_hero.motion.move_yaw) * push;
                workspace.mine2b.vB0.f[2] = 0.0f;
                FastVecAdd(&(*g_hero.motion.velocity), &(*g_hero.motion.velocity), &workspace.mine2b.vB0);
            }
            if (g_hero.swing_hooked) {
                if (vec_distance_xy(&(*g_hero.motion.pos), &g_hero.swing_target_moby->position) < g_hero.swing_rest_length * 1.57f || g_hero.ground_distance > 1.5f) {
                    hero_apply_mode_transform(&(*g_hero.motion.velocity), &(*g_hero.motion.displacement), PER_SEC_SQ(40));
                    if (g_hero.swing_entry_push && cam_get_view_space_height(&(*g_hero.motion.velocity)) > 0.0f) {
                        FastVecSub(&workspace.mine2b.vB0, &(*g_hero.motion.pos), &g_hero.swing_target_moby->position);
                        hero_apply_mode_transform(&(*g_hero.motion.velocity), &(*g_hero.motion.velocity), PER_SEC_SQ(57));
                    }
                }
                {
                f32 drag = FastVecLength(&(*g_hero.motion.velocity)) * 0.00025f;
                FastVecScale(&workspace.mine2b.vB0, &(*g_hero.motion.velocity), -1.0f);
                vec_scale_to_length(&workspace.mine2b.vB0, &workspace.mine2b.vB0, drag);
                }
                FastVecAdd(&(*g_hero.motion.velocity), &(*g_hero.motion.velocity), &workspace.mine2b.vB0);
            }
        }
        if (g_hero.swing_target_moby && g_hero.swing_target_moby->pvars) {
            f32 *limits = (f32 *)((g_hero.swing_target_moby))->pvars;
            f32 sp = FastVecLength(&(*g_hero.motion.velocity));
            if (limits[3] < sp) {
                ApproachValue(&sp, limits[3], PER_SEC_SQ(15));

                vec_scale_to_length(&(*g_hero.motion.velocity), &(*g_hero.motion.velocity), sp);
            }
        }
        {
        f32 side = FastAddRotations(g_hero.motion.rot[2], -DEG(90));
        workspace.mine2b.vD0.f[0] = FastCos(side) * 0.15f;
        workspace.mine2b.vD0.f[1] = FastSin(side) * 0.15f;
        }
        workspace.mine2b.vD0.f[2] = 0.0f;
        FastVecAdd(&workspace.mine2b.vD0, &workspace.mine2b.vD0, &(*g_hero.motion.pos));
        FastVecAdd(&workspace.mine2b.vB0, &workspace.mine2b.vD0, &(*g_hero.motion.velocity));
        FastVecSub(&workspace.mine2b.vC0, &workspace.mine2b.vB0, &g_hero.swing_target_moby->position);
        vec_scale_to_length(&workspace.mine2b.vC0, &workspace.mine2b.vC0, g_hero.swing_length);
        FastVecAdd(&workspace.mine2b.vB0, &g_hero.swing_target_moby->position, &workspace.mine2b.vC0);
        FastVecSub(&(*g_hero.motion.velocity), &workspace.mine2b.vB0, &workspace.mine2b.vD0);
        {
        f32 previous = g_hero.swing_length, change;
        math_spring_float_to_goal(&g_hero.swing_length, &g_hero.swing_length_vel, g_hero.swing_rest_length, g_hero.swing_rope_spring_k, g_hero.swing_rope_damping, g_hero.swing_rope_max_speed);
        change = g_hero.swing_length - previous;
        if (g_hero.swing_length < FastVecLength(&workspace.mine2b.vC0)) {
            vec_scale_to_length(&workspace.mine2b.vC0, &workspace.mine2b.vC0, change);
            FastVecAdd(&(*g_hero.motion.pos), &(*g_hero.motion.pos), &workspace.mine2b.vC0);
        }
        }
        if (g_hero.swing_entry_push && above) {
            f32 target = PER_SEC(14);
            f32 sp = vec_length_xy(&(*g_hero.motion.velocity));
            if (sp < target) {
                math_spring_float_to_goal(&sp, &g_hero.swing_push_speed, target, 0.047f, 0.3f, 0.0f);

                workspace.mine2b.vB0.f[0] = FastCos(g_hero.swing_yaw) * g_hero.swing_push_speed;
                workspace.mine2b.vB0.f[1] = FastSin(g_hero.swing_yaw) * g_hero.swing_push_speed;
                workspace.mine2b.vB0.f[2] = 0.0f;
                FastVecAdd(&(*g_hero.motion.velocity), &(*g_hero.motion.velocity), &workspace.mine2b.vB0);
            }
        }
        if (g_hero.swing_hooked && g_hero.air_frames) {
            if ((vz < 0.0f && g_hero.motion.velocity[2] > 0.0f) || g_hero.swing_anim_dir) {
                s32 c;
                f32 s;
                g_hero.swing_entry_push = 0;
                s = square_root(g_hero.swing_rest_length / g_hero.swing_gravity) * PI;
                if (g_hero.swing_anim_dir) {
                    c = g_hero.swing_anim_dir == 1;
                } else {
                    workspace.mine2b.vB0.q = (*(VecQuad *)g_hero.motion.displacement);

                    c = hero_get_speed_along_forward(&workspace.mine2b.vB0) > 0.0f;
                }
                if (c) {
                    if (entry_object->next_seq != 0x35) {
                        set_hero_animation(HERO_ANIM_SWING_ON, 6, 17.0f);
                        g_hero.swing_anim_dir = 1;
                        break;
                    }
                    if (g_hero.moby->seq == g_hero.moby->next_seq) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, s, 0.5f, -1.0f);
                        g_hero.swing_anim_dir = 0;
                    }
                } else {
                    if (entry_object->next_seq != 0x35) {
                        set_hero_animation(HERO_ANIM_SWING_ON, 0x15, 9.0f);
                        g_hero.swing_anim_dir = 2;
                        break;
                    }
                    if (g_hero.moby->seq == g_hero.moby->next_seq) {
                        AdjustHeroAnimationSpeedForTargetFrame(12.0f, s, 0.5f, -1.0f);
                        g_hero.swing_anim_dir = 0;
                    }
                }
            }
        }
        break;
    }

case HERO_STATE_WRENCH_SLAM:
{
    float distance, limit, magnitude;
    int accelerate, settle;
    if (g_hero.anim_changing || g_hero.anim_frame < (float)g_hero_anim_records[g_hero.attack_record].end_frame) g_hero.items[0].timer = 2;
    g_hero.target_speed = 0.0f;
    if (g_hero.on_ice_ground) {
        if (g_hero.melee_target) {
            float range = vec_distance_xy(((void *)g_hero.motion.pos), g_hero.melee_target->position);
            int boost = g_hero.on_quicksand || g_hero.on_deadly_ground || g_hero.on_burning_ground;
            if ((range > 2.0f && range < 5.0f) || boost) g_hero.target_speed = 0.075f;
            hero_approach_speed(PER_SEC_SQ(4), PER_SEC_SQ(4));
            g_hero.motion.velocity[0] = FastCos(g_hero.motion.rot[2]) * g_hero.ground_speed;
            g_hero.motion.velocity[1] = FastSin(g_hero.motion.rot[2]) * g_hero.ground_speed;
        } else {
            hero_approach_speed(PER_SEC_SQ(2), PER_SEC_SQ(2));
            cam_set_view_space_vector_length(((void *)g_hero.motion.velocity), ((void *)g_hero.motion.velocity), g_hero.ground_speed);
        }
    } else {
        accelerate = (*(u64 *)&g_hero.ground_type & 0x00FFFF0000000000ULL) || g_hero.on_deadly_ground || g_hero.ground_distance > 4.0f;
        if (g_hero.melee_target) {
            FastVecSub(&workspace.state_14.delta, g_hero.melee_target->position, ((void *)g_hero.motion.pos));
            distance = cam_get_view_space_vector_length(&workspace.state_14.delta);
            if ((distance > 2.0f && distance < 5.0f) || accelerate) g_hero.target_speed = 0.075f;
            hero_approach_speed(PER_SEC_SQ(25), PER_SEC_SQ(25));
            vec_scale_to_length(&workspace.state_14.u.movement, ((void *)g_hero.rot_matrix), g_hero.ground_speed);
            cam_set_view_space_vector_length(((void *)g_hero.motion.velocity), ((void *)g_hero.motion.velocity), 0.0f);
            FastVecAdd(((void *)g_hero.motion.velocity), ((void *)g_hero.motion.velocity), &workspace.state_14.u.movement);
        } else {
            if (accelerate && g_hero.state_timer < 70) g_hero.target_speed = 0.075f;
            hero_approach_speed(PER_SEC_SQ(15), PER_SEC_SQ(15));
            cam_set_view_space_vector_length(((void *)g_hero.motion.velocity), ((void *)g_hero.motion.velocity), g_hero.ground_speed);
        }
    }
    if (g_hero.heading_locked || g_hero.melee_target) {
        g_hero.motion.move_yaw = g_hero.attack_target_yaw;
        qcopy(&(*(Vec4A *)g_hero.motion.move_dir), &(*(Vec4A *)g_hero.melee_target_dir));
        hero_steer_heading(0, 0.05f, 0.2f, DEG_PER_SEC(970));
    } else if (g_hero.anim_frame < 25.0f) hero_select_aim_target_l00(8.0f, DEG(60), DEG(60));
    limit = PER_SEC_SQ(462);
    if (g_hero.ground_distance > 2.25f) limit = PER_SEC_SQ(231);
    else if (g_hero.ground_distance > 1.8f) limit = 0.08983333f;
    if (!g_hero.anim_changing && g_hero.anim_frame > 23.5f && g_hero.motion.displacement[2] < 0.0f && g_hero.air_frames) {

        qcopy(&workspace.state_14.delta, &(*(Vec4A *)g_hero.motion.pos));
        hero_apply_mode_transform_reversed(&workspace.state_14.delta, &workspace.state_14.delta, -0.5f);
        vec_scale_to_length(&workspace.state_14.force, ((void *)g_hero.rot_matrix), 2.0f);
        make_hit_descriptor(workspace.state_14.u.contact, g_hero.moby, 0x10000, 2.0f, &workspace.state_14.force);
        *(float *)(workspace.state_14.u.contact + 12) = 5627.9248f;
        workspace.state_14.u.contact[24] = 0;
        workspace.state_14.u.contact[25] = 1;
        *(u16 *)(workspace.state_14.u.contact + 26) = 71;
        coll_process_hit(&workspace.state_14.delta, 0x10, 0.4f, g_hero.moby, workspace.state_14.u.contact);
    }
    if (math_is_below_plane_within_depth(25.7f)) {
        actuator_play_pattern(25);
        g_hero.item_hold_up_timer = 50;
        if (g_has_box_breaker) {
            FLD(g_camera_l22, float, 0x180) = 0.1f;
            FLD(g_camera_l22, int, 0x188) = 30;
            g_hero.charge_hit_timer = 35;
            FLD(g_camera_l22, int, 0x16C) = 0;
        }
    }
    settle = 14;
    if (g_hero.state_timer < 9) {
        magnitude = cam_get_view_space_height(((void *)g_hero.motion.velocity));
        ApproachValue(&magnitude, limit, PER_SEC(2.5f));
        cam_set_view_space_height(((void *)g_hero.motion.velocity), ((void *)g_hero.motion.velocity), magnitude);
    } else if (g_hero.state_timer > settle) {
        float speed;
        hero_apply_mode_transform(((void *)g_hero.motion.velocity), ((void *)g_hero.motion.velocity), PER_SEC_SQ(130));
        if (cam_get_view_space_height(((void *)g_hero.motion.velocity)) < 0.0f) g_hero.slam_descending = 1.0f;
        shared_speed = -PER_SEC(37);
        if (g_hero_flag_a) shared_speed = -PER_SEC(70);
        if (cam_get_view_space_height(((void *)g_hero.motion.velocity)) < shared_speed) cam_set_view_space_height(((void *)g_hero.motion.velocity), ((void *)g_hero.motion.velocity), shared_speed);
    }
    break;

}

case HERO_STATE_WRENCH_THROW: case HERO_STATE_AIMED_ATTACK:
{
    float angle, correction, speed, heading;
    int steer, locked;
    g_hero.target_speed = 0.0f;
    if (g_hero.anim_changing || g_hero.anim_frame < (float)g_hero_anim_records[g_hero.attack_record].end_frame) g_hero.items[0].timer = 2;
    locked = g_hero.state.prev == 1 && g_hero.state.prev_timer >= 21;
    if (!locked) {
        if (g_hero.heading_locked || g_hero.melee_target) {
            int sharp = 0;
            if (g_hero.gravity_mode) {
                angle = hero_get_direction_angle_delta(((void *)g_hero.melee_target_dir), 0);
                correction = hero_get_direction_angle_delta(((void *)g_hero.melee_target_dir), 1);
            } else {
                angle = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                correction = math_shortest_angle_delta(g_hero.attack_target_yaw, 1, g_hero.motion.rot[2]);
            }
            if (correction < DEG(250)) sharp = 1;

            if (angle > 0.0f) g_hero.anim_speed = 1.0f / (correction + 1.0f);
            g_hero.motion.move_yaw = g_hero.attack_target_yaw;
            qcopy(&(*(Vec4A *)g_hero.motion.move_dir), &(*(Vec4A *)g_hero.melee_target_dir));
            if (sharp) hero_steer_heading(1, 0.057f, 0.2f, DEG_PER_SEC(970));
            else hero_steer_heading(0, 0.057f, 0.2f, DEG_PER_SEC(970));

        } else {
            steer = 1;
            if (g_hero.state.current == HERO_STATE_AIMED_ATTACK && g_hero.state_timer > 11) steer = 0;
            else if (!g_hero.anim_changing && g_hero.anim_frame > 6.0f) steer = 0;
            if (steer) {
                if (g_hero.state.current == HERO_STATE_WRENCH_THROW) hero_select_aim_target_l00(14.0f, DEG(30), DEG(45));
                else UpdateHeroAimTarget(64.0f, DEG(10), DEG(20));
            }
        }
    }
    if (!g_hero.anim_changing && (((u8 *)g_hero.moby))[0x43] == 26 && math_is_below_plane_within_depth(33.0f)) {
        if (g_hero.on_ice_ground && g_hero.motion.full_speed < PER_SEC(2)) {
            g_hero.motion.velocity[0] += FastCos(g_hero.motion.rot[2]) * PER_SEC_SQ(78);
            g_hero.motion.velocity[1] += FastSin(g_hero.motion.rot[2]) * PER_SEC_SQ(78);
            qcopy(&(*(Vec4A *)g_hero.motion.resolved_velocity_xy), &(*(Vec4A *)g_hero.motion.velocity));
        }
        if (g_hero.state.current == HERO_STATE_WRENCH_THROW) hero_setup_attached_object_transform();
    }
    if (g_hero.on_ice_ground) {
        if (math_is_below_plane_within_depth(84.0f)) {
            speed = PER_SEC(2.5f);
            heading = FastAddRotations(g_hero.motion.rot[2], PI);
            if (g_pad_state.held & PAD_R1) speed = PER_SEC(3);
            g_hero.motion.velocity[0] += FastCos(heading) * speed;
            g_hero.motion.velocity[1] += FastSin(heading) * speed;
            qcopy(&(*(Vec4A *)g_hero.motion.resolved_velocity_xy), &(*(Vec4A *)g_hero.motion.velocity));
        }
        { hero_steer_reference_point(); break; }
    }
    hero_approach_speed(PER_SEC_SQ(37), PER_SEC_SQ(28));
    hero_compute_push_direction(99999.0f);
    if (g_hero.air_frames) {
        hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.resolved_velocity_z), PER_SEC_SQ(25));
    } else hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), PER_SEC(0.9f));
    break;
}

case HERO_STATE_WRENCH_COMBO:
{
    unsigned char *animation;
    int steer;
    float distance, excess, scaled, radius, limit, angle, magnitude, rate, offset;
    if (g_hero.anim_changing || g_hero.anim_frame < (float)g_hero_anim_records[g_hero.attack_record].hit_end_frame) g_hero.items[0].timer = 2;
    if (g_hero.on_ice_ground) { hero_steer_reference_point(); break; }
    animation = (unsigned char *)&g_hero_anim_records[g_hero.attack_record];
    g_hero.target_speed = 0.0f;
    if (g_hero.melee_target && g_hero.state_timer < 4) {
        distance = vec_distance_xy(g_hero.melee_target->position, ((void *)g_hero.motion.pos));
        if (g_hero_flag_a) distance = fast_vec_dist(g_hero.melee_target->position, ((void *)g_hero.motion.pos));
        distance -= 0.5f;
        if (distance < 0.0f) distance = 0.0f;
        if (*(int *)(animation + 4) == 0) { offset = 0.75f; radius = 0.8f; limit = 4.0f; }
        else if (*(int *)(animation + 4) == 1) { offset = 0.6f; radius = 1.7f; limit = 4.0f; }
        else { offset = 1.3f; radius = 1.7f; limit = 1.9f; }
        excess = distance - offset;
        if (math_fabs(excess) < radius + 3.0f) {
            scaled = excess * PER_SEC_SQ(4000);
            if (scaled > limit) scaled = limit;
            if (scaled > 1.0f) g_hero.speed_scale = scaled;
        }
    }
    switch (*(int *)(animation + 4)) {
    case 0:
        if (g_hero.anim_frame < 18.0f) g_hero.target_speed = g_hero.speed_scale * PER_SEC(4.4f);
        break;
    case 1:
        if (g_hero.anim_changing || g_hero.anim_frame < 9.0f) {
            if (g_hero.anim_frame > 8.0f) g_hero.target_speed = g_hero.speed_scale * PER_SEC(3);
            else if (g_hero.anim_frame > 7.0f) g_hero.target_speed = g_hero.speed_scale * 0.075f;
            else g_hero.target_speed = g_hero.speed_scale * 0.095f;
        }
        break;
    case 2:
        if (g_hero.anim_changing || g_hero.anim_frame < 12.0f) g_hero.target_speed = g_hero.speed_scale * PER_SEC(3.7f);
        break;
    }
    ApproachValue(((void *)&g_hero.anim_speed), 1.0f, 0.2f);
    if (g_hero.heading_locked || g_hero.melee_target) {
        if (g_hero.gravity_mode) angle = hero_get_direction_angle_delta(((void *)g_hero.melee_target_dir), 0);
        else angle = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
        magnitude = math_fabs(angle);
        if (*(int *)(animation + 4) == 1 && angle > 0.0f) g_hero.anim_speed = 1.0f / (magnitude + 1.0f);
        g_hero.motion.move_yaw = g_hero.attack_target_yaw;
        qcopy(&(*(Vec4A *)g_hero.motion.move_dir), &(*(Vec4A *)g_hero.melee_target_dir));
        hero_steer_heading(0, 0.05f, 0.2f, DEG_PER_SEC(970));
    } else {
        steer = 1;
        if (*(int *)(animation + 4) == 1 && !g_hero.anim_changing && g_hero.anim_frame > 7.0f) steer = 0;
        if (steer) hero_select_aim_target_l00(5.0f, DEG(45), DEG(45));
    }
    hero_approach_speed(PER_SEC_SQ(37), PER_SEC_SQ(28));
    if (g_hero.heading_locked) {
        if (g_hero.gravity_mode) hero_set_push_direction(((void *)g_hero.melee_target_dir));
        else hero_compute_push_direction(g_hero.attack_target_yaw);
    } else hero_compute_push_direction(99999.0f);
    if (g_hero.air_frames) hero_apply_mode_transform(((void *)g_hero.motion.velocity), ((void *)g_hero.motion.resolved_velocity_z), PER_SEC_SQ(25));
    else hero_apply_mode_transform(((void *)g_hero.motion.velocity), ((void *)g_hero.motion.velocity), PER_SEC(0.9f));
    hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
    break;
}

case HERO_STATE_WALL_BONK:
    ApproachValue(&g_hero.ground_speed, 0.0f, 0.006666667f);
    if (g_hero_flag_a) {
        vec_scale_to_length(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.pushback_dir), g_hero.ground_speed);
        if (0.0f < g_hero.ground_distance)
            hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.resolved_velocity_z), PER_SEC_SQ(25));
        else cam_set_view_space_height(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), 0.0f);
        FastVecScale(&(*(Vec4A *)g_hero.motion.move_dir), &(*(Vec4A *)g_hero.pushback_dir), -1.0f);
    } else {
        g_hero.motion.velocity[0] = FastCos(g_hero.pushback_yaw) * g_hero.ground_speed;
        g_hero.motion.velocity[1] = FastSin(g_hero.pushback_yaw) * g_hero.ground_speed;
        if (0.0f < g_hero.ground_distance) g_hero.motion.velocity[2] = g_hero.motion.resolved_velocity[2] - PER_SEC_SQ(25);
        else g_hero.motion.velocity[2] = 0.0f;
        g_hero.motion.move_yaw = FastAddRotations(g_hero.pushback_yaw, PI);
    }
    hero_steer_heading(0, 0.05f, 0.2f, DEG_PER_SEC(970));
    break;

case HERO_STATE_WALLOPER_ATTACK:
{
    s32 start, fade, mode;
    if (g_hero.heading_locked || (((s32)g_hero.melee_target))) {
        g_hero.motion.move_yaw=g_hero.attack_target_yaw;
        hero_steer_heading(0,0.05f,0.2f,DEG_PER_SEC(970));
    } else if (g_hero.state_timer<4) hero_select_aim_target_l00(11.0f,DEG(50),-1.0f);
    g_hero.target_speed=0.0f;
    start = 10;
    fade = 18;
    if (g_hero.state_timer>start && g_hero.state_timer<18) g_hero.target_speed=0.3f;
    if (g_hero.state_timer==8 && g_hero.motion.platform_speed<PER_SEC(20)) {
        moby_trail_start(g_hero.moby,((void *)g_hero.trail.pos[0]));
        moby_trail_add_copy(((void *)g_hero.trail.pos[0]),48,2,0.0f);
        moby_trail_add_copy(((void *)g_hero.trail.pos[0]),23,4,0.0f);
        moby_trail_add_copy(((void *)g_hero.trail.pos[0]),12,6,0.0f);
    }
    mode = g_hero.state_timer>fade?5:0;
    moby_trail_update(((void *)g_hero.trail.pos[0]),mode);
    if (g_hero.on_ice_ground) {
        if (g_hero.state_timer>start && g_hero.state_timer<17 && g_hero.motion.forward_speed<PER_SEC(8.5f)) {
            g_hero.motion.velocity[0]+=FastCos(g_hero.motion.rot[2])*PER_SEC(1.2f);
            g_hero.motion.velocity[1]+=FastSin(g_hero.motion.rot[2])*PER_SEC(1.2f);
            qcopy(&(*(Vec4A *)g_hero.motion.resolved_velocity_xy), &(*(Vec4A *)g_hero.motion.velocity));
        }
        hero_steer_reference_point();
    } else {
        if (g_hero.state_timer>start) hero_approach_speed(PER_SEC_SQ(190),0.025f);
        if (g_hero.heading_locked) hero_compute_push_direction(g_hero.attack_target_yaw);
        else hero_compute_push_direction(99999.0f);
    }
    {
        u8 *target;
        if (g_hero.state.current==0x1F && g_hero.state_timer>start && g_hero.state_timer<22 && (target=g_hero.items[0].moby)) {

            float angle;
            int hit;
            workspace.state_1f.impulse.x=FastCos(g_hero.motion.rot[2])*2.0f;
            workspace.state_1f.impulse.y=FastSin(g_hero.motion.rot[2])*2.0f;
            workspace.state_1f.impulse.z=1.3f;
            make_hit_descriptor(workspace.state_1f.query,g_hero.moby,0x30000,3.0f,&workspace.state_1f.impulse);
            *(float*)(workspace.state_1f.query+12)=5627.9248f;
            workspace.state_1f.query[25]=3;
            workspace.state_1f.query[24]=0;
            angle=g_hero.motion.rot[2];
            *(u16*)(workspace.state_1f.query+26)=*(u16*)(target+0xAA);
            workspace.state_1f.point.x=FastCos(angle)*0.8f;
            workspace.state_1f.point.y=FastSin(angle)*0.8f;
            workspace.state_1f.point.z=0.55f;
            FastVecAdd(&workspace.state_1f.point,&workspace.state_1f.point,((void *)g_hero.motion.pos));
            hit=coll_process_hit(&workspace.state_1f.point,0,0.8f,target,workspace.state_1f.query);
            part_emit_effects_at_nearby_mobys(target,hit);
            angle=FastAddRotations(g_hero.motion.rot[2],-DEG(50));
            workspace.state_1f.point.x=FastCos(angle)*0.8f;
            workspace.state_1f.point.y=FastSin(angle)*0.8f;
            workspace.state_1f.point.z=0.55f;
            FastVecAdd(&workspace.state_1f.point,&workspace.state_1f.point,((void *)g_hero.motion.pos));
            hit=coll_process_hit(&workspace.state_1f.point,0,0.8f,g_hero.moby,workspace.state_1f.query);
            part_emit_effects_at_nearby_mobys(target,hit);
            angle=FastAddRotations(g_hero.motion.rot[2],DEG(50));
            workspace.state_1f.point.x=FastCos(angle)*0.8f;
            workspace.state_1f.point.y=FastSin(angle)*0.8f;
            workspace.state_1f.point.z=0.55f;
            FastVecAdd(&workspace.state_1f.point,&workspace.state_1f.point,((void *)g_hero.motion.pos));
            hit=coll_process_hit(&workspace.state_1f.point,0,0.8f,target,workspace.state_1f.query);
            part_emit_effects_at_nearby_mobys(target,hit);
        }
    }
    if (g_hero.state_timer>10) hero_try_surface_push_response(3.7f,0.0f,0.35f);
    hero_slide_along_walls(1);
    if (g_hero.air_frames) { hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), ((void *)g_hero.motion.resolved_velocity), PER_SEC_SQ(22)); hero_cancel_velocity_into_wall(); break; }
    hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), PER_SEC(0.9f)); break;
}

case HERO_STATE_GLOVE_THROW:
{
    g_hero.target_speed=0.0f;
    if (g_hero.heading_locked) {
        g_hero.motion.move_yaw=g_hero.attack_target_yaw;
        qcopy(&(*(Vec4A *)g_hero.motion.move_dir), &(*(Vec4A *)g_hero.melee_target_dir));
        hero_steer_heading(0,0.04f,0.2f,DEG_PER_SEC(970));
    } else hero_select_aim_target_l00(11.0f,DEG(50),-1.0f);
    hero_approach_speed(PER_SEC_SQ(30),PER_SEC_SQ(35));
    hero_compute_push_direction(99999.0f);
    if (g_hero.air_frames) { hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.displacement), PER_SEC(0.9f)); hero_cancel_velocity_into_wall(); break; }
    hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), PER_SEC(0.9f)); break;
}

    case HERO_STATE_RUN: case HERO_STATE_WADE: {
        s32 c = 0;
        f32 k, lim, m, heading;
        if (g_hero.in_water && g_hero.water_depth < 0.25f) c = 1;
        if (g_hero.wading || c) {
            if (g_hero.motion.flat_speed > PER_SEC(1)) part_emit_hero_bow_wave(0, 2);
            if (g_hero.motion.flat_speed > PER_SEC_SQ(30)) part_emit_hero_water_drop(2, 4);
            EmitHeroRandomizedMotionEffects(5, 2, 0);
        }
        if (g_hero.locked_on == 0) {
            if (g_hero.motion.flat_speed < 0.028333336f) {
                g_hero.run_turning = 1;
                if (math_fabs(g_hero.motion.yaw_error) > DEG(120) && g_hero.stick_magnitude == 1.0f) g_hero.run_quick_turn = 1;
            }
            heading = ReadPadFloatHistory(1);
            if (FastDiffRots(heading, ReadPadFloatHistory(7)) > DEG(110) && math_fabs(g_hero.motion.yaw_error) > DEG(70) && g_hero.stick_magnitude == 1.0f) {
                g_hero.run_quick_turn = 1;
                g_hero.run_turning = 1;
            }
            if (math_fabs(g_hero.motion.yaw_error) < DEG(5)) g_hero.run_turning = 0;
        }
        if (g_hero.run_quick_turn && math_fabs(g_hero.motion.yaw_error) < DEG(4)) g_hero.run_quick_turn = 0;
        if (g_hero.stick_magnitude < 0.2f) {
            if (g_hero.run_dir_held) g_hero.run_quick_turn = 1;
            g_hero.target_speed = 0.0f;
            qcopy(&(*g_hero.motion.move_dir), &(*g_hero.run_start_dir));
            g_hero.motion.move_yaw = g_hero.run_yaw;
        } else {
            hero_update_target_speed();
            if (hero_slot_item_id(0) == ITEM_WRENCH && (g_hero.raw_stick_magnitude == 1.0f || g_hero.run_dir_held) && !g_hero.item_anim_held) {
                qcopy(&(*g_hero.run_start_dir), &(*g_hero.motion.move_dir));
                g_hero.run_dir_held = 1;
                g_hero.run_yaw = g_hero.motion.move_yaw;
            } else {
                qcopy(&(*g_hero.run_start_dir), g_hero.rot_matrix);
                g_hero.run_yaw = g_hero.motion.rot[2];
            }
        }
        if (g_hero.impulse_speed > 0.0f) {
            Vec4 *impulse = &(*g_hero.move_impulse);
            hero_build_move_impulse(0.7f, 0.0f);
            workspace.mine.s00.q = impulse->q;
            g_hero.target_speed += hero_get_speed_along_forward(&workspace.mine.s00);
            if (g_hero.target_speed < PER_SEC_SQ(42)) g_hero.target_speed = PER_SEC_SQ(42);
            vec_clear_128(impulse);

        }
        k = 1.0f;
        if (g_hero.locked_on) {
            hero_update_turn_from_anim();
        } else {
            g_hero.lock_yaw = g_hero.motion.rot[2];
            qcopy(&(*g_hero.lock_dir), g_hero.rot_matrix);
            if (g_hero.state.step == 1 && !g_hero.run_quick_turn && !g_hero.item_anim_held) {
                hero_steer_heading(0, 0.02f, 0.17f, PER_SEC(DEG(570)));
            } else {
                f32 turn = math_fabs(g_hero.motion.yaw_error);
                if ((g_hero.stick_magnitude < 0.9f || (g_hero.item_anim_held && !g_hero.run_quick_turn)) && turn > DEG(45)) k = 0.0f;
                hero_set_turn_rates();
            }
        }
        hero_apply_mode_pose_offsets();
        UpdateHeroLeanAndSwayParameters();
        if (g_hero.run_quick_turn) {
            f32 cap = PER_SEC_SQ(357) - math_fabs(g_hero.motion.yaw_error) * 0.029178405f;
            if (cap < 0.0f) cap = 0.0f;
            if (cap < g_hero.target_speed) g_hero.target_speed = cap;
        }
        m = k * 0.005f;
        lim = PER_SEC_SQ(20);
        if (g_hero.run_quick_turn) {
            f32 scale = DEG(150) - g_hero.motion.yaw_error;
            if (scale > 1.0f) scale = 1.0f;
            if (scale < 0.2f) scale = 0.2f;
            g_hero.target_speed *= scale;
            lim = PER_SEC_SQ(17);
        }
        {
        f32 angle = math_fabs(g_hero.motion.yaw_error);
        if (g_hero.stick_magnitude < 0.75f && angle > DEG(35)) {
            f32 slow = 1.0f - angle * 0.4f;
            if (slow < 0.0f) slow = 0.0f;
            g_hero.target_speed *= slow;
        }
        }
        hero_approach_speed(m, lim);
        if (g_hero.run_turning || g_hero.locked_on) {
            if (!g_hero.gravity_mode) {
                if (g_hero.locked_on) hero_compute_push_direction(g_hero.lock_yaw);
                else hero_compute_push_direction(g_hero.motion.move_yaw);
            } else {
                if (g_hero.locked_on) hero_set_push_direction(&(*g_hero.lock_dir));
                else hero_set_push_direction(&(*g_hero.motion.move_dir));
            }
        } else {
            hero_compute_push_direction(99999.0f);
        }
        hero_slide_along_walls(1);
        if (g_hero.carried_timer) hero_try_surface_push_response(5.0f, 0.2f, 0.35f);
        if (g_hero.air_frames) {
            hero_apply_mode_transform(&(*g_hero.motion.velocity), &(*g_hero.motion.resolved_velocity_z), PER_SEC_SQ(25));
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform(&(*g_hero.motion.velocity), &(*g_hero.motion.velocity), PER_SEC(0.9f));
        }
        break;
    }

case HERO_STATE_CHARGE_BOOTS:
{

    float turn, shape;
    s32 hits, i;
    snd_update_slot_object(4, g_hero.moby, 13);
    hero_resolve_stick_direction(1.0f, 0);
    g_hero.target_speed = PER_SEC(11.5f);
    pad_clamp_stick_to_unit_range(&workspace.state_7b.local, &(*(Vec4A *)g_hero.swim_stick), 0.17f);
    { float t = workspace.state_7b.local.x * DEG_PER_SEC(70); turn = g_hero.stick_magnitude * t; }
    if (g_hero_flag_a == 0 && g_hero.state_timer < 60) {
        turn = turn * 0.1f;
        g_hero.target_speed = 0.5f;
    }
    if (0.2f < g_hero.stick_magnitude) hero_rotate_matrix(0.0f, 0.0f, turn);
    hero_approach_speed(PER_SEC_SQ(100), PER_SEC_SQ(15));
    hero_compute_push_direction(99999.0f);
    if (g_hero_flag_a) {
        qcopy(&workspace.state_7b.target_position, &(*(Vec4A *)g_hero.ground_point));
        hero_apply_mode_transform_reversed(&workspace.state_7b.target_position, &workspace.state_7b.target_position, 0.17f);
        vec_spring_to_target(&(*(Vec4A *)g_hero.motion.pos), &workspace.state_7b.target_position, g_hero.swim_pos_vel,
                     0.04f, 0.3f, 0.125f);
    } else {
        math_spring_float_to_goal(&g_hero.motion.pos[2], g_hero.swim_pos_vel, g_hero.ground_z + 0.17f,
                     0.04f, 0.3f, 0.125f);
    }
    FastVecScale(&workspace.state_7b.target_position, &(*(Vec4A *)g_hero.motion.displacement), 3.0f);
    FastVecAdd(&workspace.state_7b.target_position, &workspace.state_7b.target_position, &(*(Vec4A *)g_hero.motion.body_center));
    hits = coll_process_hit(&workspace.state_7b.target_position, 0, 0.57f, g_hero.moby, 0);
    if (hits != 0) {
        FastVecScale(&workspace.state_7b.impulse, &(*(Vec4A *)g_hero.motion.displacement), 7.0f);
        for (i = 0; i < hits; ++i) {
            if (moby_is_in_special_class_range(g_hit_moby_list_l22[i]) != 0)
                moby_queue_hit(g_hit_moby_list_l22[i], g_hero.moby, 0x10000,
                             &(*(Vec4A *)g_hero.motion.pos), &workspace.state_7b.impulse, 1.0f);
        }
    }
    hero_set_base_joint_limits(0.017f, 0.3f);
    hero_set_head_base_joint_limits(0.025f, 0.3f);
    hero_set_head_joint_limits(0.03f, 0.27f);
    shape = turn * 27.0f;
    if (1.7f < shape) shape = 1.7f;
    else if (shape < -1.7f) shape = -1.7f;
    g_hero_joint_eases_l22[HERO_JOINT_BASE].rot_target.f[0] = -shape;
    g_hero_joint_eases_l22[HERO_JOINT_HEAD].rot_target.f[2] = shape * 0.5f;
    g_hero_joint_eases_l22[HERO_JOINT_HEAD_BASE].rot_target.f[2] = shape * 0.5f;
    break;
}

    case HERO_STATE_ICE_RUN:
        hero_steer_reference_point();
        hero_set_base_joint_limits(0.04f, 0.2f);
        hero_set_neck_joint_limits(0.04f, 0.2f);
        hero_set_head_base_joint_limits(0.04f, 0.2f);
        hero_set_head_joint_limits(0.02f, 0.2f);
        if (entry_object->next_seq == 0x37) {
            f32 t = g_hero.motion.yaw_error;
            if (t > 1.4f) t = 1.4f;
            else if (t < -1.4f) t = -1.4f;
            g_hero_joint_eases_l22[HERO_JOINT_BASE].rot_target.f[0] = t * -0.14f;
            g_hero_joint_eases_l22[HERO_JOINT_NECK].rot_target.f[2] = t * 0.3f;
            g_hero_joint_eases_l22[HERO_JOINT_HEAD_BASE].rot_target.f[0] = t * -0.22f;
            g_hero_joint_eases_l22[HERO_JOINT_HEAD].rot_target.f[2] = t * 0.4f;
            g_hero_joint_eases_l22[HERO_JOINT_HEAD].rot_target.f[1] = math_fabs(t) * -0.09f;
            g_hero_joint_eases_l22[HERO_JOINT_HEAD].rot_target.f[0] = math_fabs(t) * 0.08f;
        } else if (entry_object->next_seq == 0x66) {
            f32 dir = FastAddRotations(fast_subtract_rotations(fast_arc_tan(g_hero.motion.displacement[0], g_hero.motion.displacement[1]), g_hero.motion.rot[2]), PI);
            f32 k = g_hero.motion.flat_speed * DEG(400);
            if (k > DEG(25)) k = DEG(25);
            {
            f32 forward = FastCos(dir) * k;
            f32 side = -FastSin(dir) * k;
            g_hero_joint_eases_l22[HERO_JOINT_NECK].rot_target.f[1] = forward;
            g_hero_joint_eases_l22[HERO_JOINT_NECK].rot_target.f[0] = side;
            }
        }
        if (g_hero.air_frames) {
            hero_apply_mode_transform(&(*g_hero.motion.velocity), &(*g_hero.motion.displacement), PER_SEC_SQ(25));
        } else {
            g_hero.motion.velocity[2] = 0.0f;
            hero_apply_mode_transform(&(*g_hero.motion.velocity), &(*g_hero.motion.velocity), PER_SEC(2.5f));
        }
        break;

    case HERO_STATE_SLIDE: {
        f32 prev, d, t;
        if (g_current_map_index == LEVEL_ARANOS_TUTORIAL || (g_current_map_index == LEVEL_OOZLA && PH_D1 == 0)) snd_update_slot_object(2, g_hero.moby, 0x13);
        if ((u32)g_current_map_index < 2) {
            EmitHeroRandomizedMotionEffects(4, 2, 1);
        } else {
            EmitHeroRandomizedMotionEffects(4, 2, 0);
            workspace.mine.s00.f[0] = g_hero.motion.pos[0] + math_random_float_range(-0.25f, 0.25f);
            workspace.mine.s00.f[1] = g_hero.motion.pos[1] + math_random_float_range(-0.25f, 0.25f);
            workspace.mine.s00.f[2] = g_hero.motion.pos[2] + math_random_float_range(-0.1f, 0.4f);
            FastVecScale(&workspace.mine.s10, &(*g_hero.motion.displacement), 0.9f);
            workspace.mine.s10.f[0] += math_random_float_range(-PER_SEC_SQ(42), PER_SEC_SQ(42));
            workspace.mine.s10.f[1] += math_random_float_range(-PER_SEC_SQ(42), PER_SEC_SQ(42));
            workspace.mine.s10.f[2] += math_random_float_range(PER_SEC(1), PER_SEC(2));
            part_spawn_two_point_effect(&workspace.mine.s00, &workspace.mine.s10, math_random_float_range(37800.0f, 75600.0f));
        }
        g_hero.motion.move_yaw = g_hero.slide_yaw;
        prev = g_hero.motion.rot[2];
        hero_steer_heading(0, 0.033f, 0.3f, PER_SEC(DEG(240)));
        d = FastDiffRots(g_hero.motion.rot[2], prev);
        vec_clear_128(&(*g_hero.motion.velocity));
        hero_shrink_vector_by_amount(PER_SEC_SQ(7));
        g_hero.motion.velocity[2] = g_hero.motion.displacement[2] - PER_SEC_SQ(50);
        if (g_hero.motion.velocity[2] > -PER_SEC_SQ(40)) g_hero.motion.velocity[2] = -PER_SEC_SQ(40);
        if (d > PER_SEC(DEG(80))) d = PER_SEC(DEG(80));
        t = d * 9.0f;
        math_approach_with_velocity(g_hero.motion.rot, t * 0.5f, &g_hero.roll_spring_velocity, 0.007f, 0.17f, DEG_PER_SEC(70), 0);
        math_approach_with_velocity(&g_hero.motion.rot[1], -g_hero.slide_pitch, &g_hero.slide_pitch_vel, 0.035f, 0.3f, DEG_PER_SEC(110), 0);
        hero_set_neck_joint_limits(0.009f, 0.22f);
        hero_set_head_base_joint_limits(0.04f, 0.2f);
        hero_set_head_joint_limits(0.02f, 0.2f);
        g_hero_joint_eases_l22[HERO_JOINT_NECK].rot_target.f[2] = t * 2.1f;
        g_hero_joint_eases_l22[HERO_JOINT_NECK].rot_target.f[0] = t * 3.5f;
        break;
    }

case HERO_STATE_GRIND: case HERO_STATE_GRIND_JUMP: case HERO_STATE_GRIND_RAIL_TRANSFER: case HERO_STATE_GRIND_ATTACK: case HERO_STATE_GRIND_HURT:
{

    int type_allows_pose,pose_available,height_jump,configuration;
    if ((u32)((g_hero.state.current)-0x28)>=2 && g_hero.state.current!=0x3E) snd_update_slot_object(0,g_hero.moby,0);
    else {
        int slot=g_hero.sound_slots[0];
        if (slot!=-1 && (void *)g_sound_state.voices[slot].moby==g_hero.moby &&
            g_sound_state.voices[slot].state) snd_stop_voice(slot);
        g_hero.sound_slots[0]=-1;
    }
    if (g_hero.state.current==0x27 || g_hero.state.current==0x2A) {

        float angle;
        float magnitude;
        qcopy(&workspace.state_27.first, &(*(Vec4A *)g_hero.motion.pos));
        angle=math_random_signed_float_range(0.0f,DEG(30));
        angle=FastAddRotations(g_hero.rail_dir_yaw,angle);
        magnitude=math_random_float_range(PER_SEC(4),PER_SEC(7));
        workspace.state_27.second.x=FastCos(angle)*magnitude;
        workspace.state_27.second.y=FastSin(angle)*magnitude;
        workspace.state_27.second.z=0.0f;
        workspace.state_27.second.z=math_random_float_range(PER_SEC(3),PER_SEC(5));
        workspace.state_27.second.w=-PER_SEC_SQ(30);
        part_spawn_white_flash(&workspace.state_27.first,&workspace.state_27.second,0,-1.0f);
    }
    configuration=(&g_weapon_table_l22[g_item_slot_to_record[g_hero.items[0].item_id]])->hold_type;
    type_allows_pose=configuration!=0;
    if (g_hero.items[0].item_id==13) type_allows_pose=0;
    pose_available=0;
    if (type_allows_pose) pose_available=g_hero.item_anim_held!=0;
    find_nearest_path_point(g_hero.rail_spline,((void *)g_hero.motion.pos),((void *)g_hero.rail_point),((void *)&g_hero.rail_segment),((void *)&g_hero.rail_seg_frac),g_hero.rail_spline_loops,999.0f,2.0f,2.5f);
    if (g_hero.rail_switching)
        find_nearest_path_point(g_hero.transfer_from_spline,((void *)g_hero.motion.pos),((void *)g_hero.prev_rail_point),((void *)&g_hero.prev_rail_segment),((void *)&g_hero.prev_rail_seg_frac),g_hero.transfer_from_loops,999.0f,2.0f,2.5f);
    height_jump=0;
    if (g_hero.ground_distance>1.0699999f && g_hero.state.current!=0x28 && g_hero.state.current!=0x3E && !g_hero.rail_switching)
        height_jump=g_hero.control_mode_timer>30;
    if (height_jump) ++g_hero.rail_drop_frames; else g_hero.rail_drop_frames=0;
    if ((g_hero.rail_off_frames && ++g_hero.rail_off_frames) || height_jump) {
        qcopy(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.resolved_velocity));
        if ((u32)((g_hero.state.current)-0x28)<2) { ApplyHeroGravityAndJumpMotion();break; }
        if (PH_G1(((void *)g_hero.motion.velocity)) < PER_SEC(2.5f)) {
            PH_G2(((void *)&g_hero.ground_speed), PER_SEC(4), PER_SEC_SQ(40));
            g_hero.motion.velocity[0]=PH_G3(g_hero.rail_dir_yaw)*g_hero.ground_speed;
            g_hero.motion.velocity[1]=PH_G4(g_hero.rail_dir_yaw)*g_hero.ground_speed;
        }
        g_hero.motion.velocity[2]-=PER_SEC_SQ(22);

        break;
    } else {
        float path_step=(float)g_hero.grind_direction;
        float path_speed=g_hero.grind_speed*path_step;
        if (g_hero.state.current==0x3E) path_speed=g_hero.grind_recoil_speed*path_step;
        Spline_AdvanceByDistance(g_hero.rail_spline,&workspace.state_27.first,((void *)&g_hero.rail_segment),((void *)&g_hero.rail_seg_frac),path_speed,g_hero.rail_spline_loops);
        if (g_hero.rail_switching)
            Spline_AdvanceByDistance(g_hero.transfer_from_spline,&workspace.state_27.second,((void *)&g_hero.prev_rail_segment),((void *)&g_hero.prev_rail_seg_frac),path_speed,g_hero.transfer_from_loops);
        if (g_hero.control_mode_timer>90) {
            int segment,hit_a,hit_b;
            float weight,heading;
            path_speed=g_hero.motion.full_speed;path_speed*=30.0f;
            qcopy(&workspace.state_27.u.p.probe_a, &(*(Vec4A *)g_hero.motion.pos));
            segment=g_hero.rail_segment;weight=g_hero.rail_seg_frac;
            hit_a=Spline_AdvanceByDistance(g_hero.rail_spline,&workspace.state_27.u.p.probe_a,&segment,&weight,path_speed,g_hero.rail_spline_loops);
            qcopy(&workspace.state_27.u.p.probe_b, &(*(Vec4A *)g_hero.motion.pos));
            segment=g_hero.rail_segment;weight=g_hero.rail_seg_frac;
            hit_b=Spline_AdvanceByDistance(g_hero.rail_spline,&workspace.state_27.u.p.probe_b,&segment,&weight,path_speed+0.1f,g_hero.rail_spline_loops);
            if ((!(hit_a | hit_b) || g_hero.rail_spline_loops) && g_hero.state.current==0x27) {
                heading=fast_arc_tan(workspace.state_27.u.p.probe_b.x-workspace.state_27.u.p.probe_a.x,workspace.state_27.u.p.probe_b.y-workspace.state_27.u.p.probe_a.y);
                heading=fast_subtract_rotations(g_hero.rail_dir_yaw,heading)*0.47f;
                if (heading>DEG(45)) heading=DEG(45);
                if (heading< -DEG(45)) heading=-DEG(45);
                hero_set_base_joint_limits(0.03f,0.2f);
                if (g_hero.grind_anim_variant) g_hero_joint_eases_l22[HERO_JOINT_BASE].rot_target.f[1]=-heading;
                else g_hero_joint_eases_l22[HERO_JOINT_BASE].rot_target.f[1]=heading;
            }
        }
        if (g_hero.state.current!=0x28 && g_hero.state.current!=0x3E && g_hero.state.current!=0x29) {
            float horizontal=vec_length_xy(((void *)g_hero.motion.displacement));
            g_hero_joint_eases_l22[HERO_JOINT_BASE].rot_target.f[0]=fast_arc_tan(horizontal,g_hero.motion.displacement[2]);
        }
        if (type_allows_pose) {
            u8 *pose_hero=&g_hero;
            float pose_scale=0.3f;
            hero_set_head_joint_limits(0.017f,0.3f);
            hero_set_neck_joint_limits(0.027f,pose_scale);
            hero_set_head_base_joint_limits(0.027f,pose_scale);
            if (g_hero.grind_look_moby) {
                float angle,side_scale;
                FastVecSub(&workspace.state_27.u.d.displacement,g_hero.grind_look_moby->position,g_hero.motion.pos);
                matrix_mul_vec3(&workspace.state_27.u.d.displacement,&workspace.state_27.u.d.displacement,g_hero.inv_rot_matrix);
                angle=fast_arc_tan(workspace.state_27.u.d.displacement.x,workspace.state_27.u.d.displacement.y);
                if (((u8 *)g_hero.moby)[0x42]==0x31) {
                    angle=fast_subtract_rotations(angle,DEG(90));side_scale=0.2f;
                } else {
                    angle=fast_subtract_rotations(angle,-DEG(90));side_scale=0.5f;
                }
                g_hero_joint_eases_l22[HERO_JOINT_HEAD_BASE].rot_target.f[2]=angle*side_scale;
                g_hero_joint_eases_l22[HERO_JOINT_HEAD].rot_target.f[2]=angle*pose_scale;
            } else {
                u8 action=((u8 *)g_hero.moby)[0x43];
                float angular_base,pose;
                if (action!=0x31 && ((u8 *)g_hero.moby)[0x43]==0x48) {

                    pose_scale=0.5f;
                    pose=FastAddRotations(DEG(8),g_hero.rail_lean);
                    angular_base=-DEG(4);
                    g_hero_joint_eases_l22[HERO_JOINT_HEAD].rot_target.f[2]=pose;
                    g_hero_joint_eases_l22[HERO_JOINT_NECK].rot_target.f[2]=FastAddRotations(angular_base,g_hero.rail_lean*pose_scale);
                    g_hero_joint_eases_l22[HERO_JOINT_HEAD_BASE].rot_target.f[2]=FastAddRotations(angular_base,g_hero.rail_lean*pose_scale);
                } else if (action==0x31 || action==0x47) {
                    pose_scale=0.58823526f;
                    pose=FastAddRotations(-DEG(47),FLD(pose_hero, float, 0x6A0));
                    angular_base=DEG(42);
                    g_hero_joint_eases_l22[HERO_JOINT_HEAD].rot_target.f[2]=pose;
                    g_hero_joint_eases_l22[HERO_JOINT_NECK].rot_target.f[2]=FastAddRotations(angular_base,FLD(pose_hero, float, 0x6A0)*pose_scale);
                    g_hero_joint_eases_l22[HERO_JOINT_HEAD_BASE].rot_target.f[2]=FastAddRotations(angular_base,FLD(pose_hero, float, 0x6A0)*pose_scale);
                }
            }
        }
        {
            int next_index=path_advance_index(g_hero.rail_spline,g_hero.rail_segment,g_hero.grind_direction,g_hero.rail_spline_loops);
            float distance;
            FastVecSub(&workspace.state_27.u.d.displacement,(u8*)g_hero.rail_spline+(next_index*16+16),&workspace.state_27.first);
            distance=FastVecLength(&workspace.state_27.u.d.displacement);
            if (distance<0.001f) {
                if (g_hero.rail_segment==next_index) { g_hero.rail_off_frames=1;break; }
            } else {
                g_hero.rail_dir_yaw=fast_arc_tan(workspace.state_27.u.d.displacement.x,workspace.state_27.u.d.displacement.y);
                g_hero.rail_pitch=fast_arc_tan(vec_length_xy(&workspace.state_27.u.d.displacement),workspace.state_27.u.d.displacement.z);
            }
        }
        g_hero.motion.move_yaw=FastAddRotations(g_hero.rail_dir_yaw,g_hero.grind_yaw_offset);
        hero_steer_heading(0,0.015f,0.15f,PER_SEC(DEG(360)));
        if (((u32)((g_hero.state.current)-0x28)<2 && !g_hero.frames_since_landing) || g_hero.state.current==0x3E) {
            if (g_hero.rail_gap_jump) {
                float desired=fast_arc_tan(g_hero.jump_target_pos[0]-g_hero.motion.pos[0],g_hero.jump_target_pos[1]-g_hero.motion.pos[1]);
                if (FastDiffRots(g_hero.motion.rot[2],desired)<DEG(90)) {
                    g_hero.motion.move_yaw=desired;
                    hero_steer_heading(0,0.04f,0.2f,PER_SEC(DEG(360)));
                }
            }
            if (g_hero.rail_switching && g_hero.rail_transfer_frames<49) {
                float fraction;
                FastVecSub(&workspace.state_27.u.d.displacement,&workspace.state_27.first,&workspace.state_27.second);
                ++g_hero.rail_transfer_frames;
                fraction=(float)g_hero.rail_transfer_frames*PER_SEC_SQ(75);
                FastVecScale(&workspace.state_27.u.d.displacement,&workspace.state_27.u.d.displacement,fraction);
                fraction=(float)((g_hero.rail_transfer_frames)-1)*PER_SEC_SQ(75);
                FastVecSub(&workspace.state_27.u.d.previous_step,&workspace.state_27.first,&workspace.state_27.second);
                FastVecScale(&workspace.state_27.u.d.previous_step,&workspace.state_27.u.d.previous_step,fraction);
                g_hero.motion.pos[2]+=workspace.state_27.u.d.displacement.z-workspace.state_27.u.d.previous_step.z;
                FastVecAdd(&workspace.state_27.u.d.previous_step,&workspace.state_27.second,&workspace.state_27.u.d.displacement);
                FastVecSub(&workspace.state_27.u.d.displacement,&workspace.state_27.u.d.previous_step,((void *)g_hero.motion.pos));
                g_hero.motion.velocity[0]=workspace.state_27.u.d.displacement.x;g_hero.motion.velocity[1]=workspace.state_27.u.d.displacement.y;
                FastVecSub(&workspace.state_27.u.d.displacement,&workspace.state_27.first,((void *)g_hero.rail_point));
                g_hero.motion.pos[2]+=workspace.state_27.u.d.displacement.z;
                if (g_hero.motion.pos[2]<g_hero.rail_point[2] && g_hero.rail_transfer_frames<49 && g_hero.motion.pos[2]<g_hero.rail_point[2]) g_hero.motion.pos[2]=g_hero.rail_point[2];
            } else {
                FastVecSub(&workspace.state_27.u.d.displacement,&workspace.state_27.first,((void *)g_hero.rail_point));
                g_hero.motion.velocity[0]=workspace.state_27.u.d.displacement.x;
                g_hero.motion.pos[2]+=workspace.state_27.u.d.displacement.z;
                g_hero.motion.velocity[1]=workspace.state_27.u.d.displacement.y;
                FastVecSub(&workspace.state_27.u.d.previous_step,((void *)g_hero.rail_point),((void *)g_hero.motion.pos));
                workspace.state_27.u.d.previous_step.z=0.0f;
                if (FastVecLength(&workspace.state_27.u.d.previous_step)>PER_SEC(1))
                    vec_scale_to_length(&workspace.state_27.u.d.previous_step,&workspace.state_27.u.d.previous_step,PER_SEC(1));
                g_hero.motion.pos[0]+=workspace.state_27.u.d.previous_step.x;
                g_hero.motion.pos[1]+=workspace.state_27.u.d.previous_step.y;
            }
            if (g_hero.state.current==0x3E) g_hero.motion.velocity[2]-=PER_SEC_SQ(23);
            else ApplyHeroGravityAndJumpMotion();
        } else {
            float steering,slope,speed_adjustment,negative_distance,distance;
            int segment;float weight;
            g_hero.rail_switching=0;
            steering=0.0f;
            if (g_hero.stick_magnitude>0.2f && pose_available) {
                hero_resolve_stick_direction(1.0f, 0);
                steering=fast_subtract_rotations(g_hero.motion.move_yaw,g_hero.rail_dir_yaw);
                if (steering>DEG(45)) steering=DEG(45);
                else if (steering< -DEG(45)) steering=-DEG(45);
            }

            math_approach_with_velocity(((void *)&g_hero.rail_lean),steering,((void *)&g_hero.grind_lean_vel),0.015f,0.3f,0.0f, 0);
            ApproachValue(((void *)&g_hero.grind_base_speed),PER_SEC(12),PER_SEC_SQ(15));
            segment=g_hero.rail_segment;weight=g_hero.rail_seg_frac;
            qcopy(&workspace.state_27.u.p.probe_a, &(*(Vec4A *)g_hero.motion.pos));
            Spline_AdvanceByDistance(g_hero.rail_spline,&workspace.state_27.u.p.probe_a,&segment,&weight,0.3f,g_hero.rail_spline_loops);
            slope=fast_arc_tan(vec_distance_xy(((void *)g_hero.rail_point),&workspace.state_27.u.p.probe_a),workspace.state_27.u.p.probe_a.z-g_hero.rail_point[2]);
            if (slope>0.0f) {
                speed_adjustment=slope*-0.07957746f;
                if (slope>DEG_PER_SEC(900)) g_hero.grind_pose=0;
                else if (slope<DEG(8) && g_hero.grind_pose==0) g_hero.grind_pose=-1;
            } else {
                speed_adjustment=-slope*0.38197184f;
                if (slope< -DEG(11)) g_hero.grind_pose=1;
                else if (slope> -DEG(7) && g_hero.grind_pose==1) g_hero.grind_pose=-1;
            }
            if (g_hero.grind_slope_speed<speed_adjustment) ApproachValue(((void *)&g_hero.grind_slope_speed),speed_adjustment,PER_SEC_SQ(8));
            else ApproachValue(((void *)&g_hero.grind_slope_speed),speed_adjustment,PER_SEC_SQ(2));
            if (g_hero.grind_slope_speed>PER_SEC(12)) g_hero.grind_slope_speed=PER_SEC(12);
            if (g_hero.grind_slope_speed< -PER_SEC(2.5f)) g_hero.grind_slope_speed=-PER_SEC(2.5f);
            g_hero.grind_speed=g_hero.grind_base_speed+g_hero.grind_slope_speed;
            if (g_hero.grind_speed<0.0f) g_hero.grind_speed=0.0f;
            FastVecSub(((void *)g_hero.motion.velocity),&workspace.state_27.first,((void *)g_hero.rail_point));
            FastVecSub(&workspace.state_27.u.d.displacement,((void *)g_hero.rail_point),((void *)g_hero.motion.pos));
            negative_distance=-FastVecLength(&workspace.state_27.u.d.displacement);
            math_spring_float_to_goal(&negative_distance,((void *)&g_hero.rail_pull_speed),0.0f,0.03f,0.3f,PER_SEC(7));
            distance=FastVecLength(&workspace.state_27.u.d.displacement);
            if (distance<g_hero.rail_pull_speed) g_hero.rail_pull_speed=distance;
            if (g_hero.rail_pull_speed<distance) vec_scale_to_length(&workspace.state_27.u.d.displacement,&workspace.state_27.u.d.displacement,g_hero.rail_pull_speed);
            FastVecAdd(((void *)g_hero.motion.pos),((void *)g_hero.motion.pos),&workspace.state_27.u.d.displacement);
            if (g_hero.motion.pos[2]<g_hero.rail_point[2] && g_hero.ground_distance<1.0f && g_hero.motion.pos[2]<g_hero.rail_point[2])
                g_hero.motion.pos[2]=g_hero.rail_point[2];
        }
        if (g_hero.state.current==0x2A && g_hero.state_timer<20) {

            float angle=math_random_signed_float_range(DEG(20),DEG(35));
            angle=FastAddRotations(g_hero.rail_dir_yaw,angle);
            workspace.state_27.direction.x=FastCos(angle);workspace.state_27.direction.y=FastSin(angle);workspace.state_27.direction.z=0.0f;
            make_hit_descriptor(workspace.state_27.u.query,g_hero.moby,0x10000,1.0f,&workspace.state_27.direction);
            qcopy(&workspace.state_27.position, &(*(Vec4A *)g_hero.motion.pos));workspace.state_27.position.z+=0.6f;
            coll_process_hit(&workspace.state_27.position,0x10,1.0f,g_hero.moby,workspace.state_27.u.query);
        }
        break;
    }
}

case HERO_STATE_ZIPLINE:
{

    float angle, radius, distance, vertical_error;
    s32 next_index;
    hero_get_overhead_hand_pos(&workspace.state_71.reference_position);
    if (g_hero.moby->next_seq == 0x5f) {
        snd_update_slot_object(0, g_hero.moby, 0);
        if ((g_frame_counter_l22 & 1) != 0) {
            qcopy(&workspace.state_71.particle_position, &workspace.state_71.reference_position); /* lq/sq at 002C524C */
            FastVecScale(&workspace.state_71.particle_velocity, &*(Vec4A *)g_hero.motion.displacement, 0.4f);
            angle = math_random_signed_float_range(0.0f, DEG(30));
            angle = FastAddRotations(g_hero.grab_rail_yaw, angle);
            radius = math_random_float_range(0.0f, PER_SEC(4));
            workspace.state_71.particle_velocity.x = workspace.state_71.particle_velocity.x + FastCos(angle) * radius;
            workspace.state_71.particle_velocity.y = workspace.state_71.particle_velocity.y + FastSin(angle) * radius;
            workspace.state_71.particle_velocity.z = math_random_float_range(PER_SEC(3), PER_SEC(5));
            workspace.state_71.particle_velocity.w = -PER_SEC_SQ(35);
            part_spawn_white_flash(&workspace.state_71.particle_position, &workspace.state_71.particle_velocity, 0, -1.0f);
        }
    }
    find_nearest_path_point(g_hero.zipline_spline, &workspace.state_71.reference_position, &*(Vec4A *)g_hero.grab_rail_point,
                       &g_hero.zipline_segment, &g_hero.zipline_seg_frac, g_hero.zipline_loops,
                       999.0f, 8.0f, 2.5f);
    if (g_hero.zipline_end_frames != 0) {
        qcopy_nc(&*(Vec4A *)g_hero.motion.velocity, &*(Vec4A *)g_hero.motion.resolved_velocity);
        g_hero.zipline_end_frames = g_hero.zipline_end_frames + 1;
        g_hero.motion.velocity[2] = g_hero.motion.velocity[2] - PER_SEC_SQ(22);
        break;
    }
    Spline_AdvanceByDistance(g_hero.zipline_spline, &workspace.state_71.particle_position, &g_hero.zipline_segment,
                       &g_hero.zipline_seg_frac, g_hero.zipline_speed, g_hero.zipline_loops);
    next_index = path_advance_index(g_hero.zipline_spline, g_hero.zipline_segment, 1, g_hero.zipline_loops);
    FastVecSub(&workspace.state_71.particle_velocity, ((u8 *)g_hero.zipline_spline) + 0x10 + next_index * 0x10, &workspace.state_71.particle_position);
    if (FastVecLength(&workspace.state_71.particle_velocity) < 0.001f) {
        if (g_hero.zipline_segment == next_index) {
            g_hero.zipline_end_frames = 1;
            break;
        }
    } else {
        g_hero.grab_rail_yaw = fast_arc_tan(workspace.state_71.particle_velocity.x, workspace.state_71.particle_velocity.y);
        distance = vec_length_xy(&workspace.state_71.particle_velocity);
        g_hero.zipline_pitch = fast_arc_tan(distance, workspace.state_71.particle_velocity.z);
    }
    g_hero.motion.move_yaw = g_hero.grab_rail_yaw;
    hero_steer_heading(0, 0.018f, 0.2f, DEG_PER_SEC(370));
    ApproachValue(&g_hero.zipline_speed, PER_SEC(14), 0.0025f);
    FastVecSub(&*(Vec4A *)g_hero.motion.velocity, &workspace.state_71.particle_position, &*(Vec4A *)g_hero.grab_rail_point);
    FastVecSub(&workspace.state_71.particle_velocity, &*(Vec4A *)g_hero.grab_rail_point, &workspace.state_71.reference_position);
    vertical_error = -FastVecLength(&workspace.state_71.particle_velocity);
    math_spring_float_to_goal(&vertical_error, &g_hero.zipline_pull_speed, 0.0f,
                 0.05f, 0.3f, PER_SEC(10));
    distance = FastVecLength(&workspace.state_71.particle_velocity);
    if (distance < g_hero.zipline_pull_speed) g_hero.zipline_pull_speed = distance;
    if (g_hero.zipline_pull_speed < distance)
        vec_scale_to_length(&workspace.state_71.particle_velocity, &workspace.state_71.particle_velocity, g_hero.zipline_pull_speed);
    FastVecAdd(&*(Vec4A *)g_hero.motion.pos, &*(Vec4A *)g_hero.motion.pos, &workspace.state_71.particle_velocity);
    break;
}

case HERO_STATE_LEDGE_HANG_ENTRY: case HERO_STATE_LEDGE_HANG:
    FastVecSub(((void *)g_hero.motion.move_dir), ((void *)g_hero.ledge_hang_pos), ((void *)g_hero.ledge_pull_pos));
    g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
    hero_steer_heading(0, 0.04f, 0.2f, PER_SEC(DEG(360)));
    if (g_hero.gravity_mode != 2) StepAngleTowardTarget(((void *)&g_hero.motion.rot[1]), 0, 0.0f, DEG_PER_SEC(270));
    FastVecSub(((void *)g_hero.motion.velocity), ((void *)g_hero.ledge_pull_pos), ((void *)g_hero.motion.pos));
    vec_clamp_length(((void *)g_hero.motion.velocity), PER_SEC(4));
    ApproachValue(((void *)&g_hero.ledge_smoothed_z),g_hero.motion.pos[2],PER_SEC(3));
    break;

case HERO_STATE_CLANK_LEDGE_HANG_ENTRY: case HERO_STATE_CLANK_LEDGE_HANG:
    FastVecSub(((void *)g_hero.motion.move_dir),((void *)g_hero.ledge_hang_pos),((void *)g_hero.ledge_pull_pos));
    g_hero.motion.move_yaw=fast_arc_tan(g_hero.motion.move_dir[0],g_hero.motion.move_dir[1]);
    hero_steer_heading(0,0.02f,0.2f,DEG_PER_SEC(270));
    FastVecSub(((void *)g_hero.motion.velocity),((void *)g_hero.ledge_pull_pos),((void *)g_hero.motion.pos));vec_clamp_length(((void *)g_hero.motion.velocity),0.028333336f);
    ApproachValue(((void *)&g_hero.ledge_smoothed_z),g_hero.motion.pos[2],PER_SEC(3));
    break;

    case HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW: case HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW:
        FastVecSub(&(*g_hero.motion.move_dir), &(*g_hero.ledge_hang_pos), &(*g_hero.ledge_pull_pos));
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, 0.02f, 0.2f, DEG_PER_SEC(270));
        FastVecSub(&workspace.mine.s60, &(*g_hero.ledge_hang_pos), &(*g_hero.ledge_pull_pos));
        vec_clear_128(&(*g_hero.motion.velocity));
        if (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW) FastVecCross(&workspace.mine.s40, &(*g_hero.gravity_dir), &workspace.mine.s60);
        else FastVecCross(&workspace.mine.s40, &workspace.mine.s60, &(*g_hero.gravity_dir));
        vec_scale_to_length(&workspace.mine.s40, &workspace.mine.s40, 0.2f);
        FastVecAdd(&workspace.mine.s50, &(*g_hero.motion.pos), &workspace.mine.s40);
        if (!hero_find_ledge_grab(&(*g_hero.motion.pos), &(*g_hero.motion.rot), 0)) break;
        if (!hero_find_ledge_grab(&workspace.mine.s50, &(*g_hero.motion.rot), &workspace.mine.s00)) break;
        FastVecSub(&(*g_hero.motion.velocity), &workspace.mine.s00, &(*g_hero.motion.pos));
        vec_scale_to_length(&(*g_hero.motion.velocity), &(*g_hero.motion.velocity), g_hero_speed_scale_table_l22[FloatToInt(g_hero.anim_frame)] * 0.5f);
        break;

case HERO_STATE_SLIP:
    g_hero.motion.move_yaw = g_hero.downhill_yaw;
    g_hero.target_speed = PER_SEC(5.5f);
    ApproachHeroVelocity(PER_SEC_SQ(25));
    hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.resolved_velocity_z), 0.005f);
    break;

case HERO_STATE_FALL: case HERO_STATE_GRAPPLE_SWING_FALL:
{
    if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) {

        float target = g_hero.ground_distance > 4.0f ? DEG(25) : 0.0f;
        qcopy(&workspace.state_06.rotation, &(*(Vec4A *)g_hero.motion.rot));
        math_approach_with_velocity(&workspace.state_06.rotation.y, target, ((void *)&g_hero.motion.rot_spring_vel[1]), 0.02f, 0.3f, DEG_PER_SEC(150), 0);
        math_approach_with_velocity(&workspace.state_06.rotation.x, 0.0f, ((void *)g_hero.motion.rot_spring_vel), 0.02f, 0.3f, DEG_PER_SEC(150), 0);
        hero_start_pose_offset(g_hero.motion.rot_spring_vel[0], g_hero.motion.rot_spring_vel[1], 0);
        if (g_hero.ground_distance > 1.0f) g_hero.state.step = 1;
    }
    hero_update_target_speed();
    if (!g_hero.move_lock_timer) hero_update_airborne_steering();
    hero_apply_mode_pose_offsets();
    hero_build_move_impulse(0.7f, 0.0f);
    hero_apply_mode_transform(((void *)g_hero.motion.velocity), ((void *)g_hero.motion.velocity), g_hero.fall_state_gravity);
    if (cam_get_view_space_height(((void *)g_hero.motion.velocity)) < -PER_SEC(50)) {
        shared_speed = -PER_SEC(50);
        { cam_set_view_space_height(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), shared_speed); break; }
    }
    break;
}

case HERO_STATE_FATAL_FALL:
{
    float speed;
    g_hero.item_use_locked = 1;
    ApproachValue(&g_hero.fatal_fall_roll_rate, g_hero.pivot_rot_x_target, DEG_PER_SEC_SQ(500));
    ApproachValue(&g_hero.fixed_pivot_rot_y, g_hero.fatal_fall_tumble_target_y, DEG_PER_SEC_SQ(500));
    hero_start_pose_offset(g_hero.fatal_fall_roll_rate, g_hero.fixed_pivot_rot_y, 0.0f);
    speed = vec_length_xy(&(*(Vec4A *)g_hero.motion.velocity));
    clamp_vec_length_xy(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), speed * 0.9f);
    hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), g_hero.fall_state_gravity);
    speed = cam_get_view_space_height(&(*(Vec4A *)g_hero.motion.velocity));
    if (speed < -PER_SEC(50)) {
        shared_speed = -PER_SEC(50);
        { cam_set_view_space_height(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), shared_speed); break; }
    }
    break;
}

case HERO_STATE_LEVITATOR:
{
    s32 phase, color;
    u32 held;
    float elevation, factor, step;
    snd_update_slot_object(4, g_hero.moby, 13);
    phase = math_lerp_int(720, 180, g_hero.levitator_power * 0.02f);
    color = color_pulse(&g_hero.levitator_gauge_angle, 0x60ffffff, 0x40ffc0a0,
                             (float)phase * DEG_PER_SEC(1));
    gauge_popup_show_kr(2, color, 0, 1.0f - g_hero.levitator_power * 0.02f);
    held = g_pad_state.held & PAD_CROSS;
    if (g_hero.levitator_power == 0.0f) held = 0;
    if (held != 0) {
        ApproachValue(&g_hero.levitator_power, 0.0f, 0.1f);
        cam_offset_point_in_view_space(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), 0.025f);
    } else ApproachValue(&g_hero.levitator_power, 0.0f, 0.02f);
    if ((g_pad_state.pressed & PAD_CROSS) != 0) ApproachValue(&g_hero.levitator_power, 0.0f, 0.5f);
    hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), PER_SEC_SQ(27));
    elevation = cam_get_view_space_height(&(*(Vec4A *)g_hero.motion.velocity));
    if (PER_SEC(6) < elevation)
        cam_set_view_space_height(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), PER_SEC(6));
    elevation = cam_get_view_space_height(&(*(Vec4A *)g_hero.motion.velocity));
    if (elevation < -PER_SEC(12))
        cam_set_view_space_height(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), -PER_SEC(12));
    elevation = cam_get_view_space_height(&(*(Vec4A *)g_hero.motion.velocity));
    if (25.0f < g_hero.levitator_power && g_hero.levitator_low_frames < 90 && elevation < 0.0f && g_hero.ground_distance < 1.2f) {
        factor = (g_hero.ground_distance - 0.25f) * 1.0526315f;
        g_hero.levitator_low_frames = g_hero.levitator_low_frames + 1;
        if (factor < 0.0f) factor = 0.0f;
        cam_set_view_space_height(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), elevation * factor);
        if (g_hero.ground_distance < 0.25f)
            math_spring_float_to_goal(&g_hero.motion.pos[2], &g_hero.levitator_power_vel, g_hero.ground_z + 0.25f,
                         0.027f, 0.3f, PER_SEC(5));
    } else if (0.0f < elevation) g_hero.levitator_low_frames = 0;
    FLD(g_camera_l22, float, 0x3C8) = cam_get_view_space_height(&(*(Vec4A *)g_hero.motion.velocity));
    hero_apply_mode_pose_offsets();
    hero_resolve_stick_direction(g_hero.stick_magnitude * PER_SEC(12), 0);
    if (g_hero.stick_magnitude < 0.2f) g_hero.motion.move_yaw = g_hero.motion.rot[2];
    hero_steer_heading(0, 0.027f, 0.3f, g_hero.stick_magnitude * DEG(5));
    step = PER_SEC_SQ(5);
    if (g_hero.stick_magnitude < 0.2f) step = PER_SEC_SQ(2);
    ApproachHeroVelocity(step);
    break;
}

    case HERO_STATE_PACK_GLIDE: {
        f32 k;
        if (hero_slot_item_id(3) == ITEM_HELI_PACK) {
            s32 idx = g_hero.sound_slots[4];
            if (idx != -1) {
                VoicePoolRow *e = VOICE_ROW(idx);
                if (e->voice.moby == g_hero.moby && e->voice.state) snd_stop_voice(idx);
            }
            g_hero.sound_slots[4] = -1;
            snd_update_slot_object(3, g_hero.moby, 2);
        } else {
            s32 idx = g_hero.sound_slots[3];
            if (idx != -1) {
                VoicePoolRow *e = VOICE_ROW(idx);
                if (e->voice.moby == g_hero.moby && e->voice.state) snd_stop_voice(idx);
            }
            g_hero.sound_slots[3] = -1;
            snd_update_slot_object(4, g_hero.moby, 0xD);
        }
        shared_limit = PER_SEC(3);
        if (g_hero.items[3].item_id == 3) shared_limit = PER_SEC(5);
        k = 0.72f;
        if (g_hero.hover_active) {
            shared_limit = PER_SEC_SQ(462);
            k = 0.98640007f;
        }
        if (g_hero.glide_boost != 0.0f) k = g_hero.glide_boost;
        {
            f32 v = cam_get_view_space_height(&(*g_hero.motion.velocity));
            hero_resolve_stick_direction(shared_limit, 0);
            hero_steer_heading(0, 0.025f, 0.3f, PER_SEC(DEG(720)));
            hero_approach_speed(PER_SEC_SQ(15), PER_SEC_SQ(7));
            hero_compute_push_direction(99999.0f);
            hero_apply_mode_pose_offsets();
            cam_project_vector_onto_view_plane(&(*g_hero.motion.velocity), &(*g_hero.motion.velocity));
            math_spring_float_to_goal(&v, &g_hero.glide_sink_vel, -shared_limit * k, 0.025f, 0.3f, PER_SEC(17));
            hero_apply_mode_transform(&(*g_hero.motion.velocity), &(*g_hero.motion.velocity), -v);
        }
        if (g_hero.motion.pos[2] < g_hero.smoothed_ground_z) ApproachValue(&g_hero.smoothed_ground_z, g_hero.motion.pos[2], PER_SEC(4));
        ProbeHeroAirborneWallContact();
        break;
    }

case HERO_STATE_JUMP: case HERO_STATE_RUN_JUMP: case HERO_STATE_PACK_JUMP: case HERO_STATE_HIGH_JUMP: case HERO_STATE_JUMP_12: case HERO_STATE_THRUSTER_JUMP: case HERO_STATE_DOUBLE_JUMP: case HERO_STATE_HELI_JUMP:
case HERO_STATE_PACK_LONG_JUMP: case HERO_STATE_WALL_JUMP: case HERO_STATE_WATER_JUMP: case HERO_STATE_LEDGE_JUMP: case HERO_STATE_BURN_JUMP: case HERO_STATE_CLANK_JUMP: case HERO_STATE_CLANK_LEDGE_JUMP:
case HERO_STATE_GIANT_CLANK_JUMP: case HERO_STATE_QUICKSAND_JUMP: case HERO_STATE_MAGNET_JUMP: case HERO_STATE_BOUNCE_JUMP: case HERO_STATE_JUMP_137: case HERO_STATE_JUMP_146:
{
    float magnitude, saved_speed;
    int frame, mark;
    if (g_hero.state.current == HERO_STATE_LEDGE_JUMP && !g_hero.pack_disabled && g_hero.items[3].item_id == 3 && math_is_below_plane_within_depth(10.0f))
        hero_play_sound(4, 0);
    if (g_hero.jump_from_ice && g_hero.on_ice_ground) g_hero.target_speed = g_hero.ground_speed;
    else {
        if (g_hero.frames_since_landing) hero_resolve_stick_direction(PER_SEC_SQ(357), 0);
        hero_resolve_stick_direction(g_hero.air_stick_speed, 0);
    }
    if (g_hero.state.current == HERO_STATE_WATER_JUMP) {
        if (g_hero.state_timer == 20) {
            part_emit_hero_splash(3, 16, 1);
            if (g_water_surface)
                RippleDisturb(g_water_surface, g_water_ripple_state_l22, 0,
                              g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, 0.35f);
        }
        if (g_hero.anim_frame >= 4.0f && g_hero.anim_frame <= 7.0f) EmitHeroRandomizedMotionEffects(7, 0, 0);
    }
    mark = g_hero.takeoff_frame; frame = g_hero.state_timer;
    if (frame == mark) qcopy(&(*(Vec4A *)g_hero.fall_look_point), &(*(Vec4A *)g_hero.motion.pos));
    if (g_hero.frames_since_landing || (frame < mark &&
        g_hero.state.current != HERO_STATE_HIGH_JUMP && g_hero.state.current != HERO_STATE_PACK_LONG_JUMP && g_hero.state.current != HERO_STATE_JUMP_12 &&
        g_hero.state.current != HERO_STATE_WALL_JUMP && g_hero.state.current != HERO_STATE_LEDGE_JUMP && g_hero.state.current != HERO_STATE_JUMP_137 && g_hero.state.current != HERO_STATE_CLANK_LEDGE_JUMP)) {
        if (g_hero.jump_from_ice) {
            hero_steer_reference_point();
            if (g_hero.state.current == HERO_STATE_PACK_JUMP && g_hero.state_timer < 10 && g_hero.motion.forward_speed < PER_SEC(7)) {
                g_hero.motion.velocity[0] += FastCos(g_hero.motion.rot[2]) * PER_SEC_SQ(42);
                g_hero.motion.velocity[1] += FastSin(g_hero.motion.rot[2]) * PER_SEC_SQ(42);
                qcopy(&(*(Vec4A *)g_hero.motion.resolved_velocity_xy), &(*(Vec4A *)g_hero.motion.velocity));
            }
        } else {
            hero_steer_heading(0, 0.015f, 0.2f, PER_SEC(DEG(860)));
            saved_speed = g_hero.ground_speed;
            if (g_hero.frames_since_landing > 1) g_hero.ground_speed *= 0.4f;
            if (g_hero.locked_on) hero_compute_push_direction(g_hero.lock_yaw);
            else hero_compute_push_direction(99999.0f);
            g_hero.ground_speed = saved_speed;
            if (g_hero.frames_since_landing != 1) hero_approach_speed(g_hero.air_speed_step_up, g_hero.jump_decel);
            if (g_hero.frames_since_landing) {
                if (g_pad_state.no_direction && g_hero.on_no_walk_moby) g_hero.ground_speed = 0.0f;
                if (g_hero.frames_since_landing) hero_shrink_vector_by_amount(g_hero.jump_decel);
            }
            hero_build_move_impulse(0.5f, PER_SEC(2));
            if (g_hero.state.current == HERO_STATE_RUN_JUMP && g_hero.state_timer < g_hero.takeoff_frame + 4)
                cam_offset_point_by_side_direction(((void *)g_hero.motion.velocity), ((void *)g_hero.motion.velocity), g_hero.state_timer * PER_SEC_SQ(16));
            if (g_hero.state.current == HERO_STATE_PACK_JUMP && g_hero.state_timer < 34)
                cam_offset_point_by_side_direction(((void *)g_hero.motion.velocity), ((void *)g_hero.motion.velocity), g_hero.state_timer * PER_SEC_SQ(53));
            if (g_hero.state_timer < 10 && g_hero.stick_magnitude > 0.2f) {

                qcopy(&workspace.state_07.origin, &(*(Vec4A *)g_hero.motion.pos));
                cam_offset_point_in_view_space(&workspace.state_07.origin, &workspace.state_07.origin, 0.5f);
                cam_offset_point_by_side_direction(&workspace.state_07.endpoint, &workspace.state_07.origin, 0.95f);
                if (CollLine(&workspace.state_07.origin, &workspace.state_07.endpoint, 4, g_hero.moby, 0)) g_hero.jump_blocked_ahead = 1;
            }
        }
    } else {
        hero_update_airborne_steering();
        if (g_hero.state.current == HERO_STATE_WATER_JUMP) {
            magnitude = vec_length_xy(((void *)g_hero.motion.velocity));
            if (magnitude > PER_SEC(3.7f)) magnitude = PER_SEC(3.7f);
            vec_set_length_xy(((void *)g_hero.motion.velocity), ((void *)g_hero.motion.velocity), magnitude);
        }
    }
    if (g_hero.ground_z > g_hero.smoothed_ground_z) {
        g_hero.smoothed_ground_z += PER_SEC(6);
        if (g_hero.smoothed_ground_z > g_hero.ground_z) g_hero.smoothed_ground_z = g_hero.ground_z;
    }
    if (g_hero.smoothed_ground_z > g_hero.motion.pos[2]) g_hero.smoothed_ground_z = g_hero.motion.pos[2];
    if (g_hero.state_timer > g_hero.takeoff_frame && cam_get_view_space_height(((void *)g_hero.motion.velocity)) < 0.001f &&
        (!g_hero.velocity_keys_active || g_hero.state_timer > g_hero.velocity_keys_end_frame) &&
        (g_hero.state.current != HERO_STATE_DOUBLE_JUMP || g_hero.state_timer > 17)) {
        g_hero.past_jump_apex = 1;
        if (g_hero.fall_gravity != 0.0f) g_hero.jump_gravity = g_hero.fall_gravity;
    }
    if (!g_hero.vehicle_mode) hero_apply_mode_pose_offsets();
    if (g_hero.vehicle_mode == 1) UpdateHeroMotionResponseParameters();
    if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP || g_hero.state.current == HERO_STATE_THRUSTER_JUMP)
        moby_trail_update(((void *)g_hero.trail.pos[0]), g_hero.state_timer < 13 ? 0 : 2);
    if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP)
        moby_trail_update(((void *)g_hero.trail.pos[0]), g_hero.state_timer < 14 ? 0 : 2);
    if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP && g_hero.state_timer > 8 && g_hero.anim_frame < 28.0f) {

        int count, i;
        hero_build_relative_point(&workspace.state_07.origin, 1, 0.8f, 0.0f, 0.3f);
        count = coll_process_hit(&workspace.state_07.origin, 0, 0.9f, g_hero.moby, 0);
        if (count) {
            FastVecScale(&workspace.state_07.endpoint, ((void *)g_hero.motion.displacement), 7.0f);
            for (i = 0; i < count; i++) {
                if (moby_is_in_special_class_range(g_hit_moby_list_l22[i]))
                    moby_queue_hit(g_hit_moby_list_l22[i], g_hero.moby, 0x10000, ((void *)g_hero.motion.pos), &workspace.state_07.endpoint, 1.0f);
            }
        }
    }
    if (g_hero.state.current == HERO_STATE_BURN_JUMP && !g_hero.past_jump_apex && g_hero.motion.velocity[2] > PER_SEC(1.5f))
        EmitHeroTimedEffects();
    ApplyHeroGravityAndJumpMotion();
    ProbeHeroAirborneWallContact();
    break;
}

case HERO_STATE_HURT:
{
    float speed = cam_get_view_space_vector_length(((void *)g_hero.motion.velocity));
    if (!g_hero.air_frames && g_hero.state_timer >= 11) speed -= PER_SEC_SQ(10);
    else speed -= PER_SEC_SQ(4);
    if (speed < 0.0f) speed = 0.0f;
    if (g_hero.on_magnet_ground) hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
    cam_set_view_space_vector_length(((void *)g_hero.motion.velocity), ((void *)g_hero.motion.velocity), speed);
    shared_scale = 0.004f;
    { hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), shared_scale); break; }
}

    case HERO_STATE_SURFACE_HURT:
        qzero(g_drive_velocity_view);
        g_hero.motion.velocity[2] = -PER_SEC(23);
        break;

case HERO_STATE_APPROACH_TARGET_POSE:
{

    float distance;
    u8 mode;
    float weight;
    FastVecSub(&workspace.state_62.difference, &(*(Vec4A *)g_hero.target_pose), &(*(Vec4A *)g_hero.motion.pos));
    g_hero.motion.move_yaw = fast_arc_tan(workspace.state_62.difference.x, workspace.state_62.difference.y);
    distance = vec_length_xy(&workspace.state_62.difference);
    if (0.2f < distance) {
        hp32 = &g_hero;
        hp32->stick_magnitude = 1.0f;
        g_hero.motion.move_yaw = fast_arc_tan(workspace.state_62.difference.x, workspace.state_62.difference.y);
        g_hero.target_speed = distance; /* store in ordinary branch delay slot */
        if (distance < g_hero_distance_params[0][2]) g_hero.target_speed = g_hero_distance_params[0][1] * PER_SEC(1);
        else g_hero.target_speed = g_hero_distance_params[1][1] * PER_SEC(1);
        if (g_hero.vehicle_mode == 1) g_hero.target_speed = PER_SEC(0.9f);
    } else {
        g_hero.stick_magnitude = 1.0f;
        g_hero.motion.move_yaw = g_hero.target_pose[3];
        g_hero.target_speed = 0.0f;
    }
    weight = 1.0f;
    mode = g_hero.vehicle_mode;
    if (mode == 3) hero_steer_heading(0, 0.03f, 0.3f, PER_SEC(DEG(320)));
    else if (mode == 1) hero_steer_heading(0, 0.03f, 0.3f, DEG_PER_SEC(450));
    else if (mode == 0) hero_steer_heading(0, 0.03f, 0.3f, DEG_PER_SEC(450));
    else goto turn_done;
    if (g_hero.vehicle_mode == 0) hero_apply_mode_pose_offsets();
turn_done:
    hero_approach_speed(weight * 0.005f, PER_SEC_SQ(20));
    hero_compute_push_direction(99999.0f);
    if (g_hero.vehicle_mode == 0) hero_slide_along_walls(1);
    if (g_hero.air_frames) { hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.displacement), PER_SEC_SQ(25)); hero_cancel_velocity_into_wall(); }
    else hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), PER_SEC(0.9f));
    {
        s32 found, k;
        u8 *m;
        qcopy(&workspace.state_07.endpoint, &(*(Vec4A *)g_hero.motion.body_center));
        found = coll_process_hit(&workspace.state_07.endpoint, 0, g_hero.capsule_radius + 0.2f, g_hero.moby, 0);
        for (k = 0; k < found; k++) {
            m = g_hit_moby_list_l22[k];
            if (m) {
                switch (*(s16 *)(m + 0xAA)) {
                case 0xCB:
                    moby_queue_hit(m, g_hero.moby, 0x10000, ((void *)g_hero.motion.body_center), PH_D2, 100.0f);
                    break;
                case 0x1366:
                    PH_F5();
                    break;
                case 0x1367:
                    PH_F6();
                    break;
                }
            }
        }
    }
    break;
}

case HERO_STATE_BRAKE_AT_TARGET_POSITION:
{

    FastVecSub(&workspace.state_63.difference, &(*(Vec4A *)g_hero.target_pose), &(*(Vec4A *)g_hero.motion.pos));
    if (FastVecDot(&workspace.state_63.difference, &(*(Vec4A *)g_hero.motion.momentum)) < 0.0f)
        vec_clear_128(&(*(Vec4A *)g_hero.motion.momentum));
    vec_clear_128(&(*(Vec4A *)g_hero.motion.velocity));
    hero_shrink_vector_by_amount(PER_SEC_SQ(27));
    hero_slide_along_walls(0);
    if (g_hero.air_frames) { hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.displacement), PER_SEC_SQ(25)); hero_cancel_velocity_into_wall(); break; }
    hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), PER_SEC(0.9f)); break;
}

case HERO_STATE_FIDGET: case HERO_STATE_AT_TARGET_POSE:
    vec_clear_128(((void *)g_hero.motion.velocity));break;

case HERO_STATE_QUICKSAND_STUCK:
    vec_clear_128(&(*(Vec4A *)g_hero.motion.velocity));
    if ((float)g_hero.sink_jump_count * 0.5f < g_hero.sink_surface_z - g_hero.motion.pos[2])
        g_hero.motion.velocity[2] = -PER_SEC_SQ(15);
    else g_hero.motion.velocity[2] = -PER_SEC(1);
    break;

case HERO_STATE_BURN_DEATH:
    part_emit_hero_radial_particles();
    /* fall through */

case HERO_STATE_DEADLY_GROUND_SINK:
    vec_clear_128(&(*(Vec4A *)g_hero.motion.velocity));
    g_hero.motion.velocity[2] = -PER_SEC(1);
    break;

case HERO_STATE_CLANK_BURN_DEATH:
    vec_clear_128(&(*(Vec4A *)g_hero.motion.velocity));
    g_hero.motion.velocity[2] = -PER_SEC_SQ(21);
    break;

case HERO_STATE_CLANK_IDLE: case HERO_STATE_CLANK_DYING:
    hero_try_surface_push_response(3.7f,0.0f,0.35f);hero_resolve_stick_direction(1.0f, 0);g_hero.target_speed=0.0f;
    hero_approach_speed(0.0f,0.0035f);vec_clear_128(((void *)g_hero.motion.velocity));hero_slide_along_walls(0);
    if (g_hero.air_frames) { hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), ((void *)g_hero.motion.resolved_velocity_z), PER_SEC_SQ(25)); hero_cancel_velocity_into_wall(); break; }
    hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), PER_SEC(0.9f)); break;

    case HERO_STATE_CLANK_ATTACK: {
        char *t = &g_hero_anim_records[g_hero.attack_record];
        g_hero.target_speed = 0.0f;
        if ((FLD(t, s32, 0x04) == 0 || FLD(t, s32, 0x04) == 1) && g_hero.anim_frame < 5.5f) g_hero.target_speed = PER_SEC(3.5f);
        if (g_hero.anim_changing == 0 && (f32)FLD(t, s32, 0x1C) <= g_hero.anim_frame && g_hero.anim_frame <= (f32)FLD(t, s32, 0x20)) {
            s32 side = 2;
            if (FLD(t, s32, 0x04) == 1) side = 0;
            moby_transform_joint_to_world(g_hero.moby, side, &workspace.mine.s10);
            moby_transform_joint_to_world(g_hero.moby, side | 1, &workspace.mine.s20);
            FastVecAdd(&workspace.mine.s00, &workspace.mine.s10, &workspace.mine.s20);
            FastVecScale(&workspace.mine.s00, &workspace.mine.s00, 0.5f);
            coll_sweep_from_object(g_hero.moby, &workspace.mine.s00, 0x10000, 0.25f, 1.0f, 1.0f, 0, 1, 0);
        }
        ApproachValue(&g_hero.anim_speed, 1.0f, 0.2f);
        if (g_hero.heading_locked || g_hero.melee_target) {
            g_hero.motion.move_yaw = g_hero.attack_target_yaw;
            hero_steer_heading(0, 0.05f, 0.2f, DEG_PER_SEC(970));
        } else {
            hero_select_aim_target_l00(5.0f, DEG(45), DEG(45));
        }
        hero_approach_speed(PER_SEC_SQ(37), PER_SEC_SQ(28));
        if (g_hero.heading_locked) {
            if (g_hero.gravity_mode == 2) hero_set_push_direction(&(*g_hero.melee_target_dir));
            else hero_compute_push_direction(g_hero.attack_target_yaw);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (g_hero.air_frames) {
            g_hero.motion.velocity[2] = g_hero.motion.displacement[2] - PER_SEC_SQ(25);
            hero_cancel_velocity_into_wall();
        } else {
            g_hero.motion.velocity[2] -= PER_SEC(0.9f);
        }
        hero_try_surface_push_response(0.7f, 0.0f, 0.3f);
        break;
    }

case HERO_STATE_CLANK_GLIDE:
    hero_resolve_stick_direction(PER_SEC(2), 0);hero_steer_heading(0,0.04f,0.2f,DEG_PER_SEC(500));
    hero_approach_speed(PER_SEC_SQ(15),PER_SEC_SQ(7));hero_compute_push_direction(99999.0f);
    cam_project_vector_onto_view_plane(((void *)g_hero.motion.velocity),((void *)g_hero.motion.velocity));shared_scale=0.024000002f;{ hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), shared_scale); break; }

case HERO_STATE_CLANK_SLIP:
    g_hero.motion.move_yaw=g_hero.downhill_yaw;g_hero.target_speed=PER_SEC(5.5f);
    ApproachHeroVelocity(PER_SEC_SQ(25));
    hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.resolved_velocity_z), 0.005f); break;

case HERO_STATE_CLANK_FALL:
    hero_resolve_stick_direction(PER_SEC(3), 0);
    if (!g_hero.move_lock_timer) hero_update_airborne_steering();
    hero_apply_mode_transform(((void *)g_hero.motion.velocity),((void *)g_hero.motion.velocity),0.0033333334f);
    if (g_hero.motion.velocity[2]< -PER_SEC(10)) g_hero.motion.velocity[2]=-PER_SEC(10);
    break;

case 0x44:
    if (g_hero.motion.velocity[2]>0.0f) hero_start_pose_offset(0.0f,PER_SEC(DEG(720)),0.0f);
    shared_scale=PER_SEC_SQ(20);{ hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), shared_scale); break; }

case HERO_STATE_CLANK_RUN: case 0x4C:
{
    float acceleration,maximum,turn;
    hero_resolve_stick_direction(PER_SEC(3), 0);
    maximum=PER_SEC(DEG(570));acceleration=0.033f;
    if (g_hero.run_quick_turn) {maximum=PER_SEC(DEG(670));acceleration=0.037f;}
    hero_steer_heading(0,acceleration,0.15f,maximum);hero_approach_speed(0.005f,PER_SEC_SQ(20));
    if (g_hero.motion.flat_speed<PER_SEC_SQ(42)) {
        g_hero.run_turning=1;
        if (math_fabs(g_hero.motion.yaw_error)>DEG(100) && g_hero.stick_magnitude>0.8f) g_hero.run_quick_turn=1;
    }
    {
        float first_angle=ReadPadFloatHistory(0),second_angle=ReadPadFloatHistory(2);
        if (FastDiffRots(first_angle,second_angle)>DEG(150) &&
            math_fabs(g_hero.motion.yaw_error)>DEG(70) && g_hero.stick_magnitude>0.8f) {
            g_hero.run_quick_turn=1;g_hero.run_turning=1;
        }
    }
    if (math_fabs(g_hero.motion.yaw_error)<DEG(5)) g_hero.run_turning=0;
    if (g_hero.run_quick_turn) {
        if (math_fabs(g_hero.motion.yaw_error)<DEG(4)) g_hero.run_quick_turn=0;
        if (g_hero.run_quick_turn) {
            turn=PER_SEC(3)-math_fabs(g_hero.motion.yaw_error)*0.02122066f;
            if (turn<0.0f) turn=0.0f;
            if (turn<g_hero.target_speed) g_hero.target_speed=turn;
        }
    }
    if (g_hero.run_turning) hero_compute_push_direction(g_hero.motion.move_yaw);
    else hero_compute_push_direction(99999.0f);
    shared_mode=1;
    { hero_slide_along_walls(shared_mode); if (g_hero.air_frames) { hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.resolved_velocity_z), PER_SEC_SQ(25)); hero_cancel_velocity_into_wall(); } else hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), PER_SEC(0.9f)); break; }
}

case HERO_STATE_CLANK_HURT:
{
    float speed=vec_length_xy(((void *)g_hero.motion.velocity));
    if (g_hero.air_frames) speed*=0.99f; else speed*=0.92f;
    clamp_vec_length_xy(((void *)g_hero.motion.velocity),((void *)g_hero.motion.velocity),speed);
    g_hero.motion.velocity[2]=0.0f;

    if (g_hero.air_frames) { hero_apply_mode_transform(((void *)g_hero.motion.velocity),((void *)g_hero.motion.resolved_velocity),PER_SEC_SQ(22)); break; }
    shared_scale=0.004f;{ hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), shared_scale); break; }
}

case HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90: case HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_MINUS_90:
{

    g_hero.anim_speed=1.3f;
    FastVecSub(((void *)g_hero.motion.move_dir),((void *)g_hero.ledge_hang_pos),((void *)g_hero.ledge_pull_pos));
    g_hero.motion.move_yaw=fast_arc_tan(g_hero.motion.move_dir[0],g_hero.motion.move_dir[1]);
    hero_steer_heading(0,0.02f,0.2f,DEG_PER_SEC(270));
    FastVecSub(&workspace.state_49.line,((void *)g_hero.ledge_hang_pos),((void *)g_hero.ledge_pull_pos));vec_clear_128(((void *)g_hero.motion.velocity));
    if (g_hero.state.current==0x49) FastVecCross(&workspace.state_49.side,((void *)g_hero.gravity_dir),&workspace.state_49.line);
    else FastVecCross(&workspace.state_49.side,&workspace.state_49.line,((void *)g_hero.gravity_dir));
    vec_scale_to_length(&workspace.state_49.side,&workspace.state_49.side,0.2f);FastVecAdd(&workspace.state_49.candidate,((void *)g_hero.motion.pos),&workspace.state_49.side);
    if (hero_find_ledge_grab(((void *)g_hero.motion.pos),((void *)g_hero.motion.rot),0) && hero_find_ledge_grab(&workspace.state_49.candidate,((void *)g_hero.motion.rot),&workspace.state_49.hit_position)) {
        FastVecSub(((void *)g_hero.motion.velocity),&workspace.state_49.hit_position,((void *)g_hero.motion.pos));
        shared_index=FloatToInt(g_hero.anim_frame);shared_table=g_hero_shared_table;
        { vec_scale_to_length(((void *)g_hero.motion.velocity), ((void *)g_hero.motion.velocity), shared_table[shared_index] * 0.5f); break; }
    }
    break;
}

case HERO_STATE_GIANT_CLANK_IDLE:
case HERO_STATE_GIANT_CLANK_DYING:
    hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
    hero_resolve_stick_direction(1.0f, 0);
    g_hero.target_speed = 0.0f;
    hero_approach_speed(0.0f, PER_SEC_SQ(17.7f));
    vec_clear_128(&(*(Vec4A *)g_hero.motion.velocity));
    hero_shrink_vector_by_amount(PER_SEC_SQ(17.7f));
    hero_slide_along_walls(0);
    if (g_hero.air_frames) { hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.resolved_velocity_z), PER_SEC_SQ(25)); hero_cancel_velocity_into_wall(); break; }
    hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), PER_SEC(0.9f)); break;

case HERO_STATE_GIANT_CLANK_PUNCH:
{

    s32 mode;
    int range = 50;
    hero_resolve_stick_direction(1.0f, 0);
    hero_steer_heading(0, 0.02f, 0.2f, DEG_PER_SEC(110));
    g_hero.target_speed = 0.0f;
    vec_clear_128(&(*(Vec4A *)g_hero.motion.velocity));
    hero_shrink_vector_by_amount(PER_SEC_SQ(17.7f));
    if (g_hero.anim_changing == 0) {
        {
            float offset = 1.5f;
            if (g_hero.attack_record == 2) offset = 5.5f;
            hero_build_relative_point(&workspace.state_5d.local_offset, 0, offset, 0.0f, 0.0f);
        }
        make_hit_descriptor(&workspace.state_5d.probe, g_hero.moby, 0xb0000, range, &workspace.state_5d.local_offset);
        workspace.state_5d.probe.push.f[3] = 5627.9248f; /* exact bits 0x45afdf66 */
        workspace.state_5d.probe.kind = 7;
        workspace.state_5d.probe.strength = 1;
        workspace.state_5d.probe.source_class = g_hero.moby->oclass;
        switch (g_hero.attack_record) {
        case 0:
            if (7.0f < g_hero.anim_frame && g_hero.anim_frame < 14.0f) {
                moby_transform_joint_to_world(g_hero.moby, 3, &workspace.state_5d.effect_position);
                coll_process_hit(&workspace.state_5d.effect_position, 0x10, 2.7f, g_hero.moby, &workspace.state_5d.probe);
            }
            break;
        case 1:
            if (7.0f < g_hero.anim_frame && g_hero.anim_frame < 14.0f) {
                moby_transform_joint_to_world(g_hero.moby, 4, &workspace.state_5d.effect_position);
                coll_process_hit(&workspace.state_5d.effect_position, 0x10, 2.7f, g_hero.moby, &workspace.state_5d.probe);
            }
            break;
        case 2:
            if (14.0f < g_hero.anim_frame && g_hero.anim_frame < 21.0f) {
                moby_transform_joint_to_world(g_hero.moby, 3, &workspace.state_5d.effect_position);
                moby_transform_joint_to_world(g_hero.moby, 4, &workspace.state_5d.midpoint);
                FastVecAdd(&workspace.state_5d.midpoint, &workspace.state_5d.effect_position, &workspace.state_5d.midpoint);
                FastVecScale(&workspace.state_5d.midpoint, &workspace.state_5d.midpoint, 0.5f);
                coll_process_hit(&workspace.state_5d.midpoint, 0x10, 2.7f, g_hero.moby, &workspace.state_5d.probe);
            }
            break;
        }
    }
    switch (g_hero.attack_record) {
    case 0: case 1:
        if (g_hero.anim_changing == 0 && 7.0f <= g_hero.anim_frame && g_hero.anim_frame < 15.7f)
            g_hero.target_speed = PER_SEC(24);
        hero_approach_speed(0.05f, PER_SEC_SQ(140));
        hero_compute_push_direction(99999.0f);
        break;
    case 2:
        if (g_hero.anim_changing == 0 && 11.0f <= g_hero.anim_frame && g_hero.anim_frame < 20.0f)
            g_hero.target_speed = 0.5f;
        hero_approach_speed(PER_SEC(2.5f), PER_SEC(2));
        hero_compute_push_direction(99999.0f);
        break;
    }
    hero_slide_along_walls(1);
    if (g_hero.air_frames) { hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.resolved_velocity_z), PER_SEC_SQ(25)); break; }
    hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), PER_SEC(0.9f)); break;
}

case HERO_STATE_GIANT_CLANK_TRIANGLE_ATTACK:
{

    g_hero.target_speed = 0.0f;
    hero_approach_speed(0.0f, PER_SEC_SQ(17.7f));
    vec_clear_128(&(*(Vec4A *)g_hero.motion.velocity));
    hero_shrink_vector_by_amount(PER_SEC_SQ(17.7f));
    if (g_hero.anim_changing == 0) {
        /* Ordered FP comparisons matter: retain the retail NaN fallthrough. */
        if (22.0f < g_hero.anim_frame && g_hero.anim_frame < 55.0f) {
            g_hero.anim_speed = 1.0f;
        } else if (g_hero.anim_changing == 0 && g_hero.anim_frame <= 22.0f) {
            moby_transform_joint_to_world(g_hero.moby, 4, &workspace.state_5e.effect_position);
            keyed_object_place(entry_object, &workspace.state_5e.effect_position, 1);
            g_hero.anim_speed = 1.0f;
        }
    }
    { if (g_hero.air_frames) { hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.resolved_velocity_z), PER_SEC_SQ(25)); hero_cancel_velocity_into_wall(); break; } hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), PER_SEC(0.9f)); break; }
}

case HERO_STATE_GIANT_CLANK_FALL:
{

    hero_resolve_stick_direction(PER_SEC(13), 0);
    hero_build_relative_point(&workspace.state_58.effect_position, 1, 0.0f, 0.0f, -1.0f);
    coll_sweep_from_object(g_hero.moby, &workspace.state_58.effect_position, 0x30000,
                 3.5f, 2.0f, 1.0f, 0, 1, 0);
    if (g_hero.move_lock_timer == 0) hero_update_airborne_steering();
    hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), PER_SEC_SQ(37));
    if (cam_get_view_space_height(&(*(Vec4A *)g_hero.motion.velocity)) < -PER_SEC(57)) {
        shared_speed = -PER_SEC(57);
        { cam_set_view_space_height(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), shared_speed); break; }
    }
    break;
}

case HERO_STATE_GIANT_CLANK_RUN:
{

    float first_angle, second_angle, turn;
    s32 i;
    FastDiffRots(g_hero.motion.rot[2], g_hero.motion.move_yaw);
    for (i = 0; i < 3; ++i) {
        float angle = FastAddRotations(-DEG(45), (float)i * DEG(45));
        hero_build_relative_offset(&workspace.state_57.effect_position, 1, 1.8f, angle, 1.4f);
        coll_sweep_from_object(g_hero.moby, &workspace.state_57.effect_position, 0x04000000,
                     2.7f, 2.0f, 1.0f, 0, 1, 0);
    }
    shared_limit = DEG_PER_SEC(270);
    hero_resolve_stick_direction(PER_SEC(13), 0);
    if (g_hero.state_timer < 3) {
        g_hero.run_turning = 1;
        if (DEG(100) < math_fabs(g_hero.motion.yaw_error) &&
            0.8f < g_hero.stick_magnitude) g_hero.run_quick_turn = 1;
    }
    first_angle = ReadPadFloatHistory(0);
    second_angle = ReadPadFloatHistory(2);
    if (DEG(150) < FastDiffRots(first_angle, second_angle) &&
        DEG(70) < math_fabs(g_hero.motion.yaw_error) &&
        0.8f < g_hero.stick_magnitude) {
        g_hero.run_quick_turn = 1;
        g_hero.run_turning = 1;
    }
    if (math_fabs(g_hero.motion.yaw_error) < DEG(5)) g_hero.run_turning = 0;
    do {
    if (g_hero.run_quick_turn != 0) {
        if (math_fabs(g_hero.motion.yaw_error) < DEG(4)) g_hero.run_quick_turn = 0;
        if (g_hero.run_quick_turn != 0) shared_limit = DEG_PER_SEC(370);
    }
    shared_rate = 0.3f;
    } while (0);
    if (g_hero.locked_on != 0) {
        hero_update_turn_from_anim();
    } else {
        g_hero.lock_yaw = g_hero.motion.rot[2];
        qcopy(&(*(Vec4A *)g_hero.lock_dir), g_hero.rot_matrix);
        hero_steer_heading(0, 0.0275f, shared_rate, shared_limit);
    }
    hero_approach_speed(PER_SEC_SQ(37), PER_SEC_SQ(20));
    if (g_hero.locked_on == 0) {
        turn = g_hero.motion.yaw_rate * 17.0f;
        if (1.9f < turn) turn = 1.9f;
        else if (turn < -1.9f) turn = -1.9f;
        g_hero_joint_eases_l22[29].accel = 0.024f;
        g_hero_joint_eases_l22[27].accel = 0.027f;
        g_hero_joint_eases_l22[28].accel = 0.02f;
        g_hero_joint_eases_l22[29].max_speed = 0.3f;
        g_hero_joint_eases_l22[27].max_speed = 0.3f;
        g_hero_joint_eases_l22[28].max_speed = 0.3f;
        g_hero_joint_eases_l22[27].rot_target.f[0] = -turn * 0.2f;
        g_hero_joint_eases_l22[27].rot_target.f[2] = turn * 0.37f;
        g_hero_joint_eases_l22[28].rot_target.f[2] = turn * 0.57f;
    }
    if (g_hero.run_turning || g_hero.locked_on) {
        if (g_hero.locked_on) hero_set_push_direction(&(*(Vec4A *)g_hero.lock_dir));
        else hero_set_push_direction(&(*(Vec4A *)g_hero.motion.move_dir));
    } else hero_compute_push_direction(99999.0f);
    hero_slide_along_walls(1);
    if (g_hero.air_frames) {
        hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.resolved_velocity_z), PER_SEC_SQ(25)); hero_cancel_velocity_into_wall();
    } else hero_apply_mode_transform(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), PER_SEC(0.9f));
    break;
}

case HERO_STATE_GIANT_CLANK_HURT:
case 0x5a:
{

    float length, elevation;
    vec_scale_to_length(&workspace.state_59.effect_position, &(*(Vec4A *)g_hero.motion.velocity), 3.5f);
    vec_add_transformed_point(g_hero.moby, &workspace.state_59.effect_position, 0.0f, 0.0f, 2.0f);
    FastVecAdd(&workspace.state_59.effect_position, &workspace.state_59.effect_position, &(*(Vec4A *)g_hero.motion.pos));
    coll_sweep_from_object(g_hero.moby, &workspace.state_59.effect_position, 0xb0000,
                 5.0f, 100.0f, 1.0f, 0, 1, 0);
    length = cam_get_view_space_vector_length(&(*(Vec4A *)g_hero.motion.velocity));
    if (PER_SEC(5) < length) {
        FastVecScale(&(*(Vec4A *)g_hero.motion.move_dir), &(*(Vec4A *)g_hero.motion.velocity), -1.0f);
        hero_steer_heading(0, 0.05f, 0.2f, PER_SEC(770));
    }
    if (g_hero.air_frames) ApproachValue(&length, 0.0f, PER_SEC_SQ(70));
    else length = length * 0.9f;
    elevation = cam_get_view_space_height(&(*(Vec4A *)g_hero.motion.velocity));
    cam_set_view_space_vector_length(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), length);
    shared_speed = elevation - PER_SEC_SQ(55);
    if (PER_SEC(11) < shared_speed) shared_speed = PER_SEC(11);
    { cam_set_view_space_height(&(*(Vec4A *)g_hero.motion.velocity), &(*(Vec4A *)g_hero.motion.velocity), shared_speed); break; }
}

case HERO_STATE_CRANK:
    if ((((u8 *)g_hero.moby))[0x43]==0x44) hero_steer_heading(0,0.137f,0.25f,DEG_PER_SEC(700));
    else hero_steer_heading(0,1.0f,0.1f,DEG_PER_SEC(1400));
    break;

case 0x60:
case HERO_STATE_CUTSCENE:
    vec_clear_128(&(*(Vec4A *)g_hero.motion.velocity));
    break;

    default: break;
    }

    if (entry_substate != g_hero.state.step) g_hero.step_frames = 0;
    if (entry_animation != entry_object->next_seq) g_hero.anim_seq_frames = 0;
}
