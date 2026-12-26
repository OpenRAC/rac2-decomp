#include "include_asm.h"

#include "common.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/pad.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "enums/item_id.h"
typedef union { u8 b[0x2600]; s8 c[0x2600]; s16 h[0x1300]; u16 uh[0x1300]; s32 i[0x980]; u32 u[0x980]; f32 f[0x980]; void *ptr[0x980]; s64 d[0x4C0]; VecQuad q[0x260]; } HeroView;
#include "structs/record_2c.h"
#include "structs/hero.h"
#include "structs/hit_info.h"
#define M2C_BITWISE(type, expr) ((type)(expr))
extern PadState g_pad_state;
extern u8 g_pad_pressed_flags[];
extern f32 g_hero_l20_speed_scale_table[];
extern u8 g_hero_state_flags[];
extern u8 g_item_slot_to_record[];
extern SoundVoices g_sound_state;
extern char g_drive_velocity_view[];
extern char g_progress_statistics[];
extern u8 g_hero_state_machine_word[];
extern u32 g_frame_counter MACRO_ADDR;
extern s32 g_current_map_index MACRO_ADDR;
extern u8 g_status_flag_b[0x40] MACRO_ADDR;
extern u8 g_hero_override_flag MACRO_ADDR;
extern f32 g_hero_l20_speed_params[][4] MACRO_ADDR;
extern s32 g_hero_l20_lock_flag_a MACRO_ADDR;
extern u8 g_hero_state_machine_bytes[];
extern s32 g_hero_hazard_flag MACRO_ADDR;
extern s32 g_frame_l20_counter MACRO_ADDR;
extern s32 g_ripple_surface MACRO_ADDR;
extern s32 g_ripple_surface_data MACRO_ADDR;
extern u8 g_hero_l20_extra_state[];
extern u8 g_hero_aim_data[];
extern u8 g_camera_l20_view_height[];
extern u8 g_special_moby_table[];
extern u8 g_hero_l20_state_alias[];
extern u8 g_hero_speed_blend_value[];
extern u8 g_hero_l20_signed_scalar[];
extern Rec2C g_hero_l20_action_table[];
extern u8 g_hero_l20_blend_table[];
extern WeaponRow g_item_l20_record_table[];
extern s32 CollLine(s32, s32, s32, s32, s32);
extern s32 coll_process_hit(f32, s32, s32, s32, s32);
extern s32 fast_dec_word_timer(s32);
extern s32 FastDecTimer(s32);
extern f32 square_root(f32);
extern f32 math_fabs(f32);
extern void vec_clear_128(s32);
extern void FastVecAdd(s32, s32, s32);
extern void FastVecSub(s32, s32, s32);
extern void FastVecScale(s32, s32, f32);
extern f32 FastVecDot(s32, s32);
extern void FastVecCross(s32, s32, s32);
extern f32 FastVecLength(s32);
extern f32 vec_length_xy(s32);
extern f32 fast_vec_dist(s32, s32);
extern f32 vec_distance_xy(s32, s32);
extern void vec_scale_to_length(s32, s32, f32);
extern void vec_set_length_xy(s32, s32, f32);
extern void matrix_mul_vec3(s32, s32, s32);
extern void transform_vector(s32, s32, s32);
extern f32 FastCos(f32);
extern f32 FastSin(f32);
extern f32 fast_arc_tan(f32, f32);
extern void euler_to_matrix(s32, s32);
extern void matrix_from_basis_rows(s32, s32);
extern f32 FastAddRotations(f32, f32);
extern f32 fast_subtract_rotations(f32, f32);
extern f32 FastDiffRots(f32, f32);
extern s32 FloatToInt(f32);
extern void gauge_popup_show(s32, s32, s32, f32);
extern void func_002A0F48(s32);
extern s32 math_random_int_below(s32);
extern s32 math_random_int_range(s32, s32);
extern f32 math_random_float_range(f32, f32);
extern f32 math_random_signed_float_range(f32, f32);
extern s32 math_solve_quadratic(s32, s32, f32, f32, f32);
extern void make_hit_descriptor(s32, s32, s32, f32, s32);
extern int coll_sweep_from_object(s32, s32, s32, f32, f32, f32, s32, s32, s32);
extern void moby_queue_hit(s32, s32, s32, s32, s32, f32);
extern f32 ApproachValue(s32, f32, f32);
extern f32 math_spring_float_to_goal(s32, s32, f32, f32, f32, f32);
extern f32 vec_spring_to_target(s32, s32, s32, f32, f32, f32);
extern f32 math_shortest_angle_delta(s32, f32, f32);
extern void StepAngleTowardTarget(s32, s32, f32, f32);
extern f32 math_approach_with_velocity(s32, f32, s32, f32, f32, f32, s32);
extern s32 moby_is_in_special_class_range(s32);
extern void vec_clamp_length(s32, f32);
extern void vec_build_spherical_offset(s32, f32, f32, f32);
extern void part_spawn_white_flash_pal(s32, s32, s32, f32);
extern void *part_spawn_bubble_pal(s32, s32, f32, f32);
extern void snd_stop_voice(s32);
extern s32 PlayMobySound(s32, s32, s32);
extern void RippleDisturb(s32, s32, void *, f32, f32, f32, f32);
extern void pad_clamp_stick_to_unit_range(s32, s32, f32);
extern float AdjustHeroAnimationSpeedForTargetFrame(f32, f32, f32, f32);
extern f32 math_blend_table_entries_by_clock(s32, s32);
extern void hero_start_pose_offset(f32, f32, f32);
extern void part_spawn_jittered_after_delay(s32, s32);
extern void part_emit_hero_side_particles_pal(s32, s32);
extern void part_emit_hero_trail_spark_pal(s32, s32);
extern void EmitHeroRandomizedMotionEffects_pal(s32, s32, s32);
extern void part_emit_hero_dust_and_debris_pal(s32, s32, s32);
extern void EmitHeroTimedEffects_pal(void);
extern void cam_set_limits_first(f32, f32);
extern void cam_set_limits_second(f32, f32);
extern void cam_set_limits_third(f32, f32);
extern void cam_set_limits_fourth(f32, f32);
extern void ProbeHeroAirborneWallContact_pal(void);
extern s32 hero_find_ledge_grab_pal(s32, s32, s32);
extern s32 hero_slot_item_id(s32);
extern void hero_update_turn_from_anim_pal(void);
extern s32 math_is_below_plane_within_depth(f32);
extern void hero_resolve_stick_direction(f32, s32);
extern void hero_update_target_speed_pal(void);
extern void hero_rotate_matrix(f32, f32, f32);
extern void hero_steer_heading(s32, f32, f32, f32);
extern void hero_set_turn_rates_pal(void);
extern void hero_approach_speed(f32, f32);
extern void hero_compute_push_direction(f32);
extern void hero_set_push_direction(s32);
extern void hero_cancel_velocity_into_wall_pal(void);
extern void hero_build_move_impulse(f32, f32);
extern f32 hero_get_speed_along_forward(s32);
extern void ApproachHeroVelocity_pal(f32);
extern void ApplyHeroGravityAndJumpMotion_pal(void);
extern void hero_update_airborne_steering_pal(void);
extern void hero_l00_select_aim_target(f32, f32, f32);
extern void hero_apply_mode_pose_offsets_pal(void);
extern void UpdateHeroMotionResponseParameters_pal(void);
extern void UpdateHeroLeanAndSwayParameters(void);
extern void hero_apply_reference_tilt_rotation(s32, s32, s32, f32, f32, f32);
extern void hero_shrink_vector_by_amount(f32);
extern void hero_steer_reference_point_pal(void);
extern f32 hero_get_direction_angle_delta(s32, s32);
extern s32 hero_play_sound(s32, s32);
extern void snd_update_slot_object(s32, s32, s32);
extern void hero_try_surface_push_response(f32, f32, f32);
extern void part_emit_effects_at_nearby_mobys_pal(s32, s32);
extern void part_emit_hero_radial_particles_pal(void);
extern void hero_setup_attached_object_transform_pal(void);
extern void hero_update_height_offset_pal(void);
extern s32 hero_try_start_grab_pal(void);
extern void set_hero_animation_pal(s32, s32, f32);
extern void hero_apply_mode_transform(s32, s32, f32);
extern void hero_build_relative_point(s32, s32, f32, f32, f32);
extern void hero_apply_mode_transform_reversed(s32, s32, f32);
extern void cam_offset_point_by_side_direction(s32, s32, f32);
extern void cam_offset_point_in_view_space(s32, s32, f32);
extern void cam_project_vector_onto_view_plane(s32, s32);
extern f32 cam_get_view_space_vector_length(s32);
extern f32 cam_get_view_space_height(s32);
extern void cam_set_view_space_height(s32, s32, f32);
extern void cam_set_view_space_vector_length(s32, s32, f32);
extern s32 actuator_play_pattern(s32);
extern s32 func_L00_002EE4D8(s32, s32, f32);
extern s32 math_lerp_int(s32, s32, f32);
extern void level_init_pending_slot(s32, s32);
extern void level_append_record_to_table(s32, s32, s32, f32);
extern void moby_update_transform_history_followers(s32, s32);
extern void vec_add_offset(s32, s32, f32, f32, f32);
extern s32 math_update_angle_and_blend(s32, s32, s32, f32);
extern f32 ReadPadFloatHistory(s32);
extern void *part_spawn_two_point_effect(s32, s32, f32);
extern s32 path_advance_index(s32, s32, s32, s32);
extern s32 Spline_AdvanceByDistance(s32, s32, s32, s32, s32, f32);
extern s32 find_nearest_path_point(s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void UpdateHeroAimTarget(f32, f32, f32);
extern s32 shooter_update_ranged_attack(s32);
extern s32 hero_get_weapon_or_form_id(s32);
extern void DeflectHeroOffSteepSurface_pal(s32);
extern s32 ref_US2_L13_002C58E8_01;
extern char g_impact_effect_data[] MACRO_ADDR;
extern void moby_l00_raise_state_to_8();
extern void moby_raise_state_to_eight_copy();

/* Per-frame update of the hero (Ratchet): reads the controller and runs the hero's state machine
   (walking, jumping, swimming, weapons and so on) for this level (PAL release). */
void hero_l13_update_state_machine_pal(void) {
    f32 speed62;
    s32 lim67;
    s32 *cnt32;
    Hero *hp32;
    f32 v0[4] __attribute__((aligned(16)));
    f32 v10[4] __attribute__((aligned(16)));
    f32 v20[4] __attribute__((aligned(16)));
    f32 v30[4] __attribute__((aligned(16)));
    f32 v40[4] __attribute__((aligned(16)));
    f32 v50[4] __attribute__((aligned(16)));
    f32 v60[4] __attribute__((aligned(16)));
    f32 m70[16] __attribute__((aligned(16)));
    f32 vB0[4] __attribute__((aligned(16)));
    f32 vC0[4] __attribute__((aligned(16)));
    f32 vD0[4] __attribute__((aligned(16)));
    f32 stick_turn;
    f32 k03;
    f32 k30;
    s32 anim2F;
    s32 blend2F;
    f32 k005;
    void *pA60;
    void* i_val1;
    void* i_val2;
    f32 f_val1;
    void* i_val3;
    s32 i_val4;
    void* i_val5;
    s32 i_val6;
    s32 i_val7;
    void* i_val8;
    s32 i_val9;
    void* i_val10;
    s32 lim;
    s32 lim2;
    s32 lim3;
    s32 sel1F;
    f32 k02;
    s32 cntA40;

    f32 i_stack1;
    f32 i_stack2;
    f32 i_stack3;
    f32 i_stack4;
    f32 i_stack5;
    f32 i_stack6;
    f32 i_stack7;
    s32 i_stack8;
    f32 i_stack9;
    s32 i_stack10;
    f32 i_stack11;
    f32 i_stack12;
    f32 i_stack13;
    s32 i_stack14;
    s32 i_stack15;
    s32 i_stack16;
    f32 f_temp1;
    f32 f_temp2;
    f32 f_temp3;
    f32 f_temp4;
    f32 f_temp5;
    f32 f_temp6;
    f32 f_temp7;
    f32 f_temp8;
    f32 f_temp9;
    f32 f_temp10;
    f32 f_temp11;
    f32 f_temp12;
    f32 f_temp13;
    f32 f_temp14;
    f32 f_temp15;
    f32 f_temp16;
    f32 f_temp17;
    f32 f_temp18;
    f32 f_temp19;
    f32 f_temp20;
    f32 f_temp21;
    f32 f_temp22;
    f32 f_temp23;
    f32 f_temp24;
    f32 f_temp25;
    f32 f_temp26;
    f32 f_temp27;
    f32 f_temp28;
    f32 f_temp29;
    f32 f_temp30;
    f32 f_temp31;
    f32 f_temp32;
    f32 f_temp33;
    f32 f_temp34;
    f32 f_temp35;
    f32 f_temp36;
    f32 f_temp37;
    f32 f_temp38;
    f32 f_temp39;
    f32 f_temp40;
    f32 f_temp41;
    f32 f_temp42;
    f32 f_temp43;
    f32 f_temp44;
    f32 f_temp45;
    f32 f_temp46;
    f32 f_temp47;
    f32 f_temp48;
    f32 f_temp49;
    f32 f_temp50;
    f32 f_temp51;
    f32 f_temp52;
    f32 f_temp53;
    f32 f_temp54;
    f32 f_temp55;
    f32 f_temp56;
    f32 f_temp57;
    f32 f_temp58;
    f32 f_temp59;
    f32 f_temp60;
    f32 f_temp61;
    f32 f_temp62;
    f32 f_temp63;
    f32 f_temp64;
    f32 f_temp65;
    f32 f_temp66;
    f32 f_temp67;
    f32 f_temp68;
    f32 f_temp69;
    f32 f_temp70;
    f32 f_temp71;
    f32 f_temp72;
    f32 f_temp73;
    f32 f_temp74;
    f32 f_temp75;
    f32 f_temp76;
    f32 f_temp77;
    f32 f_temp78;
    f32 f_temp79;
    f32 f_temp80;
    f32 f_temp81;
    f32 f_temp82;
    f32 f_temp83;
    f32 f_temp84;
    f32 f_temp85;
    f32 f_temp86;
    f32 f_temp87;
    f32 f_temp88;
    f32 f_val2;
    f32 f_val3;
    f32 f_val4;
    f32 f_val5;
    f32 f_val6;
    f32 f_val7;
    f32 f_val8;
    f32 f_val9;
    f32 f_val10;
    f32 f_val11;
    f32 f_val12;
    f32 f_val13;
    f32 f_val14;
    f32 f_val15;
    f32 f_val16;
    f32 f_val17;
    f32 f_val18;
    f32 f_val19;
    f32 f_val20;
    f32 f_val21;
    f32 f_val22;
    f32 f_val23;
    f32 f_val24;
    f32 f_val25;
    f32 f_val26;
    f32 f_val27;
    f32 f_val28;
    f32 f_val29;
    f32 f_val30;
    f32 f_val31;
    f32 f_val32;
    f32 f_val33;
    f32 f_val34;
    f32 f_val35;
    f32 f_val36;
    f32 f_val37;
    f32 f_val38;
    f32 f_val39;
    f32 f_val40;
    f32 f_val41;
    f32 f_val42;
    f32 f_val43;
    f32 f_val44;
    f32 f_val45;
    f32 f_val46;
    f32 f_val47;
    f32 f_val48;
    f32 f_val49;
    f32 f_val50;
    f32 f_val51;
    f32 f_val52;
    f32 f_val53;
    f32 f_val54;
    f32 f_val55;
    f32 f_val56;
    f32 f_val57;
    f32 f_val58;
    f32 f_val59;
    f32 f_val60;
    f32 f_val61;
    f32 f_val62;
    f32 f_val63;
    f32 f_val64;
    f32 f_val65;
    f32 f_val66;
    f32 f_val67;
    f32 f_val68;
    f32 f_val69;
    f32 f_val70;
    s16 i_temp1;
    s32 i_temp2;
    s16 i_temp3;
    s32 i_temp4;
    s32 i_temp5;
    s32 i_temp6;
    s32 i_temp7;
    s32 i_temp8;
    s32 i_temp9;
    s32 i_temp10;
    s32 i_temp11;
    s32 i_temp12;
    s32 i_temp13;
    s32 i_temp14;
    s32 i_temp15;
    s32 i_temp16;
    s32 i_temp17;
    s32 i_temp18;
    s32 i_temp19;
    s32 i_temp20;
    s32 i_temp21;
    s32 i_temp22;
    s32 i_temp23;
    s32 i_temp24;
    s32 i_temp25;
    s32 i_temp26;
    s32 i_temp27;
    s32 i_temp28;
    s32 i_temp29;
    s32 i_temp30;
    s32 i_temp31;
    s32 i_temp32;
    s32 i_temp33;
    s32 i_temp34;
    s32 i_temp35;
    s32 i_temp36;
    s32 i_temp37;
    s32 i_temp38;
    s32 i_temp39;
    s32 i_temp40;
    s32 i_temp41;
    s32 i_temp42;
    s32 i_temp43;
    s32 i_temp44;
    s32 i_temp45;
    s32 i_temp46;
    s32 i_temp47;
    s32 i_temp48;
    s32 i_val11;
    s32 i_val12;
    s32 i_val13;
    s32 i_val14;
    s32 i_val15;
    s32 i_val16;
    s32 i_val17;
    s32 i_val18;
    s32 i_val19;
    s32 i_val20;
    s32 i_val21;
    s32 i_val22;
    s32 i_val23;
    s32 i_val24;
    s32 i_val25;
    s32 i_val26;
    s32 i_val27;
    s32 i_val28;
    s32 i_val29;
    s32 i_val30;
    s32 i_val31;
    s32 i_val32;
    s32 i_val33;
    s32 i_val34;
    s32 i_val35;
    s32 i_val36;
    s32 i_val37;
    s32 i_val38;
    s32* i_val39;
    s32* i_val40;
    u16 i_temp49;
    u16 i_temp50;
    u16 i_temp51;
    u32 i_temp52;
    u32 i_temp53;
    u32 i_temp54;
    u32 i_temp55;
    u32 i_temp56;
    u32 i_temp57;
    u32 i_temp58;
    u32 i_temp59;
    u32 i_temp60;
    u32 i_temp61;
    u32 i_temp62;
    u32 i_val41;
    u8 i_temp63;
    u8 i_temp64;
    u8 i_temp65;
    u8 i_val42;
    void* i_temp66;
    void* i_temp67;
    void* i_temp68;
    VoicePoolRow *i_temp69;
    void* i_temp70;
    VoicePoolRow *i_temp71;
    VoicePoolRow *i_temp72;
    Moby *i_temp73;
    VoicePoolRow *i_temp74;
    void* i_temp75;
    void* i_temp76;
    void* i_temp77;
    Moby *f_temp89;
    Hero *hero7C;
    f32 turn24;
    f32 ang82;
    f32 min2B;
    Hero *heroA30;
    void* i_temp78;
    void* i_temp79;
    void* i_temp80;
    void* i_temp81;
    void* i_temp82;
    void* i_temp83;
    void* i_temp84;
    void* i_temp85;
    void* i_temp86;
    void* i_temp87;
    void* i_temp88;
    void* i_temp89;
    void* i_temp90;
    void* i_temp91;
    void* i_temp92;
    void* i_temp93;
    void* i_temp94;
    void* i_temp95;
    void* i_temp96;
    void* i_temp97;
    void* i_temp98;
    void* i_temp99;
    void* i_temp100;
    Moby *i_temp101;
    void* i_temp102;
    void* i_temp103;
    void* i_temp104;
    Moby *i_temp105;
    Moby *i_temp106;
    Moby *i_temp107;
    void* i_temp108;
    void* i_temp109;
    void* i_temp110;
    void* i_temp111;
    void* i_val43;
    void* i_val44;
    void* i_val45;
    void* i_val46;
    void* i_val47;
    void* i_val48;

    i_stack14 = g_hero.state.step;
    f_temp89 = g_hero.moby;
    i_stack15 = (s32) (f_temp89->next_seq);
    switch (g_hero.state.current) {                              /* switch 1 */
    case HERO_STATE_IDLE:                                       /* switch 1 */
    case HERO_STATE_LOOK:                                       /* switch 1 */
    case HERO_STATE_STOP:                                       /* switch 1 */
    case HERO_STATE_CROUCH:                                       /* switch 1 */
    case HERO_STATE_VISIBOMB:                                      /* switch 1 */
    case HERO_STATE_LOOK_WITH_WEAPON:                                      /* switch 1 */
    case HERO_STATE_STAND_STILL_30:                                      /* switch 1 */
    case HERO_STATE_DYING:                                      /* switch 1 */
    case HERO_STATE_MAGNET_ATTACK:                                      /* switch 1 */
    case HERO_STATE_STAND_STILL:                                      /* switch 1 */
    case HERO_STATE_ELECTRIC_DEATH:                                      /* switch 1 */
        if (g_hero.wading != 0) {
            part_spawn_jittered_after_delay(0xF, 0x1E);
        }
        if (g_hero.on_ice_ground != 0) {
            hero_build_move_impulse(0.7f, 0.0f);
        } else {
            hero_build_move_impulse(0.5f, 0.040000003f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        i_temp53 = g_hero.state.current;
        if ((i_temp53 == HERO_STATE_LOOK) || (i_temp53 == HERO_STATE_LOOK_WITH_WEAPON)) {
            if (g_hero.hide_hero != 0) {
                (*(VecQuad*)v0) = 0;
                v0[0] = 1.0f;
                matrix_mul_vec3((s32) g_hero.motion.move_dir, (s32)((VecQuad*)v0), (s32)&g_hero_aim_data[0x218]);
                g_hero.motion.move_yaw = ((HeroView *)g_hero_aim_data)->f[0];
                hero_steer_heading(0, 1.44f, 0.0f, 3.4906592f);
                if ((g_hero.item_hands != 0) && (g_hero.state_timer == 0x64)) {
                    if (((HeroView *)g_progress_statistics)->uh[0xD8/2] < 0xFFFF) {
                        ((HeroView *)g_progress_statistics)->uh[0xD8/2]++;
                    }
                    if (((s32)g_frame_counter * 5 + 2) / 6 > ((HeroView *)g_progress_statistics)->u[0xDC/4]) {
                        ((HeroView *)g_progress_statistics)->u[0xDC/4] = ((s32)g_frame_counter * 5 + 2) / 6;
                    }
                    ((HeroView *)g_progress_statistics)->u[0xE0/4] = ((HeroView *)g_progress_statistics)->u[0xE0/4] | (1 << g_current_map_index) | 0x80000000;
                }
            }
        }
        if (g_hero.state.current == HERO_STATE_STOP) {
            if (hero_try_start_grab_pal() != 0) {
                break;
            }
        }
        if (g_hero.state.current == HERO_STATE_CROUCH) {
            if ((g_hero.stick_magnitude > 0.2f) || (i_temp64 = (*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)), (i_temp64 == 0xE)) || (i_temp64 == 0xF)) {
                if (g_hero.state.current == HERO_STATE_CROUCH) {
                    hero_steer_heading(0, 0.0028800003f, 0.10080001f, 0.13962635f);
                }
                if (math_fabs(g_hero.motion.yaw_rate) > 0.0069813184f) {
                    i_temp7 = g_hero.motion.yaw_rate < 0.0f;
                    i_temp7 += 0xE;
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) != i_temp7) {
                        set_hero_animation_pal(i_temp7, 0, 4.0f);
                    }
                    f_temp1 = math_fabs(g_hero.motion.yaw_rate) * 12.564863f;
                    g_hero.anim_speed = f_temp1;
                    if (f_temp1 < 0.55f) {
                        g_hero.anim_speed = 0.55f;
                    }
                    if (g_hero.anim_speed > 2.5f) {
                        g_hero.anim_speed = 2.5f;
                    }
                } else if (g_hero.motion.yaw_rate == 0.0f) {
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) != 0xD) {
                        set_hero_animation_pal(0xD, 0, 6.0f);
                    }
                }
            }
        }
            i_temp62 = g_hero.state.current;
            g_hero.target_speed = 0.0f;
            if (i_temp62 == HERO_STATE_STOP) {
                f_val17 = g_hero.motion.move_slope + 1.0f;
                if (f_val17 > 1.0f) {
                    f_val17 = 1.0f;
                }
                i_temp73 = g_hero.moby;
                f_val43 = f_val17 * 0.0108f;
                g_hero.stop_decel = f_val43;
                if ((i_temp73->seq) == (i_temp73->next_seq)) {
                    f_val38 = g_hero.motion.flat_speed / f_val43;
                    if ((f_val38 > 4.0f) && ((f32) (i_temp73->next_frame) < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, f_val38, 0.5f, -1.0f);
                        if (g_hero.anim_speed > 1.1f) {
                            g_hero.anim_speed = 1.1f;
                        }
                    } else if ((f32) (*(u8*)((s8 *)((char *)g_hero.moby) + 0x41)) > 6.5f) {
                        g_hero.anim_speed = 1.0f;
                    }
                }
            } else if (i_temp62 == HERO_STATE_CROUCH) {
                f_val43 = 0.0108f;
                if (g_hero.on_ice_ground != 0) {
                    f_val43 = 0.00068000006f;
                }
            } else {
                f_val43 = 0.007080001f;
            }
            hero_approach_speed(0.0f, f_val43);
            vec_clear_128((s32)g_hero.motion.velocity);
            hero_shrink_vector_by_amount(f_val43);
            if ((g_hero.on_magnet_ground != 0) && (g_status_flag_b[3] != 0)) {
                i_val15 = (s32)g_hero.motion.velocity;
                if (g_hero.ground_distance > 0.2f) {
                    hero_apply_mode_transform(i_val15, i_val15 + 0x30, 0.0088f);
                } else {
                    hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0216f);
                    if (g_hero.ground_moby != 0) {
                        qcopy(g_hero.motion.pos, g_hero.ground_point);
                        g_hero.ground_distance = 0.0f;
                        g_hero.air_frames = 0;
                    }
                }
            } else {
                DeflectHeroOffSteepSurface_pal(0);
                if (g_hero.air_frames == 0) {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
                } else {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.010000001f);
                    hero_cancel_velocity_into_wall_pal();
                }
            }
        break;
    case HERO_STATE_FREEZE_IN_WATER:                                      /* switch 1 */
        hero7C = &g_hero;
        if (*(s32 *)((char *)(u8 *)hero7C + 0x7A4) == 0) {
            i_temp24 = CreateMoby(0x52A);
            *(s32 *)((char *)(u8 *)hero7C + 0x7A4) = i_temp24;
            if (*(s32 *)((char *)(u8 *)hero7C + 0x7A4) != 0) {
            qcopy((u8 *)i_temp24 + 0x10, hero7C->motion.pos);
            qcopy((u8 *)i_temp24 + 0xF0, hero7C->motion.rot);
            (*(s16*)((s8 *)(i_temp24) + 0x32)) = 0x40;
            (*(s8*)((s8 *)(*(s32 *)((char *)(u8 *)hero7C + 0x7A4)) + 0x31)) = 1;
            (*(s8*)((s8 *)(*(s32 *)((char *)(u8 *)hero7C + 0x7A4)) + 0x30)) = 0;
            (*(u8*)((s8 *)(*(s32 *)((char *)(u8 *)hero7C + 0x7A4)) + 0x23)) = 0U;
            i_temp44 = *(s32 *)((char *)(u8 *)hero7C + 0x7A4);
            (*(u16*)((s8 *)(i_temp44) + 0x34)) = (u16) ((*(u16*)((s8 *)(i_temp44) + 0x34)) | 0x800);
            func_002A0F48(*(s32 *)((char *)(u8 *)hero7C + 0x7A4));
            PlayMobySound(0, 0, *(s32 *)((char *)(u8 *)hero7C + 0x7A4));
            }
        }
        if (*(s32 *)((char *)(u8 *)hero7C + 0x7A4) != 0) {
        (*(u8*)((s8 *)(*(s32 *)((char *)(u8 *)hero7C + 0x7A4)) + 0x23)) += FloatToInt(6.0f);
        i_temp46 = *(s32 *)((char *)(u8 *)hero7C + 0x7A4);
        if ((u8) (*(u8*)((s8 *)(i_temp46) + 0x23)) >= 0x81U) {
            (*(u8*)((s8 *)(i_temp46) + 0x23)) = 0x80U;
        }
        i_temp8 = *(s32 *)((char *)(u8 *)hero7C + 0x7A4);
        i_temp75 = hero7C->moby;
        qcopy((u8 *)i_temp8 + 0x10, (u8 *)i_temp75 + 0x10);
        qcopy((u8 *)i_temp8 + 0xF0, (u8 *)i_temp75 + 0xF0);
        func_002A0F48(i_temp8);
        }
        g_hero.motion.velocity[2] = 0.0f;
        func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vec_length_xy((s32)g_hero.motion.velocity) * 0.90400004f);
        hero_update_height_offset_pal();
        break;
    case HERO_STATE_SWIM:                                      /* switch 1 */
    case HERO_STATE_SWIM_IDLE:                                      /* switch 1 */
    case HERO_STATE_HYDRO_PACK_DASH:                                      /* switch 1 */
        if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if (g_hero.state_timer >= 0x3b) {
                (*(u16*)&g_hero_state_machine_word) = 0xFFFF;
            }
            snd_update_slot_object(5, (s32) g_hero.moby, 0xF);
            actuator_play_pattern(0x16);
        } else {
            i_temp17 = g_hero.sound_slots[5];
            if (i_temp17 != -1) {
                i_temp74 = VOICE_ROW(i_temp17);
                if (((s32)i_temp74->voice.moby) == g_hero.moby) {
                    if ((i_temp74->voice.state) != VOICE_FREE) {
                        snd_stop_voice(i_temp17);
                    }
                }
            }
            g_hero.sound_slots[5] = -1;
        }
        if (g_hero.splash_effect_timer != 0) {
            FastDecTimer((s32) &g_hero.splash_effect_timer);
            i_temp9 = (s32) ((u16) g_hero.splash_effect_timer << 0x10) >> 0x12;
            EmitHeroRandomizedMotionEffects_pal((i_temp9 >= 9) ? 8 : i_temp9, 0, 0);
        }
        if ((g_hero.state.current == HERO_STATE_SWIM) && (g_hero.anim_changing == 0)) {
            f_temp47 = g_hero.anim_frame;
            if (f_temp47 > 0.0f) {
                if (f_temp47 < 10.0f) {
                    EmitHeroRandomizedMotionEffects_pal(4, 1, 0);
                }
            }
        }
        if (g_hero.state.current == HERO_STATE_SWIM_IDLE) {
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                i_temp47 = g_hero.state_timer;
                if (i_temp47 < 0xc) {
                    EmitHeroRandomizedMotionEffects_pal(((s32) (0x11 - i_temp47) / 3) + 1, 1, 0);
                }
            }
        }
        i_temp48 = g_hero.state.step;
        if (i_temp48 == 1) {
            if (g_hero.state_timer == i_temp48) {
                part_emit_hero_dust_and_debris_pal(3, 0x10, 0);
                if (g_ripple_surface != 0) {
                    RippleDisturb(g_ripple_surface, g_ripple_surface_data, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, -0.3f);
                }
                g_hero.splash_effect_timer = 0x3a;
            }
            i_temp31 = g_hero.swim_enter_frames + 1;
            g_hero.swim_enter_frames = i_temp31;
            if (i_temp31 >= 0x22) {
                g_hero.state.step = 0;
            }
        }
        stick_turn = 0.013962637f;
        stick_turn += (g_pad_state.analog[11] > g_pad_state.analog[10] ? g_pad_state.analog[11] : g_pad_state.analog[10]) * 0.010471976f;
        f_val30 = 0.0f;
        
        if ((((((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_CROSS | PAD_SQUARE)) == 0x80)) || (g_hero.state.step == 1)) {
            f_val32 = g_pad_state.analog[11] * 1.5f;
            if (f_val32 > 1.0f) {
                f_val32 = 1.0f;
            }
            if (f_val32 < 0.2f) {
                f_val32 = 0.2f;
            }
            if (g_pad_state.model != 0x79) {
                i_temp5 = g_hero.swim_square_hold_frames + 1;
                g_hero.swim_cross_hold_frames = 0U;
                f_val32 = ((f32) (s16) i_temp5 * 0.029411765f) + 0.5f;
                g_hero.swim_square_hold_frames = (u16) i_temp5;
                if (f_val32 > 1.0f) {
                    f_val32 = 1.0f;
                }
            }
            if ((g_hero.state.step == 1) && (f_val32 < 0.35f)) {
                f_val32 = 0.35f;
            }
            f_val30 = f_val32 * 1.361357f;
        } else if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS) {
            f_val31 = g_pad_state.analog[10] * 1.5f;
            if (f_val31 > 1.0f) {
                f_val31 = 1.0f;
            }
            if (f_val31 < 0.2f) {
                f_val31 = 0.2f;
            }
            if (g_pad_state.model != 0x79) {
                cntA40 = g_hero.swim_cross_hold_frames + 1;
                g_hero.swim_square_hold_frames = 0U;
                g_hero.swim_cross_hold_frames = cntA40;
                f_val31 = ((f32) (s16) cntA40 * 0.029411765f) + 0.5f;
                if (f_val31 > 1.0f) {
                    f_val31 = 1.0f;
                }
            }
            if ((f32) g_hero.underwater_air < 1500.0f) {
                f_val31 = 1.0f;
            }
            f_val30 = f_val31 * -1.361357f;
        } else {
            g_hero.swim_cross_hold_frames = 0U;
            g_hero.swim_square_hold_frames = 0U;
        }
        if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS) {
            g_hero.jump_button_frames = (u16) (g_hero.jump_button_frames + 1);
            if (g_pad_state.analog[10] > 0.75f) {
                i_temp4 = g_hero.swim_hard_press_frames + 1;
                g_hero.swim_hard_press_frames = i_temp4;
                if ((s16) i_temp4 >= 0x4c) {
                    i_temp50 = ((HeroView *)g_progress_statistics)->uh[0x84/2];
                    if (i_temp50 <= 0xFFFEU) {
                        ((HeroView *)g_progress_statistics)->uh[0x84/2] = (u16) (i_temp50 + 1);
                    }
                }
                i_temp32 = (*(s32*)&g_frame_counter);
                if ((u32) ((HeroView *)g_progress_statistics)->u[0x88/4] < (u32) (((s32)i_temp32 * 5 + 2) / 6)) {
                    ((HeroView *)g_progress_statistics)->u[0x88/4] = (u32) (((s32)i_temp32 * 5 + 2) / 6);
                }
                ((HeroView *)g_progress_statistics)->i[0x8C/4] = (s32) (((HeroView *)g_progress_statistics)->i[0x8C/4] | (1 << (*(s32*)&g_current_map_index)) | 0x80000000);
            } else {
                g_hero.swim_hard_press_frames = 0U;
            }
        } else {
            g_hero.jump_button_frames = 0U;
            g_hero.swim_hard_press_frames = 0U;
        }
        if (g_pad_state.pressed & PAD_CROSS) {
            hp32 = &g_hero;
            if ((g_frame_l20_counter - *(s32 *)((char *)(u8 *)hp32 + 0xA54)) < 0x3a) {
                (hp32->swim_cross_tap_count)++;
            }
            *(s32 *)((char *)(u8 *)hp32 + 0xA54) = g_frame_l20_counter;
        }
        if ((s16) g_hero.jump_button_frames >= 0x3b) {
            g_hero.swim_cross_tap_count = 0;
        }
        if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_SQUARE) {
            g_hero.swim_cross_tap_count = 0;
        }
        if (g_hero.state.current == HERO_STATE_SWIM_IDLE) {
            f_val30 = 0.0f;
        }
        f_temp55 = g_hero.motion.rot[1];
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], f_val30, (s32) ((char *)&g_hero + 0xA28), 0.0216f, 0.28800002f, stick_turn, 0);
        f_temp77 = fast_subtract_rotations(g_hero.motion.rot[1], f_temp55);
        hero_resolve_stick_direction(1.0f, 0);
        hero_steer_heading(0, 0.01008f, 0.115200005f, 0.10471977f);
        g_hero.swim_yaw_rate = (f32) g_hero.motion.yaw_rate;
        fast_dec_word_timer((s32) &g_hero.swim_enter_timer);
        if (g_hero.state.step == 1) {
            g_hero.target_speed = 0.120000005f;
        } else if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_R2 | PAD_R1)) {
                g_hero.target_speed = 0.14000002f;
            } else {
                g_hero.target_speed = 0.056000005f;
            }
        } else {
            g_hero.target_speed = 0.060000002f;
        }
        f_val66 = g_hero.stick_magnitude;
        if (((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_CROSS | PAD_SQUARE)) || (g_hero.state.step == 1)) {
            if (f_val66 < 1.0f) {
                f_val66 = 1.0f;
            }
        }
        if (g_hero.stick_magnitude > 0.15f) {
            f_val9 = 0.35f;
            if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
                f_val9 = 0.4f;
            }
            if (f_val66 < f_val9) {
                f_val66 = f_val9;
            }
        }
        if ((g_hero.state.current != HERO_STATE_HYDRO_PACK_DASH) || !((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_R2 | PAD_R1))) {
            g_hero.target_speed = (f32) (g_hero.target_speed * f_val66);
        }
        if (fast_dec_word_timer((s32)&g_hero.puff_timer) != 0) {
            heroA30 = &g_hero;
            moby_transform_joint_to_world((s32) g_hero.moby, 4, (s32)((VecQuad*)v0));
            (*(VecQuad*)v20) = 0;
            v20[0] = 0.4f;
            matrix_mul_vec3((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (s32) g_hero.moby->rot_rows);
            FastVecAdd((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v20));
            qcopy(v10, g_hero.motion.displacement);
            vec_scale_to_length((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), 0.030000001f);
            FastVecAdd((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), (s32) ((VecQuad*)v20));
            v10[2] += 0.040000003f;
            part_spawn_bubble_pal((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), 25200.0f, -1.0f);
            if ((f32) math_random_int_below(0x64) < 40.0f) {
                i_val16 = 3;
                i_val20 = 0x9;
            } else {
                i_val16 = 0x21;
                i_val20 = 0x4b;
            }
            heroA30->puff_timer = math_random_int_range(i_val16, i_val20);
        }
        if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if (FastDecTimer((s32) &g_hero.pack_particle_timer) != 0) {
                i_temp98 = g_hero.items[3].moby;
                if (i_temp98 != 0) {
                    if ((*(s16*)((s8 *)(i_temp98) + 0xAA)) == 0x261) {
                        for (i_val24 = 0; i_val24 < 4; i_val24++) {
                            moby_transform_joint_to_world((s32) i_temp98, i_val24 % 2, (s32)((VecQuad*)v0));
                            (*(VecQuad*)v20) = 0;
                            v20[0] = -0.15f;
                            matrix_mul_vec3((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (s32) g_hero.moby->rot_rows);
                            FastVecAdd((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v20));
                            v0[0] += math_random_float_range(0.0f, 0.03f);
                            v0[1] += math_random_float_range(0.0f, 0.03f);
                            v0[2] += math_random_float_range(0.0f, 0.03f);
                            qcopy(v10, g_hero.motion.displacement);
                            vec_add_offset((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), -0.015000001f, g_hero.motion.rot[2], g_hero.motion.rot[1]);
                            g_hero.pack_particle_timer = FloatToInt((0.14000002f - g_hero.ground_speed) * 28.571424f);
                            part_spawn_bubble_pal((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), math_random_float_range(6300.0f, 9450.0f), -1.0f);
                        }
                    }
                }
            }
            if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
                hero_approach_speed(0.0052000005f, 0.0032000002f);
            } else {
                goto block_198;
            }
        } else {
block_198:
            hero_approach_speed(0.0028000001f, 0.0016000001f);
        }
        f_temp74 = FastAddRotations(-g_hero.motion.rot[1], 0.0f);
        i_temp54 = g_hero.state.current;
        if (i_temp54 == HERO_STATE_HYDRO_PACK_DASH) {
            vec_build_spherical_offset((s32) g_hero.motion.velocity, g_hero.ground_speed, g_hero.motion.rot[2], f_temp74);
        } else if (i_temp54 == HERO_STATE_SWIM) {
            f_val33 = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_l20_blend_table, 0x1E) * 5.0f;
            if ((g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) && (g_hero.state_timer < 0xc) && (f_val33 < 0.09f)) {
                f_val33 = 0.09f;
            }
            vec_build_spherical_offset((s32)g_hero.motion.velocity, f_val33, g_hero.motion.rot[2], f_temp74);
        } else if (i_temp54 == HERO_STATE_SWIM_IDLE) {
            i_stack1 = FastVecLength((s32) g_hero.motion.momentum);
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                ApproachValue((s32) &i_stack1, 0.0f, 0.0032000002f);
            } else {
                ApproachValue((s32) &i_stack1, 0.0f, 0.0016000001f);
            }
            vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, i_stack1);
            qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        }
        DeflectHeroOffSteepSurface_pal(0);
        f_temp75 = g_hero.swim_yaw_rate * FastCos(f_temp74) * -7.0f;
        math_approach_with_velocity((s32) g_hero.motion.rot, f_temp75, (s32) ((char *)&g_hero + 0xA24), 0.007f, 0.17f, 0.024434613f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        f_temp81 = f_temp77 * 47.0f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x114/4] = f_temp81;
        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = (f32) (f_temp75 * 1.5f);
        ((HeroView *)g_hero_l20_state_alias)->f[0x110/4] = (f32) (f_temp75 * 1.4f);
        if (f_temp81 > 0.8726647f) {
            ((HeroView *)g_hero_l20_state_alias)->f[0x114/4] = 0.8726647f;
        } else if (f_temp81 < -0.8726647f) {
            ((HeroView *)g_hero_l20_state_alias)->f[0x114/4] = -0.8726647f;
        }
        f_temp48 = f_temp77 * 40.0f;
        f_temp22 = f_temp75 * 1.1f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x364/4] = 0.03f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x368/4] = 0.22f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x324/4] = f_temp48;
        ((HeroView *)g_hero_l20_state_alias)->f[0x328/4] = f_temp22;
        ((HeroView *)g_hero_l20_state_alias)->f[0x414/4] = 0.03f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x418/4] = 0.22f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x3D4/4] = f_temp48;
        ((HeroView *)g_hero_l20_state_alias)->f[0x3D8/4] = f_temp22;
        break;
    case HERO_STATE_SWIM_HURT:                                      /* switch 1 */
        i_temp10 = 0xA - ((s32) g_hero.state_timer / 3);
        i_temp85 = g_hero.motion.velocity;
        EmitHeroRandomizedMotionEffects_pal((i_temp10 >= 9) ? 8 : i_temp10, 0, 0);
        g_hero.motion.velocity[2] = 0.0f;
        func_L00_002EE4D8((s32) i_temp85, (s32) i_temp85, vec_length_xy((s32) i_temp85) * 0.90400004f);
        DeflectHeroOffSteepSurface_pal(0);
        break;
    case HERO_STATE_WATER_SURFACE_HURT:                                      /* switch 1 */
        part_spawn_jittered_after_delay(0xF, 0x1E);
        g_hero.motion.velocity[2] = 0.0f;
        func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vec_length_xy((s32)g_hero.motion.velocity) * 0.90400004f);
        DeflectHeroOffSteepSurface_pal(0);
        hero_update_height_offset_pal();
        break;
    case HERO_STATE_DROWN:                                      /* switch 1 */
    case HERO_STATE_DYING_UNDERWATER:                                      /* switch 1 */
        i_stack2 = FastVecLength((s32)g_hero.motion.momentum);
        ApproachValue((s32) &i_stack2, 0.0f, 0.0016000001f);
        vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, i_stack2);
        qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        if (fast_dec_word_timer((s32) (((void*)((char *)&g_hero + 0x160)) + 0x8D0)) == 2) {
            i_temp93 = ((void*)((char *)&g_hero + 0x160)) - 0x160;
            moby_transform_joint_to_world((*(s32*)((s8 *)(i_temp93) + 0x2290)), 4, (s32)((VecQuad*)v0));
            (*(VecQuad*)v20) = 0;
            v20[0] = 0.4f;
            matrix_mul_vec3((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (*(s32*)((s8 *)(i_temp93) + 0x2290)) + 0xC0);
            FastVecAdd((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v20));
            qcopy(v10, g_hero.motion.displacement);
            vec_scale_to_length((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), 0.030000001f);
            FastVecAdd((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), (s32) ((VecQuad*)v20));
            v10[2] += 0.040000003f;
            part_spawn_bubble_pal((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), 25200.0f, -1.0f);
            i_temp33 = (*(s32*)((s8 *)(i_temp93) + 0x1B8));
            if (i_temp33 < 0x21) {
                lim67 = 5;
                i_val29 = math_random_int_range(2, 4) + ((s32) (*(s32*)((s8 *)(i_temp93) + 0x1B8)) / lim67);
                goto block_224;
            }
            if (i_temp33 >= 0x3b) {
                i_val29 = math_random_int_range(0x8, 0x11);
block_224:
                (*(s32*)((s8 *)(i_temp93) + 0xA30)) = i_val29;
            }
        }
        if (g_hero.water_spring_vel > 0.0f) {
            g_hero.water_spring_vel = 0.0f;
        }
        ApproachValue((s32) &g_hero.water_spring_vel, -0.030000001f, 0.0006f);
        g_hero.motion.velocity[2] = (f32) g_hero.water_spring_vel;
        break;
    case HERO_STATE_WATER_SURFACE_MOVE:                                      /* switch 1 */
    case HERO_STATE_WATER_SURFACE_ENTRY:                                      /* switch 1 */
        if (g_hero.state.current == HERO_STATE_WATER_SURFACE_ENTRY) {
            part_spawn_jittered_after_delay(0xF, 0x1E);
        }
        if (g_hero.motion.flat_speed > 0.030000001f) {
            part_emit_hero_trail_spark_pal(4, 0xC);
        }
        if ((g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) && (g_hero.motion.flat_speed > 0.020000001f)) {
            part_emit_hero_side_particles_pal(0, 1);
        }
        if (g_hero.splash_effect_timer != 0) {
            g_hero.splash_effect_timer -= 1;
            i_temp11 = g_hero.splash_effect_timer >> 3;
            EmitHeroRandomizedMotionEffects_pal((i_temp11 >= 7) ? 6 : i_temp11, 0, 0);
        }
        g_hero.anim_speed = 0.6f;
        hero_resolve_stick_direction(0.060000002f, 0);
        if ((g_pad_state.no_direction == 0) && (g_hero.target_speed < 0.030000001f)) {
            g_hero.target_speed = 0.030000001f;
        }
        hero_steer_heading(0, 0.01008f, 0.115200005f, 0.10471977f);
        fast_dec_word_timer((s32)&g_hero.surface_still_timer);
        if (g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) {
            if ((g_pad_state.no_direction != 0) && (g_hero.surface_still_timer != 0)) {
                g_hero.target_speed = 0.060000002f;
            }
            if (math_fabs(g_hero.motion.yaw_error) > 0.78539824f) {
                g_hero.target_speed = 0.0f;
            }
            hero_approach_speed(0.0016000001f, 0.002f);
            f_temp66 = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_l20_blend_table, 0x1E) * 5.5f;
            g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.motion.rot[2]) * f_temp66);
            f_temp24 = FastSin(g_hero.motion.rot[2]) * f_temp66;
            g_hero.motion.velocity[2] = 0.0f;
            g_hero.motion.velocity[1] = f_temp24;
        } else {
            g_hero.ground_speed = 0.0f;
            vec_clear_128((s32)g_hero.motion.velocity);
        }
        if ((g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) && (g_hero.anim_changing == 0)) {
            f_temp49 = g_hero.anim_frame;
            if ((f_temp49 > 0.0f) && (f_temp49 < 10.0f)) {
                EmitHeroRandomizedMotionEffects_pal(4, 1, 0);
            }
        }
        hero_shrink_vector_by_amount(0.00168f);
        DeflectHeroOffSteepSurface_pal(0);
        hero_update_height_offset_pal();
        break;
    case HERO_STATE_BIKE_85:                                      /* switch 1 */
        i_temp76 = g_hero.ship_moby;
        qcopy(g_hero.motion.pos, (u8 *)i_temp76 + 0x10);
        qcopy(g_hero.motion.rot, (u8 *)i_temp76 + 0xF0);
        break;
    case HERO_STATE_BIKE_RACE:                                      /* switch 1 */
        FastVecScale((s32)((VecQuad*)v0), (s32)g_hero.gravity_dir, -1.0f);
        f_val34 = 0.0f;
        if (g_hero.stick_magnitude > 0.2f) {
            f_val34 = -g_hero.stick_y * 0.75f;
        }
        math_spring_float_to_goal((s32)&g_hero.slip_lean, (s32)&g_hero.slip_lean_vel, f_val34, 0.01008f, 0.43200004f, 0.036000002f);
        FastVecScale((s32) ((VecQuad*)v10), (s32)((u8 *)&g_hero), g_hero.slip_lean);
        FastVecAdd((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v10));
        vec_scale_to_length((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), 1.0f);
        hero_apply_reference_tilt_rotation((s32)((VecQuad*)v0), (s32) ((VecQuad*)v30), 0, 0.036000002f, 0.57600003f, 0.0f);
        g_hero.ground_speed = 0.26000002f;
        vec_scale_to_length((s32)g_hero.motion.velocity, (s32)((u8 *)&g_hero), 0.26000002f);
        cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
        vec_clear_128((s32)((VecQuad*)v0));
        v0[1] = -g_hero.stick_x;
        matrix_mul_vec3((s32)g_hero.motion.move_dir, (s32)((VecQuad*)v0), (s32)&g_hero_aim_data[0x218]);
        hero_steer_heading(0, 0.028800001f, 0.43200004f, 0.04188791f);
        break;
    case HERO_STATE_WAIT_FOR_ITEM_RELEASE_THEN_IDLE:                                      /* switch 1 */
        anim2F = -1;
        blend2F = 0;
        if (g_hero.on_ice_ground != 0) {
            hero_build_move_impulse(0.7f, 0.0f);
        } else {
            hero_build_move_impulse(0.5f, 0.040000003f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        hero_approach_speed(0.007080001f, 0.007080001f);
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.007080001f);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) (((void*)((char *)&g_hero + 0xF0)) + 0x20), 0.010000001f);
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0216f);
        }
        if ((anim2F != -1) && ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x42)) != 0x36)) {
            set_hero_animation_pal(anim2F, 0, (f32) blend2F);
        } else {
            i_temp106 = g_hero.moby;
            if (((i_temp106->anim_flags) & 2) && ((i_temp106->seq) == 0x36)) {
                set_hero_animation_pal(hero_get_weapon_or_form_id(0), 0, 4.0f);
            }
        }
        break;
    case HERO_STATE_PULL_SHOOT:                                      /* switch 1 */
    case HERO_STATE_PULL:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        g_hero.target_speed = 0.0f;
        hero_approach_speed(0.007080001f, 0.007080001f);
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.007080001f);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity, 0.0088f);
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0216f);
        }
        i_val48 = g_hero.pull_target;
        if (i_val48 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan((*(f32*)((s8 *)(i_val48) + 0x10)) - (f_temp89->position[0]), (*(f32*)((s8 *)(i_val48) + 0x14)) - (f_temp89->position[1]));
            hero_steer_heading(0, 0.028800001f, 0.21600002f, 0.12566373f);
        }
        break;
    case HERO_STATE_GRAPPLE_SHOOT:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        g_hero.target_speed = 0.0f;
        hero_approach_speed(0.007080001f, 0.007080001f);
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.007080001f);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity, 0.0088f);
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0216f);
        }
        i_val1 = g_hero.grapple_target;
        if (i_val1 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan((*(f32*)((s8 *)(i_val1) + 0x10)) - (f_temp89->position[0]), (*(f32*)((s8 *)(i_val1) + 0x14)) - (f_temp89->position[1]));
            hero_steer_heading(0, 0.028800001f, 0.21600002f, 0.12566373f);
        }
        break;
    case HERO_STATE_GRAPPLE_PULL:                                      /* switch 1 */
        qcopy(v0, g_hero.grapple_target->position);
        f_temp25 = fast_vec_dist((s32) g_hero.motion.pos, (s32)((VecQuad*)v0));
        g_hero.grapple_distance = f_temp25;
        g_hero.target_arrival_frames = 5e1f;
        if (g_hero.grapple_pull_speed > 0.0f) {
            g_hero.target_arrival_frames = (f32) (f_temp25 / g_hero.motion.full_speed);
        }
        i_temp34 = g_hero.state.step;
        if (i_temp34 == 0) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.54f, 0.032f);
            i_temp102 = g_hero.grapple_target;
            f_val48 = fast_arc_tan((*(f32*)((s8 *)(i_temp102) + 0x10)) - (f_temp89->position[0]), (*(f32*)((s8 *)(i_temp102) + 0x14)) - (f_temp89->position[1]));
            if (g_hero.platform_moby != 0) {
                if (FastDiffRots(g_hero.motion.rot[2], f_val48) > 1.5707964f) {
                    f_val48 = FastAddRotations(f_val48, 3.1415927f);
                }
            }
            g_hero.motion.move_yaw = f_val48;
            hero_steer_heading(0, 0.0432f, 0.21600002f, 0.14660768f);
        } else if (i_temp34 == 1) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.0f, 0.016800001f);
        }
        if ((math_solve_quadratic((s32) &i_stack3, (s32) &i_stack4, -0.008400001f, g_hero.grapple_pull_speed, 1.9f - g_hero.grapple_distance) > 0) && (i_stack3 > 0.0f)) {
            g_hero.target_arrival_frames = i_stack3;
            g_hero.state.step = 1;
        }
        g_hero.unk_226 = 3;
        if (g_hero.target_arrival_frames < 17.0f) {
            g_hero.grapple_pull_ending = 1;
        }
        if (g_hero.grapple_pull_ending != 0) {
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, 0.0f, 0.0767945f);
        } else {
            turn24 = FastAddRotations(-fast_arc_tan(vec_distance_xy((s32) g_hero.motion.pos, (s32)((VecQuad*)v0)), v0[2] - g_hero.motion.pos[2]), 1.5707965f);
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, turn24, 0.12915438f);
        }
        v20[0] = FastCos(FastAddRotations(g_hero.motion.rot[2], -1.5707965f)) * -0.57f;
        f_temp26 = FastSin(FastAddRotations(g_hero.motion.rot[2], -1.5707965f)) * -0.57f;
        v20[2] = 0;
        v20[1] = f_temp26;
        FastVecAdd((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (s32) g_hero.motion.pos);
        FastVecSub((s32) ((VecQuad*)v10), (s32) g_hero.grapple_target->position, (s32) ((VecQuad*)v20));
        vec_scale_to_length((s32) g_hero.motion.velocity, (s32) ((VecQuad*)v10), g_hero.grapple_pull_speed);
        f_temp27 = g_hero.target_arrival_frames;
        if (f_temp27 < 25.0f) {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - ((25.0f - f_temp27) * 0.011600001f));
        }
        break;
    case HERO_STATE_GRAPPLE_HANG:                                      /* switch 1 */
        ApproachValue((s32)&g_hero.tether_radius, g_hero.grapple_target_radius, 0.20000002f);
        qcopy(g_hero.motion.velocity, g_hero.motion.displacement);
        FastVecScale((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.9f);
        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.006f);
        qcopy(v0, g_hero.grapple_target->position);
        g_hero.grapple_distance = fast_vec_dist((s32)g_hero.motion.pos, (s32)((VecQuad*)v0));
        FastVecAdd((s32) ((VecQuad*)v10), (s32)g_hero.motion.pos, (s32)g_hero.motion.velocity);
        FastVecSub((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v10), (s32)((VecQuad*)v0));
        vec_scale_to_length((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v30), g_hero.tether_radius);
        FastVecAdd((s32) ((VecQuad*)v20), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v30));
        FastVecSub((s32)g_hero.motion.velocity, (s32) ((VecQuad*)v20), (s32)g_hero.motion.pos);
        break;
    case HERO_STATE_GRAPPLE_SWING:                                      /* switch 1 */
        if ((g_hero.anim_flags & 2) && ((f_temp89->next_seq) == 0x34)) {
            set_hero_animation_pal(0x35, 0xA, 1e1f);
            g_hero.anim_speed = 0.3f;
        }
        i_temp107 = g_hero.swing_target_moby;
        f_temp80 = g_hero.motion.velocity[2];
        if (i_temp107 != 0) {
            i_temp103 = (i_temp107->pvars);
            if ((i_temp103 != 0) && ((*(s32*)((s8 *)(i_temp103) + 0x34)) != 0)) {
                f_val49 = (i_temp107->rot[2]);
                if (FastDiffRots(f_val49, g_hero.motion.rot[2]) > 90.0f) {
                    f_val49 = FastAddRotations(f_val49, 3.1415927f);
                }
                math_approach_with_velocity((s32) &g_hero.swing_yaw, f_val49, (s32) &g_hero.swing_yaw_vel, 0.028800001f, 0.43200004f, 0.0f, 0);
            }
        }
        g_hero.motion.move_yaw = (f32) g_hero.swing_yaw;
        hero_steer_heading(0, 0.028800001f, 0.43200004f, 0.094247796f);
        FastVecSub((s32)((VecQuad*)v0), (s32) g_hero.swing_target_moby->position, (s32) g_hero.motion.pos);
        vec_scale_to_length((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), 1.0f);
        if (v0[2] < 0.23f) {
            v0[2] = 0.23f;
        }
        vec_clear_128((s32) ((VecQuad*)v60));
        v60[2] = g_hero.motion.rot[2];
        euler_to_matrix((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v60));
        matrix_from_basis_rows((s32) ((VecQuad*)m70), (s32) ((VecQuad*)v20));
        transform_vector((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), (s32) ((VecQuad*)m70));
        v10[0] = -fast_arc_tan(square_root((v0[0] * v0[0]) + (v0[2] * v0[2])), v0[1]);
        f_temp28 = fast_arc_tan(v0[2], v0[0]);
        v10[1] = f_temp28;
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], f_temp28, (s32) &g_hero.motion.rot_spring_vel[1], 0.057600003f, 0.28800002f, 0.19198625f, 0);
        math_approach_with_velocity((s32) g_hero.motion.rot, v10[0], (s32) g_hero.motion.rot_spring_vel, 0.057600003f, 0.28800002f, 0.19198625f, 0);
        i_val27 = g_hero.motion.pos[2] < (*(f32*)((s8 *)((char *)g_hero.swing_target_moby) + 0x18));
        if (g_hero.swing_hooked != 0) {
            if ((i_val27 != 0) && (g_hero.state_timer >= 0x22) && (g_hero.stick_magnitude > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                f_val50 = g_hero.stick_magnitude * 0.0042000003f;
                if (f_val50 > 0.10000001f) {
                    f_val50 = 0.10000001f;
                }
                vB0[0] = FastCos(g_hero.motion.move_yaw) * f_val50;
                f_temp29 = FastSin(g_hero.motion.move_yaw) * f_val50;
                i_temp66 = g_hero.motion.velocity;
                (*(s32*)&vB0[2]) = 0;
                vB0[1] = f_temp29;
                FastVecAdd((s32) i_temp66, (s32) i_temp66, (s32) ((VecQuad*)vB0));
            }
            if (g_hero.swing_hooked != 0) {
                i_temp94 = &g_hero.motion;
                if ((vec_distance_xy((s32) i_temp94, (s32) g_hero.swing_target_moby->position) < (g_hero.swing_rest_length * 1.57f)) || (g_hero.ground_distance > 1.5f)) {
                    i_temp86 = g_hero.motion.velocity;
                    hero_apply_mode_transform((s32) i_temp86, (s32) g_hero.motion.displacement, 0.016f);
                    if ((g_hero.swing_entry_push != 0) && (cam_get_view_space_height((s32) i_temp86) > 0.0f)) {
                        FastVecSub((s32) ((VecQuad*)vB0), (s32) i_temp94, (s32) g_hero.swing_target_moby->position);
                        hero_apply_mode_transform((s32) i_temp86, (s32) i_temp86, 0.0228f);
                    }
                }
                f_temp67 = FastVecLength((s32)g_hero.motion.velocity) * 0.0003f;
                FastVecScale((s32) ((VecQuad*)vB0), (s32)g_hero.motion.velocity, -1.0f);
                vec_scale_to_length((s32) ((VecQuad*)vB0), (s32) ((VecQuad*)vB0), f_temp67);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vB0));
            }
        }
        i_temp104 = g_hero.swing_target_moby;
        if (i_temp104 != 0) {
            i_temp78 = (*(void**)((s8 *)(i_temp104) + 0x68));
            i_temp87 = g_hero.motion.velocity;
            if (i_temp78 != 0) {
                f_temp30 = FastVecLength((s32) i_temp87);
                f_temp31 = (*(f32*)((s8 *)(i_temp78) + 0xC));
                i_stack5 = f_temp30;
                if (f_temp31 < f_temp30) {
                    ApproachValue((s32) &i_stack5, f_temp31, 0.006f);
                    vec_scale_to_length((s32) i_temp87, (s32) i_temp87, i_stack5);
                }
            }
        }
        f_temp2 = FastAddRotations(g_hero.motion.rot[2], -1.5707965f);
        i_temp100 = &g_hero.motion;
        i_temp99 = g_hero.motion.velocity;
        vD0[0] = FastCos(f_temp2) * 0.15f;
        f_temp3 = FastSin(f_temp2) * 0.15f;
        (*(s32*)&vD0[2]) = 0;
        vD0[1] = f_temp3;
        FastVecAdd((s32) vD0, (s32) vD0, (s32) i_temp100);
        FastVecAdd((s32) ((VecQuad*)vB0), (s32) vD0, (s32) i_temp99);
        FastVecSub((s32) ((VecQuad*)vC0), (s32) ((VecQuad*)vB0), (s32) g_hero.swing_target_moby->position);
        vec_scale_to_length((s32) ((VecQuad*)vC0), (s32) ((VecQuad*)vC0), g_hero.swing_length);
        FastVecAdd((s32) ((VecQuad*)vB0), (s32) g_hero.swing_target_moby->position, (s32) ((VecQuad*)vC0));
        FastVecSub((s32) i_temp99, (s32) ((VecQuad*)vB0), (s32) vD0);
        f_temp68 = g_hero.swing_length;
        math_spring_float_to_goal((s32) &g_hero.swing_length, (s32) &g_hero.swing_length_vel, g_hero.swing_rest_length, g_hero.swing_rope_spring_k, g_hero.swing_rope_damping, g_hero.swing_rope_max_speed);
        f_temp69 = g_hero.swing_length - f_temp68;
        if (g_hero.swing_length < FastVecLength((s32) ((VecQuad*)vC0))) {
            vec_scale_to_length((s32) ((VecQuad*)vC0), (s32) ((VecQuad*)vC0), f_temp69);
            FastVecAdd((s32) i_temp100, (s32) i_temp100, (s32) ((VecQuad*)vC0));
        }
        if ((g_hero.swing_entry_push != 0) && (i_val27 != 0)) {
            min2B = 0.28000003f;
            f_temp4 = vec_length_xy((s32) i_temp99);
            i_stack6 = f_temp4;
            if (f_temp4 < min2B) {
                math_spring_float_to_goal((s32) &i_stack6, (s32) &g_hero.swing_push_speed, min2B, 0.06768f, 0.43200004f, 0.0f);
                vB0[0] = FastCos(g_hero.swing_yaw) * g_hero.swing_push_speed;
                f_temp5 = FastSin(g_hero.swing_yaw);
                vB0[2] = 0.0f;
                vB0[1] = f_temp5 * g_hero.swing_push_speed;
                FastVecAdd((s32) i_temp99, (s32) i_temp99, (s32) ((VecQuad*)vB0));
            }
        }
        if ((g_hero.swing_hooked != 0) && (g_hero.air_frames != 0) && (((f_temp80 < 0.0f) && (g_hero.motion.velocity[2] > 0.0f)) || (g_hero.swing_anim_dir != 0))) {
            g_hero.swing_entry_push = 0;
            f_temp70 = square_root(g_hero.swing_rest_length / g_hero.swing_gravity) * 3.1415927f;
            i_temp3 = g_hero.swing_anim_dir;
            if (i_temp3 != 0) {
                i_val30 = i_temp3 == 1;
            } else {
                (*(VecQuad*)vB0) = *(VecQuad *)g_hero.motion.displacement;
                i_val30 = hero_get_speed_along_forward((s32) ((VecQuad*)vB0)) > 0.0f;
            }
            if (i_val30 != 0) {
                if ((f_temp89->next_seq) != 0x35) {
                    set_hero_animation_pal(0x35, 6, 14.0f);
                    g_hero.swing_anim_dir = 1;
                } else {
                    i_temp105 = g_hero.moby;
                    if ((i_temp105->seq) == (i_temp105->next_seq)) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, f_temp70, 0.5f, -1.0f);
                        g_hero.swing_anim_dir = 0;
                    }
                }
            } else if ((f_temp89->next_seq) != 0x35) {
                set_hero_animation_pal(0x35, 0x15, 7.0f);
                g_hero.swing_anim_dir = 2;
            } else {
                i_temp101 = g_hero.moby;
                if ((i_temp101->seq) == (i_temp101->next_seq)) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, f_temp70, 0.5f, -1.0f);
                    g_hero.swing_anim_dir = 0;
                }
            }
        }
        break;
    case HERO_STATE_WRENCH_SLAM:                                      /* switch 1 */
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l20_action_table[g_hero.attack_record].w[0x18/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        g_hero.target_speed = 0.0f;
        if (g_hero.on_ice_ground != 0) {
            i_temp12 = (s32)g_hero.melee_target;
            if (i_temp12 != 0) {
                f_temp50 = vec_distance_xy((s32) g_hero.motion.pos, i_temp12 + 0x10);
                i_val36 = 0;
                if ((g_hero.on_quicksand != 0) || (g_hero.on_deadly_ground != 0) || (g_hero.on_burning_ground != 0)) {
                    i_val36 = 1;
                }
                if (((f_temp50 > 2.0f) && (f_temp50 < 5.0f)) || (i_val36 != 0)) {
                    g_hero.target_speed = 0.09f;
                }
                hero_approach_speed(0.0016000001f, 0.0016000001f);
                g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.motion.rot[2]) * g_hero.ground_speed);
                g_hero.motion.velocity[1] = (f32) (FastSin(g_hero.motion.rot[2]) * g_hero.ground_speed);
            } else {
                hero_approach_speed(0.00080000004f, 0.00080000004f);
                i_temp67 = g_hero.motion.velocity;
                cam_set_view_space_vector_length((s32) i_temp67, (s32) i_temp67, g_hero.ground_speed);
            }
        } else {
            i_val25 = 0;
            if ((*(s64 *)&g_hero.ground_type & (0xFFFFULL << 40)) || (g_hero.on_deadly_ground != 0) || (g_hero.ground_distance > 4.0f)) {
                i_val25 = 1;
            }
            i_temp13 = (s32)g_hero.melee_target;
            if (i_temp13 != 0) {
                FastVecSub((s32)((VecQuad*)v0), i_temp13 + 0x10, (s32) g_hero.motion.pos);
                f_temp6 = cam_get_view_space_vector_length((s32)((VecQuad*)v0));
                if (((f_temp6 > 2.0f) && (f_temp6 < 5.0f)) || (i_val25 != 0)) {
                    g_hero.target_speed = 0.09f;
                }
                hero_approach_speed(0.010000001f, 0.010000001f);
                vec_scale_to_length((s32) ((VecQuad*)v10), (s32)((u8 *)&g_hero), g_hero.ground_speed);
                cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)v10));
            } else {
                if ((i_val25 != 0) && (g_hero.state_timer < 0x3a)) {
                    g_hero.target_speed = 0.09f;
                }
                hero_approach_speed(0.006f, 0.006f);
                cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, g_hero.ground_speed);
            }
        }
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = g_hero.attack_target_yaw;
            qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
            hero_steer_heading(0, 0.072000004f, 0.28800002f, 0.33859393f);
        } else if (g_hero.anim_frame < 25.0f) {
            hero_l00_select_aim_target(8.0f, 1.0471977f, 1.0471977f);
        }
        f_temp51 = g_hero.ground_distance;
        f_val56 = 0.15400001f;
        if (f_temp51 > 2.25f) {
            f_val56 = 0.07700001f;
        } else if (f_temp51 > 1.8f) {
            f_val56 = 0.10780001f;
        }
        if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 23.5f) && (g_hero.motion.displacement[2] < 0.0f) && (g_hero.air_frames != 0)) {
            qcopy(v0, g_hero.motion.pos);
            hero_apply_mode_transform_reversed((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), -0.5f);
            vec_scale_to_length((s32) v40, (s32)((u8 *)&g_hero), 2.0f);
            make_hit_descriptor((s32) ((VecQuad*)v10), (s32) g_hero.moby, 0x10000, 2.0f, (s32) v40);
            v10[3] = HIT_PUSH_MARK;
            (*(u8*)((u8*)v20+9)) = 1;
            (*(u16*)((u8*)v20+10)) = 0x47;
            (*(u8*)((u8*)v20+8)) = 0;
            coll_process_hit(0.4f, (s32)((VecQuad*)v0), 0x10, (s32) g_hero.moby, (s32) ((VecQuad*)v10));
        }
        if (math_is_below_plane_within_depth(25.7f) != 0) {
            actuator_play_pattern(0x19);
            g_hero.item_hold_up_timer = 0x2a;
            if (g_hero_override_flag != 0) {
                ((HeroView *)g_hero_l20_extra_state)->f[0x180/4] = 0.1f;
                ((HeroView *)g_hero_l20_extra_state)->i[0x188/4] = 0x19;
                g_hero.charge_hit_timer = 0x1d;
                ((HeroView *)g_hero_l20_extra_state)->i[0x16C/4] = 0;
            }
        }
        i_temp35 = g_hero.state_timer;
        lim3 = 0xc;
        if (i_temp35 < 7) {
            i_temp79 = g_hero.motion.velocity;
            i_stack7 = cam_get_view_space_height((s32) i_temp79);
            ApproachValue((s32) &i_stack7, f_val56, 0.060000002f);
            cam_set_view_space_height((s32) i_temp79, (s32) i_temp79, i_stack7);
        } else if (i_temp35 > lim3) {
            i_temp88 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) i_temp88, (s32) i_temp88, 0.052f);
            if (cam_get_view_space_height((s32) i_temp88) < 0.0f) {
                g_hero.slam_descending = 1.0f;
            }
            f_val51 = -0.74000007f;
            if (g_hero_l20_lock_flag_a != 0) {
                f_val51 = -1.4000001f;
            }
            if (cam_get_view_space_height((s32) i_temp88) < f_val51) {
                cam_set_view_space_height((s32) i_temp88, (s32) i_temp88, f_val51);
            }
        }
        break;
    case HERO_STATE_WRENCH_THROW:                                      /* switch 1 */
    case HERO_STATE_AIMED_ATTACK:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l20_action_table[g_hero.attack_record].w[0x18/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        i_val18 = (g_hero.state.prev == HERO_STATE_LOOK) && (g_hero.state.prev_timer >= 0x12);
        if (i_val18 == 0) {
            if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
                i_val26 = 0;
                if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                    i_temp80 = g_hero.melee_target_dir;
                    f_val52 = hero_get_direction_angle_delta((s32) i_temp80, 0);
                    f_val10 = hero_get_direction_angle_delta((s32) i_temp80, 1);
                } else {
                    f_val52 = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                    f_val10 = math_shortest_angle_delta(1, g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                }
                if (f_val10 < 4.3633237f) {
                    i_val26 = 1;
                }
                if (f_val52 > 0.0f) {
                    g_hero.anim_speed = (f32) (1.0f / (f_val10 + 1.0f));
                }
                g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
                qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
                if (i_val26 != 0) {
                    hero_steer_heading(1, 0.08208001f, 0.28800002f, 0.33859393f);
                } else {
                    hero_steer_heading(0, 0.08208001f, 0.28800002f, 0.33859393f);
                }
            } else {
                    i_val19 = 1;
                    if ((g_hero.state.current == HERO_STATE_AIMED_ATTACK) && (g_hero.state_timer >= 0xa)) {
                        i_val19 = 0;
                    } else if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 6.0f)) {
                        i_val19 = 0;
                    }
                    if (i_val19 != 0) {
                        if (g_hero.state.current == HERO_STATE_WRENCH_THROW) {
                            hero_l00_select_aim_target(14.0f, 0.52359885f, 0.78539824f);
                        } else {
                            UpdateHeroAimTarget(64.0f, 0.17453295f, 0.3490659f);
                        }
                    }
                }
        }
        if ((g_hero.anim_changing == 0) && ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) == 0x1A) && (math_is_below_plane_within_depth(33.0f) != 0)) {
            if ((g_hero.on_ice_ground != 0) && (g_hero.motion.full_speed < 0.040000003f)) {
                {
                    g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(g_hero.motion.rot[2]) * 0.026f));
                    g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(g_hero.motion.rot[2]) * 0.026f));
                    qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
                }
            }
            if (g_hero.state.current == HERO_STATE_WRENCH_THROW) {
                hero_setup_attached_object_transform_pal();
            }
        }
        if (g_hero.on_ice_ground != 0) {
            if (math_is_below_plane_within_depth(84.0f) != 0) {
                f_val57 = 0.050000004f;
                f_temp71 = FastAddRotations(g_hero.motion.rot[2], 3.1415927f);
                if ((*(s32*)&g_pad_pressed_flags) & 8) {
                    f_val57 = 0.060000002f;
                }
                g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(f_temp71) * f_val57));
                g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(f_temp71) * f_val57));
                qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
            }
            hero_steer_reference_point_pal();
        } else {
            hero_approach_speed(0.014800001f, 0.0112000005f);
            hero_compute_push_direction(99999.0f);
            if (g_hero.air_frames != 0) {
                hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.010000001f);
            } else {
                hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
                break;
            }
        }
        break;
    case HERO_STATE_WRENCH_COMBO:                                      /* switch 1 */
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l20_action_table[g_hero.attack_record].w[0x20/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        if (g_hero.on_ice_ground != 0) {
            hero_steer_reference_point_pal();
            break;
        }
        i_temp14 = (s32)g_hero.melee_target;
        g_hero.target_speed = 0.0f;
        i_temp95 = (g_hero.attack_record * 0x2C) + (s32)g_hero_l20_action_table;
        if ((i_temp14 != 0) && (g_hero.state_timer < 3)) {
            i_temp89 = &g_hero.motion;
            f_val20 = vec_distance_xy(i_temp14 + 0x10, (s32) i_temp89);
            if ((*(s32*)&g_hero_l20_lock_flag_a) != 0) {
                f_val20 = fast_vec_dist((s32)g_hero.melee_target + 0x10, (s32) i_temp89);
            }
            f_val20 = f_val20 - 0.5f;
            if (f_val20 < 0.0f) {
                f_val20 = 0.0f;
            }
            i_temp36 = (*(s32*)((s8 *)(i_temp95) + 4));
            if (i_temp36 == 0) {
                f_val11 = 0.75f;
                f_val58 = 0.8f;
                f_val63 = 4.0f;
            } else if (i_temp36 == 1) {
                f_val11 = 0.6f;
                f_val58 = 1.7f;
                f_val63 = 4.0f;
            } else {
                f_val11 = 1.3f;
                f_val58 = 1.7f;
                f_val63 = 1.9f;
            }
            f_temp72 = f_val20 - f_val11;
            if (math_fabs(f_temp72) < (f_val58 + 3.0f)) {
                f_val22 = f_temp72 * 1.1111112f;
                if (f_val63 < f_val22) {
                    f_val22 = f_val63;
                }
                if (f_val22 > 1.0f) {
                    g_hero.speed_scale = f_val22;
                }
            }
        }
        i_temp37 = (*(s32*)((s8 *)(i_temp95) + 4));
        switch (i_temp37) {
        case 0:
            if (g_hero.anim_frame < 18.0f) {
                g_hero.target_speed = g_hero.speed_scale * 0.08800001f;
            }
            break;
        case 1:
            f_temp52 = g_hero.anim_frame;
            if ((g_hero.anim_changing != 0) || (f_temp52 < 9.0f)) {
                if (f_temp52 > 8.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.060000002f;
                } else if (f_temp52 > 7.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.09f;
                } else {
                    g_hero.target_speed = g_hero.speed_scale * 0.11400001f;
                }
            }
            break;
        case 2:
            if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < 12.0f)) {
                g_hero.target_speed = g_hero.speed_scale * 0.07400001f;
            }
            break;
        }
        ApproachValue((s32)&g_hero.anim_speed, 1.0f, 0.2f);
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
        if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
            f_val12 = hero_get_direction_angle_delta((s32)g_hero.melee_target_dir, 0);
        } else {
            f_val12 = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
        }
        f_temp53 = math_fabs(f_val12);
        if (((*(s32*)((s8 *)(i_temp95) + 4)) == 1) && (f_val12 > 0.0f)) {
            g_hero.anim_speed = (f32) (1.0f / (f_temp53 + 1.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
        qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
        hero_steer_heading(0, 0.072000004f, 0.28800002f, 0.33859393f);
    } else {
        i_val37 = 1;
        if (((*(s32*)((s8 *)(i_temp95) + 4)) == 1) && (g_hero.anim_changing == 0) && (g_hero.anim_frame > 7.0f)) {
            i_val37 = 0;
        }
        if (i_val37 != 0) {
            hero_l00_select_aim_target(5.0f, 0.78539824f, 0.78539824f);
        }
    }
        hero_approach_speed(0.014800001f, 0.0112000005f);
        if (g_hero.heading_locked != 0) {
            if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                hero_set_push_direction((s32) g_hero.melee_target_dir);
            } else {
                hero_compute_push_direction(g_hero.attack_target_yaw);
            }
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.010000001f);
        } else {
            i_temp68 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) i_temp68, (s32) i_temp68, 0.0216f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            break;
    case HERO_STATE_WALL_BONK:                                      /* switch 1 */
        ApproachValue((s32)&g_hero.ground_speed, 0.0f, 0.0096f);
        if ((*(s32*)&g_hero_l20_lock_flag_a) != 0) {
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.unk_BD0, g_hero.ground_speed);
            if (g_hero.ground_distance > 0.0f) {
                hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.resolved_velocity_z, 0.010000001f);
            } else {
                cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
            }
            FastVecScale((s32)g_hero.motion.move_dir, (s32)g_hero.unk_BD0, -1.0f);
        } else {
            g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.pushback_yaw) * g_hero.ground_speed);
            g_hero.motion.velocity[1] = (f32) (FastSin(g_hero.pushback_yaw) * g_hero.ground_speed);
            if (g_hero.ground_distance > 0.0f) {
                g_hero.motion.velocity[2] = (f32) (g_hero.motion.resolved_velocity[2] - 0.010000001f);
            } else {
                g_hero.motion.velocity[2] = 0.0f;
            }
            g_hero.motion.move_yaw = FastAddRotations(g_hero.pushback_yaw, 3.1415927f);
        }
        hero_steer_heading(0, 0.072000004f, 0.28800002f, 0.33859393f);
        break;
    case HERO_STATE_WALLOPER_ATTACK:                                      /* switch 1 */
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = g_hero.attack_target_yaw;
            hero_steer_heading(0, 0.072000004f, 0.28800002f, 0.33859393f);
        } else if (g_hero.state_timer < 3) {
            hero_l00_select_aim_target(11.0f, 0.8726647f, -1.0f);
        }
        lim = 0x8;
        lim2 = 0xF;
        i_temp38 = g_hero.state_timer;
        g_hero.target_speed = 0.0f;
        if (i_temp38 > lim) {
            if (i_temp38 < 0xf) {
                g_hero.target_speed = 0.36f;
            }
        }
        if ((g_hero.state_timer == 7) && (g_hero.motion.platform_speed < 0.40000004f)) {
            i_temp81 = (char *)&g_hero + 0x18E0;
            level_init_pending_slot((s32) g_hero.moby, (s32) i_temp81);
            level_append_record_to_table((s32) i_temp81, 0x30, 2, 0.0f);
            level_append_record_to_table((s32) i_temp81, 0x17, 4, 0.0f);
            level_append_record_to_table((s32) i_temp81, 0xC, 6, 0.0f);
        }
        sel1F = (g_hero.state_timer > lim2) ? 5 : 0;
        moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), sel1F);
        if (g_hero.on_ice_ground != 0) {
            i_temp39 = g_hero.state_timer;
            if ((i_temp39 > lim) && (i_temp39 < 0xe) && (g_hero.motion.forward_speed < 0.17000002f)) {
                g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(g_hero.motion.rot[2]) * 0.024000002f));
                g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(g_hero.motion.rot[2]) * 0.024000002f));
                qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
            }
            hero_steer_reference_point_pal();
        } else {
            if (g_hero.state_timer > lim) {
                hero_approach_speed(0.076000005f, 0.036000002f);
            }
            if (g_hero.heading_locked != 0) {
                hero_compute_push_direction(g_hero.attack_target_yaw);
            } else {
                hero_compute_push_direction(99999.0f);
            }
        }
        if (g_hero.state.current == HERO_STATE_WALLOPER_ATTACK) {
            i_temp40 = g_hero.state_timer;
            if ((i_temp40 > lim) && (i_temp40 < 0x12)) {
                i_temp96 = g_hero.items[0].moby;
                if (i_temp96 != 0) {
                    i_temp90 = &g_hero.motion;
                    v30[0] = 2.0f * FastCos(g_hero.motion.rot[2]);
                    v30[1] = 2.0f * FastSin(g_hero.motion.rot[2]);
                    v30[2] = 1.3f;
                    make_hit_descriptor((s32)((VecQuad*)v0), (s32) g_hero.moby, 0x30000, 3.0f, (s32) ((VecQuad*)v30));
                    (*(u8*)((u8*)v10+9)) = 3;
                    v0[3] = HIT_PUSH_MARK;
                    (*(u8*)((u8*)v10+8)) = 0;
                    f_temp78 = g_hero.motion.rot[2];
                    (*(u16*)((u8*)v10+10)) = (*(u16*)((s8 *)(i_temp96) + 0xAA));
                    v40[0] = FastCos(f_temp78) * 0.8f;
                    f_temp7 = FastSin(f_temp78) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = f_temp7;
                    FastVecAdd((s32) v40, (s32) v40, (s32) i_temp90);
                    part_emit_effects_at_nearby_mobys_pal((s32) i_temp96, coll_process_hit(0.8f, (s32) v40, 0, (s32) i_temp96, (s32)((VecQuad*)v0)));
                    f_temp78 = FastAddRotations(g_hero.motion.rot[2], -0.8726647f);
                    v40[0] = FastCos(f_temp78) * 0.8f;
                    f_temp9 = FastSin(f_temp78) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = f_temp9;
                    FastVecAdd((s32) v40, (s32) v40, (s32) i_temp90);
                    part_emit_effects_at_nearby_mobys_pal((s32) i_temp96, coll_process_hit(0.8f, (s32) v40, 0, (s32) g_hero.moby, (s32)((VecQuad*)v0)));
                    f_temp78 = FastAddRotations(g_hero.motion.rot[2], 0.8726647f);
                    v40[0] = FastCos(f_temp78) * 0.8f;
                    f_temp11 = FastSin(f_temp78) * 0.8f;
                    v40[2] = 0.55f;
                    v40[1] = f_temp11;
                    FastVecAdd((s32) v40, (s32) v40, (s32) i_temp90);
                    part_emit_effects_at_nearby_mobys_pal((s32) i_temp96, coll_process_hit(0.8f, (s32) v40, 0, (s32) i_temp96, (s32)((VecQuad*)v0)));
                }
            }
        }
        if (g_hero.state_timer >= 0x9) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        DeflectHeroOffSteepSurface_pal(1);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity, 0.0088f);
            hero_cancel_velocity_into_wall_pal();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        break;
    case HERO_STATE_GLOVE_THROW:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        if (g_hero.heading_locked != 0) {
            g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
            qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
            hero_steer_heading(0, 0.057600003f, 0.28800002f, 0.33859393f);
        } else {
            hero_l00_select_aim_target(11.0f, 0.8726647f, -1.0f);
        }
        hero_approach_speed(0.012f, 0.014f);
        hero_compute_push_direction(99999.0f);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.displacement, 0.0216f);
            hero_cancel_velocity_into_wall_pal();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        break;
    case HERO_STATE_RUN:                                       /* switch 1 */
    case HERO_STATE_WADE:                                      /* switch 1 */
        i_val13 = 0;
        if ((g_hero.in_water != 0) && (g_hero.water_depth < 0.25f)) {
            i_val13 = 1;
        }
        if ((g_hero.wading != 0) || (i_val13 != 0)) {
            if (g_hero.motion.flat_speed > 0.020000001f) {
                part_emit_hero_side_particles_pal(0, 2);
            }
            if (g_hero.motion.flat_speed > 0.010000001f) {
                part_emit_hero_trail_spark_pal(2, 4);
            }
            EmitHeroRandomizedMotionEffects_pal(5, 2, 0);
        }
        if (g_hero.locked_on == 0) {
            if (g_hero.motion.flat_speed < 0.034f) {
                g_hero.run_turning = 1U;
                if ((math_fabs(g_hero.motion.yaw_error) > 2.0943954f) && (g_hero.stick_magnitude == 1.0f)) {
                    g_hero.run_quick_turn = 1U;
                }
            }
            f_temp73 = ReadPadFloatHistory(1);
            if ((FastDiffRots(f_temp73, ReadPadFloatHistory(7)) > 1.9198624f) && (math_fabs(g_hero.motion.yaw_error) > 1.2217306f) && (g_hero.stick_magnitude == 1.0f)) {
                g_hero.run_quick_turn = 1U;
                g_hero.run_turning = 1U;
            }
            if (math_fabs(g_hero.motion.yaw_error) < 0.087266475f) {
                g_hero.run_turning = 0U;
            }
        }
        if ((g_hero.run_quick_turn != 0) && (math_fabs(g_hero.motion.yaw_error) < 0.06981318f)) {
            g_hero.run_quick_turn = 0U;
        }
        if (g_hero.stick_magnitude < 0.2f) {
            if (g_hero.unk_410 != 0) {
                g_hero.run_quick_turn = 1U;
            }
            g_hero.target_speed = 0.0f;
            qcopy(g_hero.motion.move_dir, g_hero.run_start_dir);
            g_hero.motion.move_yaw = (f32) g_hero.run_yaw;
        } else {
            hero_update_target_speed_pal();
            if ((hero_slot_item_id(0) == ITEM_WRENCH) && ((g_hero.raw_stick_magnitude == 1.0f) || (g_hero.unk_410 != 0)) && (g_hero.item_anim_held == 0)) {
                qcopy(g_hero.run_start_dir, g_hero.motion.move_dir);
                g_hero.unk_410 = 1;
                g_hero.run_yaw = g_hero.motion.move_yaw;
            } else {
                qcopy(g_hero.run_start_dir, g_hero.rot_matrix);
                g_hero.run_yaw = g_hero.motion.rot[2];
            }
        }
        if (g_hero.impulse_speed > 0.0f) {
            pA60 = g_hero.move_impulse;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(VecQuad*)v0) = *(VecQuad *)g_hero.move_impulse;
            f_temp54 = g_hero.target_speed + hero_get_speed_along_forward((s32)((VecQuad*)v0));
            g_hero.target_speed = f_temp54;
            if (f_temp54 < 0.014f) {
                g_hero.target_speed = 0.014f;
            }
            vec_clear_128((s32) pA60);
        }
        f_val53 = 1.0f;
        if (g_hero.locked_on != 0) {
            hero_update_turn_from_anim_pal();
        } else {
            g_hero.lock_yaw = (f32) g_hero.motion.rot[2];
            qcopy(g_hero.items[6].lock_dir, g_hero.rot_matrix);
            if ((g_hero.state.step == 1) && (g_hero.run_quick_turn == 0) && (g_hero.item_anim_held == 0)) {
                hero_steer_heading(0, 0.028800001f, 0.24480002f, 0.19896756f);
            } else {
                f_temp82 = math_fabs(g_hero.motion.yaw_error);
                if (((g_hero.stick_magnitude < 0.9f) || ((g_hero.item_anim_held != 0) && (g_hero.run_quick_turn == 0))) && (f_temp82 > 0.78539824f)) {
                    f_val53 = 0.0f;
                }
                hero_set_turn_rates_pal();
            }
        }
        hero_apply_mode_pose_offsets_pal();
        UpdateHeroLeanAndSwayParameters();
        if (g_hero.run_quick_turn != 0) {
            f_val67 = 0.119f - (math_fabs(g_hero.motion.yaw_error) * 0.03501409f);
            if (f_val67 < 0.0f) {
                f_val67 = 0.0f;
            }
            if (f_val67 < g_hero.target_speed) {
                g_hero.target_speed = f_val67;
            }
        }
        k005 = f_val53 * 0.0072000003f;
        f_val54 = 0.008f;
        if (g_hero.run_quick_turn != 0) {
            f_val39 = 2.617994f - g_hero.motion.yaw_error;
            if (f_val39 > 1.0f) {
                f_val39 = 1.0f;
            }
            if (f_val39 < 0.2f) {
                f_val39 = 0.2f;
            }
            f_val54 = 0.0068000006f;
            g_hero.target_speed = (f32) (g_hero.target_speed * f_val39);
        }
        f_temp83 = math_fabs(g_hero.motion.yaw_error);
        if ((g_hero.stick_magnitude < 0.75f) && (f_temp83 > 0.6108653f)) {
            f_val40 = 1.0f - (f_temp83 * 0.4f);
            if (f_val40 < 0.0f) {
                f_val40 = 0.0f;
            }
            g_hero.target_speed = (f32) (g_hero.target_speed * f_val40);
        }
        hero_approach_speed(k005, f_val54);
        if ((g_hero.run_turning != 0) || (g_hero.locked_on != 0)) {
            if (g_hero.gravity_mode == HERO_GRAVITY_WORLD_DOWN) {
                if (g_hero.locked_on != 0) {
                    hero_compute_push_direction(g_hero.lock_yaw);
                } else {
                    hero_compute_push_direction(g_hero.motion.move_yaw);
                }
            } else if (g_hero.locked_on != 0) {
                hero_set_push_direction((s32) g_hero.items[6].lock_dir);
            } else {
                hero_set_push_direction((s32) g_hero.motion.move_dir);
            }
        } else {
            hero_compute_push_direction(99999.0f);
        }
        DeflectHeroOffSteepSurface_pal(1);
        if (g_hero.carried_timer != 0) {
            hero_try_surface_push_response(5.0f, 0.2f, 0.35f);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.010000001f);
            hero_cancel_velocity_into_wall_pal();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        break;
    case HERO_STATE_CHARGE_BOOTS:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        hero_resolve_stick_direction(1.0f, 0);
        g_hero.target_speed = 0.23000002f;
        pad_clamp_stick_to_unit_range((s32)((VecQuad*)v0), (s32) ((char *)&g_hero + 0x9F0), 0.24480002f);
        f_val59 = (g_hero.stick_magnitude * 0.024434613f) * v0[0];
        if ((*(s32*)&g_hero_l20_lock_flag_a) == 0) {
            if (g_hero.state_timer < 0x32) {
                f_val59 *= 0.1f;
                g_hero.target_speed = 0.6f;
            }
        }
        if (g_hero.stick_magnitude > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, f_val59);
        }
        hero_approach_speed(0.040000003f, 0.006f);
        hero_compute_push_direction(99999.0f);
        if ((*(s32*)&g_hero_l20_lock_flag_a) != 0) {
            qcopy(v10, g_hero.ground_point);
            hero_apply_mode_transform_reversed((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), 0.17f);
            vec_spring_to_target((s32) g_hero.motion.pos, (s32) ((VecQuad*)v10), (s32) ((char *)&g_hero + 0xA00), 0.057600003f, 0.43200004f, 0.15f);
        } else {
            math_spring_float_to_goal((s32) &g_hero.motion.pos[2], (s32) ((char *)&g_hero + 0xA00), g_hero.ground_z + 0.17f, 0.057600003f, 0.43200004f, 0.15f);
        }
        FastVecScale((s32) ((VecQuad*)v10), (s32)g_hero.motion.displacement, 3.0f);
        FastVecAdd((s32) ((VecQuad*)v10), (s32) ((VecQuad*)v10), (s32)g_hero.motion.body_center);
        i_temp25 = coll_process_hit(0.57f, (s32) ((VecQuad*)v10), 0, (s32) g_hero.moby, 0);
        if (i_temp25 != 0) {
            FastVecScale((s32) ((VecQuad*)v20), (s32)g_hero.motion.displacement, 7.0f);
            for (i_val22 = 0; i_val22 < i_temp25; i_val22++) {
                if (moby_is_in_special_class_range(((s32 *)g_special_moby_table)[i_val22]) != 0) {
                    moby_queue_hit(((s32 *)g_special_moby_table)[i_val22], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)v20), 1.0f);
                }
            }
        }
        cam_set_limits_first(0.024480002f, 0.43200004f);
        cam_set_limits_third(0.036000002f, 0.43200004f);
        cam_set_limits_fourth(0.0432f, 0.38880002f);
        f_val68 = f_val59 * 27.0f;
        if (f_val68 > 1.7f) {
            f_val68 = 1.7f;
        } else if (f_val68 < -1.7f) {
            f_val68 = -1.7f;
        }
        f_temp12 = f_val68 * 0.5f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x60/4] = (f32) -f_val68;
        ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = f_temp12;
        ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = f_temp12;
        break;
    case HERO_STATE_ICE_RUN:                                      /* switch 1 */
        hero_steer_reference_point_pal();
        cam_set_limits_first(0.04f, 0.2f);
        cam_set_limits_second(0.04f, 0.2f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        i_temp65 = (f_temp89->next_seq);
        if (i_temp65 == 0x37) {
            f_val13 = 1.4f;
            f_val55 = g_hero.motion.yaw_error;
            if ((f_val55 > 1.4f) || (f_val13 = -1.4f, (f_val55 < -1.4f))) {
                f_val55 = f_val13;
            }
            ((HeroView *)g_hero_l20_state_alias)->f[0x60/4] = (f32) (f_val55 * -0.14f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = (f32) (f_val55 * 0.3f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x1C0/4] = (f32) (f_val55 * -0.22f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = (f32) (f_val55 * 0.4f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x274/4] = (f32) (math_fabs(f_val55) * -0.09f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x270/4] = (f32) (math_fabs(f_val55) * 0.08f);
        } else if (i_temp65 == 0x66) {
            f_temp79 = FastAddRotations(fast_subtract_rotations(fast_arc_tan(g_hero.motion.displacement[0], g_hero.motion.displacement[1]), g_hero.motion.rot[2]), 3.1415927f);
            f_val60 = g_hero.motion.flat_speed * 5.8177648f;
            if (f_val60 > 0.43633235f) {
                f_val60 = 0.43633235f;
            }
            f_temp56 = FastCos(f_temp79) * f_val60;
            f_temp13 = -FastSin(f_temp79);
            ((HeroView *)g_hero_l20_state_alias)->f[0x114/4] = f_temp56;
            ((HeroView *)g_hero_l20_state_alias)->f[0x110/4] = (f32) (f_temp13 * f_val60);
        }
        if (g_hero.air_frames != 0) {
            f_val23 = 0.010000001f;
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.displacement, f_val23);
        } else {
            g_hero.motion.velocity[2] = 0.0f;
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.060000002f);
            break;
        }
        break;
    case HERO_STATE_SLIDE:                                      /* switch 1 */
        i_temp41 = (*(s32*)&g_current_map_index);
        if (i_temp41 == 0 || (i_temp41 == 1 && ref_US2_L13_002C58E8_01 == 0)) {
            snd_update_slot_object(2, (s32) g_hero.moby, 0x13);
        }
        i_val32 = g_current_map_index;
        if ((u32) i_val32 < 2U) {
            EmitHeroRandomizedMotionEffects_pal(4, 2, 1);
        } else {
            EmitHeroRandomizedMotionEffects_pal(4, 2, 0);
            v0[0] = g_hero.motion.pos[0] + math_random_float_range(-0.25f, 0.25f);
            v0[1] = g_hero.motion.pos[1] + math_random_float_range(-0.25f, 0.25f);
            v0[2] = g_hero.motion.pos[2] + math_random_float_range(-0.1f, 0.4f);
            FastVecScale((s32) ((VecQuad*)v10), (s32) g_hero.motion.displacement, 0.9f);
            v10[0] += math_random_float_range(-0.014f, 0.014f);
            v10[1] += math_random_float_range(-0.014f, 0.014f);
            v10[2] = M2C_BITWISE(f32, v10[2]) + math_random_float_range(0.020000001f, 0.040000003f);
            part_spawn_two_point_effect((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), math_random_float_range(37800.0f, 75600.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.slide_yaw;
        f_temp57 = g_hero.motion.rot[2];
        hero_steer_heading(0, 0.04752f, 0.43200004f, 0.08377582f);
        f_val61 = FastDiffRots(g_hero.motion.rot[2], f_temp57);
        vec_clear_128((s32) g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.0028000001f);
        f_temp14 = g_hero.motion.displacement[2] - 0.020000001f;
        g_hero.motion.velocity[2] = f_temp14;
        if (f_temp14 > -0.016f) {
            g_hero.motion.velocity[2] = -0.016f;
        }
        if (f_val61 > 0.027925273f) {
            f_val61 = 0.027925273f;
        }
        f_temp58 = f_val61 * 9.0f;
        math_approach_with_velocity((s32) g_hero.motion.rot, f_temp58 * 0.5f, (s32) &g_hero.roll_spring_velocity, 0.007f, 0.17f, 0.024434613f, 0);
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], -g_hero.slide_pitch, (s32) &g_hero.slide_pitch_vel, 0.050400004f, 0.43200004f, 0.03839725f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = (f32) (f_temp58 * 2.1f);
        ((HeroView *)g_hero_l20_state_alias)->f[0x110/4] = (f32) (f_temp58 * 3.5f);
        break;
    case HERO_STATE_GRIND:                                      /* switch 1 */
    case HERO_STATE_GRIND_JUMP:                                      /* switch 1 */
    case HERO_STATE_GRIND_RAIL_TRANSFER:                                      /* switch 1 */
    case HERO_STATE_GRIND_ATTACK:                                      /* switch 1 */
    case HERO_STATE_GRIND_HURT:                                      /* switch 1 */
        i_temp55 = g_hero.state.current;
        if (((u32) (i_temp55 - 0x28) >= 2U) && (i_temp55 != HERO_STATE_GRIND_HURT)) {
            snd_update_slot_object(0, (s32) g_hero.moby, 0);
        } else {
            i_temp18 = g_hero.sound_slots[0];
            if (i_temp18 != -1) {
                i_temp69 = VOICE_ROW(i_temp18);
                if (((s32)i_temp69->voice.moby) == g_hero.moby) {
                    if ((i_temp69->voice.state) != VOICE_FREE) {
                        snd_stop_voice(i_temp18);
                    }
                }
            }
            g_hero.sound_slots[0] = -1;
        }
        i_temp56 = g_hero.state.current;
        if ((i_temp56 == HERO_STATE_GRIND) || (i_temp56 == HERO_STATE_GRIND_ATTACK)) {
            qcopy(v0, g_hero.motion.pos);
            f_temp59 = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(0.0f, 0.52359885f));
            f_temp76 = math_random_float_range(0.080000006f, 0.14000002f);
            v10[0] = FastCos(f_temp59) * f_temp76;
            f_temp15 = FastSin(f_temp59) * f_temp76;
            v10[2] = 0.0f;
            v10[1] = f_temp15;
            v10[2] = math_random_float_range(0.060000002f, 0.10000001f);
            v10[3] = -0.012f;
            part_spawn_white_flash_pal((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), 0, -1.0f);
        }
        i_temp77 = (void *)g_hero.items[0].item_id;
        i_stack16 = 0;
        i_temp23 = ((&g_item_l20_record_table[g_item_slot_to_record[(s32)i_temp77]])->hold_type != 0);
        if ((s32)i_temp77 == 0xD) {
            i_temp23 = 0;
        }
        if (i_temp23 != 0) {
            i_stack16 = g_hero.item_anim_held != 0;
        }
        i_temp91 = &g_hero.motion;
        find_nearest_path_point((s32)g_hero.rail_spline, (s32) i_temp91, (s32) g_hero.rail_point, (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, 999.0f, 2.0f, 2.5f);
        if (g_hero.rail_switching != 0) {
            find_nearest_path_point((s32)g_hero.transfer_from_spline, (s32) i_temp91, (s32) g_hero.prev_rail_point, (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, 999.0f, 2.0f, 2.5f);
        }
        i_val21 = 0;
        if (g_hero.ground_distance > 1.0699999f) {
            i_temp57 = g_hero.state.current;
            if ((i_temp57 != HERO_STATE_GRIND_JUMP) && (i_temp57 != HERO_STATE_GRIND_HURT) && (g_hero.rail_switching == 0)) {
                i_val21 = g_hero.control_mode_timer >= 0x1a;
            }
        }
        if (i_val21 != 0) {
            g_hero.unk_6C8 = (s32) (g_hero.unk_6C8 + 1);
        } else {
            g_hero.unk_6C8 = 0;
        }
        i_temp26 = g_hero.rail_off_frames;
        if (((i_temp26 != 0) && ((g_hero.rail_off_frames = i_temp26 + 1) != 0)) || (i_val21 != 0)) {
            qcopy(g_hero.motion.velocity, g_hero.motion.resolved_velocity);
            i_temp108 = ((void*)((char *)&g_hero + 0xF0)) - 0xF0;
            if ((u32) ((*(s32*)((s8 *)(i_temp108) + 0x2294)) - 0x28) < 2U) {
                ApplyHeroGravityAndJumpMotion_pal();
            } else {
                if (vec_length_xy((s32)g_hero.motion.velocity) < 0.050000004f) {
                    ApproachValue((s32)((char *)&g_hero + 0xF0) + 0xC4, 0.080000006f, 0.016f);
                    (*(f32*)((s8 *)(i_temp108) + 0xF0)) = FastCos((*(f32*)((s8 *)(i_temp108) + 0x64C))) * (*(f32*)((s8 *)(i_temp108) + 0x1B4));
                    (*(f32*)((s8 *)(i_temp108) + 0xF4)) = FastSin((*(f32*)((s8 *)(i_temp108) + 0x64C))) * (*(f32*)((s8 *)(i_temp108) + 0x1B4));
                }
                (*(f32*)((s8 *)(i_temp108) + 0xF8)) = (f32) ((*(f32*)((s8 *)(i_temp108) + 0xF8)) - 0.0088f);
            }
        } else {
            f_temp39 = (f32) g_hero.grind_direction;
            f_val44 = g_hero.grind_speed * f_temp39;
            if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                f_val44 = g_hero.grind_recoil_speed * f_temp39;
            }
            Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32)((VecQuad*)v0), (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, f_val44);
            if (g_hero.rail_switching != 0) {
                Spline_AdvanceByDistance((s32)g_hero.transfer_from_spline, (s32) ((VecQuad*)v10), (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, f_val44);
            }
            if (g_hero.control_mode_timer >= 0x4c) {
                f_temp60 = g_hero.motion.full_speed * 25.333334f;
                qcopy(v20, g_hero.motion.pos);
                i_stack8 = g_hero.rail_segment;
                i_stack9 = g_hero.rail_seg_frac;
                i_temp21 = Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)v20), (s32) &i_stack8, (s32) &i_stack9, g_hero.rail_spline_loops, f_temp60);
                qcopy(v30, g_hero.motion.pos);
                i_stack8 = g_hero.rail_segment;
                i_stack9 = g_hero.rail_seg_frac;
                if ((((i_temp21 | Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)v30), (s32) &i_stack8, (s32) &i_stack9, g_hero.rail_spline_loops, f_temp60 + 0.1f)) == 0) || (g_hero.rail_spline_loops != 0)) && (g_hero.state.current == HERO_STATE_GRIND)) {
                    f_val45 = fast_subtract_rotations(g_hero.rail_dir_yaw, fast_arc_tan(v30[0] - v20[0], v30[1] - v20[1])) * 0.47f;
                    if (f_val45 > 0.78539824f) {
                        f_val45 = 0.78539824f;
                    }
                    if (f_val45 < -0.78539824f) {
                        f_val45 = -0.78539824f;
                    }
                    cam_set_limits_first(0.03f, 0.2f);
                    if (g_hero.grind_anim_variant != 0) {
                        (*(f32*)&g_hero_l20_signed_scalar) = -f_val45;
                    } else {
                        (*(f32*)&g_hero_l20_signed_scalar) = f_val45;
                    }
                }
            }
            i_temp58 = g_hero.state.current;
            if ((i_temp58 != HERO_STATE_GRIND_JUMP) && (i_temp58 != HERO_STATE_GRIND_HURT) && (i_temp58 != HERO_STATE_GRIND_RAIL_TRANSFER)) {
                (*(f32*)&g_hero_speed_blend_value) = fast_arc_tan(vec_length_xy((s32) g_hero.motion.displacement), g_hero.motion.displacement[2]);
            }
            if (i_temp23 != 0) {
                k03 = 0.43200004f;
                cam_set_limits_fourth(0.024480002f, k03);
                cam_set_limits_second(0.03888f, k03);
                cam_set_limits_third(0.03888f, k03);
                i_temp15 = (s32)g_hero.grind_look_moby;
                if (i_temp15 != 0) {
                    FastVecSub((s32) ((VecQuad*)v20), i_temp15 + 0x10, (s32) g_hero.motion.pos);
                    matrix_mul_vec3((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (s32) g_hero.inv_rot_matrix);
                    f_temp32 = fast_arc_tan(v20[0], v20[1]);
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x42)) == 0x31) {
                        f_temp32 = fast_subtract_rotations(f_temp32, 1.5707965f);
                        ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = (f32) (f_temp32 * 0.3f);
                        ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = (f32) (f_temp32 * 0.2f);
                    } else {
                        f_temp32 = fast_subtract_rotations(f_temp32, -1.5707965f);
                        ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = (f32) (f_temp32 * 0.3f);
                        ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = (f32) (f_temp32 * 0.5f);
                    }
                } else {
                    i_temp63 = (*(u8*)((s8 *)((char *)g_hero.moby) + 0x43));
                    if (i_temp63 == 0x31) {
                        f_val62 = 0.58823526f;
                        f_val15 = FastAddRotations(-0.8203048f, g_hero.rail_lean);
                        f_val46 = 0.73303837f;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = f_val15;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = FastAddRotations(f_val46, g_hero.rail_lean * f_val62);
                        ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = FastAddRotations(f_val46, g_hero.rail_lean * f_val62);
                    } else if (i_temp63 == 0x48) {
                        f_val62 = 0.5f;
                        f_val15 = FastAddRotations(0.13962635f, g_hero.rail_lean);
                        f_val46 = -0.06981318f;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = f_val15;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = FastAddRotations(f_val46, g_hero.rail_lean * f_val62);
                        ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = FastAddRotations(f_val46, g_hero.rail_lean * f_val62);
                    } else if (i_temp63 == 0x47) {
                        f_val62 = 0.58823526f;
                        f_val15 = FastAddRotations(-0.8203048f, g_hero.rail_lean);
                        f_val46 = 0.73303837f;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = f_val15;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = FastAddRotations(f_val46, g_hero.rail_lean * f_val62);
                        ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = FastAddRotations(f_val46, g_hero.rail_lean * f_val62);
                    }
                }
            }
            i_temp28 = path_advance_index((s32)g_hero.rail_spline, g_hero.rail_segment, g_hero.grind_direction, g_hero.rail_spline_loops);
            FastVecSub((s32) ((VecQuad*)v20), (s32) &((VecQuad *)g_hero.rail_spline)[i_temp28 + 1], (s32)((VecQuad*)v0));
            if (FastVecLength((s32) ((VecQuad*)v20)) < 0.001f) {
                if (g_hero.rail_segment == i_temp28) {
                    g_hero.rail_off_frames = 1;
                } else {
                    goto block_807;
                }
            } else {
                g_hero.rail_dir_yaw = fast_arc_tan(v20[0], v20[1]);
                g_hero.rail_pitch = fast_arc_tan(vec_length_xy((s32) ((VecQuad*)v20)), M2C_BITWISE(f32, v20[2]));
block_807:
                g_hero.motion.move_yaw = FastAddRotations(g_hero.rail_dir_yaw, g_hero.grind_yaw_offset);
                hero_steer_heading(0, 0.0216f, 0.21600002f, 0.12566373f);
                i_temp59 = g_hero.state.current;
                if ((((u32) (i_temp59 - 0x28) < 2U) && (g_hero.frames_since_landing == 0)) || (i_temp59 == HERO_STATE_GRIND_HURT)) {
                    if (g_hero.rail_gap_jump != 0) {
                        f_temp19 = fast_arc_tan(g_hero.jump_target_pos[0] - g_hero.motion.pos[0], g_hero.jump_target_pos[1] - g_hero.motion.pos[1]);
                        if (FastDiffRots(g_hero.motion.rot[2], f_temp19) < 1.5707965f) {
                            g_hero.motion.move_yaw = f_temp19;
                            hero_steer_heading(0, 0.057600003f, 0.28800002f, 0.12566373f);
                        }
                    }
                    if ((g_hero.rail_switching != 0) && (g_hero.rail_transfer_frames < 0x29)) {
                        FastVecSub((s32) ((VecQuad*)v20), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v10));
                        i_temp29 = g_hero.rail_transfer_frames + 1;
                        g_hero.rail_transfer_frames = i_temp29;
                        FastVecScale((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), (f32) i_temp29 * 0.025f);
                        f_temp61 = (f32) (g_hero.rail_transfer_frames - 1) * 0.025f;
                        FastVecSub((s32) ((VecQuad*)v30), (s32)((VecQuad*)v0), (s32) ((VecQuad*)v10));
                        FastVecScale((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v30), f_temp61);
                        g_hero.motion.pos[2] = (f32) (g_hero.motion.pos[2] + (M2C_BITWISE(f32, v20[2]) - v30[2]));
                        FastVecAdd((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v10), (s32) ((VecQuad*)v20));
                        FastVecSub((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v30), (s32) g_hero.motion.pos);
                        g_hero.motion.velocity[0] = v20[0];
                        g_hero.motion.velocity[1] = v20[1];
                        FastVecSub((s32) ((VecQuad*)v20), (s32)((VecQuad*)v0), (s32) g_hero.rail_point);
                        f_temp85 = g_hero.rail_point[2];
                        f_temp40 = g_hero.motion.pos[2] + M2C_BITWISE(f32, v20[2]);
                        g_hero.motion.pos[2] = f_temp40;
                        if (f_temp40 < f_temp85) {
                            if (g_hero.rail_transfer_frames < 0x29) {
                                if (f_temp40 < f_temp85) {
                                    g_hero.motion.pos[2] = f_temp85;
                                }
                            }
                        }
                    } else {
                        FastVecSub((s32) ((VecQuad*)v20), (s32)((VecQuad*)v0), (s32)g_hero.rail_point);
                        g_hero.motion.velocity[0] = v20[0];
                        g_hero.motion.velocity[1] = v20[1];
                        g_hero.motion.pos[2] = (f32) (g_hero.motion.pos[2] + M2C_BITWISE(f32, v20[2]));
                        FastVecSub((s32) ((VecQuad*)v30), (s32)g_hero.rail_point, (s32)g_hero.motion.pos);
                        v30[2] = 0.0f;
                        if (FastVecLength((s32) ((VecQuad*)v30)) > 0.020000001f) {
                            vec_scale_to_length((s32) ((VecQuad*)v30), (s32) ((VecQuad*)v30), 0.020000001f);
                        }
                        g_hero.motion.pos[0] = (f32) (g_hero.motion.pos[0] + v30[0]);
                        g_hero.motion.pos[1] = (f32) (g_hero.motion.pos[1] + v30[1]);
                    }
                    if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.0092f);
                    } else {
                        ApplyHeroGravityAndJumpMotion_pal();
                    }
                } else {
                    g_hero.rail_switching = 0;
                    f_val16 = 0.0f;
                    if ((g_hero.stick_magnitude > 0.2f) && (i_stack16 != 0)) {
                        hero_resolve_stick_direction(1.0f, 0);
                        f_val16 = fast_subtract_rotations(g_hero.motion.move_yaw, g_hero.rail_dir_yaw);
                        if (f_val16 > 0.78539824f) {
                            f_val16 = 0.78539824f;
                        } else if (f_val16 < -0.78539824f) {
                            f_val16 = -0.78539824f;
                        }
                    }
                    math_approach_with_velocity((s32)&g_hero.rail_lean, f_val16, (s32)&g_hero.grind_lean_vel, 0.0216f, 0.43200004f, 0.0f, 0);
                    ApproachValue((s32)&g_hero.grind_base_speed, 0.24000001f, 0.006f);
                    i_stack10 = g_hero.rail_segment;
                    i_stack11 = g_hero.rail_seg_frac;
                    k30 = 0.3f;
                    qcopy(v20, g_hero.motion.pos);
                    Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)v20), (s32) &i_stack10, (s32) &i_stack11, g_hero.rail_spline_loops, k30);
                    f_temp16 = fast_arc_tan(vec_distance_xy((s32)g_hero.rail_point, (s32) ((VecQuad*)v20)), M2C_BITWISE(f32, v20[2]) - g_hero.rail_point[2]);
                    if (f_temp16 > 0.0f) {
                        f_val24 = f_temp16 * -0.09549296f;
                        if (f_temp16 > 0.26179942f) {
                            g_hero.grind_pose = 0;
                        } else if ((f_temp16 < 0.13962635f) && (g_hero.grind_pose == 0)) {
                            g_hero.grind_pose = -1;
                        }
                    } else {
                        f_val24 = -f_temp16 * 0.4583662f;
                        if (f_temp16 < -0.19198623f) {
                            g_hero.grind_pose = 1;
                        } else if ((f_temp16 > -0.122173056f) && (g_hero.grind_pose == 1)) {
                            g_hero.grind_pose = -1;
                        }
                    }
                    if (g_hero.grind_slope_speed < f_val24) {
                        ApproachValue((s32) &g_hero.grind_slope_speed, f_val24, 0.0032000002f);
                    } else {
                        ApproachValue((s32) &g_hero.grind_slope_speed, f_val24, 0.00080000004f);
                    }
                    if (g_hero.grind_slope_speed > 0.24000001f) {
                        g_hero.grind_slope_speed = 0.24000001f;
                    }
                    if (g_hero.grind_slope_speed < -0.050000004f) {
                        g_hero.grind_slope_speed = -0.050000004f;
                    }
                    f_temp17 = g_hero.grind_base_speed + g_hero.grind_slope_speed;
                    g_hero.grind_speed = f_temp17;
                    if (f_temp17 < 0.0f) {
                        g_hero.grind_speed = 0.0f;
                    }
                    i_temp82 = g_hero.rail_point;
                    FastVecSub((s32) g_hero.motion.velocity, (s32)((VecQuad*)v0), (s32) i_temp82);
                    i_temp97 = &g_hero.motion;
                    FastVecSub((s32) ((VecQuad*)v20), (s32) i_temp82, (s32) i_temp97);
                    i_stack12 = -FastVecLength((s32) ((VecQuad*)v20));
                    math_spring_float_to_goal((s32) &i_stack12, (s32) &g_hero.rail_pull_speed, 0.0f, 0.0432f, 0.43200004f, 0.14000002f);
                    f_temp18 = FastVecLength((s32) ((VecQuad*)v20));
                    if (f_temp18 < g_hero.rail_pull_speed) {
                        g_hero.rail_pull_speed = f_temp18;
                    }
                    f_temp33 = g_hero.rail_pull_speed;
                    if (f_temp33 < f_temp18) {
                        vec_scale_to_length((s32) ((VecQuad*)v20), (s32) ((VecQuad*)v20), f_temp33);
                    }
                    FastVecAdd((s32) i_temp97, (s32) i_temp97, (s32) ((VecQuad*)v20));
                    f_temp88 = g_hero.motion.pos[2];
                    f_temp84 = g_hero.rail_point[2];
                    if (f_temp88 < f_temp84) {
                        if (g_hero.ground_distance < 1.0f) {
                            if (f_temp88 < f_temp84) {
                                g_hero.motion.pos[2] = f_temp84;
                            }
                        }
                    }
                }
                if (g_hero.state.current == HERO_STATE_GRIND_ATTACK) {
                    if (g_hero.state_timer < 0x11) {
                        f_temp20 = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(0.3490659f, 0.6108653f));
                        v50[0] = FastCos(f_temp20);
                        v50[1] = FastSin(f_temp20);
                        v50[2] = 0.0f;
                        make_hit_descriptor((s32) ((VecQuad*)v20), (s32) g_hero.moby, 0x10000, 1.0f, (s32) v50);
                        qcopy(v60, g_hero.motion.pos);
                        v60[2] += 0.6f;
                        coll_process_hit(1.0f, (s32) ((VecQuad*)v60), 0x10, (s32) g_hero.moby, (s32) ((VecQuad*)v20));
                    }
                }
            }
        }
        break;
    case HERO_STATE_LEDGE_HANG_ENTRY:                                      /* switch 1 */
    case HERO_STATE_LEDGE_HANG:                                      /* switch 1 */
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, 0.057600003f, 0.28800002f, 0.12566373f);
        if (g_hero.gravity_mode != HERO_GRAVITY_TOWARD_REFERENCE_POINT) {
            StepAngleTowardTarget((s32)&g_hero.motion.rot[1], 0, 0.0f, 0.094247796f);
        }
        FastVecSub((s32)g_hero.motion.velocity, (s32)g_hero.unk_550, (s32)g_hero.motion.pos);
        vec_clamp_length((s32)g_hero.motion.velocity, 0.080000006f);
        ApproachValue((s32)&g_hero.ledge_smoothed_z, g_hero.motion.pos[2], 0.060000002f);
        break;
    case HERO_STATE_CLANK_LEDGE_HANG_ENTRY:                                      /* switch 1 */
    case HERO_STATE_CLANK_LEDGE_HANG:                                      /* switch 1 */
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, 0.028800001f, 0.28800002f, 0.094247796f);
        FastVecSub((s32)g_hero.motion.velocity, (s32)g_hero.unk_550, (s32)g_hero.motion.pos);
        vec_clamp_length((s32)g_hero.motion.velocity, 0.034f);
        ApproachValue((s32)&g_hero.ledge_smoothed_z, g_hero.motion.pos[2], 0.060000002f);
        break;
    case HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW:                                      /* switch 1 */
    case HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW:                                      /* switch 1 */
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, 0.028800001f, 0.28800002f, 0.094247796f);
        FastVecSub((s32) ((VecQuad*)v60), (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        vec_clear_128((s32)g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW) {
            FastVecCross((s32) v40, (s32)g_hero.gravity_dir, (s32) ((VecQuad*)v60));
        } else {
            FastVecCross((s32) v40, (s32) ((VecQuad*)v60), (s32)g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) v40, (s32) v40, 0.2f);
        FastVecAdd((s32) v50, (s32)g_hero.motion.pos, (s32) v40);
        if ((hero_find_ledge_grab_pal((s32)&g_hero.motion, (s32)g_hero.motion.rot, 0) != 0) && (hero_find_ledge_grab_pal((s32) v50, (s32)g_hero.motion.rot, (s32)((VecQuad*)v0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)v0), (s32)g_hero.motion.pos);
            i_val34 = FloatToInt(g_hero.anim_frame) * 4;
            i_val38 = (s32)g_hero_state_machine_bytes;
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, *(f32*)(i_val34 + i_val38) * 0.5f);
        }
        break;
    case HERO_STATE_SLIP:                                      /* switch 1 */
        g_hero.motion.move_yaw = g_hero.downhill_yaw;
        g_hero.target_speed = 0.11000001f;
        ApproachHeroVelocity_pal(0.010000001f);
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0072000003f);
        break;
    case HERO_STATE_FALL:                                       /* switch 1 */
    case HERO_STATE_GRAPPLE_SWING_FALL:                                      /* switch 1 */
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) {
            f_val25 = 0.0f;
            if (g_hero.ground_distance > 4.0f) {
                f_val25 = 0.43633235f;
            }
            qcopy(v0, g_hero.motion.rot);
            math_approach_with_velocity((s32) &v0[1], f_val25, (s32) &g_hero.motion.rot_spring_vel[1], 0.028800001f, 0.43200004f, 0.052359886f, 0);
            math_approach_with_velocity((s32)((VecQuad*)v0), 0.0f, (s32) g_hero.motion.rot_spring_vel, 0.028800001f, 0.43200004f, 0.052359886f, 0);
            hero_start_pose_offset(g_hero.motion.rot_spring_vel[0], g_hero.motion.rot_spring_vel[1], 0.0f);
            if (g_hero.ground_distance > 1.0f) {
                g_hero.state.step = 1;
            }
        }
        hero_update_target_speed_pal();
        if (g_hero.move_lock_timer == 0) {
            hero_update_airborne_steering_pal();
        }
        i_val47 = g_hero.motion.velocity;
        hero_apply_mode_pose_offsets_pal();
        hero_build_move_impulse(0.7f, 0.0f);
        hero_apply_mode_transform((s32) i_val47, (s32) i_val47, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) i_val47) < -1.0000001f) {
            cam_set_view_space_height((s32) i_val47, (s32) i_val47, -1.0000001f);
        }
        break;
    case HERO_STATE_FATAL_FALL:                                      /* switch 1 */
        g_hero.item_use_locked = 1;
        i_val2 = g_hero.motion.velocity;
        ApproachValue((s32) &g_hero.fatal_fall_roll_rate, g_hero.pivot_rot_x_target, 0.0034906592f);
        ApproachValue((s32) &g_hero.fixed_pivot_rot_y, g_hero.fatal_fall_tumble_target_y, 0.0034906592f);
        hero_start_pose_offset(g_hero.fatal_fall_roll_rate, g_hero.fixed_pivot_rot_y, 0.0f);
        func_L00_002EE4D8((s32) i_val2, (s32) i_val2, vec_length_xy((s32) i_val2) * 0.88f);
        hero_apply_mode_transform((s32) i_val2, (s32) i_val2, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) i_val2) < -1.0000001f) {
            cam_set_view_space_height((s32) i_val2, (s32) i_val2, -1.0000001f);
        }
        break;
    case HERO_STATE_LEVITATOR:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        ang82 = (f32) math_lerp_int(0x2D0, 0xB4, g_hero.levitator_power * 0.02f) * 0.0003490659f;
        gauge_popup_show(2, math_update_angle_and_blend((s32) ((char *)&g_hero + 0x5A0), 0x60FFFFFF, 0x40FFC0A0, ang82), 0, 1.0f - (g_hero.levitator_power * 0.02f));
        i_val14 = (s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS;
        if (g_hero.levitator_power == 0.0f) {
            i_val14 = 0;
        }
        if (i_val14 != 0) {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, 0.120000005f);
            i_temp70 = g_hero.motion.velocity;
            cam_offset_point_in_view_space((s32) i_temp70, (s32) i_temp70, 0.036000002f);
        } else {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, 0.024f);
        }
        if (g_pad_state.pressed & PAD_CROSS) {
            ApproachValue((s32)&g_hero.levitator_power, 0.0f, 0.6f);
        }
        hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0108f);
        if (cam_get_view_space_height((s32)g_hero.motion.velocity) > 0.120000005f) {
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.120000005f);
        }
        if (cam_get_view_space_height((s32)g_hero.motion.velocity) < -0.24000001f) {
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, -0.24000001f);
        }
        f_temp34 = cam_get_view_space_height((s32)g_hero.motion.velocity);
        if ((g_hero.levitator_power > 25.0f) && (g_hero.levitator_low_frames < 0x4b) && (f_temp34 < 0.0f) && (f_temp86 = g_hero.ground_distance, (f_temp86 < 1.2f))) {
            f_val3 = (f_temp86 - 0.25f) * 1.0526315f;
            g_hero.levitator_low_frames = (s16) ((u16) g_hero.levitator_low_frames + 1);
            if (f_val3 < 0.0f) {
                f_val3 = 0.0f;
            }
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, f_temp34 * f_val3);
            if (g_hero.ground_distance < 0.25f) {
                math_spring_float_to_goal((s32)&g_hero.motion.pos[2], (s32)&g_hero.levitator_power_vel, g_hero.ground_z + 0.25f, 0.03888f, 0.43200004f, 0.10000001f);
            }
        } else if (f_temp34 > 0.0f) {
            g_hero.levitator_low_frames = 0;
        }
        (*(f32*)&g_camera_l20_view_height) = cam_get_view_space_height((s32)g_hero.motion.velocity);
        hero_apply_mode_pose_offsets_pal();
        hero_resolve_stick_direction(g_hero.stick_magnitude * 0.24000001f, 0);
        if (g_hero.stick_magnitude < 0.2f) {
            g_hero.motion.move_yaw = (f32) g_hero.motion.rot[2];
        }
        hero_steer_heading(0, 0.03888f, 0.43200004f, g_hero.stick_magnitude * 0.10471977f);
        f_val26 = 0.002f;
        if (g_hero.stick_magnitude < 0.2f) {
            f_val26 = 0.00080000004f;
        }
        ApproachHeroVelocity_pal(f_val26);
        break;
    case HERO_STATE_PACK_GLIDE:                                       /* switch 1 */
        if (hero_slot_item_id(3) == ITEM_HELI_PACK) {
            i_temp19 = g_hero.sound_slots[4];
            if (i_temp19 != -1) {
                i_temp71 = VOICE_ROW(i_temp19);
                if ((((s32)i_temp71->voice.moby) == g_hero.moby) && ((i_temp71->voice.state) != VOICE_FREE)) {
                    snd_stop_voice(i_temp19);
                }
            }
            g_hero.sound_slots[4] = -1;
            snd_update_slot_object(3, (s32) g_hero.moby, 2);
        } else {
            i_temp20 = g_hero.sound_slots[3];
            if (i_temp20 != -1) {
                i_temp72 = VOICE_ROW(i_temp20);
                if ((((s32)i_temp72->voice.moby) == g_hero.moby) && ((i_temp72->voice.state) != VOICE_FREE)) {
                    snd_stop_voice(i_temp20);
                }
            }
            g_hero.sound_slots[3] = -1;
            snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        }
        f_val64 = 0.060000002f;
        if (g_hero.items[3].item_id == ITEM_THRUSTER_PACK) {
            f_val64 = 0.10000001f;
        }
        f_val65 = 0.72f;
        f_temp41 = g_hero.glide_boost;
        if (g_hero.hover_active != 0) {
            f_val64 = 0.15400001f;
            f_val65 = 0.98640007f;
        }
        if (f_temp41 != 0.0f) {
            f_val65 = f_temp41;
        }
        i_temp83 = g_hero.motion.velocity;
        i_stack13 = cam_get_view_space_height((s32) i_temp83);
        hero_resolve_stick_direction(f_val64, 0);
        hero_steer_heading(0, 0.036000002f, 0.43200004f, 0.25132746f);
        hero_approach_speed(0.006f, 0.0028000001f);
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets_pal();
        cam_project_vector_onto_view_plane((s32) i_temp83, (s32) i_temp83);
        math_spring_float_to_goal((s32) &i_stack13, (s32) ((char *)&g_hero + 0xA98), -f_val64 * f_val65, 0.036000002f, 0.43200004f, 0.34000003f);
        hero_apply_mode_transform((s32) i_temp83, (s32) i_temp83, -i_stack13);
        f_temp35 = g_hero.motion.pos[2];
        if (f_temp35 < g_hero.smoothed_ground_z) {
            ApproachValue((s32) &g_hero.smoothed_ground_z, f_temp35, 0.080000006f);
        }
        ProbeHeroAirborneWallContact_pal();
        break;
    case HERO_STATE_JUMP:                                       /* switch 1 */
    case HERO_STATE_RUN_JUMP:                                       /* switch 1 */
    case HERO_STATE_PACK_JUMP:                                       /* switch 1 */
    case HERO_STATE_HIGH_JUMP:                                       /* switch 1 */
    case HERO_STATE_JUMP_12:                                       /* switch 1 */
    case HERO_STATE_THRUSTER_JUMP:                                       /* switch 1 */
    case HERO_STATE_DOUBLE_JUMP:                                       /* switch 1 */
    case HERO_STATE_HELI_JUMP:                                       /* switch 1 */
    case HERO_STATE_PACK_LONG_JUMP:                                      /* switch 1 */
    case HERO_STATE_WALL_JUMP:                                      /* switch 1 */
    case HERO_STATE_WATER_JUMP:                                      /* switch 1 */
    case HERO_STATE_LEDGE_JUMP:                                      /* switch 1 */
    case HERO_STATE_BURN_JUMP:                                      /* switch 1 */
    case HERO_STATE_CLANK_JUMP:                                      /* switch 1 */
    case HERO_STATE_CLANK_LEDGE_JUMP:                                      /* switch 1 */
    case HERO_STATE_GIANT_CLANK_JUMP:                                      /* switch 1 */
    case HERO_STATE_QUICKSAND_JUMP:                                      /* switch 1 */
    case HERO_STATE_MAGNET_JUMP:                                      /* switch 1 */
    case HERO_STATE_BOUNCE_JUMP:                                      /* switch 1 */
    case HERO_STATE_JUMP_137:                                      /* switch 1 */
    case HERO_STATE_JUMP_146:                                      /* switch 1 */
        if ((g_hero.state.current == HERO_STATE_LEDGE_JUMP) && (g_hero.pack_disabled == 0) && (g_hero.items[3].item_id == ITEM_THRUSTER_PACK)) {
            if (math_is_below_plane_within_depth(10.0f) != 0) {
                hero_play_sound(4, 0);
            }
        }
        if ((g_hero.jump_from_ice != 0) && (g_hero.on_ice_ground != 0)) {
            g_hero.target_speed = (f32) g_hero.ground_speed;
        } else {
            if (g_hero.frames_since_landing != 0) {
                hero_resolve_stick_direction(0.119f, 0);
            }
            hero_resolve_stick_direction(g_hero.air_stick_speed, 0);
        }
        if (g_hero.state.current == HERO_STATE_WATER_JUMP) {
            if (g_hero.state_timer == 0x11) {
                part_emit_hero_dust_and_debris_pal(3, 0x10, 1);
                if (g_ripple_surface != 0) {
                    RippleDisturb(g_ripple_surface, g_ripple_surface_data, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, 0.35f);
                }
            }
            f_temp42 = g_hero.anim_frame;
            if ((f_temp42 >= 4.0f) && (f_temp42 <= 7.0f)) {
                EmitHeroRandomizedMotionEffects_pal(7, 0, 0);
            }
        }
        i_temp1 = g_hero.takeoff_frame;
        i_temp16 = g_hero.state_timer;
        if (i_temp16 == i_temp1) {
            qcopy(g_hero.fall_look_point, g_hero.motion.pos);
        }
        if ((g_hero.frames_since_landing != 0) || ((i_temp16 < i_temp1) && (i_temp60 = g_hero.state.current, (i_temp60 != HERO_STATE_HIGH_JUMP)) && (i_temp60 != HERO_STATE_PACK_LONG_JUMP) && (i_temp60 != HERO_STATE_JUMP_12) && (i_temp60 != HERO_STATE_WALL_JUMP) && (i_temp60 != HERO_STATE_LEDGE_JUMP) && (i_temp60 != HERO_STATE_JUMP_137) && (i_temp60 != HERO_STATE_CLANK_LEDGE_JUMP))) {
            if (g_hero.jump_from_ice != 0) {
                hero_steer_reference_point_pal();
                if ((g_hero.state.current == HERO_STATE_PACK_JUMP) && (g_hero.state_timer < 0x8) && (g_hero.motion.forward_speed < 0.14000002f)) {
                    g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(g_hero.motion.rot[2]) * 0.014f));
                    g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(g_hero.motion.rot[2]) * 0.014f));
                    qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
                }
            } else {
                hero_steer_heading(0, 0.0216f, 0.28800002f, 0.30019668f);
                f_temp62 = g_hero.ground_speed;
                if ((u8) g_hero.frames_since_landing >= 2U) {
                    g_hero.ground_speed = (f32) (f_temp62 * 0.4f);
                }
                if (g_hero.locked_on != 0) {
                    hero_compute_push_direction(g_hero.lock_yaw);
                } else {
                    hero_compute_push_direction(99999.0f);
                }
                g_hero.ground_speed = f_temp62;
                if (g_hero.frames_since_landing != 1) {
                    hero_approach_speed(g_hero.air_speed_step_up, g_hero.jump_decel);
                }
                if (g_hero.frames_since_landing != 0) {
                    if ((*(s32*)&g_hero_state_flags) != 0) {
                        if (g_hero.on_no_walk_moby != 0) {
                            g_hero.ground_speed = 0.0f;
                        }
                    }
                    if (g_hero.frames_since_landing != 0) {
                        hero_shrink_vector_by_amount(g_hero.jump_decel);
                    }
                }
                hero_build_move_impulse(0.5f, 0.040000003f);
                if (g_hero.state.current == HERO_STATE_RUN_JUMP) {
                    i_temp42 = g_hero.state_timer;
                    if (i_temp42 < (g_hero.takeoff_frame + 3)) {
                        cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) i_temp42 * 0.0064000003f);
                    }
                }
                if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
                    i_temp43 = g_hero.state_timer;
                    if (i_temp43 < 0x1c) {
                        cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) i_temp43 * 0.021200001f);
                    }
                }
                if ((g_hero.state_timer < 0x8) && (g_hero.stick_magnitude > 0.2f)) {
                    qcopy(v0, g_hero.motion.pos);
                    cam_offset_point_in_view_space((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), 0.5f);
                    cam_offset_point_by_side_direction((s32) ((VecQuad*)v10), (s32)((VecQuad*)v0), 0.95f);
                    if (CollLine((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), 4, (s32) g_hero.moby, 0) != 0) {
                        g_hero.jump_blocked_ahead = 1;
                    }
                }
            }
        } else {
            hero_update_airborne_steering_pal();
            if (g_hero.state.current == HERO_STATE_WATER_JUMP) {
                i_temp84 = g_hero.motion.velocity;
                f_val4 = vec_length_xy((s32) i_temp84);
                if (f_val4 > 0.07400001f) {
                    f_val4 = 0.07400001f;
                }
                vec_set_length_xy((s32) i_temp84, (s32) i_temp84, f_val4);
            }
        }
        f_temp43 = g_hero.ground_z;
        f_temp87 = g_hero.smoothed_ground_z;
        if (f_temp87 < f_temp43) {
            f_temp21 = f_temp87 + 0.120000005f;
            g_hero.smoothed_ground_z = f_temp21;
            if (f_temp43 < f_temp21) {
                g_hero.smoothed_ground_z = f_temp43;
            }
        }
        f_temp44 = g_hero.motion.pos[2];
        if (f_temp44 < g_hero.smoothed_ground_z) {
            g_hero.smoothed_ground_z = f_temp44;
        }
        if ((g_hero.takeoff_frame < g_hero.state_timer) && (cam_get_view_space_height((s32) g_hero.motion.velocity) < 0.001f) && ((g_hero.velocity_keys_active == 0) || (g_hero.state_timer > g_hero.velocity_keys_end_frame)) && ((g_hero.state.current != HERO_STATE_DOUBLE_JUMP) || (g_hero.state_timer >= 0xf))) {
            f_temp45 = g_hero.fall_gravity;
            g_hero.past_jump_apex = 1U;
            if (f_temp45 != 0.0f) {
                g_hero.jump_gravity = f_temp45;
            }
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets_pal();
        }
        if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            UpdateHeroMotionResponseParameters_pal();
        }
        i_temp61 = g_hero.state.current;
        if ((i_temp61 == HERO_STATE_PACK_LONG_JUMP) || (i_temp61 == HERO_STATE_THRUSTER_JUMP)) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xb) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xc) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            if (g_hero.state_timer >= 8) {
                if (g_hero.anim_frame < 28.0f) {
                    hero_build_relative_point((s32)((VecQuad*)v0), 1, 0.8f, 0.0f, 0.3f);
                    i_temp30 = coll_process_hit(0.9f, (s32)((VecQuad*)v0), 0, (s32) g_hero.moby, 0);
                    if (i_temp30 != 0) {
                        FastVecScale((s32) ((VecQuad*)v10), (s32) g_hero.motion.displacement, 7.0f);
                        for (i_val23 = 0; i_val23 < i_temp30; i_val23++) {
                            if (moby_is_in_special_class_range(((s32 *)g_special_moby_table)[i_val23]) != 0) {
                                moby_queue_hit(((s32 *)g_special_moby_table)[i_val23], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)v10), 1.0f);
                            }
                        }
                    }
                }
            }
        }
        if ((g_hero.state.current == HERO_STATE_BURN_JUMP) && (g_hero.past_jump_apex == 0) && (g_hero.motion.velocity[2] > 0.030000001f)) {
            EmitHeroTimedEffects_pal();
        }
        ApplyHeroGravityAndJumpMotion_pal();
        ProbeHeroAirborneWallContact_pal();
        break;
    case HERO_STATE_HURT:                                      /* switch 1 */
        f_val47 = cam_get_view_space_vector_length((s32)g_hero.motion.velocity);
        f_val5 = 0.0016000001f;
        if ((g_hero.air_frames == 0) && (g_hero.state_timer >= 0x9)) {
            f_val5 = 0.004f;
        }
        f_val47 = f_val47 - f_val5;
        if (f_val47 < 0.0f) {
            f_val47 = 0.0f;
        }
        if (g_hero.on_magnet_ground != 0) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        i_val46 = g_hero.motion.velocity;
        cam_set_view_space_vector_length((s32) i_val46, (s32) i_val46, f_val47);
        hero_apply_mode_transform((s32) i_val46, (s32) i_val46, 0.004f);
        break;
    case HERO_STATE_SURFACE_HURT:                                      /* switch 1 */
        qzero(g_drive_velocity_view);
        g_hero.motion.velocity[2] = -0.46000004f;
        break;
    case HERO_STATE_APPROACH_TARGET_POSE:                                      /* switch 1 */
        FastVecSub((s32)((VecQuad*)v0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        g_hero.motion.move_yaw = fast_arc_tan(v0[0], v0[1]);
        f_temp23 = vec_length_xy((s32)((VecQuad*)v0));
        if (f_temp23 > 0.2f) {
            hp32 = &g_hero;
            hp32->stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = fast_arc_tan(v0[0], v0[1]);
            g_hero.target_speed = f_temp23;
            if (f_temp23 < g_hero_l20_speed_params[0][2]) {
                g_hero.target_speed = g_hero_l20_speed_params[0][1] * 0.020000001f;
            } else {
                g_hero.target_speed = g_hero_l20_speed_params[1][1] * 0.020000001f;
            }
            if (g_hero.vehicle_mode == HERO_AS_CLANK) {
                g_hero.target_speed = 0.018000001f;
            }
        } else {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = (f32) g_hero.target_pose[3];
            g_hero.target_speed = 0.0f;
        }
        speed62 = 1.0f;
        if (g_hero.vehicle_mode == 3) {
            hero_steer_heading(0, 0.0432f, 0.43200004f, 0.11170109f);
        } else if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            hero_steer_heading(0, 0.0432f, 0.43200004f, 0.15707967f);
        } else if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_steer_heading(0, 0.0432f, 0.43200004f, 0.15707967f);
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets_pal();
        }
        hero_approach_speed(speed62 * 0.0072000003f, 0.008f);
        hero_compute_push_direction(99999.0f);
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            DeflectHeroOffSteepSurface_pal(1);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.displacement, 0.010000001f);
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        }
        {
            s32 found, k, m;
            qcopy(v10, g_hero.motion.body_center);
            found = coll_process_hit(g_hero.capsule_radius + 0.2f, (s32)((VecQuad*)v10), 0, (s32) g_hero.moby, 0);
            for (k = 0; k < found; k++) {
                m = ((s32 *)g_special_moby_table)[k];
                if (m != 0) {
                    switch (*(s16 *)(m + 0xAA)) {
                    case 0xCB:
                        moby_queue_hit(m, (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.body_center, (s32) g_impact_effect_data, 100.0f);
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
        break;
    case HERO_STATE_BRAKE_AT_TARGET_POSITION:                                      /* switch 1 */
        FastVecSub((s32)((VecQuad*)v0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        if (FastVecDot((s32)((VecQuad*)v0), (s32)g_hero.motion.momentum) < 0.0f) {
            vec_clear_128((s32)g_hero.motion.momentum);
        }
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.0108f);
        DeflectHeroOffSteepSurface_pal(0);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) (g_hero.target_pose) - 0x1790, 0.010000001f);
            hero_cancel_velocity_into_wall_pal();
            break;
        }
        hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) (g_hero.motion.velocity), 0.0216f);
        break;
    case HERO_STATE_FIDGET:                                      /* switch 1 */
    case HERO_STATE_AT_TARGET_POSE:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    case HERO_STATE_QUICKSAND_STUCK:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        if (((f32) g_hero.sink_jump_count * 0.5f) < (g_hero.sink_surface_z - g_hero.motion.pos[2])) {
            g_hero.motion.velocity[2] = -0.0050000004f;
        } else {
            g_hero.motion.velocity[2] = -0.020000001f;
        }
        break;
    case HERO_STATE_BURN_DEATH:                                      /* switch 1 */
        part_emit_hero_radial_particles_pal();
        /* fallthrough */
    case HERO_STATE_DEADLY_GROUND_SINK:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        (*(f32*)((s8 *)((g_hero.motion.velocity)) + 8)) = -0.020000001f;
        break;
    case HERO_STATE_CLANK_BURN_DEATH:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        (*(f32*)((s8 *)((g_hero.motion.velocity)) + 8)) = -0.007f;
        break;
    case HERO_STATE_CLANK_IDLE:                                      /* switch 1 */
    case HERO_STATE_CLANK_DYING:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        g_hero.target_speed = 0.0f;
        hero_approach_speed(0.0f, 0.00504f);
        vec_clear_128((s32)g_hero.motion.velocity);
        DeflectHeroOffSteepSurface_pal(0);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) g_hero.motion.resolved_velocity_z, 0.010000001f);
            hero_cancel_velocity_into_wall_pal();
            break;
        }
        hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) (g_hero.motion.velocity), 0.0216f);
        break;
    case HERO_STATE_CLANK_ATTACK:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        i_temp109 = (s32) &g_hero_l20_action_table[g_hero.attack_record];
        i_temp6 = (*(s32*)((s8 *)(i_temp109) + 4));
        switch (i_temp6) {
        case 0:
            if (g_hero.anim_frame < 5.5f) {
                g_hero.target_speed = 0.07000001f;
            }
            break;
        case 1:
            if (g_hero.anim_frame < 5.5f) {
                g_hero.target_speed = 0.07000001f;
            }
            break;
        }
        if (g_hero.anim_changing == 0) {
            f_temp46 = g_hero.anim_frame;
            if ((f32) (*(s32*)((s8 *)(i_temp109) + 0x1C)) <= f_temp46) {
                if (f_temp46 <= (f32) (*(s32*)((s8 *)(i_temp109) + 0x20))) {
                    i_temp22 = (((*(s32*)((s8 *)(i_temp109) + 4)) ^ 1) == 0) ? 0 : 2;
                    moby_transform_joint_to_world((s32) g_hero.moby, i_temp22, (s32) ((VecQuad*)v10));
                    moby_transform_joint_to_world((s32) g_hero.moby, i_temp22 | 1, (s32) ((VecQuad*)v20));
                    FastVecAdd((s32)((VecQuad*)v0), (s32) ((VecQuad*)v10), (s32) ((VecQuad*)v20));
                    FastVecScale((s32)((VecQuad*)v0), (s32)((VecQuad*)v0), 0.5f);
                    coll_sweep_from_object((s32) g_hero.moby, (s32)((VecQuad*)v0), 0x10000, 0.25f, 1.0f, 1.0f, 0, 1, 0);
                }
            }
        }
        ApproachValue((s32)&g_hero.anim_speed, 1.0f, 0.2f);
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
            hero_steer_heading(0, 0.072000004f, 0.28800002f, 0.33859393f);
        } else {
            hero_l00_select_aim_target(5.0f, 0.78539824f, 0.78539824f);
        }
        hero_approach_speed(0.014800001f, 0.0112000005f);
        if (g_hero.heading_locked != 0) {
            if (g_hero.gravity_mode == HERO_GRAVITY_TOWARD_REFERENCE_POINT) {
                hero_set_push_direction((s32) g_hero.melee_target_dir);
            } else {
                hero_compute_push_direction(g_hero.attack_target_yaw);
            }
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (g_hero.air_frames != 0) {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.displacement[2] - 0.010000001f);
            hero_cancel_velocity_into_wall_pal();
        } else {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.0216f);
        }
        hero_try_surface_push_response(0.7f, 0.0f, 0.3f);
        break;
    case HERO_STATE_CLANK_GLIDE:                                      /* switch 1 */
        hero_resolve_stick_direction(0.040000003f, 0);
        hero_steer_heading(0, 0.057600003f, 0.28800002f, 0.17453296f);
        hero_approach_speed(0.006f, 0.0028000001f);
        hero_compute_push_direction(99999.0f);
        cam_project_vector_onto_view_plane((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity);
        hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) (g_hero.motion.velocity), 0.028800003f);
        break;
    case HERO_STATE_CLANK_SLIP:                                      /* switch 1 */
        g_hero.motion.move_yaw = (f32) g_hero.downhill_yaw;
        g_hero.target_speed = 0.11000001f;
        ApproachHeroVelocity_pal(0.010000001f);
        f_val1 = 0.0072000003f;
        i_val3 = g_hero.motion.resolved_velocity_z;
        hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) i_val3, f_val1);
        break;
    case HERO_STATE_CLANK_FALL:                                      /* switch 1 */
        hero_resolve_stick_direction(0.060000002f, 0);
        if (g_hero.move_lock_timer == 0) {
            hero_update_airborne_steering_pal();
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0048f);
        if (g_hero.motion.velocity[2] < -0.20000002f) {
            g_hero.motion.velocity[2] = -0.20000002f;
        }
        break;
    case 0x44:                                      /* switch 1 */
        if (g_hero.motion.velocity[2] > 0.0f) {
            hero_start_pose_offset(0.0f, 0.25132746f, 0.0f);
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.008f);
        break;
    case HERO_STATE_CLANK_RUN:                                      /* switch 1 */
    case 0x4C:                                      /* switch 1 */
        hero_resolve_stick_direction(0.060000002f, 0);
        f_val36 = 0.19896756f;
        f_val28 = 0.04752f;
        if (g_hero.run_quick_turn != 0) {
            f_val36 = 0.23387417f;
            f_val28 = 0.053280003f;
        }
        hero_steer_heading(0, f_val28, 0.21600002f, f_val36);
        hero_approach_speed(0.0072000003f, 0.008f);
        if (g_hero.motion.flat_speed < 0.014f) {
            g_hero.run_turning = 1U;
            if ((math_fabs(g_hero.motion.yaw_error) > 1.7453294f) && (g_hero.stick_magnitude > 0.8f)) {
                g_hero.run_quick_turn = 1U;
            }
        }
        f_temp64 = ReadPadFloatHistory(0);
        if ((FastDiffRots(f_temp64, ReadPadFloatHistory(2)) > 2.617994f) && (math_fabs(g_hero.motion.yaw_error) > 1.2217306f) && (g_hero.stick_magnitude > 0.8f)) {
            g_hero.run_quick_turn = 1U;
            g_hero.run_turning = 1U;
        }
        if (math_fabs(g_hero.motion.yaw_error) < 0.087266475f) {
            g_hero.run_turning = 0U;
        }
        if (g_hero.run_quick_turn != 0) {
            if (math_fabs(g_hero.motion.yaw_error) < 0.06981318f) {
                g_hero.run_quick_turn = 0U;
            }
            if (g_hero.run_quick_turn != 0) {
                f_val69 = 0.060000002f - (math_fabs(g_hero.motion.yaw_error) * 0.025464792f);
                if (f_val69 < 0.0f) {
                    f_val69 = 0.0f;
                }
                if (f_val69 < g_hero.target_speed) {
                    g_hero.target_speed = f_val69;
                }
            }
        }
        if (g_hero.run_turning != 0) {
            hero_compute_push_direction(g_hero.motion.move_yaw);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        DeflectHeroOffSteepSurface_pal(1);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.010000001f);
            hero_cancel_velocity_into_wall_pal();
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0216f);
        }
        break;
    case HERO_STATE_CLANK_HURT:                                      /* switch 1 */
        f_temp36 = vec_length_xy((s32)g_hero.motion.velocity);
        if (g_hero.air_frames != 0) {
            f_temp36 = f_temp36 * 0.98800004f;
        } else {
            f_temp36 = f_temp36 * 0.90400004f;
        }
        func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, f_temp36);
        i_temp110 = ((void*)((char *)&g_hero + 0xF0)) - 0xF0;
        (*(s32*)((s8 *)(i_temp110) + 0xF8)) = 0;
        if ((*(s16*)((s8 *)(i_temp110) + 0x34E)) != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)((char *)&g_hero + 0xF0) + 0x30, 0.0088f);
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.004f);
        }
        break;
    case HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90:                                      /* switch 1 */
    case HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_MINUS_90:                                      /* switch 1 */
        g_hero.anim_speed = 1.3f;
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, 0.028800001f, 0.28800002f, 0.094247796f);
        FastVecSub((s32) ((VecQuad*)v60), (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        vec_clear_128((s32) g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90) {
            FastVecCross((s32) v40, (s32) g_hero.gravity_dir, (s32) ((VecQuad*)v60));
        } else {
            FastVecCross((s32) v40, (s32) ((VecQuad*)v60), (s32) g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) v40, (s32) v40, 0.2f);
        FastVecAdd((s32) v50, (s32)g_hero.motion.pos, (s32) v40);
        if ((hero_find_ledge_grab_pal((s32)&g_hero.motion, (s32)g_hero.motion.rot, 0) != 0) && (hero_find_ledge_grab_pal((s32) v50, (s32)g_hero.motion.rot, (s32)((VecQuad*)v0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)v0), (s32)g_hero.motion.pos);
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, g_hero_l20_speed_scale_table[FloatToInt(g_hero.anim_frame)] * 0.5f);
            break;
        }
        break;
    case HERO_STATE_CRANK:                                      /* switch 1 */
        if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) == 0x44) {
            hero_steer_heading(0, 0.19728f, 0.36f, 0.24434614f);
        } else {
            hero_steer_heading(0, 1.44f, 0.14400001f, 0.48869228f);
        }
        break;
    case 0x60:                                      /* switch 1 */
    case HERO_STATE_CUTSCENE:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    }
    if (i_stack14 != g_hero.state.step) {
        g_hero.step_frames = 0;
    }
    if (i_stack15 != (f_temp89->next_seq)) {
        g_hero.anim_seq_frames = 0;
    }
}
