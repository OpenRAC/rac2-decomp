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
extern f32 g_hero_scale_table[];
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
extern f32 g_hero_l03_speed_params[][4] MACRO_ADDR;
extern s32 g_hero_l03_block_flag MACRO_ADDR;
extern u8 g_hero_state_buffer[];
extern s32 g_bot_child_value MACRO_ADDR;
extern s32 g_level_flag_word_a MACRO_ADDR;
extern s32 g_level_flag_word_b MACRO_ADDR;
extern s32 g_level_flag_word_c MACRO_ADDR;
extern u8 g_hero_l03_state_alias[];
extern u8 g_hero_l03_aux_state[];
extern u8 g_hero_l03_view_space_height[];
extern u8 g_nearby_l03_moby_list[];
extern u8 g_hero_l03_motion_params[];
extern u8 g_hero_l03_speed_value[];
extern u8 g_hero_l03_signed_scalar[];
extern Rec2C g_hero_state_params[];
extern u8 g_level_data_buffer[];
extern WeaponRow g_item_l03_record_table[];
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
extern void part_spawn_white_flash(s32, s32, s32, f32);
extern void *part_spawn_bubble(s32, s32, f32, f32);
extern void snd_stop_voice(s32);
extern s32 PlayMobySound(s32, s32, s32);
extern void pad_clamp_stick_to_unit_range(s32, s32, f32);
extern float AdjustHeroAnimationSpeedForTargetFrame(f32, f32, f32, f32);
extern f32 math_blend_table_entries_by_clock(s32, s32);
extern void hero_start_pose_offset(f32, f32, f32);
extern void EmitHeroTimedEffects(void);
extern void cam_set_limits_first(f32, f32);
extern void cam_set_limits_second(f32, f32);
extern void cam_set_limits_third(f32, f32);
extern void cam_set_limits_fourth(f32, f32);
extern void ProbeHeroAirborneWallContact(void);
extern s32 hero_find_ledge_grab(s32, s32, s32);
extern s32 hero_slot_item_id(s32);
extern void hero_update_turn_from_anim(void);
extern s32 math_is_below_plane_within_depth(f32);
extern void hero_resolve_stick_direction(f32, s32);
extern void hero_refresh_speed_from_timer(void);
extern void hero_rotate_matrix(f32, f32, f32);
extern void hero_steer_heading(s32, f32, f32, f32);
extern void hero_set_turn_rates(void);
extern void hero_approach_speed(f32, f32);
extern void hero_compute_push_direction(f32);
extern void hero_set_push_direction(s32);
extern void hero_cancel_velocity_into_wall(void);
extern void hero_build_move_impulse(f32, f32);
extern f32 hero_get_speed_along_forward(s32);
extern void hero_approach_velocity(f32);
extern void ApplyHeroGravityAndJumpMotion(void);
extern void HeroUpdateHopVelocity(void);
extern void hero_l00_select_aim_target(f32, f32, f32);
extern void hero_apply_mode_pose_offsets(void);
extern void UpdateHeroMotionResponseParameters(void);
extern void UpdateHeroLeanAndSwayParameters(void);
extern void hero_shrink_vector_by_amount(f32);
extern f32 hero_get_direction_angle_delta(s32, s32);
extern s32 hero_play_sound(s32, s32);
extern void snd_update_slot_object(s32, s32, s32);
extern void hero_try_surface_push_response(f32, f32, f32);
extern void part_emit_effects_at_nearby_mobys(s32, s32);
extern void part_emit_hero_radial_particles(void);
extern void hero_setup_attached_object_transform(void);
extern s32 hero_try_start_grab(void);
extern void set_hero_animation(s32, s32, f32);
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
extern s32 math_update_angle_and_blend(s32, s32, s32, f32);
extern f32 ReadPadFloatHistory(s32);
extern void *part_spawn_two_point_effect(s32, s32, f32);
extern s32 path_advance_index(s32, s32, s32, s32);
extern s32 Spline_AdvanceByDistance(s32, s32, s32, s32, s32, f32);
extern s32 find_nearest_path_point(s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void UpdateHeroAimTarget(f32, f32, f32);
extern s32 shooter_update_ranged_attack(s32);
extern s32 hero_get_gadget_value(s32);
extern void DeflectHeroOffSteepSurface(s32);
extern char g_impact_effect_data[] MACRO_ADDR;
extern void moby_raise_state_to_eight();
extern void moby_raise_state_to_eight_copy();

/* Runs the hero's state machine once per frame in Endako: moves and collides the hero for the current state and picks the animation. (USA v2.00) */
void hero_l03_update_state_machine_us2(void) {
    f32 speed;
    s32 limit_d;
    s32 *counter_ptr;
    Hero *hero_alias;
    f32 vec0[4] __attribute__((aligned(16)));
    f32 vec10[4] __attribute__((aligned(16)));
    f32 vec20[4] __attribute__((aligned(16)));
    f32 vec30[4] __attribute__((aligned(16)));
    f32 vec40[4] __attribute__((aligned(16)));
    f32 vec50[4] __attribute__((aligned(16)));
    f32 vec60[8] __attribute__((aligned(16)));
    f32 matrix70[16] __attribute__((aligned(16)));
    f32 vec_c0[4] __attribute__((aligned(16)));
    f32 vec_d0[4] __attribute__((aligned(16)));
    f32 stick_turn;
    f32 scale_a;
    s32 anim_id;
    s32 blend_frames;
    f32 scale_b;
    void *work_ptr;
    void* ptr1;
    void* ptr2;
    f32 scalar1;
    void* ptr3;
    s32 value1;
    void* ptr4;
    s32 value2;
    s32 value3;
    void* ptr5;
    s32 value4;
    void* ptr6;
    s32 limit_a;
    s32 limit_b;
    s32 limit_c;
    s32 selector;
    f32 scale_c;
    s32 counter;

    f32 spill_float1;
    f32 spill_float2;
    f32 spill_float3;
    f32 spill_float4;
    f32 spill_float5;
    f32 spill_float6;
    f32 spill_float7;
    s32 spill1;
    f32 spill_float8;
    s32 spill2;
    f32 spill_float9;
    f32 spill_float10;
    f32 spill_float11;
    s32 spill3;
    s32 spill4;
    s32 spill5;
    f32 scalar2;
    f32 scalar3;
    f32 scalar4;
    f32 scalar5;
    f32 scalar6;
    f32 scalar7;
    f32 scalar8;
    f32 scalar9;
    f32 scalar10;
    f32 scalar11;
    f32 scalar12;
    f32 scalar13;
    f32 scalar14;
    f32 scalar15;
    f32 scalar16;
    f32 scalar17;
    f32 scalar18;
    f32 scalar19;
    f32 scalar20;
    f32 scalar21;
    f32 scalar22;
    f32 scalar23;
    f32 scalar24;
    f32 scalar25;
    f32 scalar26;
    f32 scalar27;
    f32 scalar28;
    f32 scalar29;
    f32 scalar30;
    f32 scalar31;
    f32 scalar32;
    f32 scalar33;
    f32 scalar34;
    f32 scalar35;
    f32 scalar36;
    f32 scalar37;
    f32 scalar38;
    f32 scalar39;
    f32 scalar40;
    f32 scalar41;
    f32 scalar42;
    f32 scalar43;
    f32 scalar44;
    f32 scalar45;
    f32 scalar46;
    f32 scalar47;
    f32 scalar48;
    f32 scalar49;
    f32 scalar50;
    f32 scalar51;
    f32 scalar52;
    f32 scalar53;
    f32 scalar54;
    f32 scalar55;
    f32 scalar56;
    f32 scalar57;
    f32 scalar58;
    f32 scalar59;
    f32 scalar60;
    f32 scalar61;
    f32 scalar62;
    f32 scalar63;
    f32 scalar64;
    f32 scalar65;
    f32 scalar66;
    f32 scalar67;
    f32 scalar68;
    f32 scalar69;
    f32 scalar70;
    f32 scalar71;
    f32 scalar72;
    f32 scalar73;
    f32 scalar74;
    f32 scalar75;
    f32 scalar76;
    f32 scalar77;
    f32 scalar78;
    f32 scalar79;
    f32 scalar80;
    f32 scalar81;
    f32 scalar82;
    f32 scalar83;
    f32 scalar84;
    f32 scalar85;
    f32 scalar86;
    f32 scalar87;
    f32 scalar88;
    f32 scalar89;
    f32 scalar90;
    f32 scalar91;
    f32 scalar92;
    f32 scalar93;
    f32 scalar94;
    f32 scalar95;
    f32 scalar96;
    f32 scalar97;
    f32 scalar98;
    f32 scalar99;
    f32 scalar100;
    f32 scalar101;
    f32 scalar102;
    f32 scalar103;
    f32 scalar104;
    f32 scalar105;
    f32 scalar106;
    f32 scalar107;
    f32 scalar108;
    f32 scalar109;
    f32 scalar110;
    f32 scalar111;
    f32 scalar112;
    f32 scalar113;
    f32 scalar114;
    f32 scalar115;
    f32 scalar116;
    f32 scalar117;
    f32 scalar118;
    f32 scalar119;
    f32 scalar120;
    f32 scalar121;
    f32 scalar122;
    f32 scalar123;
    f32 scalar124;
    f32 scalar125;
    f32 scalar126;
    f32 scalar127;
    f32 scalar128;
    f32 scalar129;
    f32 scalar130;
    f32 scalar131;
    f32 scalar132;
    f32 scalar133;
    f32 scalar134;
    f32 scalar135;
    f32 scalar136;
    f32 scalar137;
    f32 scalar138;
    f32 scalar139;
    f32 scalar140;
    f32 scalar141;
    f32 scalar142;
    f32 scalar143;
    f32 scalar144;
    f32 scalar145;
    f32 scalar146;
    f32 scalar147;
    f32 scalar148;
    f32 scalar149;
    f32 scalar150;
    f32 scalar151;
    f32 scalar152;
    f32 scalar153;
    f32 scalar154;
    f32 scalar155;
    f32 scalar156;
    f32 scalar157;
    f32 scalar158;
    s16 value5;
    s32 value6;
    s16 value7;
    s32 value8;
    s32 value9;
    s32 value10;
    s32 value11;
    s32 value12;
    s32 value13;
    s32 value14;
    s32 value15;
    s32 value16;
    s32 value17;
    s32 value18;
    s32 value19;
    s32 value20;
    s32 value21;
    s32 value22;
    s32 value23;
    s32 value24;
    s32 value25;
    s32 value26;
    s32 value27;
    s32 value28;
    s32 value29;
    s32 value30;
    s32 value31;
    s32 value32;
    s32 value33;
    s32 value34;
    s32 value35;
    s32 value36;
    s32 value37;
    s32 value38;
    s32 value39;
    s32 value40;
    s32 value41;
    s32 value42;
    s32 value43;
    s32 value44;
    s32 value45;
    s32 value46;
    s32 value47;
    s32 value48;
    s32 value49;
    s32 value50;
    s32 value51;
    s32 value52;
    s32 value53;
    s32 value54;
    s32 value55;
    s32 value56;
    s32 value57;
    s32 value58;
    s32 value59;
    s32 value60;
    s32 value61;
    s32 value62;
    s32 value63;
    s32 value64;
    s32 value65;
    s32 value66;
    s32 value67;
    s32 value68;
    s32 value69;
    s32 value70;
    s32 value71;
    s32 value72;
    s32 value73;
    s32 value74;
    s32 value75;
    s32 value76;
    s32 value77;
    s32 value78;
    s32 value79;
    s32 value80;
    s32* ptr7;
    s32* ptr8;
    u16 value81;
    u16 value82;
    u16 value83;
    u32 value84;
    u32 value85;
    u32 value86;
    u32 value87;
    u32 value88;
    u32 value89;
    u32 value90;
    u32 value91;
    u32 value92;
    u32 value93;
    u32 value94;
    u32 value95;
    u8 value96;
    u8 value97;
    u8 value98;
    u8 value99;
    void* ptr9;
    void* ptr10;
    void* ptr11;
    VoicePoolRow *ptr12;
    void* ptr13;
    VoicePoolRow *ptr14;
    VoicePoolRow *ptr15;
    Moby *ptr16;
    void* ptr17;
    void* ptr18;
    void* ptr19;
    void* ptr20;
    Moby *ptr21;
    void* hero_ptr_a;
    f32 turn_amount;
    f32 angle;
    f32 min_value;
    void* hero_ptr_b;
    void* ptr22;
    void* ptr23;
    void* ptr24;
    void* ptr25;
    void* ptr26;
    void* ptr27;
    void* ptr28;
    void* ptr29;
    void* ptr30;
    void* ptr31;
    void* ptr32;
    void* ptr33;
    void* ptr34;
    void* ptr35;
    void* ptr36;
    void* ptr37;
    void* ptr38;
    void* ptr39;
    void* ptr40;
    void* ptr41;
    void* ptr42;
    void* ptr43;
    void* ptr44;
    Moby *ptr45;
    void* ptr46;
    void* ptr47;
    void* ptr48;
    Moby *ptr49;
    Moby *ptr50;
    Moby *ptr51;
    void* ptr52;
    void* ptr53;
    void* ptr54;
    void* ptr55;
    void* ptr56;
    void* ptr57;
    void* ptr58;
    void* ptr59;
    void* ptr60;
    void* ptr61;

    spill3 = g_hero.state.step;
    ptr21 = g_hero.moby;
    spill4 = (s32) (ptr21->next_seq);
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
        hero_build_move_impulse(0.5f, 0.033333335f);
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        value85 = g_hero.state.current;
        if ((value85 == HERO_STATE_LOOK) || (value85 == HERO_STATE_LOOK_WITH_WEAPON)) {
            if (g_hero.hide_hero != 0) {
                (*(VecQuad*)vec0) = 0;
                vec0[0] = 1.0f;
                matrix_mul_vec3((s32) g_hero.motion.move_dir, (s32)((VecQuad*)vec0), (s32)&g_hero_l03_aux_state[0x218]);
                g_hero.motion.move_yaw = ((HeroView *)g_hero_l03_aux_state)->f[0];
                hero_steer_heading(0, 1.0f, 0.0f, 2.9088826f);
                if ((g_hero.item_hands != 0) && (g_hero.state_timer == 0x78)) {
                    if (((HeroView *)g_progress_statistics)->uh[0xD8/2] < 0xFFFF) {
                        ((HeroView *)g_progress_statistics)->uh[0xD8/2]++;
                    }
                    if (g_frame_counter > ((HeroView *)g_progress_statistics)->u[0xDC/4]) {
                        ((HeroView *)g_progress_statistics)->u[0xDC/4] = g_frame_counter;
                    }
                    ((HeroView *)g_progress_statistics)->u[0xE0/4] = ((HeroView *)g_progress_statistics)->u[0xE0/4] | (1 << g_current_map_index) | 0x80000000;
                }
            }
        }
        if (g_hero.state.current == HERO_STATE_STOP) {
            if (hero_try_start_grab() != 0) {
                break;
            }
        }
        if (g_hero.state.current == HERO_STATE_CROUCH) {
            if ((g_hero.stick_magnitude > 0.2f) || (value97 = (*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)), (value97 == 0xE)) || (value97 == 0xF)) {
                if (g_hero.state.current == HERO_STATE_CROUCH) {
                    hero_steer_heading(0, 0.002f, 0.07f, 0.1163553f);
                }
                if (math_fabs(g_hero.motion.yaw_rate) > 0.0058177654f) {
                    value11 = g_hero.motion.yaw_rate < 0.0f;
                    value11 += 0xE;
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) != value11) {
                        set_hero_animation(value11, 0, 5.0f);
                    }
                    scalar2 = math_fabs(g_hero.motion.yaw_rate) * 18.093401f;
                    g_hero.anim_speed = scalar2;
                    if (scalar2 < 0.55f) {
                        g_hero.anim_speed = 0.55f;
                    }
                    if (g_hero.anim_speed > 2.5f) {
                        g_hero.anim_speed = 2.5f;
                    }
                } else if (g_hero.motion.yaw_rate == 0.0f) {
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) != 0xD) {
                        set_hero_animation(0xD, 0, 7.0f);
                    }
                }
            }
        }
            value94 = g_hero.state.current;
            g_hero.target_speed = 0.0f;
            if (value94 == HERO_STATE_STOP) {
                scalar105 = g_hero.motion.move_slope + 1.0f;
                if (scalar105 > 1.0f) {
                    scalar105 = 1.0f;
                }
                ptr16 = g_hero.moby;
                scalar131 = scalar105 * 0.0075000003f;
                g_hero.stop_decel = scalar131;
                if ((ptr16->seq) == (ptr16->next_seq)) {
                    scalar126 = g_hero.motion.flat_speed / scalar131;
                    if ((scalar126 > 5.0f) && ((f32) (ptr16->next_frame) < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, scalar126, 0.5f, -1.0f);
                        if (g_hero.anim_speed > 1.1f) {
                            g_hero.anim_speed = 1.1f;
                        }
                    } else if ((f32) (*(u8*)((s8 *)((char *)g_hero.moby) + 0x41)) > 6.5f) {
                        g_hero.anim_speed = 1.0f;
                    }
                }
            } else if (value94 == HERO_STATE_CROUCH) {
                scalar131 = 0.0075000003f;
            } else {
                scalar131 = 0.004916667f;
            }
            hero_approach_speed(0.0f, scalar131);
            vec_clear_128((s32)g_hero.motion.velocity);
            hero_shrink_vector_by_amount(scalar131);
            if ((g_hero.on_magnet_ground != 0) && (g_status_flag_b[3] != 0)) {
                value57 = (s32)g_hero.motion.velocity;
                if (g_hero.ground_distance > 0.2f) {
                    hero_apply_mode_transform(value57, value57 + 0x30, 0.0061111115f);
                } else {
                    hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.015000001f);
                    if (g_hero.ground_moby != 0) {
                        qcopy(g_hero.motion.pos, g_hero.ground_point);
                        g_hero.ground_distance = 0.0f;
                        g_hero.air_frames = 0;
                    }
                }
            } else {
                DeflectHeroOffSteepSurface(0);
                if (g_hero.air_frames == 0) {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
                } else {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
                    hero_cancel_velocity_into_wall();
                }
            }
        break;
    case HERO_STATE_BIKE_85:                                      /* switch 1 */
        ptr19 = g_hero.ship_moby;
        qcopy(g_hero.motion.pos, (u8 *)ptr19 + 0x10);
        qcopy(g_hero.motion.rot, (u8 *)ptr19 + 0xF0);
        break;
    case HERO_STATE_WAIT_FOR_ITEM_RELEASE_THEN_IDLE:                                      /* switch 1 */
        anim_id = -1;
        blend_frames = 0;
        if (g_hero.on_ice_ground != 0) {
            hero_build_move_impulse(0.7f, 0.0f);
        } else {
            hero_build_move_impulse(0.5f, 0.033333335f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        hero_approach_speed(0.004916667f, 0.004916667f);
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.004916667f);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) (((void*)((char *)&g_hero + 0xF0)) + 0x20), 0.0069444445f);
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.015000001f);
        }
        if ((anim_id != -1) && ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x42)) != 0x36)) {
            set_hero_animation(anim_id, 0, (f32) blend_frames);
        } else {
            ptr50 = g_hero.moby;
            if (((ptr50->anim_flags) & 2) && ((ptr50->seq) == 0x36)) {
                set_hero_animation(hero_get_gadget_value(0), 0, 5.0f);
            }
        }
        break;
    case HERO_STATE_PULL_SHOOT:                                      /* switch 1 */
    case HERO_STATE_PULL:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        g_hero.target_speed = 0.0f;
        hero_approach_speed(0.004916667f, 0.004916667f);
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.004916667f);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity, 0.0061111115f);
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.015000001f);
        }
        ptr61 = g_hero.pull_target;
        if (ptr61 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan((*(f32*)((s8 *)(ptr61) + 0x10)) - (ptr21->position[0]), (*(f32*)((s8 *)(ptr61) + 0x14)) - (ptr21->position[1]));
            hero_steer_heading(0, 0.02f, 0.15f, 0.10471977f);
        }
        break;
    case HERO_STATE_GRAPPLE_SHOOT:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        g_hero.target_speed = 0.0f;
        hero_approach_speed(0.004916667f, 0.004916667f);
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.004916667f);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity, 0.0061111115f);
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.015000001f);
        }
        ptr1 = g_hero.grapple_target;
        if (ptr1 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan((*(f32*)((s8 *)(ptr1) + 0x10)) - (ptr21->position[0]), (*(f32*)((s8 *)(ptr1) + 0x14)) - (ptr21->position[1]));
            hero_steer_heading(0, 0.02f, 0.15f, 0.10471977f);
        }
        break;
    case HERO_STATE_GRAPPLE_PULL:                                      /* switch 1 */
        qcopy(vec0, g_hero.grapple_target->position);
        scalar26 = fast_vec_dist((s32) g_hero.motion.pos, (s32)((VecQuad*)vec0));
        g_hero.grapple_distance = scalar26;
        g_hero.target_arrival_frames = 60.0f;
        if (g_hero.grapple_pull_speed > 0.0f) {
            g_hero.target_arrival_frames = (f32) (scalar26 / g_hero.motion.full_speed);
        }
        value38 = g_hero.state.step;
        if (value38 == 0) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.45000002f, 0.022222223f);
            ptr46 = g_hero.grapple_target;
            scalar136 = fast_arc_tan((*(f32*)((s8 *)(ptr46) + 0x10)) - (ptr21->position[0]), (*(f32*)((s8 *)(ptr46) + 0x14)) - (ptr21->position[1]));
            if (g_hero.platform_moby != 0) {
                if (FastDiffRots(g_hero.motion.rot[2], scalar136) > 1.5707964f) {
                    scalar136 = FastAddRotations(scalar136, 3.1415927f);
                }
            }
            g_hero.motion.move_yaw = scalar136;
            hero_steer_heading(0, 0.03f, 0.15f, 0.12217307f);
        } else if (value38 == 1) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.0f, 0.011666667f);
        }
        if ((math_solve_quadratic((s32) &spill_float3, (s32) &spill_float4, -0.0058333334f, g_hero.grapple_pull_speed, 1.9f - g_hero.grapple_distance) > 0) && (spill_float3 > 0.0f)) {
            g_hero.target_arrival_frames = spill_float3;
            g_hero.state.step = 1;
        }
        g_hero.unk_226 = 3;
        if (g_hero.target_arrival_frames < 20.0f) {
            g_hero.grapple_pull_ending = 1;
        }
        if (g_hero.grapple_pull_ending != 0) {
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, 0.0f, 0.06399541f);
        } else {
            turn_amount = FastAddRotations(-fast_arc_tan(vec_distance_xy((s32) g_hero.motion.pos, (s32)((VecQuad*)vec0)), vec0[2] - g_hero.motion.pos[2]), 1.5707965f);
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, turn_amount, 0.10762865f);
        }
        vec20[0] = FastCos(FastAddRotations(g_hero.motion.rot[2], -1.5707965f)) * -0.57f;
        scalar27 = FastSin(FastAddRotations(g_hero.motion.rot[2], -1.5707965f)) * -0.57f;
        vec20[2] = 0;
        vec20[1] = scalar27;
        FastVecAdd((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), (s32) g_hero.motion.pos);
        FastVecSub((s32) ((VecQuad*)vec10), (s32) g_hero.grapple_target->position, (s32) ((VecQuad*)vec20));
        vec_scale_to_length((s32) g_hero.motion.velocity, (s32) ((VecQuad*)vec10), g_hero.grapple_pull_speed);
        scalar28 = g_hero.target_arrival_frames;
        if (scalar28 < 30.0f) {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - ((30.0f - scalar28) * 0.008055556f));
        }
        break;
    case HERO_STATE_GRAPPLE_HANG:                                      /* switch 1 */
        ApproachValue((s32)&g_hero.tether_radius, g_hero.grapple_target_radius, 0.16666667f);
        qcopy(g_hero.motion.velocity, g_hero.motion.displacement);
        FastVecScale((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.9f);
        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.004166667f);
        qcopy(vec0, g_hero.grapple_target->position);
        g_hero.grapple_distance = fast_vec_dist((s32)g_hero.motion.pos, (s32)((VecQuad*)vec0));
        FastVecAdd((s32) ((VecQuad*)vec10), (s32)g_hero.motion.pos, (s32)g_hero.motion.velocity);
        FastVecSub((s32) ((VecQuad*)vec30), (s32) ((VecQuad*)vec10), (s32)((VecQuad*)vec0));
        vec_scale_to_length((s32) ((VecQuad*)vec30), (s32) ((VecQuad*)vec30), g_hero.tether_radius);
        FastVecAdd((s32) ((VecQuad*)vec20), (s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec30));
        FastVecSub((s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec20), (s32)g_hero.motion.pos);
        break;
    case HERO_STATE_GRAPPLE_SWING:                                      /* switch 1 */
        if ((g_hero.anim_flags & 2) && ((ptr21->next_seq) == 0x34)) {
            set_hero_animation(0x35, 0xA, 12.0f);
            g_hero.anim_speed = 0.3f;
        }
        ptr51 = g_hero.swing_target_moby;
        scalar81 = g_hero.motion.velocity[2];
        if (ptr51 != 0) {
            ptr47 = (ptr51->pvars);
            if ((ptr47 != 0) && ((*(s32*)((s8 *)(ptr47) + 0x34)) != 0)) {
                scalar137 = (ptr51->rot[2]);
                if (FastDiffRots(scalar137, g_hero.motion.rot[2]) > 90.0f) {
                    scalar137 = FastAddRotations(scalar137, 3.1415927f);
                }
                math_approach_with_velocity((s32) &g_hero.swing_yaw, scalar137, (s32) &g_hero.swing_yaw_vel, 0.02f, 0.3f, 0.0f, 0);
            }
        }
        g_hero.motion.move_yaw = (f32) g_hero.swing_yaw;
        hero_steer_heading(0, 0.02f, 0.3f, 0.078539826f);
        FastVecSub((s32)((VecQuad*)vec0), (s32) g_hero.swing_target_moby->position, (s32) g_hero.motion.pos);
        vec_scale_to_length((s32)((VecQuad*)vec0), (s32)((VecQuad*)vec0), 1.0f);
        if (vec0[2] < 0.23f) {
            vec0[2] = 0.23f;
        }
        vec_clear_128((s32) ((VecQuad*)vec20));
        vec20[2] = g_hero.motion.rot[2];
        euler_to_matrix((s32) ((VecQuad*)vec40), (s32) ((VecQuad*)vec20));
        matrix_from_basis_rows((s32) ((VecQuad*)matrix70), (s32) ((VecQuad*)vec40));
        transform_vector((s32)((VecQuad*)vec0), (s32)((VecQuad*)vec0), (s32) ((VecQuad*)matrix70));
        vec10[0] = -fast_arc_tan(square_root((vec0[0] * vec0[0]) + (vec0[2] * vec0[2])), vec0[1]);
        scalar29 = fast_arc_tan(vec0[2], vec0[0]);
        vec10[1] = scalar29;
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], scalar29, (s32) &g_hero.motion.rot_spring_vel[1], 0.04f, 0.2f, 0.15998854f, 0);
        math_approach_with_velocity((s32) g_hero.motion.rot, vec10[0], (s32) g_hero.motion.rot_spring_vel, 0.04f, 0.2f, 0.15998854f, 0);
        value69 = g_hero.motion.pos[2] < (*(f32*)((s8 *)((char *)g_hero.swing_target_moby) + 0x18));
        if (g_hero.swing_hooked != 0) {
            if ((value69 != 0) && (g_hero.state_timer >= 0x29) && (g_hero.stick_magnitude > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                scalar138 = g_hero.stick_magnitude * 0.0035f;
                if (scalar138 > 0.083333336f) {
                    scalar138 = 0.083333336f;
                }
                vec30[0] = FastCos(g_hero.motion.move_yaw) * scalar138;
                scalar30 = FastSin(g_hero.motion.move_yaw) * scalar138;
                ptr9 = g_hero.motion.velocity;
                (*(s32*)&vec30[2]) = 0;
                vec30[1] = scalar30;
                FastVecAdd((s32) ptr9, (s32) ptr9, (s32) ((VecQuad*)vec30));
            }
            if (g_hero.swing_hooked != 0) {
                ptr38 = &g_hero.motion;
                if ((vec_distance_xy((s32) ptr38, (s32) g_hero.swing_target_moby->position) < (g_hero.swing_rest_length * 1.57f)) || (g_hero.ground_distance > 1.5f)) {
                    ptr30 = g_hero.motion.velocity;
                    hero_apply_mode_transform((s32) ptr30, (s32) g_hero.motion.displacement, 0.011111111f);
                    if ((g_hero.swing_entry_push != 0) && (cam_get_view_space_height((s32) ptr30) > 0.0f)) {
                        FastVecSub((s32) ((VecQuad*)vec30), (s32) ptr38, (s32) g_hero.swing_target_moby->position);
                        hero_apply_mode_transform((s32) ptr30, (s32) ptr30, 0.015833333f);
                    }
                }
                scalar68 = FastVecLength((s32)g_hero.motion.velocity) * 0.00025f;
                FastVecScale((s32) ((VecQuad*)vec30), (s32)g_hero.motion.velocity, -1.0f);
                vec_scale_to_length((s32) ((VecQuad*)vec30), (s32) ((VecQuad*)vec30), scalar68);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec30));
            }
        }
        ptr48 = g_hero.swing_target_moby;
        if (ptr48 != 0) {
            ptr22 = (*(void**)((s8 *)(ptr48) + 0x68));
            ptr31 = g_hero.motion.velocity;
            if (ptr22 != 0) {
                scalar31 = FastVecLength((s32) ptr31);
                scalar32 = (*(f32*)((s8 *)(ptr22) + 0xC));
                spill_float5 = scalar31;
                if (scalar32 < scalar31) {
                    ApproachValue((s32) &spill_float5, scalar32, 0.004166667f);
                    vec_scale_to_length((s32) ptr31, (s32) ptr31, spill_float5);
                }
            }
        }
        scalar3 = FastAddRotations(g_hero.motion.rot[2], -1.5707965f);
        ptr44 = &g_hero.motion;
        ptr43 = g_hero.motion.velocity;
        vec_d0[0] = FastCos(scalar3) * 0.15f;
        scalar4 = FastSin(scalar3) * 0.15f;
        (*(s32*)&vec_d0[2]) = 0;
        vec_d0[1] = scalar4;
        FastVecAdd((s32) vec_d0, (s32) vec_d0, (s32) ptr44);
        FastVecAdd((s32) ((VecQuad*)vec30), (s32) vec_d0, (s32) ptr43);
        FastVecSub((s32) ((VecQuad*)vec_c0), (s32) ((VecQuad*)vec30), (s32) g_hero.swing_target_moby->position);
        vec_scale_to_length((s32) ((VecQuad*)vec_c0), (s32) ((VecQuad*)vec_c0), g_hero.swing_length);
        FastVecAdd((s32) ((VecQuad*)vec30), (s32) g_hero.swing_target_moby->position, (s32) ((VecQuad*)vec_c0));
        FastVecSub((s32) ptr43, (s32) ((VecQuad*)vec30), (s32) vec_d0);
        scalar69 = g_hero.swing_length;
        math_spring_float_to_goal((s32) &g_hero.swing_length, (s32) &g_hero.swing_length_vel, g_hero.swing_rest_length, g_hero.swing_rope_spring_k, g_hero.swing_rope_damping, g_hero.swing_rope_max_speed);
        scalar70 = g_hero.swing_length - scalar69;
        if (g_hero.swing_length < FastVecLength((s32) ((VecQuad*)vec_c0))) {
            vec_scale_to_length((s32) ((VecQuad*)vec_c0), (s32) ((VecQuad*)vec_c0), scalar70);
            FastVecAdd((s32) ptr44, (s32) ptr44, (s32) ((VecQuad*)vec_c0));
        }
        if ((g_hero.swing_entry_push != 0) && (value69 != 0)) {
            min_value = 0.23333335f;
            scalar5 = vec_length_xy((s32) ptr43);
            spill_float6 = scalar5;
            if (scalar5 < min_value) {
                math_spring_float_to_goal((s32) &spill_float6, (s32) &g_hero.swing_push_speed, min_value, 0.047f, 0.3f, 0.0f);
                vec30[0] = FastCos(g_hero.swing_yaw) * g_hero.swing_push_speed;
                scalar6 = FastSin(g_hero.swing_yaw);
                vec30[2] = 0.0f;
                vec30[1] = scalar6 * g_hero.swing_push_speed;
                FastVecAdd((s32) ptr43, (s32) ptr43, (s32) ((VecQuad*)vec30));
            }
        }
        if ((g_hero.swing_hooked != 0) && (g_hero.air_frames != 0) && (((scalar81 < 0.0f) && (g_hero.motion.velocity[2] > 0.0f)) || (g_hero.swing_anim_dir != 0))) {
            g_hero.swing_entry_push = 0;
            scalar71 = square_root(g_hero.swing_rest_length / g_hero.swing_gravity) * 3.1415927f;
            value7 = g_hero.swing_anim_dir;
            if (value7 != 0) {
                value72 = value7 == 1;
            } else {
                (*(VecQuad*)vec30) = *(VecQuad *)g_hero.motion.displacement;
                value72 = hero_get_speed_along_forward((s32) ((VecQuad*)vec30)) > 0.0f;
            }
            if (value72 != 0) {
                if ((ptr21->next_seq) != 0x35) {
                    set_hero_animation(0x35, 6, 17.0f);
                    g_hero.swing_anim_dir = 1;
                } else {
                    ptr49 = g_hero.moby;
                    if ((ptr49->seq) == (ptr49->next_seq)) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, scalar71, 0.5f, -1.0f);
                        g_hero.swing_anim_dir = 0;
                    }
                }
            } else if ((ptr21->next_seq) != 0x35) {
                set_hero_animation(0x35, 0x15, 9.0f);
                g_hero.swing_anim_dir = 2;
            } else {
                ptr45 = g_hero.moby;
                if ((ptr45->seq) == (ptr45->next_seq)) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, scalar71, 0.5f, -1.0f);
                    g_hero.swing_anim_dir = 0;
                }
            }
        }
        break;
    case HERO_STATE_WRENCH_SLAM:                                      /* switch 1 */
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params[g_hero.attack_record].w[0x18/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        g_hero.target_speed = 0.0f;
        value67 = 0;
        if ((*(s64 *)&g_hero.ground_type & (0xFFFFULL << 40)) || (g_hero.on_deadly_ground != 0) || (g_hero.ground_distance > 4.0f)) {
            value67 = 1;
        }
        value17 = (s32)g_hero.melee_target;
        if (value17 != 0) {
            FastVecSub((s32)((VecQuad*)vec0), value17 + 0x10, (s32) g_hero.motion.pos);
            scalar7 = cam_get_view_space_vector_length((s32)((VecQuad*)vec0));
            if (((scalar7 > 2.0f) && (scalar7 < 5.0f)) || (value67 != 0)) {
                g_hero.target_speed = 0.075f;
            }
            hero_approach_speed(0.0069444445f, 0.0069444445f);
            vec_scale_to_length((s32) ((VecQuad*)vec10), (s32)((u8 *)&g_hero), g_hero.ground_speed);
            cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
            FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec10));
        } else {
            if ((value67 != 0) && (g_hero.state_timer < 0x46)) {
                g_hero.target_speed = 0.075f;
            }
            hero_approach_speed(0.004166667f, 0.004166667f);
            cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, g_hero.ground_speed);
        }
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = g_hero.attack_target_yaw;
            qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
            hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
        } else if (g_hero.anim_frame < 25.0f) {
            hero_l00_select_aim_target(8.0f, 1.0471977f, 1.0471977f);
        }
        scalar52 = g_hero.ground_distance;
        scalar144 = 0.12833333f;
        if (scalar52 > 2.25f) {
            scalar144 = 0.064166665f;
        } else if (scalar52 > 1.8f) {
            scalar144 = 0.08983333f;
        }
        if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 23.5f) && (g_hero.motion.displacement[2] < 0.0f) && (g_hero.air_frames != 0)) {
            qcopy(vec0, g_hero.motion.pos);
            hero_apply_mode_transform_reversed((s32)((VecQuad*)vec0), (s32)((VecQuad*)vec0), -0.5f);
            vec_scale_to_length((s32) vec40, (s32)((u8 *)&g_hero), 2.0f);
            make_hit_descriptor((s32) ((VecQuad*)vec10), (s32) g_hero.moby, 0x10000, 2.0f, (s32) vec40);
            vec10[3] = HIT_PUSH_MARK;
            (*(u8*)((u8*)vec20+9)) = 1;
            (*(u16*)((u8*)vec20+10)) = 0x47;
            (*(u8*)((u8*)vec20+8)) = 0;
            coll_process_hit(0.4f, (s32)((VecQuad*)vec0), 0x10, (s32) g_hero.moby, (s32) ((VecQuad*)vec10));
        }
        if (math_is_below_plane_within_depth(25.7f) != 0) {
            actuator_play_pattern(0x19);
            g_hero.item_hold_up_timer = 0x32;
            if (g_hero_override_flag != 0) {
                ((HeroView *)g_hero_l03_state_alias)->f[0x180/4] = 0.1f;
                ((HeroView *)g_hero_l03_state_alias)->i[0x188/4] = 0x1E;
                g_hero.charge_hit_timer = 0x23;
                ((HeroView *)g_hero_l03_state_alias)->i[0x16C/4] = 0;
            }
        }
        value39 = g_hero.state_timer;
        limit_c = 0xE;
        if (value39 < 9) {
            ptr23 = g_hero.motion.velocity;
            spill_float7 = cam_get_view_space_height((s32) ptr23);
            ApproachValue((s32) &spill_float7, scalar144, 0.041666668f);
            cam_set_view_space_height((s32) ptr23, (s32) ptr23, spill_float7);
        } else if (value39 > limit_c) {
            ptr32 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) ptr32, (s32) ptr32, 0.036111113f);
            if (cam_get_view_space_height((s32) ptr32) < 0.0f) {
                g_hero.slam_descending = 1.0f;
            }
            scalar139 = -0.6166667f;
            if (g_hero_l03_block_flag != 0) {
                scalar139 = -1.1666667f;
            }
            if (cam_get_view_space_height((s32) ptr32) < scalar139) {
                cam_set_view_space_height((s32) ptr32, (s32) ptr32, scalar139);
            }
        }
        break;
    case HERO_STATE_WRENCH_THROW:                                      /* switch 1 */
    case HERO_STATE_AIMED_ATTACK:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params[g_hero.attack_record].w[0x18/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        value60 = (g_hero.state.prev == HERO_STATE_LOOK) && (g_hero.state.prev_timer >= 0x15);
        if (value60 == 0) {
            if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
                value68 = 0;
                if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                    ptr24 = g_hero.melee_target_dir;
                    scalar140 = hero_get_direction_angle_delta((s32) ptr24, 0);
                    scalar98 = hero_get_direction_angle_delta((s32) ptr24, 1);
                } else {
                    scalar140 = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                    scalar98 = math_shortest_angle_delta(1, g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                }
                if (scalar98 < 4.3633237f) {
                    value68 = 1;
                }
                if (scalar140 > 0.0f) {
                    g_hero.anim_speed = (f32) (1.0f / (scalar98 + 1.0f));
                }
                g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
                qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
                if (value68 != 0) {
                    hero_steer_heading(1, 0.057f, 0.2f, 0.2821616f);
                } else {
                    hero_steer_heading(0, 0.057f, 0.2f, 0.2821616f);
                }
            } else {
                    value61 = 1;
                    if ((g_hero.state.current == HERO_STATE_AIMED_ATTACK) && (g_hero.state_timer >= 0xC)) {
                        value61 = 0;
                    } else if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 6.0f)) {
                        value61 = 0;
                    }
                    if (value61 != 0) {
                        if (g_hero.state.current == HERO_STATE_WRENCH_THROW) {
                            hero_l00_select_aim_target(14.0f, 0.52359885f, 0.78539824f);
                        } else {
                            UpdateHeroAimTarget(64.0f, 0.17453295f, 0.3490659f);
                        }
                    }
                }
        }
        if ((g_hero.anim_changing == 0) && ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) == 0x1A) && (math_is_below_plane_within_depth(33.0f) != 0)) {
            if (g_hero.state.current == HERO_STATE_WRENCH_THROW) {
                hero_setup_attached_object_transform();
            }
        }
        hero_approach_speed(0.010277778f, 0.007777778f);
        hero_compute_push_direction(99999.0f);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
            break;
        }
        break;
    case HERO_STATE_WRENCH_COMBO:                                      /* switch 1 */
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_state_params[g_hero.attack_record].w[0x20/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        value18 = (s32)g_hero.melee_target;
        g_hero.target_speed = 0.0f;
        ptr39 = (g_hero.attack_record * 0x2C) + (s32)g_hero_state_params;
        if ((value18 != 0) && (g_hero.state_timer < 4)) {
            ptr33 = &g_hero.motion;
            scalar108 = vec_distance_xy(value18 + 0x10, (s32) ptr33);
            if ((*(s32*)&g_hero_l03_block_flag) != 0) {
                scalar108 = fast_vec_dist((s32)g_hero.melee_target + 0x10, (s32) ptr33);
            }
            scalar108 = scalar108 - 0.5f;
            if (scalar108 < 0.0f) {
                scalar108 = 0.0f;
            }
            value40 = (*(s32*)((s8 *)(ptr39) + 4));
            if (value40 == 0) {
                scalar99 = 0.75f;
                scalar146 = 0.8f;
                scalar151 = 4.0f;
            } else if (value40 == 1) {
                scalar99 = 0.6f;
                scalar146 = 1.7f;
                scalar151 = 4.0f;
            } else {
                scalar99 = 1.3f;
                scalar146 = 1.7f;
                scalar151 = 1.9f;
            }
            scalar73 = scalar108 - scalar99;
            if (math_fabs(scalar73) < (scalar146 + 3.0f)) {
                scalar110 = scalar73 * 1.1111112f;
                if (scalar151 < scalar110) {
                    scalar110 = scalar151;
                }
                if (scalar110 > 1.0f) {
                    g_hero.speed_scale = scalar110;
                }
            }
        }
        value41 = (*(s32*)((s8 *)(ptr39) + 4));
        switch (value41) {
        case 0:
            if (g_hero.anim_frame < 18.0f) {
                g_hero.target_speed = g_hero.speed_scale * 0.07333334f;
            }
            break;
        case 1:
            scalar53 = g_hero.anim_frame;
            if ((g_hero.anim_changing != 0) || (scalar53 < 9.0f)) {
                if (scalar53 > 8.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.050000004f;
                } else if (scalar53 > 7.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.075f;
                } else {
                    g_hero.target_speed = g_hero.speed_scale * 0.095f;
                }
            }
            break;
        case 2:
            if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < 12.0f)) {
                g_hero.target_speed = g_hero.speed_scale * 0.06166667f;
            }
            break;
        }
        ApproachValue((s32)&g_hero.anim_speed, 1.0f, 0.2f);
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
        if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
            scalar100 = hero_get_direction_angle_delta((s32)g_hero.melee_target_dir, 0);
        } else {
            scalar100 = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
        }
        scalar54 = math_fabs(scalar100);
        if (((*(s32*)((s8 *)(ptr39) + 4)) == 1) && (scalar100 > 0.0f)) {
            g_hero.anim_speed = (f32) (1.0f / (scalar54 + 1.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
        qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
        hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
    } else {
        value79 = 1;
        if (((*(s32*)((s8 *)(ptr39) + 4)) == 1) && (g_hero.anim_changing == 0) && (g_hero.anim_frame > 7.0f)) {
            value79 = 0;
        }
        if (value79 != 0) {
            hero_l00_select_aim_target(5.0f, 0.78539824f, 0.78539824f);
        }
    }
        hero_approach_speed(0.010277778f, 0.007777778f);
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
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
        } else {
            ptr11 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) ptr11, (s32) ptr11, 0.015000001f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
            break;
    case HERO_STATE_WALL_BONK:                                      /* switch 1 */
        ApproachValue((s32)&g_hero.ground_speed, 0.0f, 0.006666667f);
        if ((*(s32*)&g_hero_l03_block_flag) != 0) {
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.unk_BD0, g_hero.ground_speed);
            if (g_hero.ground_distance > 0.0f) {
                hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.resolved_velocity_z, 0.0069444445f);
            } else {
                cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
            }
            FastVecScale((s32)g_hero.motion.move_dir, (s32)g_hero.unk_BD0, -1.0f);
        } else {
            g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.pushback_yaw) * g_hero.ground_speed);
            g_hero.motion.velocity[1] = (f32) (FastSin(g_hero.pushback_yaw) * g_hero.ground_speed);
            if (g_hero.ground_distance > 0.0f) {
                g_hero.motion.velocity[2] = (f32) (g_hero.motion.resolved_velocity[2] - 0.0069444445f);
            } else {
                g_hero.motion.velocity[2] = 0.0f;
            }
            g_hero.motion.move_yaw = FastAddRotations(g_hero.pushback_yaw, 3.1415927f);
        }
        hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
        break;
    case HERO_STATE_WALLOPER_ATTACK:                                      /* switch 1 */
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = g_hero.attack_target_yaw;
            hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
        } else if (g_hero.state_timer < 4) {
            hero_l00_select_aim_target(11.0f, 0.8726647f, -1.0f);
        }
        limit_a = 0xA;
        limit_b = 0x12;
        value42 = g_hero.state_timer;
        g_hero.target_speed = 0.0f;
        if (value42 > limit_a) {
            if (value42 < 0x12) {
                g_hero.target_speed = 0.3f;
            }
        }
        if ((g_hero.state_timer == 8) && (g_hero.motion.platform_speed < 0.33333334f)) {
            ptr25 = (char *)&g_hero + 0x18E0;
            level_init_pending_slot((s32) g_hero.moby, (s32) ptr25);
            level_append_record_to_table((s32) ptr25, 0x30, 2, 0.0f);
            level_append_record_to_table((s32) ptr25, 0x17, 4, 0.0f);
            level_append_record_to_table((s32) ptr25, 0xC, 6, 0.0f);
        }
        selector = (g_hero.state_timer > limit_b) ? 5 : 0;
        moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), selector);
        if (g_hero.state_timer > limit_a) {
            hero_approach_speed(0.05277778f, 0.025f);
        }
        if (g_hero.heading_locked != 0) {
            hero_compute_push_direction(g_hero.attack_target_yaw);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        if (g_hero.state.current == HERO_STATE_WALLOPER_ATTACK) {
            value44 = g_hero.state_timer;
            if ((value44 > limit_a) && (value44 < 0x16)) {
                ptr40 = g_hero.items[0].moby;
                if (ptr40 != 0) {
                    ptr34 = &g_hero.motion;
                    vec30[0] = 2.0f * FastCos(g_hero.motion.rot[2]);
                    vec30[1] = 2.0f * FastSin(g_hero.motion.rot[2]);
                    vec30[2] = 1.3f;
                    make_hit_descriptor((s32)((VecQuad*)vec0), (s32) g_hero.moby, 0x30000, 3.0f, (s32) ((VecQuad*)vec30));
                    (*(u8*)((u8*)vec10+9)) = 3;
                    vec0[3] = HIT_PUSH_MARK;
                    (*(u8*)((u8*)vec10+8)) = 0;
                    scalar79 = g_hero.motion.rot[2];
                    (*(u16*)((u8*)vec10+10)) = (*(u16*)((s8 *)(ptr40) + 0xAA));
                    vec40[0] = FastCos(scalar79) * 0.8f;
                    scalar8 = FastSin(scalar79) * 0.8f;
                    vec40[2] = 0.55f;
                    vec40[1] = scalar8;
                    FastVecAdd((s32) vec40, (s32) vec40, (s32) ptr34);
                    part_emit_effects_at_nearby_mobys((s32) ptr40, coll_process_hit(0.8f, (s32) vec40, 0, (s32) ptr40, (s32)((VecQuad*)vec0)));
                    scalar79 = FastAddRotations(g_hero.motion.rot[2], -0.8726647f);
                    vec40[0] = FastCos(scalar79) * 0.8f;
                    scalar10 = FastSin(scalar79) * 0.8f;
                    vec40[2] = 0.55f;
                    vec40[1] = scalar10;
                    FastVecAdd((s32) vec40, (s32) vec40, (s32) ptr34);
                    part_emit_effects_at_nearby_mobys((s32) ptr40, coll_process_hit(0.8f, (s32) vec40, 0, (s32) g_hero.moby, (s32)((VecQuad*)vec0)));
                    scalar79 = FastAddRotations(g_hero.motion.rot[2], 0.8726647f);
                    vec40[0] = FastCos(scalar79) * 0.8f;
                    scalar12 = FastSin(scalar79) * 0.8f;
                    vec40[2] = 0.55f;
                    vec40[1] = scalar12;
                    FastVecAdd((s32) vec40, (s32) vec40, (s32) ptr34);
                    part_emit_effects_at_nearby_mobys((s32) ptr40, coll_process_hit(0.8f, (s32) vec40, 0, (s32) ptr40, (s32)((VecQuad*)vec0)));
                }
            }
        }
        if (g_hero.state_timer >= 0xB) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        DeflectHeroOffSteepSurface(1);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity, 0.0061111115f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
        break;
    case HERO_STATE_GLOVE_THROW:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        if (g_hero.heading_locked != 0) {
            g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
            qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
            hero_steer_heading(0, 0.04f, 0.2f, 0.2821616f);
        } else {
            hero_l00_select_aim_target(11.0f, 0.8726647f, -1.0f);
        }
        hero_approach_speed(0.008333334f, 0.009722223f);
        hero_compute_push_direction(99999.0f);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.displacement, 0.015000001f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
        break;
    case HERO_STATE_RUN:                                       /* switch 1 */
    case HERO_STATE_WADE:                                      /* switch 1 */
        if (g_hero.locked_on == 0) {
            if (g_hero.motion.flat_speed < 0.028333336f) {
                g_hero.run_turning = 1U;
                if ((math_fabs(g_hero.motion.yaw_error) > 2.0943954f) && (g_hero.stick_magnitude == 1.0f)) {
                    g_hero.run_quick_turn = 1U;
                }
            }
            scalar74 = ReadPadFloatHistory(1);
            if ((FastDiffRots(scalar74, ReadPadFloatHistory(7)) > 1.9198624f) && (math_fabs(g_hero.motion.yaw_error) > 1.2217306f) && (g_hero.stick_magnitude == 1.0f)) {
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
            hero_refresh_speed_from_timer();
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
            work_ptr = g_hero.move_impulse;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(VecQuad*)vec0) = *(VecQuad *)g_hero.move_impulse;
            scalar55 = g_hero.target_speed + hero_get_speed_along_forward((s32)((VecQuad*)vec0));
            g_hero.target_speed = scalar55;
            if (scalar55 < 0.011666667f) {
                g_hero.target_speed = 0.011666667f;
            }
            vec_clear_128((s32) work_ptr);
        }
        scalar141 = 1.0f;
        if (g_hero.locked_on != 0) {
            hero_update_turn_from_anim();
        } else {
            g_hero.lock_yaw = (f32) g_hero.motion.rot[2];
            qcopy(g_hero.items[6].lock_dir, g_hero.rot_matrix);
            if ((g_hero.state.step == 1) && (g_hero.run_quick_turn == 0) && (g_hero.item_anim_held == 0)) {
                hero_steer_heading(0, 0.02f, 0.17f, 0.16580631f);
            } else {
                scalar83 = math_fabs(g_hero.motion.yaw_error);
                if (((g_hero.stick_magnitude < 0.9f) || ((g_hero.item_anim_held != 0) && (g_hero.run_quick_turn == 0))) && (scalar83 > 0.78539824f)) {
                    scalar141 = 0.0f;
                }
                hero_set_turn_rates();
            }
        }
        hero_apply_mode_pose_offsets();
        UpdateHeroLeanAndSwayParameters();
        if (g_hero.run_quick_turn != 0) {
            scalar155 = 0.09916667f - (math_fabs(g_hero.motion.yaw_error) * 0.029178405f);
            if (scalar155 < 0.0f) {
                scalar155 = 0.0f;
            }
            if (scalar155 < g_hero.target_speed) {
                g_hero.target_speed = scalar155;
            }
        }
        scale_b = scalar141 * 0.005f;
        scalar142 = 0.0055555557f;
        if (g_hero.run_quick_turn != 0) {
            scalar127 = 2.617994f - g_hero.motion.yaw_error;
            if (scalar127 > 1.0f) {
                scalar127 = 1.0f;
            }
            if (scalar127 < 0.2f) {
                scalar127 = 0.2f;
            }
            scalar142 = 0.004722222f;
            g_hero.target_speed = (f32) (g_hero.target_speed * scalar127);
        }
        scalar84 = math_fabs(g_hero.motion.yaw_error);
        if ((g_hero.stick_magnitude < 0.75f) && (scalar84 > 0.6108653f)) {
            scalar128 = 1.0f - (scalar84 * 0.4f);
            if (scalar128 < 0.0f) {
                scalar128 = 0.0f;
            }
            g_hero.target_speed = (f32) (g_hero.target_speed * scalar128);
        }
        hero_approach_speed(scale_b, scalar142);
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
        DeflectHeroOffSteepSurface(1);
        if (g_hero.carried_timer != 0) {
            hero_try_surface_push_response(5.0f, 0.2f, 0.35f);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
        break;
    case HERO_STATE_CHARGE_BOOTS:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        hero_resolve_stick_direction(1.0f, 0);
        g_hero.target_speed = 0.19166668f;
        pad_clamp_stick_to_unit_range((s32)((VecQuad*)vec0), (s32) ((char *)&g_hero + 0x9F0), 0.17f);
        scalar147 = (g_hero.stick_magnitude * 0.020362178f) * vec0[0];
        if ((*(s32*)&g_hero_l03_block_flag) == 0) {
            if (g_hero.state_timer < 0x3C) {
                scalar147 *= 0.1f;
                g_hero.target_speed = 0.5f;
            }
        }
        if (g_hero.stick_magnitude > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, scalar147);
        }
        hero_approach_speed(0.027777778f, 0.004166667f);
        hero_compute_push_direction(99999.0f);
        if ((*(s32*)&g_hero_l03_block_flag) != 0) {
            qcopy(vec10, g_hero.ground_point);
            hero_apply_mode_transform_reversed((s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec10), 0.17f);
            vec_spring_to_target((s32) g_hero.motion.pos, (s32) ((VecQuad*)vec10), (s32) ((char *)&g_hero + 0xA00), 0.04f, 0.3f, 0.125f);
        } else {
            math_spring_float_to_goal((s32) &g_hero.motion.pos[2], (s32) ((char *)&g_hero + 0xA00), g_hero.ground_z + 0.17f, 0.04f, 0.3f, 0.125f);
        }
        FastVecScale((s32) ((VecQuad*)vec10), (s32)g_hero.motion.displacement, 3.0f);
        FastVecAdd((s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec10), (s32)g_hero.motion.body_center);
        value29 = coll_process_hit(0.57f, (s32) ((VecQuad*)vec10), 0, (s32) g_hero.moby, 0);
        if (value29 != 0) {
            FastVecScale((s32) ((VecQuad*)vec20), (s32)g_hero.motion.displacement, 7.0f);
            for (value64 = 0; value64 < value29; value64++) {
                if (moby_is_in_special_class_range(((s32 *)g_nearby_l03_moby_list)[value64]) != 0) {
                    moby_queue_hit(((s32 *)g_nearby_l03_moby_list)[value64], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)vec20), 1.0f);
                }
            }
        }
        cam_set_limits_first(0.017f, 0.3f);
        cam_set_limits_third(0.025f, 0.3f);
        cam_set_limits_fourth(0.03f, 0.27f);
        scalar156 = scalar147 * 27.0f;
        if (scalar156 > 1.7f) {
            scalar156 = 1.7f;
        } else if (scalar156 < -1.7f) {
            scalar156 = -1.7f;
        }
        scalar13 = scalar156 * 0.5f;
        ((HeroView *)g_hero_l03_motion_params)->f[0x60/4] = (f32) -scalar156;
        ((HeroView *)g_hero_l03_motion_params)->f[0x278/4] = scalar13;
        ((HeroView *)g_hero_l03_motion_params)->f[0x1C8/4] = scalar13;
        break;
    case HERO_STATE_GRIND:                                      /* switch 1 */
    case HERO_STATE_GRIND_JUMP:                                      /* switch 1 */
    case HERO_STATE_GRIND_RAIL_TRANSFER:                                      /* switch 1 */
    case HERO_STATE_GRIND_ATTACK:                                      /* switch 1 */
    case HERO_STATE_GRIND_HURT:                                      /* switch 1 */
        value87 = g_hero.state.current;
        if (((u32) (value87 - 0x28) >= 2U) && (value87 != HERO_STATE_GRIND_HURT)) {
            snd_update_slot_object(0, (s32) g_hero.moby, 0);
        } else {
            value22 = g_hero.sound_slots[0];
            if (value22 != -1) {
                ptr12 = VOICE_ROW(value22);
                if (((s32)ptr12->voice.moby) == g_hero.moby) {
                    if ((ptr12->voice.state) != VOICE_FREE) {
                        snd_stop_voice(value22);
                    }
                }
            }
            g_hero.sound_slots[0] = -1;
        }
        value88 = g_hero.state.current;
        if ((value88 == HERO_STATE_GRIND) || (value88 == HERO_STATE_GRIND_ATTACK)) {
            qcopy(vec0, g_hero.motion.pos);
            scalar60 = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(0.0f, 0.52359885f));
            scalar77 = math_random_float_range(0.06666667f, 0.116666675f);
            vec10[0] = FastCos(scalar60) * scalar77;
            scalar16 = FastSin(scalar60) * scalar77;
            vec10[2] = 0.0f;
            vec10[1] = scalar16;
            vec10[2] = math_random_float_range(0.050000004f, 0.083333336f);
            vec10[3] = -0.008333334f;
            part_spawn_white_flash((s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10), 0, -1.0f);
        }
        ptr20 = (void *)g_hero.items[0].item_id;
        spill5 = 0;
        value27 = ((&g_item_l03_record_table[g_item_slot_to_record[(s32)ptr20]])->hold_type != 0);
        if ((s32)ptr20 == 0xD) {
            value27 = 0;
        }
        if (value27 != 0) {
            spill5 = g_hero.item_anim_held != 0;
        }
        ptr35 = &g_hero.motion;
        find_nearest_path_point((s32)g_hero.rail_spline, (s32) ptr35, (s32) g_hero.rail_point, (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, 999.0f, 2.0f, 2.5f);
        if (g_hero.rail_switching != 0) {
            find_nearest_path_point((s32)g_hero.transfer_from_spline, (s32) ptr35, (s32) g_hero.prev_rail_point, (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, 999.0f, 2.0f, 2.5f);
        }
        value63 = 0;
        if (g_hero.ground_distance > 1.0699999f) {
            value89 = g_hero.state.current;
            if ((value89 != HERO_STATE_GRIND_JUMP) && (value89 != HERO_STATE_GRIND_HURT) && (g_hero.rail_switching == 0)) {
                value63 = g_hero.control_mode_timer >= 0x1F;
            }
        }
        if (value63 != 0) {
            g_hero.unk_6C8 = (s32) (g_hero.unk_6C8 + 1);
        } else {
            g_hero.unk_6C8 = 0;
        }
        value30 = g_hero.rail_off_frames;
        if (((value30 != 0) && ((g_hero.rail_off_frames = value30 + 1) != 0)) || (value63 != 0)) {
            qcopy(g_hero.motion.velocity, g_hero.motion.resolved_velocity);
            ptr52 = ((void*)((char *)&g_hero + 0xF0)) - 0xF0;
            if ((u32) ((*(s32*)((s8 *)(ptr52) + 0x2294)) - 0x28) < 2U) {
                ApplyHeroGravityAndJumpMotion();
            } else {
                if (vec_length_xy((s32)g_hero.motion.velocity) < 0.041666668f) {
                    ApproachValue((s32)((char *)&g_hero + 0xF0) + 0xC4, 0.06666667f, 0.011111111f);
                    (*(f32*)((s8 *)(ptr52) + 0xF0)) = FastCos((*(f32*)((s8 *)(ptr52) + 0x64C))) * (*(f32*)((s8 *)(ptr52) + 0x1B4));
                    (*(f32*)((s8 *)(ptr52) + 0xF4)) = FastSin((*(f32*)((s8 *)(ptr52) + 0x64C))) * (*(f32*)((s8 *)(ptr52) + 0x1B4));
                }
                (*(f32*)((s8 *)(ptr52) + 0xF8)) = (f32) ((*(f32*)((s8 *)(ptr52) + 0xF8)) - 0.0061111115f);
            }
        } else {
            scalar40 = (f32) g_hero.grind_direction;
            scalar132 = g_hero.grind_speed * scalar40;
            if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                scalar132 = g_hero.grind_recoil_speed * scalar40;
            }
            Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32)((VecQuad*)vec0), (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, scalar132);
            if (g_hero.rail_switching != 0) {
                Spline_AdvanceByDistance((s32)g_hero.transfer_from_spline, (s32) ((VecQuad*)vec10), (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, scalar132);
            }
            if (g_hero.control_mode_timer >= 0x5B) {
                scalar61 = g_hero.motion.full_speed * 30.0f;
                qcopy(vec20, g_hero.motion.pos);
                spill1 = g_hero.rail_segment;
                spill_float8 = g_hero.rail_seg_frac;
                value25 = Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)vec20), (s32) &spill1, (s32) &spill_float8, g_hero.rail_spline_loops, scalar61);
                qcopy(vec30, g_hero.motion.pos);
                spill1 = g_hero.rail_segment;
                spill_float8 = g_hero.rail_seg_frac;
                if ((((value25 | Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)vec30), (s32) &spill1, (s32) &spill_float8, g_hero.rail_spline_loops, scalar61 + 0.1f)) == 0) || (g_hero.rail_spline_loops != 0)) && (g_hero.state.current == HERO_STATE_GRIND)) {
                    scalar133 = fast_subtract_rotations(g_hero.rail_dir_yaw, fast_arc_tan(vec30[0] - vec20[0], vec30[1] - vec20[1])) * 0.47f;
                    if (scalar133 > 0.78539824f) {
                        scalar133 = 0.78539824f;
                    }
                    if (scalar133 < -0.78539824f) {
                        scalar133 = -0.78539824f;
                    }
                    cam_set_limits_first(0.03f, 0.2f);
                    if (g_hero.grind_anim_variant != 0) {
                        (*(f32*)&g_hero_l03_signed_scalar) = -scalar133;
                    } else {
                        (*(f32*)&g_hero_l03_signed_scalar) = scalar133;
                    }
                }
            }
            value90 = g_hero.state.current;
            if ((value90 != HERO_STATE_GRIND_JUMP) && (value90 != HERO_STATE_GRIND_HURT) && (value90 != HERO_STATE_GRIND_RAIL_TRANSFER)) {
                (*(f32*)&g_hero_l03_speed_value) = fast_arc_tan(vec_length_xy((s32) g_hero.motion.displacement), g_hero.motion.displacement[2]);
            }
            if (value27 != 0) {
                scale_a = 0.3f;
                cam_set_limits_fourth(0.017f, scale_a);
                cam_set_limits_second(0.027f, scale_a);
                cam_set_limits_third(0.027f, scale_a);
                value19 = (s32)g_hero.grind_look_moby;
                if (value19 != 0) {
                    FastVecSub((s32) ((VecQuad*)vec20), value19 + 0x10, (s32) g_hero.motion.pos);
                    matrix_mul_vec3((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), (s32) g_hero.inv_rot_matrix);
                    scalar33 = fast_arc_tan(vec20[0], vec20[1]);
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x42)) == 0x31) {
                        scalar33 = fast_subtract_rotations(scalar33, 1.5707965f);
                        scalar129 = 0.2f;
                    } else {
                        scalar33 = fast_subtract_rotations(scalar33, -1.5707965f);
                        scalar129 = 0.5f;
                    }
                    ((HeroView *)g_hero_l03_motion_params)->f[0x1C8/4] = (f32) (scalar33 * scalar129);
                    ((HeroView *)g_hero_l03_motion_params)->f[0x278/4] = (f32) (scalar33 * scale_a);
                } else {
                    value96 = (*(u8*)((s8 *)((char *)g_hero.moby) + 0x43));
                    if (value96 == 0x31) {
                        scalar150 = 0.58823526f;
                        scalar103 = FastAddRotations(-0.8203048f, g_hero.rail_lean);
                        scalar134 = 0.73303837f;
                        ((HeroView *)g_hero_l03_motion_params)->f[0x278/4] = scalar103;
                        ((HeroView *)g_hero_l03_motion_params)->f[0x118/4] = FastAddRotations(scalar134, g_hero.rail_lean * scalar150);
                        ((HeroView *)g_hero_l03_motion_params)->f[0x1C8/4] = FastAddRotations(scalar134, g_hero.rail_lean * scalar150);
                    } else if (value96 == 0x48) {
                        scalar150 = 0.5f;
                        scalar103 = FastAddRotations(0.13962635f, g_hero.rail_lean);
                        scalar134 = -0.06981318f;
                        ((HeroView *)g_hero_l03_motion_params)->f[0x278/4] = scalar103;
                        ((HeroView *)g_hero_l03_motion_params)->f[0x118/4] = FastAddRotations(scalar134, g_hero.rail_lean * scalar150);
                        ((HeroView *)g_hero_l03_motion_params)->f[0x1C8/4] = FastAddRotations(scalar134, g_hero.rail_lean * scalar150);
                    } else if (value96 == 0x47) {
                        scalar150 = 0.58823526f;
                        scalar103 = FastAddRotations(-0.8203048f, g_hero.rail_lean);
                        scalar134 = 0.73303837f;
                        ((HeroView *)g_hero_l03_motion_params)->f[0x278/4] = scalar103;
                        ((HeroView *)g_hero_l03_motion_params)->f[0x118/4] = FastAddRotations(scalar134, g_hero.rail_lean * scalar150);
                        ((HeroView *)g_hero_l03_motion_params)->f[0x1C8/4] = FastAddRotations(scalar134, g_hero.rail_lean * scalar150);
                    }
                }
            }
            value32 = path_advance_index((s32)g_hero.rail_spline, g_hero.rail_segment, g_hero.grind_direction, g_hero.rail_spline_loops);
            FastVecSub((s32) ((VecQuad*)vec20), (s32) &((VecQuad *)g_hero.rail_spline)[value32 + 1], (s32)((VecQuad*)vec0));
            if (FastVecLength((s32) ((VecQuad*)vec20)) < 0.001f) {
                if (g_hero.rail_segment == value32) {
                    g_hero.rail_off_frames = 1;
                } else {
                    goto block_807;
                }
            } else {
                g_hero.rail_dir_yaw = fast_arc_tan(vec20[0], vec20[1]);
                g_hero.rail_pitch = fast_arc_tan(vec_length_xy((s32) ((VecQuad*)vec20)), M2C_BITWISE(f32, vec20[2]));
block_807:
                g_hero.motion.move_yaw = FastAddRotations(g_hero.rail_dir_yaw, g_hero.grind_yaw_offset);
                hero_steer_heading(0, 0.015f, 0.15f, 0.10471977f);
                value91 = g_hero.state.current;
                if ((((u32) (value91 - 0x28) < 2U) && (g_hero.frames_since_landing == 0)) || (value91 == HERO_STATE_GRIND_HURT)) {
                    if (g_hero.rail_gap_jump != 0) {
                        scalar20 = fast_arc_tan(g_hero.jump_target_pos[0] - g_hero.motion.pos[0], g_hero.jump_target_pos[1] - g_hero.motion.pos[1]);
                        if (FastDiffRots(g_hero.motion.rot[2], scalar20) < 1.5707965f) {
                            g_hero.motion.move_yaw = scalar20;
                            hero_steer_heading(0, 0.04f, 0.2f, 0.10471977f);
                        }
                    }
                    if ((g_hero.rail_switching != 0) && (g_hero.rail_transfer_frames < 0x31)) {
                        FastVecSub((s32) ((VecQuad*)vec20), (s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10));
                        value33 = g_hero.rail_transfer_frames + 1;
                        g_hero.rail_transfer_frames = value33;
                        FastVecScale((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), (f32) value33 * 0.020833334f);
                        scalar62 = (f32) (g_hero.rail_transfer_frames - 1) * 0.020833334f;
                        FastVecSub((s32) ((VecQuad*)vec30), (s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10));
                        FastVecScale((s32) ((VecQuad*)vec30), (s32) ((VecQuad*)vec30), scalar62);
                        g_hero.motion.pos[2] = (f32) (g_hero.motion.pos[2] + (M2C_BITWISE(f32, vec20[2]) - vec30[2]));
                        FastVecAdd((s32) ((VecQuad*)vec30), (s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec20));
                        FastVecSub((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec30), (s32) g_hero.motion.pos);
                        g_hero.motion.velocity[0] = vec20[0];
                        g_hero.motion.velocity[1] = vec20[1];
                        FastVecSub((s32) ((VecQuad*)vec20), (s32)((VecQuad*)vec0), (s32) g_hero.rail_point);
                        scalar86 = g_hero.rail_point[2];
                        scalar41 = g_hero.motion.pos[2] + M2C_BITWISE(f32, vec20[2]);
                        g_hero.motion.pos[2] = scalar41;
                        if (scalar41 < scalar86) {
                            if (g_hero.rail_transfer_frames < 0x31) {
                                if (scalar41 < scalar86) {
                                    g_hero.motion.pos[2] = scalar86;
                                }
                            }
                        }
                    } else {
                        FastVecSub((s32) ((VecQuad*)vec20), (s32)((VecQuad*)vec0), (s32)g_hero.rail_point);
                        g_hero.motion.velocity[0] = vec20[0];
                        g_hero.motion.velocity[1] = vec20[1];
                        g_hero.motion.pos[2] = (f32) (g_hero.motion.pos[2] + M2C_BITWISE(f32, vec20[2]));
                        FastVecSub((s32) ((VecQuad*)vec30), (s32)g_hero.rail_point, (s32)g_hero.motion.pos);
                        vec30[2] = 0.0f;
                        if (FastVecLength((s32) ((VecQuad*)vec30)) > 0.016666668f) {
                            vec_scale_to_length((s32) ((VecQuad*)vec30), (s32) ((VecQuad*)vec30), 0.016666668f);
                        }
                        g_hero.motion.pos[0] = (f32) (g_hero.motion.pos[0] + vec30[0]);
                        g_hero.motion.pos[1] = (f32) (g_hero.motion.pos[1] + vec30[1]);
                    }
                    if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.006388889f);
                    } else {
                        ApplyHeroGravityAndJumpMotion();
                    }
                } else {
                    g_hero.rail_switching = 0;
                    scalar104 = 0.0f;
                    if ((g_hero.stick_magnitude > 0.2f) && (spill5 != 0)) {
                        hero_resolve_stick_direction(1.0f, 0);
                        scalar104 = fast_subtract_rotations(g_hero.motion.move_yaw, g_hero.rail_dir_yaw);
                        if (scalar104 > 0.78539824f) {
                            scalar104 = 0.78539824f;
                        } else if (scalar104 < -0.78539824f) {
                            scalar104 = -0.78539824f;
                        }
                    }
                    math_approach_with_velocity((s32)&g_hero.rail_lean, scalar104, (s32)&g_hero.grind_lean_vel, 0.015f, 0.3f, 0.0f, 0);
                    ApproachValue((s32)&g_hero.grind_base_speed, 0.20000002f, 0.004166667f);
                    spill2 = g_hero.rail_segment;
                    spill_float9 = g_hero.rail_seg_frac;
                    qcopy(vec20, g_hero.motion.pos);
                    Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)vec20), (s32) &spill2, (s32) &spill_float9, g_hero.rail_spline_loops, 0.3f);
                    scalar17 = fast_arc_tan(vec_distance_xy((s32)g_hero.rail_point, (s32) ((VecQuad*)vec20)), M2C_BITWISE(f32, vec20[2]) - g_hero.rail_point[2]);
                    if (scalar17 > 0.0f) {
                        scalar112 = scalar17 * -0.07957746f;
                        if (scalar17 > 0.26179942f) {
                            g_hero.grind_pose = 0;
                        } else if ((scalar17 < 0.13962635f) && (g_hero.grind_pose == 0)) {
                            g_hero.grind_pose = -1;
                        }
                    } else {
                        scalar112 = -scalar17 * 0.38197184f;
                        if (scalar17 < -0.19198623f) {
                            g_hero.grind_pose = 1;
                        } else if ((scalar17 > -0.122173056f) && (g_hero.grind_pose == 1)) {
                            g_hero.grind_pose = -1;
                        }
                    }
                    if (g_hero.grind_slope_speed < scalar112) {
                        ApproachValue((s32) &g_hero.grind_slope_speed, scalar112, 0.0022222223f);
                    } else {
                        ApproachValue((s32) &g_hero.grind_slope_speed, scalar112, 0.00055555557f);
                    }
                    if (g_hero.grind_slope_speed > 0.20000002f) {
                        g_hero.grind_slope_speed = 0.20000002f;
                    }
                    if (g_hero.grind_slope_speed < -0.041666668f) {
                        g_hero.grind_slope_speed = -0.041666668f;
                    }
                    scalar18 = g_hero.grind_base_speed + g_hero.grind_slope_speed;
                    g_hero.grind_speed = scalar18;
                    if (scalar18 < 0.0f) {
                        g_hero.grind_speed = 0.0f;
                    }
                    ptr26 = g_hero.rail_point;
                    FastVecSub((s32) g_hero.motion.velocity, (s32)((VecQuad*)vec0), (s32) ptr26);
                    ptr41 = &g_hero.motion;
                    FastVecSub((s32) ((VecQuad*)vec20), (s32) ptr26, (s32) ptr41);
                    spill_float10 = -FastVecLength((s32) ((VecQuad*)vec20));
                    math_spring_float_to_goal((s32) &spill_float10, (s32) &g_hero.rail_pull_speed, 0.0f, 0.03f, 0.3f, 0.116666675f);
                    scalar19 = FastVecLength((s32) ((VecQuad*)vec20));
                    if (scalar19 < g_hero.rail_pull_speed) {
                        g_hero.rail_pull_speed = scalar19;
                    }
                    scalar34 = g_hero.rail_pull_speed;
                    if (scalar34 < scalar19) {
                        vec_scale_to_length((s32) ((VecQuad*)vec20), (s32) ((VecQuad*)vec20), scalar34);
                    }
                    FastVecAdd((s32) ptr41, (s32) ptr41, (s32) ((VecQuad*)vec20));
                    scalar89 = g_hero.motion.pos[2];
                    scalar85 = g_hero.rail_point[2];
                    if (scalar89 < scalar85) {
                        if (g_hero.ground_distance < 1.0f) {
                            if (scalar89 < scalar85) {
                                g_hero.motion.pos[2] = scalar85;
                            }
                        }
                    }
                }
                if (g_hero.state.current == HERO_STATE_GRIND_ATTACK) {
                    if (g_hero.state_timer < 0x14) {
                        scalar21 = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(0.3490659f, 0.6108653f));
                        vec50[0] = FastCos(scalar21);
                        vec50[1] = FastSin(scalar21);
                        vec50[2] = 0.0f;
                        make_hit_descriptor((s32) ((VecQuad*)vec20), (s32) g_hero.moby, 0x10000, 1.0f, (s32) vec50);
                        qcopy(vec60, g_hero.motion.pos);
                        vec60[2] += 0.6f;
                        coll_process_hit(1.0f, (s32) ((VecQuad*)vec60), 0x10, (s32) g_hero.moby, (s32) ((VecQuad*)vec20));
                    }
                }
            }
        }
        break;
    case HERO_STATE_LEDGE_HANG_ENTRY:                                      /* switch 1 */
    case HERO_STATE_LEDGE_HANG:                                      /* switch 1 */
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, 0.04f, 0.2f, 0.10471977f);
        if (g_hero.gravity_mode != HERO_GRAVITY_TOWARD_REFERENCE_POINT) {
            StepAngleTowardTarget((s32)&g_hero.motion.rot[1], 0, 0.0f, 0.078539826f);
        }
        FastVecSub((s32)g_hero.motion.velocity, (s32)g_hero.unk_550, (s32)g_hero.motion.pos);
        vec_clamp_length((s32)g_hero.motion.velocity, 0.06666667f);
        ApproachValue((s32)&g_hero.ledge_smoothed_z, g_hero.motion.pos[2], 0.050000004f);
        break;
    case HERO_STATE_CLANK_LEDGE_HANG_ENTRY:                                      /* switch 1 */
    case HERO_STATE_CLANK_LEDGE_HANG:                                      /* switch 1 */
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, 0.02f, 0.2f, 0.078539826f);
        FastVecSub((s32)g_hero.motion.velocity, (s32)g_hero.unk_550, (s32)g_hero.motion.pos);
        vec_clamp_length((s32)g_hero.motion.velocity, 0.028333336f);
        ApproachValue((s32)&g_hero.ledge_smoothed_z, g_hero.motion.pos[2], 0.050000004f);
        break;
    case HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW:                                      /* switch 1 */
    case HERO_STATE_LEDGE_SHIMMY_NEGATIVE_YAW:                                      /* switch 1 */
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, 0.02f, 0.2f, 0.078539826f);
        FastVecSub((s32) ((VecQuad*)vec60), (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        vec_clear_128((s32)g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW) {
            FastVecCross((s32) vec40, (s32)g_hero.gravity_dir, (s32) ((VecQuad*)vec60));
        } else {
            FastVecCross((s32) vec40, (s32) ((VecQuad*)vec60), (s32)g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) vec40, (s32) vec40, 0.2f);
        FastVecAdd((s32) vec50, (s32)g_hero.motion.pos, (s32) vec40);
        if ((hero_find_ledge_grab((s32)&g_hero.motion, (s32)g_hero.motion.rot, 0) != 0) && (hero_find_ledge_grab((s32) vec50, (s32)g_hero.motion.rot, (s32)((VecQuad*)vec0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)vec0), (s32)g_hero.motion.pos);
            value76 = FloatToInt(g_hero.anim_frame) * 4;
            value80 = (s32)g_hero_state_buffer;
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, *(f32*)(value76 + value80) * 0.5f);
        }
        break;
    case HERO_STATE_SLIP:                                      /* switch 1 */
        g_hero.motion.move_yaw = g_hero.downhill_yaw;
        g_hero.target_speed = 0.09166667f;
        hero_approach_velocity(0.0069444445f);
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.005f);
        break;
    case HERO_STATE_FALL:                                       /* switch 1 */
    case HERO_STATE_GRAPPLE_SWING_FALL:                                      /* switch 1 */
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) {
            scalar113 = 0.0f;
            if (g_hero.ground_distance > 4.0f) {
                scalar113 = 0.43633235f;
            }
            qcopy(vec0, g_hero.motion.rot);
            math_approach_with_velocity((s32) &vec0[1], scalar113, (s32) &g_hero.motion.rot_spring_vel[1], 0.02f, 0.3f, 0.043633237f, 0);
            math_approach_with_velocity((s32)((VecQuad*)vec0), 0.0f, (s32) g_hero.motion.rot_spring_vel, 0.02f, 0.3f, 0.043633237f, 0);
            hero_start_pose_offset(g_hero.motion.rot_spring_vel[0], g_hero.motion.rot_spring_vel[1], 0.0f);
            if (g_hero.ground_distance > 1.0f) {
                g_hero.state.step = 1;
            }
        }
        hero_refresh_speed_from_timer();
        if (g_hero.move_lock_timer == 0) {
            HeroUpdateHopVelocity();
        }
        ptr60 = g_hero.motion.velocity;
        hero_apply_mode_pose_offsets();
        hero_build_move_impulse(0.7f, 0.0f);
        hero_apply_mode_transform((s32) ptr60, (s32) ptr60, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) ptr60) < -0.8333334f) {
            cam_set_view_space_height((s32) ptr60, (s32) ptr60, -0.8333334f);
        }
        break;
    case HERO_STATE_FATAL_FALL:                                      /* switch 1 */
        g_hero.item_use_locked = 1;
        ptr2 = g_hero.motion.velocity;
        ApproachValue((s32) &g_hero.fatal_fall_roll_rate, g_hero.pivot_rot_x_target, 0.0024240687f);
        ApproachValue((s32) &g_hero.fixed_pivot_rot_y, g_hero.fatal_fall_tumble_target_y, 0.0024240687f);
        hero_start_pose_offset(g_hero.fatal_fall_roll_rate, g_hero.fixed_pivot_rot_y, 0.0f);
        func_L00_002EE4D8((s32) ptr2, (s32) ptr2, vec_length_xy((s32) ptr2) * 0.9f);
        hero_apply_mode_transform((s32) ptr2, (s32) ptr2, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) ptr2) < -0.8333334f) {
            cam_set_view_space_height((s32) ptr2, (s32) ptr2, -0.8333334f);
        }
        break;
    case HERO_STATE_LEVITATOR:                                      /* switch 1 */
        snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        angle = (f32) math_lerp_int(0x2D0, 0xB4, g_hero.levitator_power * 0.02f) * 0.00029088825f;
        gauge_popup_show(2, math_update_angle_and_blend((s32) ((char *)&g_hero + 0x5A0), 0x60FFFFFF, 0x40FFC0A0, angle), 0, 1.0f - (g_hero.levitator_power * 0.02f));
        value56 = (s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS;
        if (g_hero.levitator_power == 0.0f) {
            value56 = 0;
        }
        if (value56 != 0) {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, 0.1f);
            ptr13 = g_hero.motion.velocity;
            cam_offset_point_in_view_space((s32) ptr13, (s32) ptr13, 0.025f);
        } else {
            ApproachValue((s32) &g_hero.levitator_power, 0.0f, 0.02f);
        }
        if (g_pad_state.pressed & PAD_CROSS) {
            ApproachValue((s32)&g_hero.levitator_power, 0.0f, 0.5f);
        }
        hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0075000003f);
        if (cam_get_view_space_height((s32)g_hero.motion.velocity) > 0.10000001f) {
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.10000001f);
        }
        if (cam_get_view_space_height((s32)g_hero.motion.velocity) < -0.20000002f) {
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, -0.20000002f);
        }
        scalar35 = cam_get_view_space_height((s32)g_hero.motion.velocity);
        if ((g_hero.levitator_power > 25.0f) && (g_hero.levitator_low_frames < 0x5A) && (scalar35 < 0.0f) && (scalar87 = g_hero.ground_distance, (scalar87 < 1.2f))) {
            scalar91 = (scalar87 - 0.25f) * 1.0526315f;
            g_hero.levitator_low_frames = (s16) ((u16) g_hero.levitator_low_frames + 1);
            if (scalar91 < 0.0f) {
                scalar91 = 0.0f;
            }
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, scalar35 * scalar91);
            if (g_hero.ground_distance < 0.25f) {
                math_spring_float_to_goal((s32)&g_hero.motion.pos[2], (s32)&g_hero.levitator_power_vel, g_hero.ground_z + 0.25f, 0.027f, 0.3f, 0.083333336f);
            }
        } else if (scalar35 > 0.0f) {
            g_hero.levitator_low_frames = 0;
        }
        (*(f32*)&g_hero_l03_view_space_height) = cam_get_view_space_height((s32)g_hero.motion.velocity);
        hero_apply_mode_pose_offsets();
        hero_resolve_stick_direction(g_hero.stick_magnitude * 0.20000002f, 0);
        if (g_hero.stick_magnitude < 0.2f) {
            g_hero.motion.move_yaw = (f32) g_hero.motion.rot[2];
        }
        hero_steer_heading(0, 0.027f, 0.3f, g_hero.stick_magnitude * 0.087266475f);
        scalar114 = 0.0013888889f;
        if (g_hero.stick_magnitude < 0.2f) {
            scalar114 = 0.00055555557f;
        }
        hero_approach_velocity(scalar114);
        break;
    case HERO_STATE_PACK_GLIDE:                                       /* switch 1 */
        if (hero_slot_item_id(3) == ITEM_HELI_PACK) {
            value23 = g_hero.sound_slots[4];
            if (value23 != -1) {
                ptr14 = VOICE_ROW(value23);
                if ((((s32)ptr14->voice.moby) == g_hero.moby) && ((ptr14->voice.state) != VOICE_FREE)) {
                    snd_stop_voice(value23);
                }
            }
            g_hero.sound_slots[4] = -1;
            snd_update_slot_object(3, (s32) g_hero.moby, 2);
        } else {
            value24 = g_hero.sound_slots[3];
            if (value24 != -1) {
                ptr15 = VOICE_ROW(value24);
                if ((((s32)ptr15->voice.moby) == g_hero.moby) && ((ptr15->voice.state) != VOICE_FREE)) {
                    snd_stop_voice(value24);
                }
            }
            g_hero.sound_slots[3] = -1;
            snd_update_slot_object(4, (s32) g_hero.moby, 0xD);
        }
        scalar152 = 0.050000004f;
        if (g_hero.items[3].item_id == ITEM_THRUSTER_PACK) {
            scalar152 = 0.083333336f;
        }
        scalar153 = 0.72f;
        scalar42 = g_hero.glide_boost;
        if (g_hero.hover_active != 0) {
            scalar152 = 0.12833333f;
            scalar153 = 0.98640007f;
        }
        if (scalar42 != 0.0f) {
            scalar153 = scalar42;
        }
        ptr27 = g_hero.motion.velocity;
        spill_float11 = cam_get_view_space_height((s32) ptr27);
        hero_resolve_stick_direction(scalar152, 0);
        hero_steer_heading(0, 0.025f, 0.3f, 0.20943955f);
        hero_approach_speed(0.004166667f, 0.0019444445f);
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets();
        cam_project_vector_onto_view_plane((s32) ptr27, (s32) ptr27);
        math_spring_float_to_goal((s32) &spill_float11, (s32) ((char *)&g_hero + 0xA98), -scalar152 * scalar153, 0.025f, 0.3f, 0.28333336f);
        hero_apply_mode_transform((s32) ptr27, (s32) ptr27, -spill_float11);
        scalar36 = g_hero.motion.pos[2];
        if (scalar36 < g_hero.smoothed_ground_z) {
            ApproachValue((s32) &g_hero.smoothed_ground_z, scalar36, 0.06666667f);
        }
        ProbeHeroAirborneWallContact();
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
                hero_resolve_stick_direction(0.09916667f, 0);
            }
            hero_resolve_stick_direction(g_hero.air_stick_speed, 0);
        }
        value5 = g_hero.takeoff_frame;
        value20 = g_hero.state_timer;
        if (value20 == value5) {
            qcopy(g_hero.fall_look_point, g_hero.motion.pos);
        }
        if ((g_hero.frames_since_landing != 0) || ((value20 < value5) && (value92 = g_hero.state.current, (value92 != HERO_STATE_HIGH_JUMP)) && (value92 != HERO_STATE_PACK_LONG_JUMP) && (value92 != HERO_STATE_JUMP_12) && (value92 != HERO_STATE_WALL_JUMP) && (value92 != HERO_STATE_LEDGE_JUMP) && (value92 != HERO_STATE_JUMP_137) && (value92 != HERO_STATE_CLANK_LEDGE_JUMP))) {
            hero_steer_heading(0, 0.015f, 0.2f, 0.2501639f);
            scalar63 = g_hero.ground_speed;
            if ((u8) g_hero.frames_since_landing >= 2U) {
                g_hero.ground_speed = (f32) (scalar63 * 0.4f);
            }
            if (g_hero.locked_on != 0) {
                hero_compute_push_direction(g_hero.lock_yaw);
            } else {
                hero_compute_push_direction(99999.0f);
            }
            g_hero.ground_speed = scalar63;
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
            hero_build_move_impulse(0.5f, 0.033333335f);
            if (g_hero.state.current == HERO_STATE_RUN_JUMP) {
                value46 = g_hero.state_timer;
                if (value46 < (g_hero.takeoff_frame + 4)) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) value46 * 0.0044444446f);
                }
            }
            if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
                value47 = g_hero.state_timer;
                if (value47 < 0x22) {
                    cam_offset_point_by_side_direction((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, (f32) value47 * 0.014722222f);
                }
            }
            if ((g_hero.state_timer < 0xA) && (g_hero.stick_magnitude > 0.2f)) {
                qcopy(vec0, g_hero.motion.pos);
                cam_offset_point_in_view_space((s32)((VecQuad*)vec0), (s32)((VecQuad*)vec0), 0.5f);
                cam_offset_point_by_side_direction((s32) ((VecQuad*)vec10), (s32)((VecQuad*)vec0), 0.95f);
                if (CollLine((s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10), 4, (s32) g_hero.moby, 0) != 0) {
                    g_hero.jump_blocked_ahead = 1;
                }
            }
        } else {
            HeroUpdateHopVelocity();
        }
        scalar44 = g_hero.ground_z;
        scalar88 = g_hero.smoothed_ground_z;
        if (scalar88 < scalar44) {
            scalar22 = scalar88 + 0.10000001f;
            g_hero.smoothed_ground_z = scalar22;
            if (scalar44 < scalar22) {
                g_hero.smoothed_ground_z = scalar44;
            }
        }
        scalar45 = g_hero.motion.pos[2];
        if (scalar45 < g_hero.smoothed_ground_z) {
            g_hero.smoothed_ground_z = scalar45;
        }
        if ((g_hero.takeoff_frame < g_hero.state_timer) && (cam_get_view_space_height((s32) g_hero.motion.velocity) < 0.001f) && ((g_hero.velocity_keys_active == 0) || (g_hero.state_timer > g_hero.velocity_keys_end_frame)) && ((g_hero.state.current != HERO_STATE_DOUBLE_JUMP) || (g_hero.state_timer >= 0x12))) {
            scalar46 = g_hero.fall_gravity;
            g_hero.past_jump_apex = 1U;
            if (scalar46 != 0.0f) {
                g_hero.jump_gravity = scalar46;
            }
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets();
        }
        if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            UpdateHeroMotionResponseParameters();
        }
        value93 = g_hero.state.current;
        if ((value93 == HERO_STATE_PACK_LONG_JUMP) || (value93 == HERO_STATE_THRUSTER_JUMP)) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xD) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xE) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            if (g_hero.state_timer >= 9) {
                if (g_hero.anim_frame < 28.0f) {
                    hero_build_relative_point((s32)((VecQuad*)vec0), 1, 0.8f, 0.0f, 0.3f);
                    value34 = coll_process_hit(0.9f, (s32)((VecQuad*)vec0), 0, (s32) g_hero.moby, 0);
                    if (value34 != 0) {
                        FastVecScale((s32) ((VecQuad*)vec10), (s32) g_hero.motion.displacement, 7.0f);
                        for (value65 = 0; value65 < value34; value65++) {
                            if (moby_is_in_special_class_range(((s32 *)g_nearby_l03_moby_list)[value65]) != 0) {
                                moby_queue_hit(((s32 *)g_nearby_l03_moby_list)[value65], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)vec10), 1.0f);
                            }
                        }
                    }
                }
            }
        }
        if ((g_hero.state.current == HERO_STATE_BURN_JUMP) && (g_hero.past_jump_apex == 0) && (g_hero.motion.velocity[2] > 0.025000002f)) {
            EmitHeroTimedEffects();
        }
        ApplyHeroGravityAndJumpMotion();
        ProbeHeroAirborneWallContact();
        break;
    case HERO_STATE_HURT:                                      /* switch 1 */
        scalar135 = cam_get_view_space_vector_length((s32)g_hero.motion.velocity);
        scalar93 = 0.0011111111f;
        if ((g_hero.air_frames == 0) && (g_hero.state_timer >= 0xB)) {
            scalar93 = 0.0027777778f;
        }
        scalar135 = scalar135 - scalar93;
        if (scalar135 < 0.0f) {
            scalar135 = 0.0f;
        }
        if (g_hero.on_magnet_ground != 0) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        ptr59 = g_hero.motion.velocity;
        cam_set_view_space_vector_length((s32) ptr59, (s32) ptr59, scalar135);
        hero_apply_mode_transform((s32) ptr59, (s32) ptr59, 0.004f);
        break;
    case HERO_STATE_SURFACE_HURT:                                      /* switch 1 */
        qzero(g_drive_velocity_view);
        g_hero.motion.velocity[2] = -0.38333336f;
        break;
    case HERO_STATE_APPROACH_TARGET_POSE:                                      /* switch 1 */
        FastVecSub((s32)((VecQuad*)vec0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        g_hero.motion.move_yaw = fast_arc_tan(vec0[0], vec0[1]);
        scalar24 = vec_length_xy((s32)((VecQuad*)vec0));
        if (scalar24 > 0.2f) {
            hero_alias = &g_hero;
            hero_alias->stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = fast_arc_tan(vec0[0], vec0[1]);
            g_hero.target_speed = scalar24;
            if (scalar24 < g_hero_l03_speed_params[0][2]) {
                g_hero.target_speed = g_hero_l03_speed_params[0][1] * 0.016666668f;
            } else {
                g_hero.target_speed = g_hero_l03_speed_params[1][1] * 0.016666668f;
            }
            if (g_hero.vehicle_mode == HERO_AS_CLANK) {
                g_hero.target_speed = 0.015000001f;
            }
        } else {
            g_hero.stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = (f32) g_hero.target_pose[3];
            g_hero.target_speed = 0.0f;
        }
        speed = 1.0f;
        if (g_hero.vehicle_mode == 3) {
            hero_steer_heading(0, 0.03f, 0.3f, 0.093084246f);
        } else if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            hero_steer_heading(0, 0.03f, 0.3f, 0.13089971f);
        } else if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_steer_heading(0, 0.03f, 0.3f, 0.13089971f);
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets();
        }
        hero_approach_speed(speed * 0.005f, 0.0055555557f);
        hero_compute_push_direction(99999.0f);
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            DeflectHeroOffSteepSurface(1);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.displacement, 0.0069444445f);
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
        }
        {
            s32 found, k, m;
            qcopy(vec10, g_hero.motion.body_center);
            found = coll_process_hit(g_hero.capsule_radius + 0.2f, (s32)((VecQuad*)vec10), 0, (s32) g_hero.moby, 0);
            for (k = 0; k < found; k++) {
                m = ((s32 *)g_nearby_l03_moby_list)[k];
                if (m != 0) {
                    switch (*(s16 *)(m + 0xAA)) {
                    case 0xCB:
                        moby_queue_hit(m, (s32) g_hero.moby, 0x10000, (s32) g_hero.motion.body_center, (s32) g_impact_effect_data, 100.0f);
                        break;
                    case 0x1366:
                        moby_raise_state_to_eight();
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
        FastVecSub((s32)((VecQuad*)vec0), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        if (FastVecDot((s32)((VecQuad*)vec0), (s32)g_hero.motion.momentum) < 0.0f) {
            vec_clear_128((s32)g_hero.motion.momentum);
        }
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.0075000003f);
        DeflectHeroOffSteepSurface(0);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) (g_hero.target_pose) - 0x1790, 0.0069444445f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) (g_hero.motion.velocity), 0.015000001f);
        break;
    case HERO_STATE_FIDGET:                                      /* switch 1 */
    case HERO_STATE_AT_TARGET_POSE:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    case HERO_STATE_BURN_DEATH:                                      /* switch 1 */
        part_emit_hero_radial_particles();
        vec_clear_128((s32)g_hero.motion.velocity);
        (*(f32*)((s8 *)((g_hero.motion.velocity)) + 8)) = -0.016666668f;
        break;
    case HERO_STATE_CLANK_BURN_DEATH:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        (*(f32*)((s8 *)((g_hero.motion.velocity)) + 8)) = -0.0058333334f;
        break;
    case HERO_STATE_CLANK_IDLE:                                      /* switch 1 */
    case HERO_STATE_CLANK_DYING:                                      /* switch 1 */
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        g_hero.target_speed = 0.0f;
        hero_approach_speed(0.0f, 0.0035f);
        vec_clear_128((s32)g_hero.motion.velocity);
        DeflectHeroOffSteepSurface(0);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) (g_hero.motion.velocity), 0.015000001f);
        break;
    case HERO_STATE_CLANK_ATTACK:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        ptr53 = (s32) &g_hero_state_params[g_hero.attack_record];
        value10 = (*(s32*)((s8 *)(ptr53) + 4));
        switch (value10) {
        case 0:
            if (g_hero.anim_frame < 5.5f) {
                g_hero.target_speed = 0.058333337f;
            }
            break;
        case 1:
            if (g_hero.anim_frame < 5.5f) {
                g_hero.target_speed = 0.058333337f;
            }
            break;
        }
        if (g_hero.anim_changing == 0) {
            scalar47 = g_hero.anim_frame;
            if ((f32) (*(s32*)((s8 *)(ptr53) + 0x1C)) <= scalar47) {
                if (scalar47 <= (f32) (*(s32*)((s8 *)(ptr53) + 0x20))) {
                    value26 = (((*(s32*)((s8 *)(ptr53) + 4)) ^ 1) == 0) ? 0 : 2;
                    moby_transform_joint_to_world((s32) g_hero.moby, value26, (s32) ((VecQuad*)vec10));
                    moby_transform_joint_to_world((s32) g_hero.moby, value26 | 1, (s32) ((VecQuad*)vec20));
                    FastVecAdd((s32)((VecQuad*)vec0), (s32) ((VecQuad*)vec10), (s32) ((VecQuad*)vec20));
                    FastVecScale((s32)((VecQuad*)vec0), (s32)((VecQuad*)vec0), 0.5f);
                    coll_sweep_from_object((s32) g_hero.moby, (s32)((VecQuad*)vec0), 0x10000, 0.25f, 1.0f, 1.0f, 0, 1, 0);
                }
            }
        }
        ApproachValue((s32)&g_hero.anim_speed, 1.0f, 0.2f);
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
            hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
        } else {
            hero_l00_select_aim_target(5.0f, 0.78539824f, 0.78539824f);
        }
        hero_approach_speed(0.010277778f, 0.007777778f);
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
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.displacement[2] - 0.0069444445f);
            hero_cancel_velocity_into_wall();
        } else {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.015000001f);
        }
        hero_try_surface_push_response(0.7f, 0.0f, 0.3f);
        break;
    case HERO_STATE_CLANK_GLIDE:                                      /* switch 1 */
        hero_resolve_stick_direction(0.033333335f, 0);
        hero_steer_heading(0, 0.04f, 0.2f, 0.14544412f);
        hero_approach_speed(0.004166667f, 0.0019444445f);
        hero_compute_push_direction(99999.0f);
        cam_project_vector_onto_view_plane((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity);
        hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) (g_hero.motion.velocity), 0.024000002f);
        break;
    case HERO_STATE_CLANK_SLIP:                                      /* switch 1 */
        g_hero.motion.move_yaw = (f32) g_hero.downhill_yaw;
        g_hero.target_speed = 0.09166667f;
        hero_approach_velocity(0.0069444445f);
        scalar1 = 0.005f;
        ptr3 = g_hero.motion.resolved_velocity_z;
        hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) ptr3, scalar1);
        break;
    case HERO_STATE_CLANK_FALL:                                      /* switch 1 */
        hero_resolve_stick_direction(0.050000004f, 0);
        if (g_hero.move_lock_timer == 0) {
            HeroUpdateHopVelocity();
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0033333334f);
        if (g_hero.motion.velocity[2] < -0.16666667f) {
            g_hero.motion.velocity[2] = -0.16666667f;
        }
        break;
    case 0x44:                                      /* switch 1 */
        if (g_hero.motion.velocity[2] > 0.0f) {
            hero_start_pose_offset(0.0f, 0.20943955f, 0.0f);
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.0055555557f);
        break;
    case HERO_STATE_CLANK_RUN:                                      /* switch 1 */
    case 0x4C:                                      /* switch 1 */
        hero_resolve_stick_direction(0.050000004f, 0);
        scalar124 = 0.16580631f;
        scalar116 = 0.033f;
        if (g_hero.run_quick_turn != 0) {
            scalar124 = 0.19489513f;
            scalar116 = 0.037f;
        }
        hero_steer_heading(0, scalar116, 0.15f, scalar124);
        hero_approach_speed(0.005f, 0.0055555557f);
        if (g_hero.motion.flat_speed < 0.011666667f) {
            g_hero.run_turning = 1U;
            if ((math_fabs(g_hero.motion.yaw_error) > 1.7453294f) && (g_hero.stick_magnitude > 0.8f)) {
                g_hero.run_quick_turn = 1U;
            }
        }
        scalar65 = ReadPadFloatHistory(0);
        if ((FastDiffRots(scalar65, ReadPadFloatHistory(2)) > 2.617994f) && (math_fabs(g_hero.motion.yaw_error) > 1.2217306f) && (g_hero.stick_magnitude > 0.8f)) {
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
                scalar157 = 0.050000004f - (math_fabs(g_hero.motion.yaw_error) * 0.02122066f);
                if (scalar157 < 0.0f) {
                    scalar157 = 0.0f;
                }
                if (scalar157 < g_hero.target_speed) {
                    g_hero.target_speed = scalar157;
                }
            }
        }
        if (g_hero.run_turning != 0) {
            hero_compute_push_direction(g_hero.motion.move_yaw);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        DeflectHeroOffSteepSurface(1);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
        }
        break;
    case HERO_STATE_CLANK_HURT:                                      /* switch 1 */
        scalar37 = vec_length_xy((s32)g_hero.motion.velocity);
        if (g_hero.air_frames != 0) {
            scalar37 = scalar37 * 0.99f;
        } else {
            scalar37 = scalar37 * 0.92f;
        }
        func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, scalar37);
        ptr54 = ((void*)((char *)&g_hero + 0xF0)) - 0xF0;
        (*(s32*)((s8 *)(ptr54) + 0xF8)) = 0;
        if ((*(s16*)((s8 *)(ptr54) + 0x34E)) != 0) {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)((char *)&g_hero + 0xF0) + 0x30, 0.0061111115f);
        } else {
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.004f);
        }
        break;
    case HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90:                                      /* switch 1 */
    case HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_MINUS_90:                                      /* switch 1 */
        g_hero.anim_speed = 1.3f;
        FastVecSub((s32)g_hero.motion.move_dir, (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        g_hero.motion.move_yaw = fast_arc_tan(g_hero.motion.move_dir[0], g_hero.motion.move_dir[1]);
        hero_steer_heading(0, 0.02f, 0.2f, 0.078539826f);
        FastVecSub((s32) ((VecQuad*)vec60), (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        vec_clear_128((s32) g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90) {
            FastVecCross((s32) vec40, (s32) g_hero.gravity_dir, (s32) ((VecQuad*)vec60));
        } else {
            FastVecCross((s32) vec40, (s32) ((VecQuad*)vec60), (s32) g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) vec40, (s32) vec40, 0.2f);
        FastVecAdd((s32) vec50, (s32)g_hero.motion.pos, (s32) vec40);
        if ((hero_find_ledge_grab((s32)&g_hero.motion, (s32)g_hero.motion.rot, 0) != 0) && (hero_find_ledge_grab((s32) vec50, (s32)g_hero.motion.rot, (s32)((VecQuad*)vec0)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)vec0), (s32)g_hero.motion.pos);
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, g_hero_scale_table[FloatToInt(g_hero.anim_frame)] * 0.5f);
            break;
        }
        break;
    case 0x60:                                      /* switch 1 */
    case HERO_STATE_CUTSCENE:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    }
    if (spill3 != g_hero.state.step) {
        g_hero.step_frames = 0;
    }
    if (spill4 != (ptr21->next_seq)) {
        g_hero.anim_seq_frames = 0;
    }
}
