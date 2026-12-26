/* func_L00_002BA7D8: the hero's per-frame state handler, the twin of func_L20_002CD928 (see
   src/levels/20_yeedil/hero_update_state_machine.c for what each flag in this unit's config/cflags.txt line is for).
   One function: one prologue, one return, a switch on the state at 0x2294. */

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
#define M2C_ERROR(d) (0)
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
extern void FadeToBlack(s32);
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
extern void part_spawn_white_flash(s32, s32, s32, f32);
extern void *part_spawn_bubble(s32, s32, f32, f32);
extern void snd_stop_voice(s32);
extern s32 PlayMobySound(s32, s32, s32);
extern void RippleDisturb(s32, s32, void *, f32, f32, f32, f32);
extern void pad_clamp_stick_to_unit_range(s32, s32, f32);
extern float AdjustHeroAnimationSpeedForTargetFrame(f32, f32, f32, f32);
extern f32 math_blend_table_entries_by_clock(s32, s32);
extern void hero_start_pose_offset(f32, f32, f32);
extern void part_spawn_jittered_after_delay(s32, s32);
extern void part_emit_hero_side_particles(s32, s32);
extern void part_emit_hero_trail_spark(s32, s32);
extern void EmitHeroRandomizedMotionEffects(s32, s32, s32);
extern void part_emit_hero_dust_and_debris(s32, s32, s32);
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
extern void hero_update_target_speed(void);
extern void hero_rotate_matrix(f32, f32, f32);
extern void hero_steer_heading(s32, f32, f32, f32);
extern void hero_set_turn_rates(void);
extern void hero_approach_speed(f32, f32);
extern void hero_compute_push_direction(f32);
extern void hero_set_push_direction(s32);
extern void hero_cancel_velocity_into_wall(void);
extern void hero_build_move_impulse(f32, f32);
extern f32 hero_get_speed_along_forward(s32);
extern void ApproachHeroVelocity(f32);
extern void ApplyHeroGravityAndJumpMotion(void);
extern void hero_update_airborne_steering(void);
extern void hero_l00_select_aim_target(f32, f32, f32);
extern void hero_apply_mode_pose_offsets(void);
extern void UpdateHeroMotionResponseParameters(void);
extern void UpdateHeroLeanAndSwayParameters(void);
extern void hero_apply_reference_tilt_rotation(s32, s32, s32, f32, f32, f32);
extern void hero_shrink_vector_by_amount(f32);
extern void hero_steer_reference_point(void);
extern f32 hero_get_direction_angle_delta(s32, s32);
extern s32 hero_play_sound(s32, s32);
extern void snd_update_slot_object(s32, s32, s32);
extern void hero_try_surface_push_response(f32, f32, f32);
extern void part_emit_effects_at_nearby_mobys(s32, s32);
extern void part_emit_hero_radial_particles(void);
extern void hero_setup_attached_object_transform(void);
extern void hero_update_height_offset(void);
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
extern void vec_add_offset(s32, s32, f32, f32, f32);
extern s32 math_update_angle_and_blend(s32, s32, s32, f32);
extern f32 ReadPadFloatHistory(s32);
extern void *part_spawn_two_point_effect(s32, s32, f32);
extern s32 path_advance_index(s32, s32, s32, s32);
extern s32 Spline_AdvanceByDistance(s32, s32, s32, s32, s32, f32);
extern s32 find_nearest_path_point(s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void UpdateHeroAimTarget(f32, f32, f32);
extern void hero_update_held_grab(void);
extern s32 shooter_update_ranged_attack(s32);
extern s32 SelectHeroStateAnimation(s32);
extern void hero_exit_vehicle_mode(s32);
extern void hero_slide_along_wall(s32);
extern s32 hero_l20_set_move_state(s32, s32);
extern s32 ref_L00_002BA7D8_00 MACRO_ADDR;
extern void hero_get_offset_vector(f32 *);
/* Runs the hero's state machine once per frame. It picks the code for the current state (walk, jump,
 * swing, swim, hurt and so on) and moves, animates and steers the hero accordingly. */
void hero_l00_update_state_machine(void) {
    Hero *hero_ptr_a;
    s32 index_a;
    s32 count_a;
    f32 scalar1;
    f32 scalar2;
    f32 scalar3;
    f32 speed;
    s32 limit_a;
    s32 *count_ptr;
    Hero *hero_ptr_b;
    f32 vec_a[4] __attribute__((aligned(16)));
    f32 vec_b[4] __attribute__((aligned(16)));
    f32 vec_c[4] __attribute__((aligned(16)));
    f32 vec_d[4] __attribute__((aligned(16)));
    f32 vec_e[4] __attribute__((aligned(16)));
    f32 vec_f[4] __attribute__((aligned(16)));
    f32 vec_g[4] __attribute__((aligned(16)));
    f32 matrix_a[16] __attribute__((aligned(16)));
    f32 vec_h[4] __attribute__((aligned(16)));
    f32 vec_i[4] __attribute__((aligned(16)));
    f32 vec_j[4] __attribute__((aligned(16)));
    f32 stick_turn;
    f32 const_a;
    s32 anim_id_a;
    s32 blend_a;
    f32 const_b;
    void *ptr_a60;
    void* ptr1;
    void* ptr2;
    f32 scalar4;
    void* ptr3;
    s32 value1;
    void* ptr4;
    s32 value2;
    s32 value3;
    void* ptr5;
    s32 value4;
    void* ptr6;
    s32 limit;
    s32 limit2;
    s32 limit3;
    s32 selection_a;
    f32 const_c;
    s32 count_b;

    f32 scalar5;
    f32 scalar6;
    f32 scalar7;
    f32 scalar8;
    f32 scalar9;
    f32 scalar10;
    f32 scalar11;
    s32 value5;
    f32 scalar12;
    s32 value6;
    f32 scalar13;
    f32 scalar14;
    f32 scalar_sp_n;
    f32 scalar15;
    s32 saved_sub_state;
    s32 saved_anim_id;
    s32 flag_a;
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
    f32 scalar159;
    f32 scalar160;
    f32 scalar161;
    f32 scalar162;
    f32 scalar163;
    f32 scalar164;
    f32 scalar165;
    f32 scalar166;
    f32 scalar167;
    f32 scalar168;
    f32 scalar169;
    f32 scalar170;
    f32 scalar171;
    f32 scalar172;
    s16 short_val1;
    s32 value7;
    s16 short_val2;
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
    u16 short_val3;
    u16 short_val4;
    u16 short_val5;
    u32 value81;
    u32 value82;
    u32 value83;
    u32 value84;
    u32 value85;
    u32 value86;
    u32 value87;
    u32 value88;
    u32 value89;
    u32 value90;
    u32 value91;
    u32 value92;
    u8 byte_val1;
    u8 byte_val2;
    u8 byte_val3;
    u8 byte_val4;
    void* ptr9;
    void* ptr10;
    void* ptr11;
    VoicePoolRow *ptr12;
    void* ptr13;
    VoicePoolRow *ptr14;
    VoicePoolRow *ptr15;
    Moby *ptr16;
    VoicePoolRow *ptr17;
    void* ptr18;
    void* ptr19;
    void* ptr20;
    Moby *hero_object;
    Hero *hero_block;
    f32 turn_amount;
    f32 angle_a;
    f32 min_value_a;
    Hero *hero_block_a30;
    void* ptr21;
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
    Moby *ptr44;
    void* ptr45;
    void* ptr46;
    void* ptr47;
    Moby *ptr48;
    Moby *ptr49;
    Moby *ptr50;
    void* ptr51;
    void* ptr52;
    void* ptr53;
    void* ptr54;
    void* ptr55;
    void* ptr56;
    void* ptr57;
    void* ptr58;
    void* ptr59;
    void* ptr60;

    saved_sub_state = g_hero.state.step;
    hero_object = g_hero.moby;
    saved_anim_id = (s32) (hero_object->next_seq);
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
            hero_build_move_impulse(0.5f, 0.033333335f);
        }
        hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        hero_resolve_stick_direction(1.0f, 0);
        value82 = g_hero.state.current;
        if ((value82 == HERO_STATE_LOOK) || (value82 == HERO_STATE_LOOK_WITH_WEAPON)) {
            if (g_hero.hide_hero != 0) {
                (*(VecQuad*)vec_a) = 0;
                vec_a[0] = 1.0f;
                matrix_mul_vec3((s32) g_hero.motion.move_dir, (s32)((VecQuad*)vec_a), (s32)&g_hero_aim_data[0x218]);
                g_hero.motion.move_yaw = ((HeroView *)g_hero_aim_data)->f[0];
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
            if ((g_hero.stick_magnitude > 0.2f) || (byte_val2 = (*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)), (byte_val2 == 0xE)) || (byte_val2 == 0xF)) {
                if (g_hero.state.current == HERO_STATE_CROUCH) {
                    hero_steer_heading(0, 0.002f, 0.07f, 0.1163553f);
                }
                if (math_fabs(g_hero.motion.yaw_rate) > 0.0058177654f) {
                    value11 = g_hero.motion.yaw_rate < 0.0f;
                    value11 += 0xE;
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) != value11) {
                        set_hero_animation(value11, 0, 5.0f);
                    }
                    scalar16 = math_fabs(g_hero.motion.yaw_rate) * 18.093401f;
                    g_hero.anim_speed = scalar16;
                    if (scalar16 < 0.55f) {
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
            value91 = g_hero.state.current;
            g_hero.target_speed = 0.0f;
            if (value91 == HERO_STATE_STOP) {
                scalar119 = g_hero.motion.move_slope + 1.0f;
                if (scalar119 > 1.0f) {
                    scalar119 = 1.0f;
                }
                ptr16 = g_hero.moby;
                scalar145 = scalar119 * 0.0075000003f;
                g_hero.stop_decel = scalar145;
                if ((ptr16->seq) == (ptr16->next_seq)) {
                    scalar140 = g_hero.motion.flat_speed / scalar145;
                    if ((scalar140 > 5.0f) && ((f32) (ptr16->next_frame) < 5.5f)) {
                        AdjustHeroAnimationSpeedForTargetFrame(13.0f, scalar140, 0.5f, -1.0f);
                        if (g_hero.anim_speed > 1.1f) {
                            g_hero.anim_speed = 1.1f;
                        }
                    } else if ((f32) (*(u8*)((s8 *)((char *)g_hero.moby) + 0x41)) > 6.5f) {
                        g_hero.anim_speed = 1.0f;
                    }
                }
            } else if (value91 == HERO_STATE_CROUCH) {
                scalar145 = 0.0075000003f;
                if (g_hero.on_ice_ground != 0) {
                    scalar145 = 0.00047222225f;
                }
            } else {
                scalar145 = 0.004916667f;
            }
            hero_approach_speed(0.0f, scalar145);
            vec_clear_128((s32)g_hero.motion.velocity);
            hero_shrink_vector_by_amount(scalar145);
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
                hero_slide_along_wall(0);
                if (g_hero.air_frames == 0) {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
                } else {
                    hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
                    hero_cancel_velocity_into_wall();
                }
            }
        break;
    case HERO_STATE_FREEZE_IN_WATER:                                      /* switch 1 */
        hero_block = &g_hero;
        if (*(s32 *)((char *)(u8 *)hero_block + 0x7A4) == 0) {
            value28 = CreateMoby(0x52A /* moby class 1322 */);
            *(s32 *)((char *)(u8 *)hero_block + 0x7A4) = value28;
            if (*(s32 *)((char *)(u8 *)hero_block + 0x7A4) != 0) {
            qcopy((u8 *)value28 + 0x10, hero_block->motion.pos);
            qcopy((u8 *)value28 + 0xF0, hero_block->motion.rot);
            (*(s16*)((s8 *)(value28) + 0x32)) = 0x40;
            (*(s8*)((s8 *)(*(s32 *)((char *)(u8 *)hero_block + 0x7A4)) + 0x31)) = 1;
            (*(s8*)((s8 *)(*(s32 *)((char *)(u8 *)hero_block + 0x7A4)) + 0x30)) = 0;
            (*(u8*)((s8 *)(*(s32 *)((char *)(u8 *)hero_block + 0x7A4)) + 0x23)) = 0U;
            value48 = *(s32 *)((char *)(u8 *)hero_block + 0x7A4);
            (*(u16*)((s8 *)(value48) + 0x34)) = (u16) ((*(u16*)((s8 *)(value48) + 0x34)) | 0x800);
            func_002A0F48(*(s32 *)((char *)(u8 *)hero_block + 0x7A4));
            PlayMobySound(0, 0, *(s32 *)((char *)(u8 *)hero_block + 0x7A4));
            }
        }
        if (*(s32 *)((char *)(u8 *)hero_block + 0x7A4) != 0) {
        (*(u8*)((s8 *)(*(s32 *)((char *)(u8 *)hero_block + 0x7A4)) + 0x23)) += FloatToInt(5.0f);
        value50 = *(s32 *)((char *)(u8 *)hero_block + 0x7A4);
        if ((u8) (*(u8*)((s8 *)(value50) + 0x23)) >= 0x81U) {
            (*(u8*)((s8 *)(value50) + 0x23)) = 0x80U;
        }
        value12 = *(s32 *)((char *)(u8 *)hero_block + 0x7A4);
        ptr18 = hero_block->moby;
        qcopy((u8 *)value12 + 0x10, (u8 *)ptr18 + 0x10);
        qcopy((u8 *)value12 + 0xF0, (u8 *)ptr18 + 0xF0);
        func_002A0F48(value12);
        }
        g_hero.motion.velocity[2] = 0.0f;
        func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vec_length_xy((s32)g_hero.motion.velocity) * 0.92f);
        hero_update_height_offset();
        break;
    case HERO_STATE_SWIM:                                      /* switch 1 */
    case HERO_STATE_SWIM_IDLE:                                      /* switch 1 */
    case HERO_STATE_HYDRO_PACK_DASH:                                      /* switch 1 */
        if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if (g_hero.state_timer >= 0x47) {
                (*(u16*)&g_hero_state_machine_word) = 0xFFFF;
            }
            snd_update_slot_object(5, (s32) g_hero.moby, 0xF);
            actuator_play_pattern(0x16);
        } else {
            value21 = g_hero.sound_slots[5];
            if (value21 != -1) {
                ptr17 = VOICE_ROW(value21);
                if (((s32)ptr17->voice.moby) == g_hero.moby) {
                    if ((ptr17->voice.state) != VOICE_FREE) {
                        snd_stop_voice(value21);
                    }
                }
            }
            g_hero.sound_slots[5] = -1;
        }
        if (g_hero.splash_effect_timer != 0) {
            FastDecTimer((s32) &g_hero.splash_effect_timer);
            value13 = (s32) ((u16) g_hero.splash_effect_timer << 0x10) >> 0x12;
            EmitHeroRandomizedMotionEffects((value13 >= 9) ? 8 : value13, 0, 0);
        }
        if ((g_hero.state.current == HERO_STATE_SWIM) && (g_hero.anim_changing == 0)) {
            scalar62 = g_hero.anim_frame;
            if (scalar62 > 0.0f) {
                if (scalar62 < 10.0f) {
                    EmitHeroRandomizedMotionEffects(4, 1, 0);
                }
            }
        }
        if (g_hero.state.current == HERO_STATE_SWIM_IDLE) {
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                value51 = g_hero.state_timer;
                if (value51 < 0xF) {
                    EmitHeroRandomizedMotionEffects(((s32) (0x14 - value51) / 3) + 1, 1, 0);
                }
            }
        }
        value52 = g_hero.state.step;
        if (value52 == 1) {
            if (g_hero.state_timer == value52) {
                part_emit_hero_dust_and_debris(3, 0x10, 0);
                if (g_ripple_surface != 0) {
                    RippleDisturb(g_ripple_surface, g_ripple_surface_data, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, -0.3f);
                }
                g_hero.splash_effect_timer = 0x46;
            }
            value35 = g_hero.swim_enter_frames + 1;
            g_hero.swim_enter_frames = value35;
            if (value35 >= 0x29) {
                g_hero.state.step = 0;
            }
        }
        stick_turn = 0.011635531f;
        stick_turn += (g_pad_state.analog[11] > g_pad_state.analog[10] ? g_pad_state.analog[11] : g_pad_state.analog[10]) * 0.008726647f;
        scalar132 = 0.0f;
        const_c = 0.2f;
        if ((((((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_CROSS | PAD_SQUARE)) == 0x80)) || (g_hero.state.step == 1)) {
            scalar134 = g_pad_state.analog[11] * 1.5f;
            if (scalar134 > 1.0f) {
                scalar134 = 1.0f;
            }
            if (scalar134 < const_c) {
                scalar134 = const_c;
            }
            if (g_pad_state.model != 0x79) {
                value9 = g_hero.swim_square_hold_frames + 1;
                g_hero.swim_cross_hold_frames = 0U;
                scalar134 = ((f32) (s16) value9 * 0.025f) + 0.5f;
                g_hero.swim_square_hold_frames = (u16) value9;
                if (scalar134 > 1.0f) {
                    scalar134 = 1.0f;
                }
            }
            if ((g_hero.state.step == 1) && (scalar134 < 0.35f)) {
                scalar134 = 0.35f;
            }
            scalar132 = scalar134 * 1.361357f;
        } else if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS) {
            scalar133 = g_pad_state.analog[10] * 1.5f;
            if (scalar133 > 1.0f) {
                scalar133 = 1.0f;
            }
            if (scalar133 < const_c) {
                scalar133 = const_c;
            }
            if (g_pad_state.model != 0x79) {
                count_b = g_hero.swim_cross_hold_frames + 1;
                g_hero.swim_square_hold_frames = 0U;
                g_hero.swim_cross_hold_frames = count_b;
                scalar133 = ((f32) (s16) count_b * 0.025f) + 0.5f;
                if (scalar133 > 1.0f) {
                    scalar133 = 1.0f;
                }
            }
            if ((f32) g_hero.underwater_air < 1500.0f) {
                scalar133 = 1.0f;
            }
            scalar132 = scalar133 * -1.361357f;
        } else {
            g_hero.swim_cross_hold_frames = 0U;
            g_hero.swim_square_hold_frames = 0U;
        }
        if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_CROSS) {
            g_hero.jump_button_frames = (u16) (g_hero.jump_button_frames + 1);
            if (g_pad_state.analog[10] > 0.75f) {
                value8 = g_hero.swim_hard_press_frames + 1;
                g_hero.swim_hard_press_frames = value8;
                if ((s16) value8 >= 0x5B) {
                    short_val4 = ((HeroView *)g_progress_statistics)->uh[0x84/2];
                    if (short_val4 <= 0xFFFEU) {
                        ((HeroView *)g_progress_statistics)->uh[0x84/2] = (u16) (short_val4 + 1);
                    }
                }
                value36 = (*(s32*)&g_frame_counter);
                if ((u32) ((HeroView *)g_progress_statistics)->u[0x88/4] < (u32) value36) {
                    ((HeroView *)g_progress_statistics)->u[0x88/4] = (u32) value36;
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
            hero_ptr_b = &g_hero;
            if ((g_frame_l20_counter - *(s32 *)((char *)(u8 *)hero_ptr_b + 0xA54)) < 0x46) {
                (hero_ptr_b->swim_cross_tap_count)++;
            }
            *(s32 *)((char *)(u8 *)hero_ptr_b + 0xA54) = g_frame_l20_counter;
        }
        if ((s16) g_hero.jump_button_frames >= 0x47) {
            g_hero.swim_cross_tap_count = 0;
        }
        if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & PAD_SQUARE) {
            g_hero.swim_cross_tap_count = 0;
        }
        if (g_hero.state.current == HERO_STATE_SWIM_IDLE) {
            scalar132 = 0.0f;
        }
        scalar70 = g_hero.motion.rot[1];
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], scalar132, (s32) ((char *)&g_hero + 0xA28), 0.015f, 0.2f, stick_turn, 0);
        scalar92 = fast_subtract_rotations(g_hero.motion.rot[1], scalar70);
        hero_resolve_stick_direction(1.0f, 0);
        hero_steer_heading(0, 0.007f, 0.08f, 0.087266475f);
        g_hero.swim_yaw_rate = (f32) g_hero.motion.yaw_rate;
        fast_dec_word_timer((s32) &g_hero.swim_enter_timer);
        if (g_hero.state.step == 1) {
            g_hero.target_speed = 0.10000001f;
        } else if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if ((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_R2 | PAD_R1)) {
                g_hero.target_speed = 0.116666675f;
            } else {
                g_hero.target_speed = 0.04666667f;
            }
        } else {
            g_hero.target_speed = 0.050000004f;
        }
        scalar168 = g_hero.stick_magnitude;
        if (((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_CROSS | PAD_SQUARE)) || (g_hero.state.step == 1)) {
            if (scalar168 < 1.0f) {
                scalar168 = 1.0f;
            }
        }
        if (g_hero.stick_magnitude > 0.15f) {
            scalar111 = 0.35f;
            if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
                scalar111 = 0.4f;
            }
            if (scalar168 < scalar111) {
                scalar168 = scalar111;
            }
        }
        if ((g_hero.state.current != HERO_STATE_HYDRO_PACK_DASH) || !((s32) ((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_R2 | PAD_R1))) {
            g_hero.target_speed = (f32) (g_hero.target_speed * scalar168);
        }
        if (fast_dec_word_timer((s32)&g_hero.puff_timer) != 0) {
            hero_block_a30 = &g_hero;
            moby_transform_joint_to_world((s32) g_hero.moby, 4, (s32)((VecQuad*)vec_a));
            (*(VecQuad*)vec_c) = 0;
            vec_c[0] = 0.4f;
            matrix_mul_vec3((s32) ((VecQuad*)vec_c), (s32) ((VecQuad*)vec_c), (s32) g_hero.moby->rot_rows);
            FastVecAdd((s32)((VecQuad*)vec_a), (s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_c));
            qcopy(vec_b, g_hero.motion.displacement);
            vec_scale_to_length((s32) ((VecQuad*)vec_c), (s32) ((VecQuad*)vec_c), 0.025000002f);
            FastVecAdd((s32) ((VecQuad*)vec_b), (s32) ((VecQuad*)vec_b), (s32) ((VecQuad*)vec_c));
            vec_b[2] += 0.033333335f;
            part_spawn_bubble((s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_b), 25200.0f, -1.0f);
            if ((f32) math_random_int_below(0x64) < 40.0f) {
                value58 = 4;
                value62 = 0xB;
            } else {
                value58 = 0x28;
                value62 = 0x5A;
            }
            hero_block_a30->puff_timer = math_random_int_range(value58, value62);
        }
        if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
            if (FastDecTimer((s32) &g_hero.pack_particle_timer) != 0) {
                ptr41 = g_hero.items[3].moby;
                if (ptr41 != 0) {
                    if ((*(s16*)((s8 *)(ptr41) + 0xAA)) == 0x261 /* moby class 609 */) {
                        for (value66 = 0; value66 < 4; value66++) {
                            moby_transform_joint_to_world((s32) ptr41, value66 % 2, (s32)((VecQuad*)vec_a));
                            (*(VecQuad*)vec_c) = 0;
                            vec_c[0] = -0.15f;
                            matrix_mul_vec3((s32) ((VecQuad*)vec_c), (s32) ((VecQuad*)vec_c), (s32) g_hero.moby->rot_rows);
                            FastVecAdd((s32)((VecQuad*)vec_a), (s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_c));
                            vec_a[0] += math_random_float_range(0.0f, 0.03f);
                            vec_a[1] += math_random_float_range(0.0f, 0.03f);
                            vec_a[2] += math_random_float_range(0.0f, 0.03f);
                            qcopy(vec_b, g_hero.motion.displacement);
                            vec_add_offset((s32) ((VecQuad*)vec_b), (s32) ((VecQuad*)vec_b), -0.012500001f, g_hero.motion.rot[2], g_hero.motion.rot[1]);
                            g_hero.pack_particle_timer = FloatToInt((0.116666675f - g_hero.ground_speed) * 42.85714f);
                            part_spawn_bubble((s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_b), math_random_float_range(6300.0f, 9450.0f), -1.0f);
                        }
                    }
                }
            }
            if (g_hero.state.current == HERO_STATE_HYDRO_PACK_DASH) {
                hero_approach_speed(0.003611111f, 0.0022222223f);
            } else {
                goto block_198;
            }
        } else {
block_198:
            hero_approach_speed(0.0019444445f, 0.0011111111f);
        }
        scalar89 = FastAddRotations(-g_hero.motion.rot[1], 0.0f);
        value83 = g_hero.state.current;
        if (value83 == HERO_STATE_HYDRO_PACK_DASH) {
            vec_build_spherical_offset((s32) g_hero.motion.velocity, g_hero.ground_speed, g_hero.motion.rot[2], scalar89);
        } else if (value83 == HERO_STATE_SWIM) {
            scalar135 = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_l20_blend_table, 0x1E) * 5.0f;
            if ((g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) && (g_hero.state_timer < 0xF) && (scalar135 < 0.075f)) {
                scalar135 = 0.075f;
            }
            vec_build_spherical_offset((s32)g_hero.motion.velocity, scalar135, g_hero.motion.rot[2], scalar89);
        } else if (value83 == HERO_STATE_SWIM_IDLE) {
            scalar5 = FastVecLength((s32) g_hero.motion.momentum);
            if (g_hero.state.prev == HERO_STATE_HYDRO_PACK_DASH) {
                ApproachValue((s32) &scalar5, 0.0f, 0.0022222223f);
            } else {
                ApproachValue((s32) &scalar5, 0.0f, 0.0011111111f);
            }
            vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, scalar5);
            qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        }
        hero_slide_along_wall(0);
        scalar90 = g_hero.swim_yaw_rate * FastCos(scalar89) * -7.0f;
        math_approach_with_velocity((s32) g_hero.motion.rot, scalar90, (s32) ((char *)&g_hero + 0xA24), 0.007f, 0.17f, 0.020362178f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        scalar96 = scalar92 * 47.0f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x114/4] = scalar96;
        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = (f32) (scalar90 * 1.5f);
        ((HeroView *)g_hero_l20_state_alias)->f[0x110/4] = (f32) (scalar90 * 1.4f);
        if (scalar96 > 0.8726647f) {
            ((HeroView *)g_hero_l20_state_alias)->f[0x114/4] = 0.8726647f;
        } else if (scalar96 < -0.8726647f) {
            ((HeroView *)g_hero_l20_state_alias)->f[0x114/4] = -0.8726647f;
        }
        scalar63 = scalar92 * 40.0f;
        scalar37 = scalar90 * 1.1f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x364/4] = 0.03f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x368/4] = 0.22f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x324/4] = scalar63;
        ((HeroView *)g_hero_l20_state_alias)->f[0x328/4] = scalar37;
        ((HeroView *)g_hero_l20_state_alias)->f[0x414/4] = 0.03f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x418/4] = 0.22f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x3D4/4] = scalar63;
        ((HeroView *)g_hero_l20_state_alias)->f[0x3D8/4] = scalar37;
        break;
    case HERO_STATE_SWIM_HURT:                                      /* switch 1 */
        value14 = 0xA - ((s32) g_hero.state_timer / 3);
        ptr28 = g_hero.motion.velocity;
        EmitHeroRandomizedMotionEffects((value14 >= 9) ? 8 : value14, 0, 0);
        g_hero.motion.velocity[2] = 0.0f;
        func_L00_002EE4D8((s32) ptr28, (s32) ptr28, vec_length_xy((s32) ptr28) * 0.92f);
        hero_slide_along_wall(0);
        break;
    case HERO_STATE_WATER_SURFACE_HURT:                                      /* switch 1 */
        part_spawn_jittered_after_delay(0xF, 0x1E);
        g_hero.motion.velocity[2] = 0.0f;
        func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, vec_length_xy((s32)g_hero.motion.velocity) * 0.92f);
        hero_slide_along_wall(0);
        hero_update_height_offset();
        break;
    case HERO_STATE_DROWN:                                      /* switch 1 */
    case HERO_STATE_DYING_UNDERWATER:                                      /* switch 1 */
        scalar6 = FastVecLength((s32)g_hero.motion.momentum);
        ApproachValue((s32) &scalar6, 0.0f, 0.0011111111f);
        vec_scale_to_length((s32)g_hero.motion.momentum, (s32)g_hero.motion.momentum, scalar6);
        qcopy(g_hero.motion.velocity, g_hero.motion.momentum);
        if (fast_dec_word_timer((s32) (((void*)((char *)&g_hero + 0x160)) + 0x8D0)) == 2) {
            ptr36 = ((void*)((char *)&g_hero + 0x160)) - 0x160;
            moby_transform_joint_to_world((*(s32*)((s8 *)(ptr36) + 0x2290)), 4, (s32)((VecQuad*)vec_a));
            (*(VecQuad*)vec_c) = 0;
            vec_c[0] = 0.4f;
            matrix_mul_vec3((s32) ((VecQuad*)vec_c), (s32) ((VecQuad*)vec_c), (*(s32*)((s8 *)(ptr36) + 0x2290)) + 0xC0);
            FastVecAdd((s32)((VecQuad*)vec_a), (s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_c));
            qcopy(vec_b, g_hero.motion.displacement);
            vec_scale_to_length((s32) ((VecQuad*)vec_c), (s32) ((VecQuad*)vec_c), 0.025000002f);
            FastVecAdd((s32) ((VecQuad*)vec_b), (s32) ((VecQuad*)vec_b), (s32) ((VecQuad*)vec_c));
            vec_b[2] += 0.033333335f;
            part_spawn_bubble((s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_b), 25200.0f, -1.0f);
            value37 = (*(s32*)((s8 *)(ptr36) + 0x1B8));
            if (value37 < 0x28) {
                limit_a = 5;
                value71 = math_random_int_range(2, limit_a) + ((s32) (*(s32*)((s8 *)(ptr36) + 0x1B8)) / limit_a);
                goto block_224;
            }
            if (value37 >= 0x47) {
                value71 = math_random_int_range(0xA, 0x14);
block_224:
                (*(s32*)((s8 *)(ptr36) + 0xA30)) = value71;
            }
        }
        if (g_hero.water_spring_vel > 0.0f) {
            g_hero.water_spring_vel = 0.0f;
        }
        ApproachValue((s32) &g_hero.water_spring_vel, -0.025000002f, 0.00041666668f);
        g_hero.motion.velocity[2] = (f32) g_hero.water_spring_vel;
        break;
    case HERO_STATE_WATER_SURFACE_MOVE:                                      /* switch 1 */
    case HERO_STATE_WATER_SURFACE_ENTRY:                                      /* switch 1 */
        if (g_hero.state.current == HERO_STATE_WATER_SURFACE_ENTRY) {
            part_spawn_jittered_after_delay(0xF, 0x1E);
        }
        if (g_hero.motion.flat_speed > 0.025000002f) {
            part_emit_hero_trail_spark(4, 0xC);
        }
        if ((g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) && (g_hero.motion.flat_speed > 0.016666668f)) {
            part_emit_hero_side_particles(0, 1);
        }
        if (g_hero.splash_effect_timer != 0) {
            g_hero.splash_effect_timer -= 1;
            value15 = g_hero.splash_effect_timer >> 3;
            EmitHeroRandomizedMotionEffects((value15 >= 7) ? 6 : value15, 0, 0);
        }
        g_hero.anim_speed = 0.6f;
        hero_resolve_stick_direction(0.050000004f, 0);
        if ((g_pad_state.no_direction == 0) && (g_hero.target_speed < 0.025000002f)) {
            g_hero.target_speed = 0.025000002f;
        }
        hero_steer_heading(0, 0.007f, 0.08f, 0.087266475f);
        fast_dec_word_timer((s32)&g_hero.surface_still_timer);
        if (g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) {
            if ((g_pad_state.no_direction != 0) && (g_hero.surface_still_timer != 0)) {
                g_hero.target_speed = 0.050000004f;
            }
            if (math_fabs(g_hero.motion.yaw_error) > 0.78539824f) {
                g_hero.target_speed = 0.0f;
            }
            hero_approach_speed(0.0011111111f, 0.0013888889f);
            scalar81 = g_hero.ground_speed * math_blend_table_entries_by_clock((s32)g_hero_l20_blend_table, 0x1E) * 5.5f;
            g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.motion.rot[2]) * scalar81);
            scalar39 = FastSin(g_hero.motion.rot[2]) * scalar81;
            g_hero.motion.velocity[2] = 0.0f;
            g_hero.motion.velocity[1] = scalar39;
        } else {
            g_hero.ground_speed = 0.0f;
            vec_clear_128((s32)g_hero.motion.velocity);
        }
        if ((g_hero.state.current == HERO_STATE_WATER_SURFACE_MOVE) && (g_hero.anim_changing == 0)) {
            scalar64 = g_hero.anim_frame;
            if ((scalar64 > 0.0f) && (scalar64 < 10.0f)) {
                EmitHeroRandomizedMotionEffects(4, 1, 0);
            }
        }
        hero_shrink_vector_by_amount(0.0011666666f);
        hero_slide_along_wall(0);
        hero_update_height_offset();
        break;
    case HERO_STATE_BIKE_85:                                      /* switch 1 */
        ptr19 = g_hero.ship_moby;
        qcopy(g_hero.motion.pos, (u8 *)ptr19 + 0x10);
        qcopy(g_hero.motion.rot, (u8 *)ptr19 + 0xF0);
        break;
    case HERO_STATE_BIKE_RACE:                                      /* switch 1 */
        FastVecScale((s32)((VecQuad*)vec_a), (s32)g_hero.gravity_dir, -1.0f);
        scalar136 = 0.0f;
        if (g_hero.stick_magnitude > 0.2f) {
            scalar136 = -g_hero.stick_y * 0.75f;
        }
        math_spring_float_to_goal((s32)&g_hero.slip_lean, (s32)&g_hero.slip_lean_vel, scalar136, 0.007f, 0.3f, 0.03f);
        FastVecScale((s32) ((VecQuad*)vec_b), (s32)((u8 *)&g_hero), g_hero.slip_lean);
        FastVecAdd((s32)((VecQuad*)vec_a), (s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_b));
        vec_scale_to_length((s32)((VecQuad*)vec_a), (s32)((VecQuad*)vec_a), 1.0f);
        hero_apply_reference_tilt_rotation((s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_d), 0, 0.025f, 0.4f, 0.0f);
        g_hero.ground_speed = 0.21666668f;
        vec_scale_to_length((s32)g_hero.motion.velocity, (s32)((u8 *)&g_hero), 0.21666668f);
        cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
        vec_clear_128((s32)((VecQuad*)vec_a));
        vec_a[1] = -g_hero.stick_x;
        matrix_mul_vec3((s32)g_hero.motion.move_dir, (s32)((VecQuad*)vec_a), (s32)&g_hero_aim_data[0x218]);
        hero_steer_heading(0, 0.02f, 0.3f, 0.034906592f);
        break;
    case HERO_STATE_WAIT_FOR_ITEM_RELEASE_THEN_IDLE:                                      /* switch 1 */
        anim_id_a = -1;
        blend_a = 0;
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
        if ((anim_id_a != -1) && ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x42)) != 0x36)) {
            set_hero_animation(anim_id_a, 0, (f32) blend_a);
        } else {
            ptr49 = g_hero.moby;
            if (((ptr49->anim_flags) & 2) && ((ptr49->seq) == 0x36)) {
                set_hero_animation(SelectHeroStateAnimation(0), 0, 5.0f);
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
        ptr60 = g_hero.pull_target;
        if (ptr60 != 0) {
            g_hero.motion.move_yaw = fast_arc_tan((*(f32*)((s8 *)(ptr60) + 0x10)) - (hero_object->position[0]), (*(f32*)((s8 *)(ptr60) + 0x14)) - (hero_object->position[1]));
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
            g_hero.motion.move_yaw = fast_arc_tan((*(f32*)((s8 *)(ptr1) + 0x10)) - (hero_object->position[0]), (*(f32*)((s8 *)(ptr1) + 0x14)) - (hero_object->position[1]));
            hero_steer_heading(0, 0.02f, 0.15f, 0.10471977f);
        }
        break;
    case HERO_STATE_GRAPPLE_PULL:                                      /* switch 1 */
        qcopy(vec_a, g_hero.grapple_target->position);
        scalar40 = fast_vec_dist((s32) g_hero.motion.pos, (s32)((VecQuad*)vec_a));
        g_hero.grapple_distance = scalar40;
        g_hero.target_arrival_frames = 60.0f;
        if (g_hero.grapple_pull_speed > 0.0f) {
            g_hero.target_arrival_frames = (f32) (scalar40 / g_hero.motion.full_speed);
        }
        value38 = g_hero.state.step;
        if (value38 == 0) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.45000002f, 0.022222223f);
            ptr45 = g_hero.grapple_target;
            scalar150 = fast_arc_tan((*(f32*)((s8 *)(ptr45) + 0x10)) - (hero_object->position[0]), (*(f32*)((s8 *)(ptr45) + 0x14)) - (hero_object->position[1]));
            if (g_hero.platform_moby != 0) {
                if (FastDiffRots(g_hero.motion.rot[2], scalar150) > 1.5707964f) {
                    scalar150 = FastAddRotations(scalar150, 3.1415927f);
                }
            }
            g_hero.motion.move_yaw = scalar150;
            hero_steer_heading(0, 0.03f, 0.15f, 0.12217307f);
        } else if (value38 == 1) {
            ApproachValue((s32) &g_hero.grapple_pull_speed, 0.0f, 0.011666667f);
        }
        if ((math_solve_quadratic((s32) &scalar7, (s32) &scalar8, -0.0058333334f, g_hero.grapple_pull_speed, 1.9f - g_hero.grapple_distance) > 0) && (scalar7 > 0.0f)) {
            g_hero.target_arrival_frames = scalar7;
            g_hero.state.step = 1;
        }
        g_hero.unk_226 = 3;
        if (g_hero.target_arrival_frames < 20.0f) {
            g_hero.grapple_pull_ending = 1;
        }
        if (g_hero.grapple_pull_ending != 0) {
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, 0.0f, 0.06399541f);
        } else {
            turn_amount = FastAddRotations(-fast_arc_tan(vec_distance_xy((s32) g_hero.motion.pos, (s32)((VecQuad*)vec_a)), vec_a[2] - g_hero.motion.pos[2]), 1.5707965f);
            StepAngleTowardTarget((s32) &g_hero.motion.rot[1], 0, turn_amount, 0.10762865f);
        }
        vec_c[0] = FastCos(FastAddRotations(g_hero.motion.rot[2], -1.5707965f)) * -0.57f;
        scalar41 = FastSin(FastAddRotations(g_hero.motion.rot[2], -1.5707965f)) * -0.57f;
        vec_c[2] = 0;
        vec_c[1] = scalar41;
        FastVecAdd((s32) ((VecQuad*)vec_c), (s32) ((VecQuad*)vec_c), (s32) g_hero.motion.pos);
        FastVecSub((s32) ((VecQuad*)vec_b), (s32) g_hero.grapple_target->position, (s32) ((VecQuad*)vec_c));
        vec_scale_to_length((s32) g_hero.motion.velocity, (s32) ((VecQuad*)vec_b), g_hero.grapple_pull_speed);
        scalar42 = g_hero.target_arrival_frames;
        if (scalar42 < 30.0f) {
            g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - ((30.0f - scalar42) * 0.008055556f));
        }
        break;
    case HERO_STATE_GRAPPLE_HANG:                                      /* switch 1 */
        ApproachValue((s32)&g_hero.tether_radius, g_hero.grapple_target_radius, 0.16666667f);
        qcopy(g_hero.motion.velocity, g_hero.motion.displacement);
        FastVecScale((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.9f);
        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.004166667f);
        qcopy(vec_a, g_hero.grapple_target->position);
        g_hero.grapple_distance = fast_vec_dist((s32)g_hero.motion.pos, (s32)((VecQuad*)vec_a));
        FastVecAdd((s32) ((VecQuad*)vec_b), (s32)g_hero.motion.pos, (s32)g_hero.motion.velocity);
        FastVecSub((s32) ((VecQuad*)vec_d), (s32) ((VecQuad*)vec_b), (s32)((VecQuad*)vec_a));
        vec_scale_to_length((s32) ((VecQuad*)vec_d), (s32) ((VecQuad*)vec_d), g_hero.tether_radius);
        FastVecAdd((s32) ((VecQuad*)vec_c), (s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_d));
        FastVecSub((s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec_c), (s32)g_hero.motion.pos);
        break;
    case HERO_STATE_GRAPPLE_SWING:                                      /* switch 1 */
        if ((g_hero.anim_flags & 2) && ((hero_object->next_seq) == 0x34)) {
            set_hero_animation(0x35, 0xA, 12.0f);
            g_hero.anim_speed = 0.3f;
        }
        ptr50 = g_hero.swing_target_moby;
        scalar95 = g_hero.motion.velocity[2];
        if (ptr50 != 0) {
            ptr46 = (ptr50->pvars);
            if ((ptr46 != 0) && ((*(s32*)((s8 *)(ptr46) + 0x34)) != 0)) {
                scalar151 = (ptr50->rot[2]);
                if (FastDiffRots(scalar151, g_hero.motion.rot[2]) > 90.0f) {
                    scalar151 = FastAddRotations(scalar151, 3.1415927f);
                }
                math_approach_with_velocity((s32) &g_hero.swing_yaw, scalar151, (s32) &g_hero.swing_yaw_vel, 0.02f, 0.3f, 0.0f, 0);
            }
        }
        g_hero.motion.move_yaw = (f32) g_hero.swing_yaw;
        hero_steer_heading(0, 0.02f, 0.3f, 0.078539826f);
        FastVecSub((s32)((VecQuad*)vec_a), (s32) g_hero.swing_target_moby->position, (s32) g_hero.motion.pos);
        vec_scale_to_length((s32)((VecQuad*)vec_a), (s32)((VecQuad*)vec_a), 1.0f);
        if (vec_a[2] < 0.23f) {
            vec_a[2] = 0.23f;
        }
        vec_clear_128((s32) ((VecQuad*)vec_g));
        vec_g[2] = g_hero.motion.rot[2];
        euler_to_matrix((s32) ((VecQuad*)vec_c), (s32) ((VecQuad*)vec_g));
        matrix_from_basis_rows((s32) ((VecQuad*)matrix_a), (s32) ((VecQuad*)vec_c));
        transform_vector((s32)((VecQuad*)vec_a), (s32)((VecQuad*)vec_a), (s32) ((VecQuad*)matrix_a));
        vec_b[0] = -fast_arc_tan(square_root((vec_a[0] * vec_a[0]) + (vec_a[2] * vec_a[2])), vec_a[1]);
        scalar43 = fast_arc_tan(vec_a[2], vec_a[0]);
        vec_b[1] = scalar43;
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], scalar43, (s32) &g_hero.motion.rot_spring_vel[1], 0.04f, 0.2f, 0.15998854f, 0);
        math_approach_with_velocity((s32) g_hero.motion.rot, vec_b[0], (s32) g_hero.motion.rot_spring_vel, 0.04f, 0.2f, 0.15998854f, 0);
        value69 = g_hero.motion.pos[2] < (*(f32*)((s8 *)((char *)g_hero.swing_target_moby) + 0x18));
        if (g_hero.swing_hooked != 0) {
            if ((value69 != 0) && (g_hero.state_timer >= 0x29) && (g_hero.stick_magnitude > 0.25f)) {
                hero_resolve_stick_direction(1.0f, 0);
                scalar152 = g_hero.stick_magnitude * 0.0035f;
                if (scalar152 > 0.083333336f) {
                    scalar152 = 0.083333336f;
                }
                vec_h[0] = FastCos(g_hero.motion.move_yaw) * scalar152;
                scalar44 = FastSin(g_hero.motion.move_yaw) * scalar152;
                ptr9 = g_hero.motion.velocity;
                (*(s32*)&vec_h[2]) = 0;
                vec_h[1] = scalar44;
                FastVecAdd((s32) ptr9, (s32) ptr9, (s32) ((VecQuad*)vec_h));
            }
            if (g_hero.swing_hooked != 0) {
                ptr37 = &g_hero.motion;
                if ((vec_distance_xy((s32) ptr37, (s32) g_hero.swing_target_moby->position) < (g_hero.swing_rest_length * 1.57f)) || (g_hero.ground_distance > 1.5f)) {
                    ptr29 = g_hero.motion.velocity;
                    hero_apply_mode_transform((s32) ptr29, (s32) g_hero.motion.displacement, 0.011111111f);
                    if ((g_hero.swing_entry_push != 0) && (cam_get_view_space_height((s32) ptr29) > 0.0f)) {
                        FastVecSub((s32) ((VecQuad*)vec_h), (s32) ptr37, (s32) g_hero.swing_target_moby->position);
                        hero_apply_mode_transform((s32) ptr29, (s32) ptr29, 0.015833333f);
                    }
                }
                scalar82 = FastVecLength((s32)g_hero.motion.velocity) * 0.00025f;
                FastVecScale((s32) ((VecQuad*)vec_h), (s32)g_hero.motion.velocity, -1.0f);
                vec_scale_to_length((s32) ((VecQuad*)vec_h), (s32) ((VecQuad*)vec_h), scalar82);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec_h));
            }
        }
        ptr47 = g_hero.swing_target_moby;
        if (ptr47 != 0) {
            ptr21 = (*(void**)((s8 *)(ptr47) + 0x68));
            ptr30 = g_hero.motion.velocity;
            if (ptr21 != 0) {
                scalar45 = FastVecLength((s32) ptr30);
                scalar46 = (*(f32*)((s8 *)(ptr21) + 0xC));
                scalar9 = scalar45;
                if (scalar46 < scalar45) {
                    ApproachValue((s32) &scalar9, scalar46, 0.004166667f);
                    vec_scale_to_length((s32) ptr30, (s32) ptr30, scalar9);
                }
            }
        }
        scalar17 = FastAddRotations(g_hero.motion.rot[2], -1.5707965f);
        ptr43 = &g_hero.motion;
        ptr42 = g_hero.motion.velocity;
        vec_j[0] = FastCos(scalar17) * 0.15f;
        scalar18 = FastSin(scalar17) * 0.15f;
        (*(s32*)&vec_j[2]) = 0;
        vec_j[1] = scalar18;
        FastVecAdd((s32) vec_j, (s32) vec_j, (s32) ptr43);
        FastVecAdd((s32) ((VecQuad*)vec_h), (s32) vec_j, (s32) ptr42);
        FastVecSub((s32) ((VecQuad*)vec_i), (s32) ((VecQuad*)vec_h), (s32) g_hero.swing_target_moby->position);
        vec_scale_to_length((s32) ((VecQuad*)vec_i), (s32) ((VecQuad*)vec_i), g_hero.swing_length);
        FastVecAdd((s32) ((VecQuad*)vec_h), (s32) g_hero.swing_target_moby->position, (s32) ((VecQuad*)vec_i));
        FastVecSub((s32) ptr42, (s32) ((VecQuad*)vec_h), (s32) vec_j);
        scalar83 = g_hero.swing_length;
        math_spring_float_to_goal((s32) &g_hero.swing_length, (s32) &g_hero.swing_length_vel, g_hero.swing_rest_length, g_hero.swing_rope_spring_k, g_hero.swing_rope_damping, g_hero.swing_rope_max_speed);
        scalar84 = g_hero.swing_length - scalar83;
        if (g_hero.swing_length < FastVecLength((s32) ((VecQuad*)vec_i))) {
            vec_scale_to_length((s32) ((VecQuad*)vec_i), (s32) ((VecQuad*)vec_i), scalar84);
            FastVecAdd((s32) ptr43, (s32) ptr43, (s32) ((VecQuad*)vec_i));
        }
        if ((g_hero.swing_entry_push != 0) && (value69 != 0)) {
            min_value_a = 0.23333335f;
            scalar19 = vec_length_xy((s32) ptr42);
            scalar10 = scalar19;
            if (scalar19 < min_value_a) {
                math_spring_float_to_goal((s32) &scalar10, (s32) &g_hero.swing_push_speed, min_value_a, 0.047f, 0.3f, 0.0f);
                vec_h[0] = FastCos(g_hero.swing_yaw) * g_hero.swing_push_speed;
                scalar20 = FastSin(g_hero.swing_yaw);
                vec_h[2] = 0.0f;
                vec_h[1] = scalar20 * g_hero.swing_push_speed;
                FastVecAdd((s32) ptr42, (s32) ptr42, (s32) ((VecQuad*)vec_h));
            }
        }
        if ((g_hero.swing_hooked != 0) && (g_hero.air_frames != 0) && (((scalar95 < 0.0f) && (g_hero.motion.velocity[2] > 0.0f)) || (g_hero.swing_anim_dir != 0))) {
            g_hero.swing_entry_push = 0;
            scalar85 = square_root(g_hero.swing_rest_length / g_hero.swing_gravity) * 3.1415927f;
            short_val2 = g_hero.swing_anim_dir;
            if (short_val2 != 0) {
                value72 = short_val2 == 1;
            } else {
                (*(VecQuad*)vec_h) = *(VecQuad *)g_hero.motion.displacement;
                value72 = hero_get_speed_along_forward((s32) ((VecQuad*)vec_h)) > 0.0f;
            }
            if (value72 != 0) {
                if ((hero_object->next_seq) != 0x35) {
                    set_hero_animation(0x35, 6, 17.0f);
                    g_hero.swing_anim_dir = 1;
                } else {
                    ptr48 = g_hero.moby;
                    if ((ptr48->seq) == (ptr48->next_seq)) {
                        AdjustHeroAnimationSpeedForTargetFrame(42.0f, scalar85, 0.5f, -1.0f);
                        g_hero.swing_anim_dir = 0;
                    }
                }
            } else if ((hero_object->next_seq) != 0x35) {
                set_hero_animation(0x35, 0x15, 9.0f);
                g_hero.swing_anim_dir = 2;
            } else {
                ptr44 = g_hero.moby;
                if ((ptr44->seq) == (ptr44->next_seq)) {
                    AdjustHeroAnimationSpeedForTargetFrame(12.0f, scalar85, 0.5f, -1.0f);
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
            value16 = (s32)g_hero.melee_target;
            if (value16 != 0) {
                scalar65 = vec_distance_xy((s32) g_hero.motion.pos, value16 + 0x10);
                value78 = 0;
                if ((g_hero.on_quicksand != 0) || (g_hero.on_deadly_ground != 0) || (g_hero.on_burning_ground != 0)) {
                    value78 = 1;
                }
                if (((scalar65 > 2.0f) && (scalar65 < 5.0f)) || (value78 != 0)) {
                    g_hero.target_speed = 0.075f;
                }
                hero_approach_speed(0.0011111111f, 0.0011111111f);
                g_hero.motion.velocity[0] = (f32) (FastCos(g_hero.motion.rot[2]) * g_hero.ground_speed);
                g_hero.motion.velocity[1] = (f32) (FastSin(g_hero.motion.rot[2]) * g_hero.ground_speed);
            } else {
                hero_approach_speed(0.00055555557f, 0.00055555557f);
                ptr10 = g_hero.motion.velocity;
                cam_set_view_space_vector_length((s32) ptr10, (s32) ptr10, g_hero.ground_speed);
            }
        } else {
            value67 = 0;
            if ((*(s64 *)&g_hero.ground_type & (0xFFFFULL << 40)) || (g_hero.on_deadly_ground != 0) || (g_hero.ground_distance > 4.0f)) {
                value67 = 1;
            }
            value17 = (s32)g_hero.melee_target;
            if (value17 != 0) {
                FastVecSub((s32)((VecQuad*)vec_a), value17 + 0x10, (s32) g_hero.motion.pos);
                scalar21 = cam_get_view_space_vector_length((s32)((VecQuad*)vec_a));
                if (((scalar21 > 2.0f) && (scalar21 < 5.0f)) || (value67 != 0)) {
                    g_hero.target_speed = 0.075f;
                }
                hero_approach_speed(0.0069444445f, 0.0069444445f);
                vec_scale_to_length((s32) ((VecQuad*)vec_b), (s32)((u8 *)&g_hero), g_hero.ground_speed);
                cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, 0.0f);
                FastVecAdd((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, (s32) ((VecQuad*)vec_b));
            } else {
                if ((value67 != 0) && (g_hero.state_timer < 0x46)) {
                    g_hero.target_speed = 0.075f;
                }
                hero_approach_speed(0.004166667f, 0.004166667f);
                cam_set_view_space_vector_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, g_hero.ground_speed);
            }
        }
        if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
            g_hero.motion.move_yaw = g_hero.attack_target_yaw;
            qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
            hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
        } else if (g_hero.anim_frame < 25.0f) {
            hero_l00_select_aim_target(8.0f, 1.0471977f, 1.0471977f);
        }
        scalar66 = g_hero.ground_distance;
        scalar158 = 0.12833333f;
        if (scalar66 > 2.25f) {
            scalar158 = 0.064166665f;
        } else if (scalar66 > 1.8f) {
            scalar158 = 0.08983333f;
        }
        if ((g_hero.anim_changing == 0) && (g_hero.anim_frame > 23.5f) && (g_hero.motion.displacement[2] < 0.0f) && (g_hero.air_frames != 0)) {
            qcopy(vec_a, g_hero.motion.pos);
            hero_apply_mode_transform_reversed((s32)((VecQuad*)vec_a), (s32)((VecQuad*)vec_a), -0.5f);
            vec_scale_to_length((s32) vec_e, (s32)((u8 *)&g_hero), 2.0f);
            make_hit_descriptor((s32) ((VecQuad*)vec_b), (s32) g_hero.moby, 0x10000, 2.0f, (s32) vec_e);
            vec_b[3] = HIT_PUSH_MARK;
            (*(u8*)((u8*)vec_c+9)) = 1;
            (*(u16*)((u8*)vec_c+10)) = 0x47;
            (*(u8*)((u8*)vec_c+8)) = 0;
            coll_process_hit(0.4f, (s32)((VecQuad*)vec_a), 0x10, (s32) g_hero.moby, (s32) ((VecQuad*)vec_b));
        }
        if (math_is_below_plane_within_depth(25.7f) != 0) {
            actuator_play_pattern(0x19);
            g_hero.item_hold_up_timer = 0x32;
            if (g_hero_override_flag != 0) {
                ((HeroView *)g_hero_l20_extra_state)->f[0x180/4] = 0.1f;
                ((HeroView *)g_hero_l20_extra_state)->i[0x188/4] = 0x1E;
                g_hero.charge_hit_timer = 0x23;
                ((HeroView *)g_hero_l20_extra_state)->i[0x16C/4] = 0;
            }
        }
        value39 = g_hero.state_timer;
        limit3 = 0xE;
        if (value39 < 9) {
            ptr22 = g_hero.motion.velocity;
            scalar11 = cam_get_view_space_height((s32) ptr22);
            ApproachValue((s32) &scalar11, scalar158, 0.041666668f);
            cam_set_view_space_height((s32) ptr22, (s32) ptr22, scalar11);
        } else if (value39 > limit3) {
            ptr31 = g_hero.motion.velocity;
            hero_apply_mode_transform((s32) ptr31, (s32) ptr31, 0.036111113f);
            if (cam_get_view_space_height((s32) ptr31) < 0.0f) {
                g_hero.slam_descending = 1.0f;
            }
            scalar153 = -0.6166667f;
            if (g_hero_l20_lock_flag_a != 0) {
                scalar153 = -1.1666667f;
            }
            if (cam_get_view_space_height((s32) ptr31) < scalar153) {
                cam_set_view_space_height((s32) ptr31, (s32) ptr31, scalar153);
            }
        }
        break;
    case HERO_STATE_WRENCH_THROW:                                      /* switch 1 */
    case HERO_STATE_AIMED_ATTACK:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l20_action_table[g_hero.attack_record].w[0x18/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        value60 = (g_hero.state.prev == HERO_STATE_LOOK) && (g_hero.state.prev_timer >= 0x15);
        if (value60 == 0) {
            if ((g_hero.heading_locked != 0) || (g_hero.melee_target != 0)) {
                value68 = 0;
                if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                    ptr23 = g_hero.melee_target_dir;
                    scalar154 = hero_get_direction_angle_delta((s32) ptr23, 0);
                    scalar112 = hero_get_direction_angle_delta((s32) ptr23, 1);
                } else {
                    scalar154 = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                    scalar112 = math_shortest_angle_delta(1, g_hero.attack_target_yaw, g_hero.motion.rot[2]);
                }
                if (scalar112 < 4.3633237f) {
                    value68 = 1;
                }
                if (scalar154 > 0.0f) {
                    g_hero.anim_speed = (f32) (1.0f / (scalar112 + 1.0f));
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
            if ((g_hero.on_ice_ground != 0) && (g_hero.motion.full_speed < 0.033333335f)) {
                {
                    g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(g_hero.motion.rot[2]) * 0.021666666f));
                    g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(g_hero.motion.rot[2]) * 0.021666666f));
                    qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
                }
            }
            if (g_hero.state.current == HERO_STATE_WRENCH_THROW) {
                hero_setup_attached_object_transform();
            }
        }
        if (g_hero.on_ice_ground != 0) {
            if (math_is_below_plane_within_depth(84.0f) != 0) {
                scalar159 = 0.041666668f;
                scalar86 = FastAddRotations(g_hero.motion.rot[2], 3.1415927f);
                if ((*(s32*)&g_pad_pressed_flags) & 8) {
                    scalar159 = 0.050000004f;
                }
                g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(scalar86) * scalar159));
                g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(scalar86) * scalar159));
                qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
            }
            hero_steer_reference_point();
        } else {
            hero_approach_speed(0.010277778f, 0.007777778f);
            hero_compute_push_direction(99999.0f);
            if (g_hero.air_frames != 0) {
                hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
            } else {
                hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
                break;
            }
        }
        break;
    case HERO_STATE_WRENCH_COMBO:                                      /* switch 1 */
        if ((g_hero.anim_changing != 0) || (g_hero.anim_frame < (f32) g_hero_l20_action_table[g_hero.attack_record].w[0x20/4])) {
            *(s8 *)((char *)&g_hero + 0x1239) = 2;
        }
        if (g_hero.on_ice_ground != 0) {
            hero_steer_reference_point();
            break;
        }
        value18 = (s32)g_hero.melee_target;
        g_hero.target_speed = 0.0f;
        ptr38 = (g_hero.attack_record * 0x2C) + (s32)g_hero_l20_action_table;
        if ((value18 != 0) && (g_hero.state_timer < 4)) {
            ptr32 = &g_hero.motion;
            scalar122 = vec_distance_xy(value18 + 0x10, (s32) ptr32);
            if ((*(s32*)&g_hero_l20_lock_flag_a) != 0) {
                scalar122 = fast_vec_dist((s32)g_hero.melee_target + 0x10, (s32) ptr32);
            }
            scalar122 = scalar122 - 0.5f;
            if (scalar122 < 0.0f) {
                scalar122 = 0.0f;
            }
            value40 = (*(s32*)((s8 *)(ptr38) + 4));
            if (value40 == 0) {
                scalar113 = 0.75f;
                scalar160 = 0.8f;
                scalar165 = 4.0f;
            } else if (value40 == 1) {
                scalar113 = 0.6f;
                scalar160 = 1.7f;
                scalar165 = 4.0f;
            } else {
                scalar113 = 1.3f;
                scalar160 = 1.7f;
                scalar165 = 1.9f;
            }
            scalar87 = scalar122 - scalar113;
            if (math_fabs(scalar87) < (scalar160 + 3.0f)) {
                scalar124 = scalar87 * 1.1111112f;
                if (scalar165 < scalar124) {
                    scalar124 = scalar165;
                }
                if (scalar124 > 1.0f) {
                    g_hero.speed_scale = scalar124;
                }
            }
        }
        value41 = (*(s32*)((s8 *)(ptr38) + 4));
        switch (value41) {
        case 0:
            if (g_hero.anim_frame < 18.0f) {
                g_hero.target_speed = g_hero.speed_scale * 0.07333334f;
            }
            break;
        case 1:
            scalar67 = g_hero.anim_frame;
            if ((g_hero.anim_changing != 0) || (scalar67 < 9.0f)) {
                if (scalar67 > 8.0f) {
                    g_hero.target_speed = g_hero.speed_scale * 0.050000004f;
                } else if (scalar67 > 7.0f) {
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
            scalar114 = hero_get_direction_angle_delta((s32)g_hero.melee_target_dir, 0);
        } else {
            scalar114 = fast_subtract_rotations(g_hero.attack_target_yaw, g_hero.motion.rot[2]);
        }
        scalar68 = math_fabs(scalar114);
        if (((*(s32*)((s8 *)(ptr38) + 4)) == 1) && (scalar114 > 0.0f)) {
            g_hero.anim_speed = (f32) (1.0f / (scalar68 + 1.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.attack_target_yaw;
        qcopy(g_hero.motion.move_dir, g_hero.melee_target_dir);
        hero_steer_heading(0, 0.05f, 0.2f, 0.2821616f);
    } else {
        value79 = 1;
        if (((*(s32*)((s8 *)(ptr38) + 4)) == 1) && (g_hero.anim_changing == 0) && (g_hero.anim_frame > 7.0f)) {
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
        if ((*(s32*)&g_hero_l20_lock_flag_a) != 0) {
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
        limit = 0xA;
        limit2 = 0x12;
        value42 = g_hero.state_timer;
        g_hero.target_speed = 0.0f;
        if (value42 > limit) {
            if (value42 < 0x12) {
                g_hero.target_speed = 0.3f;
            }
        }
        if ((g_hero.state_timer == 8) && (g_hero.motion.platform_speed < 0.33333334f)) {
            ptr24 = (char *)&g_hero + 0x18E0;
            level_init_pending_slot((s32) g_hero.moby, (s32) ptr24);
            level_append_record_to_table((s32) ptr24, 0x30, 2, 0.0f);
            level_append_record_to_table((s32) ptr24, 0x17, 4, 0.0f);
            level_append_record_to_table((s32) ptr24, 0xC, 6, 0.0f);
        }
        selection_a = (g_hero.state_timer > limit2) ? 5 : 0;
        moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), selection_a);
        if (g_hero.on_ice_ground != 0) {
            value43 = g_hero.state_timer;
            if ((value43 > limit) && (value43 < 0x11) && (g_hero.motion.forward_speed < 0.14166668f)) {
                g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(g_hero.motion.rot[2]) * 0.020000001f));
                g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(g_hero.motion.rot[2]) * 0.020000001f));
                qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
            }
            hero_steer_reference_point();
        } else {
            if (g_hero.state_timer > limit) {
                hero_approach_speed(0.05277778f, 0.025f);
            }
            if (g_hero.heading_locked != 0) {
                hero_compute_push_direction(g_hero.attack_target_yaw);
            } else {
                hero_compute_push_direction(99999.0f);
            }
        }
        if (g_hero.state.current == HERO_STATE_WALLOPER_ATTACK) {
            value44 = g_hero.state_timer;
            if ((value44 > limit) && (value44 < 0x16)) {
                ptr39 = g_hero.items[0].moby;
                if (ptr39 != 0) {
                    ptr33 = &g_hero.motion;
                    vec_d[0] = 2.0f * FastCos(g_hero.motion.rot[2]);
                    vec_d[1] = 2.0f * FastSin(g_hero.motion.rot[2]);
                    vec_d[2] = 1.3f;
                    make_hit_descriptor((s32)((VecQuad*)vec_a), (s32) g_hero.moby, 0x30000, 3.0f, (s32) ((VecQuad*)vec_d));
                    (*(u8*)((u8*)vec_b+9)) = 3;
                    vec_a[3] = HIT_PUSH_MARK;
                    (*(u8*)((u8*)vec_b+8)) = 0;
                    scalar93 = g_hero.motion.rot[2];
                    (*(u16*)((u8*)vec_b+10)) = (*(u16*)((s8 *)(ptr39) + 0xAA));
                    vec_e[0] = FastCos(scalar93) * 0.8f;
                    scalar22 = FastSin(scalar93) * 0.8f;
                    vec_e[2] = 0.55f;
                    vec_e[1] = scalar22;
                    FastVecAdd((s32) vec_e, (s32) vec_e, (s32) ptr33);
                    part_emit_effects_at_nearby_mobys((s32) ptr39, coll_process_hit(0.8f, (s32) vec_e, 0, (s32) ptr39, (s32)((VecQuad*)vec_a)));
                    scalar93 = FastAddRotations(g_hero.motion.rot[2], -0.8726647f);
                    vec_e[0] = FastCos(scalar93) * 0.8f;
                    scalar24 = FastSin(scalar93) * 0.8f;
                    vec_e[2] = 0.55f;
                    vec_e[1] = scalar24;
                    FastVecAdd((s32) vec_e, (s32) vec_e, (s32) ptr33);
                    part_emit_effects_at_nearby_mobys((s32) ptr39, coll_process_hit(0.8f, (s32) vec_e, 0, (s32) g_hero.moby, (s32)((VecQuad*)vec_a)));
                    scalar93 = FastAddRotations(g_hero.motion.rot[2], 0.8726647f);
                    vec_e[0] = FastCos(scalar93) * 0.8f;
                    scalar26 = FastSin(scalar93) * 0.8f;
                    vec_e[2] = 0.55f;
                    vec_e[1] = scalar26;
                    FastVecAdd((s32) vec_e, (s32) vec_e, (s32) ptr33);
                    part_emit_effects_at_nearby_mobys((s32) ptr39, coll_process_hit(0.8f, (s32) vec_e, 0, (s32) ptr39, (s32)((VecQuad*)vec_a)));
                }
            }
        }
        if (g_hero.state_timer >= 0xB) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        hero_slide_along_wall(1);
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
        value55 = 0;
        if ((g_hero.in_water != 0) && (g_hero.water_depth < 0.25f)) {
            value55 = 1;
        }
        if ((g_hero.wading != 0) || (value55 != 0)) {
            if (g_hero.motion.flat_speed > 0.016666668f) {
                part_emit_hero_side_particles(0, 2);
            }
            if (g_hero.motion.flat_speed > 0.008333334f) {
                part_emit_hero_trail_spark(2, 4);
            }
            EmitHeroRandomizedMotionEffects(5, 2, 0);
        }
        if (g_hero.locked_on == 0) {
            if (g_hero.motion.flat_speed < 0.028333336f) {
                g_hero.run_turning = 1U;
                if ((math_fabs(g_hero.motion.yaw_error) > 2.0943954f) && (g_hero.stick_magnitude == 1.0f)) {
                    g_hero.run_quick_turn = 1U;
                }
            }
            scalar88 = ReadPadFloatHistory(1);
            if ((FastDiffRots(scalar88, ReadPadFloatHistory(7)) > 1.9198624f) && (math_fabs(g_hero.motion.yaw_error) > 1.2217306f) && (g_hero.stick_magnitude == 1.0f)) {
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
            hero_update_target_speed();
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
            ptr_a60 = g_hero.move_impulse;
            hero_build_move_impulse(0.7f, 0.0f);
            (*(VecQuad*)vec_a) = *(VecQuad *)g_hero.move_impulse;
            scalar69 = g_hero.target_speed + hero_get_speed_along_forward((s32)((VecQuad*)vec_a));
            g_hero.target_speed = scalar69;
            if (scalar69 < 0.011666667f) {
                g_hero.target_speed = 0.011666667f;
            }
            vec_clear_128((s32) ptr_a60);
        }
        scalar155 = 1.0f;
        if (g_hero.locked_on != 0) {
            hero_update_turn_from_anim();
        } else {
            g_hero.lock_yaw = (f32) g_hero.motion.rot[2];
            qcopy(g_hero.items[6].lock_dir, g_hero.rot_matrix);
            if ((g_hero.state.step == 1) && (g_hero.run_quick_turn == 0) && (g_hero.item_anim_held == 0)) {
                hero_steer_heading(0, 0.02f, 0.17f, 0.16580631f);
            } else {
                scalar97 = math_fabs(g_hero.motion.yaw_error);
                if (((g_hero.stick_magnitude < 0.9f) || ((g_hero.item_anim_held != 0) && (g_hero.run_quick_turn == 0))) && (scalar97 > 0.78539824f)) {
                    scalar155 = 0.0f;
                }
                hero_set_turn_rates();
            }
        }
        hero_apply_mode_pose_offsets();
        UpdateHeroLeanAndSwayParameters();
        if (g_hero.run_quick_turn != 0) {
            scalar169 = 0.09916667f - (math_fabs(g_hero.motion.yaw_error) * 0.029178405f);
            if (scalar169 < 0.0f) {
                scalar169 = 0.0f;
            }
            if (scalar169 < g_hero.target_speed) {
                g_hero.target_speed = scalar169;
            }
        }
        const_b = scalar155 * 0.005f;
        scalar156 = 0.0055555557f;
        if (g_hero.run_quick_turn != 0) {
            scalar141 = 2.617994f - g_hero.motion.yaw_error;
            if (scalar141 > 1.0f) {
                scalar141 = 1.0f;
            }
            if (scalar141 < 0.2f) {
                scalar141 = 0.2f;
            }
            scalar156 = 0.004722222f;
            g_hero.target_speed = (f32) (g_hero.target_speed * scalar141);
        }
        scalar98 = math_fabs(g_hero.motion.yaw_error);
        if ((g_hero.stick_magnitude < 0.75f) && (scalar98 > 0.6108653f)) {
            scalar142 = 1.0f - (scalar98 * 0.4f);
            if (scalar142 < 0.0f) {
                scalar142 = 0.0f;
            }
            g_hero.target_speed = (f32) (g_hero.target_speed * scalar142);
        }
        hero_approach_speed(const_b, scalar156);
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
        hero_slide_along_wall(1);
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
        pad_clamp_stick_to_unit_range((s32)((VecQuad*)vec_a), (s32) ((char *)&g_hero + 0x9F0), 0.17f);
        scalar161 = (g_hero.stick_magnitude * 0.020362178f) * vec_a[0];
        if ((*(s32*)&g_hero_l20_lock_flag_a) == 0) {
            if (g_hero.state_timer < 0x3C) {
                scalar161 *= 0.1f;
                g_hero.target_speed = 0.5f;
            }
        }
        if (g_hero.stick_magnitude > 0.2f) {
            hero_rotate_matrix(0.0f, 0.0f, scalar161);
        }
        hero_approach_speed(0.027777778f, 0.004166667f);
        hero_compute_push_direction(99999.0f);
        if ((*(s32*)&g_hero_l20_lock_flag_a) != 0) {
            qcopy(vec_b, g_hero.ground_point);
            hero_apply_mode_transform_reversed((s32) ((VecQuad*)vec_b), (s32) ((VecQuad*)vec_b), 0.17f);
            vec_spring_to_target((s32) g_hero.motion.pos, (s32) ((VecQuad*)vec_b), (s32) ((char *)&g_hero + 0xA00), 0.04f, 0.3f, 0.125f);
        } else {
            math_spring_float_to_goal((s32) &g_hero.motion.pos[2], (s32) ((char *)&g_hero + 0xA00), g_hero.ground_z + 0.17f, 0.04f, 0.3f, 0.125f);
        }
        FastVecScale((s32) ((VecQuad*)vec_b), (s32)g_hero.motion.displacement, 3.0f);
        FastVecAdd((s32) ((VecQuad*)vec_b), (s32) ((VecQuad*)vec_b), (s32)g_hero.motion.body_center);
        value29 = coll_process_hit(0.57f, (s32) ((VecQuad*)vec_b), 0, (s32) g_hero.moby, 0);
        if (value29 != 0) {
            FastVecScale((s32) ((VecQuad*)vec_c), (s32)g_hero.motion.displacement, 7.0f);
            for (value64 = 0; value64 < value29; value64++) {
                if (moby_is_in_special_class_range(((s32 *)g_special_moby_table)[value64]) != 0) {
                    moby_queue_hit(((s32 *)g_special_moby_table)[value64], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)vec_c), 1.0f);
                }
            }
        }
        cam_set_limits_first(0.017f, 0.3f);
        cam_set_limits_third(0.025f, 0.3f);
        cam_set_limits_fourth(0.03f, 0.27f);
        scalar170 = scalar161 * 27.0f;
        if (scalar170 > 1.7f) {
            scalar170 = 1.7f;
        } else if (scalar170 < -1.7f) {
            scalar170 = -1.7f;
        }
        scalar27 = scalar170 * 0.5f;
        ((HeroView *)g_hero_l20_state_alias)->f[0x60/4] = (f32) -scalar170;
        ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = scalar27;
        ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = scalar27;
        break;
    case HERO_STATE_ICE_RUN:                                      /* switch 1 */
        hero_steer_reference_point();
        cam_set_limits_first(0.04f, 0.2f);
        cam_set_limits_second(0.04f, 0.2f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        byte_val3 = (hero_object->next_seq);
        if (byte_val3 == 0x37) {
            scalar115 = 1.4f;
            scalar157 = g_hero.motion.yaw_error;
            if ((scalar157 > 1.4f) || (scalar115 = -1.4f, (scalar157 < -1.4f))) {
                scalar157 = scalar115;
            }
            ((HeroView *)g_hero_l20_state_alias)->f[0x60/4] = (f32) (scalar157 * -0.14f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = (f32) (scalar157 * 0.3f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x1C0/4] = (f32) (scalar157 * -0.22f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = (f32) (scalar157 * 0.4f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x274/4] = (f32) (math_fabs(scalar157) * -0.09f);
            ((HeroView *)g_hero_l20_state_alias)->f[0x270/4] = (f32) (math_fabs(scalar157) * 0.08f);
        } else if (byte_val3 == 0x66) {
            scalar94 = FastAddRotations(fast_subtract_rotations(fast_arc_tan(g_hero.motion.displacement[0], g_hero.motion.displacement[1]), g_hero.motion.rot[2]), 3.1415927f);
            scalar162 = g_hero.motion.flat_speed * 6.9813175f;
            if (scalar162 > 0.43633235f) {
                scalar162 = 0.43633235f;
            }
            scalar71 = FastCos(scalar94) * scalar162;
            scalar28 = -FastSin(scalar94);
            ((HeroView *)g_hero_l20_state_alias)->f[0x114/4] = scalar71;
            ((HeroView *)g_hero_l20_state_alias)->f[0x110/4] = (f32) (scalar28 * scalar162);
        }
        if (g_hero.air_frames != 0) {
            scalar125 = 0.0069444445f;
            hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) g_hero.motion.displacement, scalar125);
        } else {
            g_hero.motion.velocity[2] = 0.0f;
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.041666668f);
            break;
        }
        break;
    case HERO_STATE_SLIDE:                                      /* switch 1 */
        value45 = (*(s32*)&g_current_map_index);
        if (value45 == 0) {
            snd_update_slot_object(2, (s32) g_hero.moby, 0x13);
            value74 = g_current_map_index;
        } else {
            if (value45 != 1) {
                snd_update_slot_object(2, (s32) g_hero.moby, 6);
            }
            value74 = (*(s32*)&g_current_map_index);
        }
        if ((u32) value74 < 2U) {
            EmitHeroRandomizedMotionEffects(4, 2, 1);
        } else {
            EmitHeroRandomizedMotionEffects(4, 2, 0);
            vec_a[0] = g_hero.motion.pos[0] + math_random_float_range(-0.25f, 0.25f);
            vec_a[1] = g_hero.motion.pos[1] + math_random_float_range(-0.25f, 0.25f);
            vec_a[2] = g_hero.motion.pos[2] + math_random_float_range(-0.1f, 0.4f);
            FastVecScale((s32) ((VecQuad*)vec_b), (s32) g_hero.motion.displacement, 0.9f);
            vec_b[0] += math_random_float_range(-0.011666667f, 0.011666667f);
            vec_b[1] += math_random_float_range(-0.011666667f, 0.011666667f);
            vec_b[2] = M2C_BITWISE(f32, vec_b[2]) + math_random_float_range(0.016666668f, 0.033333335f);
            part_spawn_two_point_effect((s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_b), math_random_float_range(37800.0f, 75600.0f));
        }
        g_hero.motion.move_yaw = (f32) g_hero.slide_yaw;
        scalar72 = g_hero.motion.rot[2];
        hero_steer_heading(0, 0.033f, 0.3f, 0.069813184f);
        scalar163 = FastDiffRots(g_hero.motion.rot[2], scalar72);
        vec_clear_128((s32) g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.0019444445f);
        scalar29 = g_hero.motion.displacement[2] - 0.013888889f;
        g_hero.motion.velocity[2] = scalar29;
        if (scalar29 > -0.011111111f) {
            g_hero.motion.velocity[2] = -0.011111111f;
        }
        if (scalar163 > 0.023271061f) {
            scalar163 = 0.023271061f;
        }
        scalar73 = scalar163 * 9.0f;
        math_approach_with_velocity((s32) g_hero.motion.rot, scalar73 * 0.5f, (s32) &g_hero.roll_spring_velocity, 0.007f, 0.17f, 0.020362178f, 0);
        math_approach_with_velocity((s32) &g_hero.motion.rot[1], -g_hero.slide_pitch, (s32) &g_hero.slide_pitch_vel, 0.035f, 0.3f, 0.031997707f, 0);
        cam_set_limits_second(0.009f, 0.22f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = (f32) (scalar73 * 2.1f);
        ((HeroView *)g_hero_l20_state_alias)->f[0x110/4] = (f32) (scalar73 * 3.5f);
        break;
    case HERO_STATE_GRIND:                                      /* switch 1 */
    case HERO_STATE_GRIND_JUMP:                                      /* switch 1 */
    case HERO_STATE_GRIND_RAIL_TRANSFER:                                      /* switch 1 */
    case HERO_STATE_GRIND_ATTACK:                                      /* switch 1 */
    case HERO_STATE_GRIND_HURT:                                      /* switch 1 */
        value84 = g_hero.state.current;
        if (((u32) (value84 - 0x28) >= 2U) && (value84 != HERO_STATE_GRIND_HURT)) {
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
        value85 = g_hero.state.current;
        if ((value85 == HERO_STATE_GRIND) || (value85 == HERO_STATE_GRIND_ATTACK)) {
            qcopy(vec_a, g_hero.motion.pos);
            scalar74 = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(0.0f, 0.52359885f));
            scalar91 = math_random_float_range(0.06666667f, 0.116666675f);
            vec_b[0] = FastCos(scalar74) * scalar91;
            scalar30 = FastSin(scalar74) * scalar91;
            vec_b[2] = 0.0f;
            vec_b[1] = scalar30;
            vec_b[2] = math_random_float_range(0.050000004f, 0.083333336f);
            vec_b[3] = -0.008333334f;
            part_spawn_white_flash((s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_b), 0, -1.0f);
        }
        ptr20 = (void *)g_hero.items[0].item_id;
        flag_a = 0;
        value27 = ((&g_item_l20_record_table[g_item_slot_to_record[(s32)ptr20]])->hold_type != 0);
        if ((s32)ptr20 == 0xD) {
            value27 = 0;
        }
        if (value27 != 0) {
            flag_a = g_hero.item_anim_held != 0;
        }
        ptr34 = &g_hero.motion;
        find_nearest_path_point((s32)g_hero.rail_spline, (s32) ptr34, (s32) g_hero.rail_point, (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, 999.0f, 2.0f, 2.5f);
        if (g_hero.rail_switching != 0) {
            find_nearest_path_point((s32)g_hero.transfer_from_spline, (s32) ptr34, (s32) g_hero.prev_rail_point, (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, 999.0f, 2.0f, 2.5f);
        }
        value63 = 0;
        if (g_hero.ground_distance > 1.0699999f) {
            value86 = g_hero.state.current;
            if ((value86 != HERO_STATE_GRIND_JUMP) && (value86 != HERO_STATE_GRIND_HURT) && (g_hero.rail_switching == 0)) {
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
            ptr51 = ((void*)((char *)&g_hero + 0xF0)) - 0xF0;
            if ((u32) ((*(s32*)((s8 *)(ptr51) + 0x2294)) - 0x28) < 2U) {
                ApplyHeroGravityAndJumpMotion();
            } else {
                (*(f32*)((s8 *)(ptr51) + 0xF8)) = (f32) ((*(f32*)((s8 *)(ptr51) + 0xF8)) - 0.0061111115f);
            }
        } else {
            scalar54 = (f32) g_hero.grind_direction;
            scalar146 = g_hero.grind_speed * scalar54;
            if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                scalar146 = g_hero.grind_recoil_speed * scalar54;
            }
            Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32)((VecQuad*)vec_a), (s32) &g_hero.rail_segment, (s32) &g_hero.rail_seg_frac, g_hero.rail_spline_loops, scalar146);
            if (g_hero.rail_switching != 0) {
                Spline_AdvanceByDistance((s32)g_hero.transfer_from_spline, (s32) ((VecQuad*)vec_b), (s32) &g_hero.prev_rail_segment, (s32) &g_hero.prev_rail_seg_frac, g_hero.transfer_from_loops, scalar146);
            }
            if (g_hero.control_mode_timer >= 0x5B) {
                scalar75 = g_hero.motion.full_speed * 30.0f;
                qcopy(vec_c, g_hero.motion.pos);
                value5 = g_hero.rail_segment;
                scalar12 = g_hero.rail_seg_frac;
                value25 = Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)vec_c), (s32) &value5, (s32) &scalar12, g_hero.rail_spline_loops, scalar75);
                qcopy(vec_d, g_hero.motion.pos);
                value5 = g_hero.rail_segment;
                scalar12 = g_hero.rail_seg_frac;
                if ((((value25 | Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)vec_d), (s32) &value5, (s32) &scalar12, g_hero.rail_spline_loops, scalar75 + 0.1f)) == 0) || (g_hero.rail_spline_loops != 0)) && (g_hero.state.current == HERO_STATE_GRIND)) {
                    scalar147 = fast_subtract_rotations(g_hero.rail_dir_yaw, fast_arc_tan(vec_d[0] - vec_c[0], vec_d[1] - vec_c[1])) * 0.47f;
                    if (scalar147 > 0.78539824f) {
                        scalar147 = 0.78539824f;
                    }
                    if (scalar147 < -0.78539824f) {
                        scalar147 = -0.78539824f;
                    }
                    cam_set_limits_first(0.03f, 0.2f);
                    if (g_hero.grind_anim_variant != 0) {
                        (*(f32*)&g_hero_l20_signed_scalar) = -scalar147;
                    } else {
                        (*(f32*)&g_hero_l20_signed_scalar) = scalar147;
                    }
                }
            }
            value87 = g_hero.state.current;
            if ((value87 != HERO_STATE_GRIND_JUMP) && (value87 != HERO_STATE_GRIND_HURT) && (value87 != HERO_STATE_GRIND_RAIL_TRANSFER)) {
                (*(f32*)&g_hero_speed_blend_value) = fast_arc_tan(vec_length_xy((s32) g_hero.motion.displacement), g_hero.motion.displacement[2]);
            }
            if (value27 != 0) {
                const_a = 0.3f;
                cam_set_limits_fourth(0.017f, const_a);
                cam_set_limits_second(0.027f, const_a);
                cam_set_limits_third(0.027f, const_a);
                value19 = (s32)g_hero.grind_look_moby;
                if (value19 != 0) {
                    FastVecSub((s32) ((VecQuad*)vec_c), value19 + 0x10, (s32) g_hero.motion.pos);
                    matrix_mul_vec3((s32) ((VecQuad*)vec_c), (s32) ((VecQuad*)vec_c), (s32) g_hero.inv_rot_matrix);
                    scalar47 = fast_arc_tan(vec_c[0], vec_c[1]);
                    if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x42)) == 0x31) {
                        scalar47 = fast_subtract_rotations(scalar47, 1.5707965f);
                        scalar143 = 0.2f;
                    } else {
                        scalar47 = fast_subtract_rotations(scalar47, -1.5707965f);
                        scalar143 = 0.5f;
                    }
                    ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = (f32) (scalar47 * scalar143);
                    ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = (f32) (scalar47 * const_a);
                } else {
                    byte_val1 = (*(u8*)((s8 *)((char *)g_hero.moby) + 0x43));
                    if (byte_val1 == 0x31) {
                        scalar164 = 0.58823526f;
                        scalar117 = FastAddRotations(-0.8203048f, g_hero.rail_lean);
                        scalar148 = 0.73303837f;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = scalar117;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = FastAddRotations(scalar148, g_hero.rail_lean * scalar164);
                        ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = FastAddRotations(scalar148, g_hero.rail_lean * scalar164);
                    } else if (byte_val1 == 0x48) {
                        scalar164 = 0.5f;
                        scalar117 = FastAddRotations(0.13962635f, g_hero.rail_lean);
                        scalar148 = -0.06981318f;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = scalar117;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = FastAddRotations(scalar148, g_hero.rail_lean * scalar164);
                        ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = FastAddRotations(scalar148, g_hero.rail_lean * scalar164);
                    } else if (byte_val1 == 0x47) {
                        scalar164 = 0.58823526f;
                        scalar117 = FastAddRotations(-0.8203048f, g_hero.rail_lean);
                        scalar148 = 0.73303837f;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x278/4] = scalar117;
                        ((HeroView *)g_hero_l20_state_alias)->f[0x118/4] = FastAddRotations(scalar148, g_hero.rail_lean * scalar164);
                        ((HeroView *)g_hero_l20_state_alias)->f[0x1C8/4] = FastAddRotations(scalar148, g_hero.rail_lean * scalar164);
                    }
                }
            }
            value32 = path_advance_index((s32)g_hero.rail_spline, g_hero.rail_segment, g_hero.grind_direction, g_hero.rail_spline_loops);
            FastVecSub((s32) ((VecQuad*)vec_c), (s32) &((VecQuad *)g_hero.rail_spline)[value32 + 1], (s32)((VecQuad*)vec_a));
            if (FastVecLength((s32) ((VecQuad*)vec_c)) < 0.001f) {
                if (g_hero.rail_segment == value32) {
                    g_hero.rail_off_frames = 1;
                } else {
                    goto block_807;
                }
            } else {
                g_hero.rail_dir_yaw = fast_arc_tan(vec_c[0], vec_c[1]);
                g_hero.rail_pitch = fast_arc_tan(vec_length_xy((s32) ((VecQuad*)vec_c)), M2C_BITWISE(f32, vec_c[2]));
block_807:
                g_hero.motion.move_yaw = FastAddRotations(g_hero.rail_dir_yaw, g_hero.grind_yaw_offset);
                hero_steer_heading(0, 0.015f, 0.15f, 0.10471977f);
                value88 = g_hero.state.current;
                if ((((u32) (value88 - 0x28) < 2U) && (g_hero.frames_since_landing == 0)) || (value88 == HERO_STATE_GRIND_HURT)) {
                    if (g_hero.rail_gap_jump != 0) {
                        scalar34 = fast_arc_tan(g_hero.jump_target_pos[0] - g_hero.motion.pos[0], g_hero.jump_target_pos[1] - g_hero.motion.pos[1]);
                        if (FastDiffRots(g_hero.motion.rot[2], scalar34) < 1.5707965f) {
                            g_hero.motion.move_yaw = scalar34;
                            hero_steer_heading(0, 0.04f, 0.2f, 0.10471977f);
                        }
                    }
                    if ((g_hero.rail_switching != 0) && (g_hero.rail_transfer_frames < 0x31)) {
                        FastVecSub((s32) ((VecQuad*)vec_c), (s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_b));
                        value33 = g_hero.rail_transfer_frames + 1;
                        g_hero.rail_transfer_frames = value33;
                        FastVecScale((s32) ((VecQuad*)vec_c), (s32) ((VecQuad*)vec_c), (f32) value33 * 0.020833334f);
                        scalar76 = (f32) (g_hero.rail_transfer_frames - 1) * 0.020833334f;
                        FastVecSub((s32) ((VecQuad*)vec_d), (s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_b));
                        FastVecScale((s32) ((VecQuad*)vec_d), (s32) ((VecQuad*)vec_d), scalar76);
                        g_hero.motion.pos[2] = (f32) (g_hero.motion.pos[2] + (M2C_BITWISE(f32, vec_c[2]) - vec_d[2]));
                        FastVecAdd((s32) ((VecQuad*)vec_d), (s32) ((VecQuad*)vec_b), (s32) ((VecQuad*)vec_c));
                        FastVecSub((s32) ((VecQuad*)vec_c), (s32) ((VecQuad*)vec_d), (s32) g_hero.motion.pos);
                        g_hero.motion.velocity[0] = vec_c[0];
                        g_hero.motion.velocity[1] = vec_c[1];
                        FastVecSub((s32) ((VecQuad*)vec_c), (s32)((VecQuad*)vec_a), (s32) g_hero.rail_point);
                        scalar100 = g_hero.rail_point[2];
                        scalar55 = g_hero.motion.pos[2] + M2C_BITWISE(f32, vec_c[2]);
                        g_hero.motion.pos[2] = scalar55;
                        if (scalar55 < scalar100) {
                            if (g_hero.rail_transfer_frames < 0x31) {
                                if (scalar55 < scalar100) {
                                    g_hero.motion.pos[2] = scalar100;
                                }
                            }
                        }
                    } else {
                        FastVecSub((s32) ((VecQuad*)vec_c), (s32)((VecQuad*)vec_a), (s32)g_hero.rail_point);
                        g_hero.motion.velocity[0] = vec_c[0];
                        g_hero.motion.velocity[1] = vec_c[1];
                        g_hero.motion.pos[2] = (f32) (g_hero.motion.pos[2] + M2C_BITWISE(f32, vec_c[2]));
                        FastVecSub((s32) ((VecQuad*)vec_d), (s32)g_hero.rail_point, (s32)g_hero.motion.pos);
                        vec_d[2] = 0.0f;
                        if (FastVecLength((s32) ((VecQuad*)vec_d)) > 0.016666668f) {
                            vec_scale_to_length((s32) ((VecQuad*)vec_d), (s32) ((VecQuad*)vec_d), 0.016666668f);
                        }
                        g_hero.motion.pos[0] = (f32) (g_hero.motion.pos[0] + vec_d[0]);
                        g_hero.motion.pos[1] = (f32) (g_hero.motion.pos[1] + vec_d[1]);
                    }
                    if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
                        g_hero.motion.velocity[2] = (f32) (g_hero.motion.velocity[2] - 0.006388889f);
                    } else {
                        ApplyHeroGravityAndJumpMotion();
                    }
                } else {
                    g_hero.rail_switching = 0;
                    scalar118 = 0.0f;
                    if ((g_hero.stick_magnitude > 0.2f) && (flag_a != 0)) {
                        hero_resolve_stick_direction(1.0f, 0);
                        scalar118 = fast_subtract_rotations(g_hero.motion.move_yaw, g_hero.rail_dir_yaw);
                        if (scalar118 > 0.78539824f) {
                            scalar118 = 0.78539824f;
                        } else if (scalar118 < -0.78539824f) {
                            scalar118 = -0.78539824f;
                        }
                    }
                    math_approach_with_velocity((s32)&g_hero.rail_lean, scalar118, (s32)&g_hero.grind_lean_vel, 0.015f, 0.3f, 0.0f, 0);
                    ApproachValue((s32)&g_hero.grind_base_speed, 0.20000002f, 0.004166667f);
                    value6 = g_hero.rail_segment;
                    scalar13 = g_hero.rail_seg_frac;
                    qcopy(vec_c, g_hero.motion.pos);
                    Spline_AdvanceByDistance((s32)g_hero.rail_spline, (s32) ((VecQuad*)vec_c), (s32) &value6, (s32) &scalar13, g_hero.rail_spline_loops, 0.3f);
                    scalar31 = fast_arc_tan(vec_distance_xy((s32)g_hero.rail_point, (s32) ((VecQuad*)vec_c)), M2C_BITWISE(f32, vec_c[2]) - g_hero.rail_point[2]);
                    if (scalar31 > 0.0f) {
                        scalar126 = scalar31 * -0.07957746f;
                        if (scalar31 > 0.26179942f) {
                            g_hero.grind_pose = 0;
                        } else if ((scalar31 < 0.13962635f) && (g_hero.grind_pose == 0)) {
                            g_hero.grind_pose = -1;
                        }
                    } else {
                        scalar126 = -scalar31 * 0.38197184f;
                        if (scalar31 < -0.19198623f) {
                            g_hero.grind_pose = 1;
                        } else if ((scalar31 > -0.122173056f) && (g_hero.grind_pose == 1)) {
                            g_hero.grind_pose = -1;
                        }
                    }
                    if (g_hero.grind_slope_speed < scalar126) {
                        ApproachValue((s32) &g_hero.grind_slope_speed, scalar126, 0.0022222223f);
                    } else {
                        ApproachValue((s32) &g_hero.grind_slope_speed, scalar126, 0.00055555557f);
                    }
                    if (g_hero.grind_slope_speed > 0.20000002f) {
                        g_hero.grind_slope_speed = 0.20000002f;
                    }
                    if (g_hero.grind_slope_speed < -0.041666668f) {
                        g_hero.grind_slope_speed = -0.041666668f;
                    }
                    scalar32 = g_hero.grind_base_speed + g_hero.grind_slope_speed;
                    g_hero.grind_speed = scalar32;
                    if (scalar32 < 0.0f) {
                        g_hero.grind_speed = 0.0f;
                    }
                    ptr25 = g_hero.rail_point;
                    FastVecSub((s32) g_hero.motion.velocity, (s32)((VecQuad*)vec_a), (s32) ptr25);
                    ptr40 = &g_hero.motion;
                    FastVecSub((s32) ((VecQuad*)vec_c), (s32) ptr25, (s32) ptr40);
                    scalar14 = -FastVecLength((s32) ((VecQuad*)vec_c));
                    math_spring_float_to_goal((s32) &scalar14, (s32) &g_hero.rail_pull_speed, 0.0f, 0.03f, 0.3f, 0.116666675f);
                    scalar33 = FastVecLength((s32) ((VecQuad*)vec_c));
                    if (scalar33 < g_hero.rail_pull_speed) {
                        g_hero.rail_pull_speed = scalar33;
                    }
                    scalar48 = g_hero.rail_pull_speed;
                    if (scalar48 < scalar33) {
                        vec_scale_to_length((s32) ((VecQuad*)vec_c), (s32) ((VecQuad*)vec_c), scalar48);
                    }
                    FastVecAdd((s32) ptr40, (s32) ptr40, (s32) ((VecQuad*)vec_c));
                    scalar103 = g_hero.motion.pos[2];
                    scalar99 = g_hero.rail_point[2];
                    if (scalar103 < scalar99) {
                        if (g_hero.ground_distance < 1.0f) {
                            if (scalar103 < scalar99) {
                                g_hero.motion.pos[2] = scalar99;
                            }
                        }
                    }
                }
                if (g_hero.state.current == HERO_STATE_GRIND_ATTACK) {
                    if (g_hero.state_timer < 0x14) {
                        scalar35 = FastAddRotations(g_hero.rail_dir_yaw, math_random_signed_float_range(0.3490659f, 0.6108653f));
                        vec_f[0] = FastCos(scalar35);
                        vec_f[1] = FastSin(scalar35);
                        vec_f[2] = 0.0f;
                        make_hit_descriptor((s32) ((VecQuad*)vec_c), (s32) g_hero.moby, 0x10000, 1.0f, (s32) vec_f);
                        qcopy(vec_g, g_hero.motion.pos);
                        vec_g[2] += 0.6f;
                        coll_process_hit(1.0f, (s32) ((VecQuad*)vec_g), 0x10, (s32) g_hero.moby, (s32) ((VecQuad*)vec_c));
                    }
                }
            }
        }
        break;
    case HERO_STATE_ZIPLINE:                                      /* switch 1 */
        hero_get_offset_vector(vec_a);
        hero_ptr_a = &g_hero;
        if ((*(u8*)((s8 *)((char *)hero_ptr_a->moby) + 0x43)) == 0x5F) {
            snd_update_slot_object(0, (s32) g_hero.moby, 0);
            if (ref_L00_002BA7D8_00 & 1) {
                qcopy(vec_b, vec_a);
                FastVecScale((s32) ((VecQuad*)vec_c), (s32) g_hero.motion.displacement, 0.4f);
                scalar1 = FastAddRotations(g_hero.grab_rail_yaw, math_random_signed_float_range(0.0f, 0.52359885f));
                scalar2 = math_random_float_range(0.0f, 0.06666667f);
                vec_c[0] += FastCos(scalar1) * scalar2;
                vec_c[1] += FastSin(scalar1) * scalar2;
                vec_c[2] = math_random_float_range(0.050000004f, 0.083333336f);
                vec_c[3] = -0.009722223f;
                part_spawn_white_flash((s32) ((VecQuad*)vec_b), (s32) ((VecQuad*)vec_c), 0, -1.0f);
            }
        }
        find_nearest_path_point((s32)g_hero.zipline_spline, (s32) ((VecQuad*)vec_a), (s32) g_hero.grab_rail_point, (s32) &g_hero.zipline_segment, (s32) &g_hero.zipline_seg_frac, g_hero.zipline_loops, 999.0f, 8.0f, 2.5f);
        count_a = g_hero.zipline_end_frames;
        if (count_a != 0) {
            qcopy(g_hero.motion.velocity, g_hero.motion.resolved_velocity);
            g_hero.zipline_end_frames = count_a + 1;
            g_hero.motion.velocity[2] = g_hero.motion.velocity[2] - 0.0061111115f;
        } else {
            scalar3 = g_hero.zipline_speed;
            /* retail evaluates the float (fifth) argument first */
            ((s32 (*)(s32, s32, s32, s32, f32, s32))Spline_AdvanceByDistance)((s32)g_hero.zipline_spline, (s32) ((VecQuad*)vec_b), (s32) &g_hero.zipline_segment, (s32) &g_hero.zipline_seg_frac, scalar3, g_hero.zipline_loops);
            index_a = path_advance_index((s32)g_hero.zipline_spline, g_hero.zipline_segment, 1, g_hero.zipline_loops);
            FastVecSub((s32) ((VecQuad*)vec_c), (s32)((u8 *)g_hero.zipline_spline + (index_a * 16 + 0x10)), (s32) ((VecQuad*)vec_b));
            if (FastVecLength((s32) ((VecQuad*)vec_c)) < 0.001f) {
                if (g_hero.zipline_segment == index_a) {
                    g_hero.zipline_end_frames = 1;
                    break;
                }
            } else {
                g_hero.grab_rail_yaw = fast_arc_tan(vec_c[0], vec_c[1]);
                g_hero.zipline_pitch = fast_arc_tan(vec_length_xy((s32) ((VecQuad*)vec_c)), vec_c[2]);
            }
            g_hero.motion.move_yaw = g_hero.grab_rail_yaw;
            hero_steer_heading(0, 0.018f, 0.2f, 0.10762865f);
            ApproachValue((s32) &g_hero.zipline_speed, 0.23333335f, 0.0025f);
            FastVecSub((s32) g_hero.motion.velocity, (s32) ((VecQuad*)vec_b), (s32) g_hero.grab_rail_point);
            FastVecSub((s32) ((VecQuad*)vec_c), (s32) g_hero.grab_rail_point, (s32) ((VecQuad*)vec_a));
            scalar_sp_n = -FastVecLength((s32) ((VecQuad*)vec_c));
            math_spring_float_to_goal((s32) &scalar_sp_n, (s32) &g_hero.zipline_pull_speed, 0.0f, 0.05f, 0.3f, 0.16666667f);
            scalar3 = FastVecLength((s32) ((VecQuad*)vec_c));
            if (scalar3 < g_hero.zipline_pull_speed) {
                g_hero.zipline_pull_speed = scalar3;
            }
            if (g_hero.zipline_pull_speed < scalar3) {
                vec_scale_to_length((s32) ((VecQuad*)vec_c), (s32) ((VecQuad*)vec_c), g_hero.zipline_pull_speed);
            }
            FastVecAdd((s32) g_hero.motion.pos, (s32) g_hero.motion.pos, (s32) ((VecQuad*)vec_c));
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
        FastVecSub((s32) ((VecQuad*)vec_g), (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        vec_clear_128((s32)g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_LEDGE_SHIMMY_POSITIVE_YAW) {
            FastVecCross((s32) vec_e, (s32)g_hero.gravity_dir, (s32) ((VecQuad*)vec_g));
        } else {
            FastVecCross((s32) vec_e, (s32) ((VecQuad*)vec_g), (s32)g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) vec_e, (s32) vec_e, 0.2f);
        FastVecAdd((s32) vec_f, (s32)g_hero.motion.pos, (s32) vec_e);
        if ((hero_find_ledge_grab((s32)&g_hero.motion, (s32)g_hero.motion.rot, 0) != 0) && (hero_find_ledge_grab((s32) vec_f, (s32)g_hero.motion.rot, (s32)((VecQuad*)vec_a)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)vec_a), (s32)g_hero.motion.pos);
            value76 = FloatToInt(g_hero.anim_frame) * 4;
            value80 = (s32)g_hero_state_machine_bytes;
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, *(f32*)(value76 + value80) * 0.5f);
        }
        break;
    case HERO_STATE_SLIP:                                      /* switch 1 */
        g_hero.motion.move_yaw = g_hero.downhill_yaw;
        g_hero.target_speed = 0.09166667f;
        ApproachHeroVelocity(0.0069444445f);
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.005f);
        break;
    case HERO_STATE_FALL:                                       /* switch 1 */
    case HERO_STATE_GRAPPLE_SWING_FALL:                                      /* switch 1 */
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) {
            scalar127 = 0.0f;
            if (g_hero.ground_distance > 4.0f) {
                scalar127 = 0.43633235f;
            }
            qcopy(vec_a, g_hero.motion.rot);
            math_approach_with_velocity((s32) &vec_a[1], scalar127, (s32) &g_hero.motion.rot_spring_vel[1], 0.02f, 0.3f, 0.043633237f, 0);
            math_approach_with_velocity((s32)((VecQuad*)vec_a), 0.0f, (s32) g_hero.motion.rot_spring_vel, 0.02f, 0.3f, 0.043633237f, 0);
            hero_start_pose_offset(g_hero.motion.rot_spring_vel[0], g_hero.motion.rot_spring_vel[1], 0.0f);
            if (g_hero.ground_distance > 1.0f) {
                g_hero.state.step = 1;
            }
        }
        hero_update_target_speed();
        if (g_hero.move_lock_timer == 0) {
            hero_update_airborne_steering();
        }
        ptr59 = g_hero.motion.velocity;
        hero_apply_mode_pose_offsets();
        hero_build_move_impulse(0.7f, 0.0f);
        hero_apply_mode_transform((s32) ptr59, (s32) ptr59, g_hero.fall_state_gravity);
        if (cam_get_view_space_height((s32) ptr59) < -0.8333334f) {
            cam_set_view_space_height((s32) ptr59, (s32) ptr59, -0.8333334f);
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
        angle_a = (f32) math_lerp_int(0x2D0, 0xB4, g_hero.levitator_power * 0.02f) * 0.00029088825f;
        gauge_popup_show(2, math_update_angle_and_blend((s32) ((char *)&g_hero + 0x5A0), 0x60FFFFFF, 0x40FFC0A0, angle_a), 0, 1.0f - (g_hero.levitator_power * 0.02f));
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
        scalar49 = cam_get_view_space_height((s32)g_hero.motion.velocity);
        if ((g_hero.levitator_power > 25.0f) && (g_hero.levitator_low_frames < 0x5A) && (scalar49 < 0.0f) && (scalar101 = g_hero.ground_distance, (scalar101 < 1.2f))) {
            scalar105 = (scalar101 - 0.25f) * 1.0526315f;
            g_hero.levitator_low_frames = (s16) ((u16) g_hero.levitator_low_frames + 1);
            if (scalar105 < 0.0f) {
                scalar105 = 0.0f;
            }
            cam_set_view_space_height((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, scalar49 * scalar105);
            if (g_hero.ground_distance < 0.25f) {
                math_spring_float_to_goal((s32)&g_hero.motion.pos[2], (s32)&g_hero.levitator_power_vel, g_hero.ground_z + 0.25f, 0.027f, 0.3f, 0.083333336f);
            }
        } else if (scalar49 > 0.0f) {
            g_hero.levitator_low_frames = 0;
        }
        (*(f32*)&g_camera_l20_view_height) = cam_get_view_space_height((s32)g_hero.motion.velocity);
        hero_apply_mode_pose_offsets();
        hero_resolve_stick_direction(g_hero.stick_magnitude * 0.20000002f, 0);
        if (g_hero.stick_magnitude < 0.2f) {
            g_hero.motion.move_yaw = (f32) g_hero.motion.rot[2];
        }
        hero_steer_heading(0, 0.027f, 0.3f, g_hero.stick_magnitude * 0.087266475f);
        scalar128 = 0.0013888889f;
        if (g_hero.stick_magnitude < 0.2f) {
            scalar128 = 0.00055555557f;
        }
        ApproachHeroVelocity(scalar128);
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
        scalar166 = 0.050000004f;
        if (g_hero.items[3].item_id == ITEM_THRUSTER_PACK) {
            scalar166 = 0.083333336f;
        }
        scalar167 = 0.72f;
        scalar56 = g_hero.glide_boost;
        if (g_hero.hover_active != 0) {
            scalar166 = 0.12833333f;
            scalar167 = 0.98640007f;
        }
        if (scalar56 != 0.0f) {
            scalar167 = scalar56;
        }
        ptr26 = g_hero.motion.velocity;
        scalar15 = cam_get_view_space_height((s32) ptr26);
        hero_resolve_stick_direction(scalar166, 0);
        hero_steer_heading(0, 0.025f, 0.3f, 0.20943955f);
        hero_approach_speed(0.004166667f, 0.0019444445f);
        hero_compute_push_direction(99999.0f);
        hero_apply_mode_pose_offsets();
        cam_project_vector_onto_view_plane((s32) ptr26, (s32) ptr26);
        math_spring_float_to_goal((s32) &scalar15, (s32) ((char *)&g_hero + 0xA98), -scalar166 * scalar167, 0.025f, 0.3f, 0.28333336f);
        hero_apply_mode_transform((s32) ptr26, (s32) ptr26, -scalar15);
        scalar50 = g_hero.motion.pos[2];
        if (scalar50 < g_hero.smoothed_ground_z) {
            ApproachValue((s32) &g_hero.smoothed_ground_z, scalar50, 0.06666667f);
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
        if (g_hero.state.current == HERO_STATE_WATER_JUMP) {
            if (g_hero.state_timer == 0x14) {
                part_emit_hero_dust_and_debris(3, 0x10, 1);
                if (g_ripple_surface != 0) {
                    RippleDisturb(g_ripple_surface, g_ripple_surface_data, 0, g_hero.motion.pos[0], g_hero.motion.pos[1], 0.4f, 0.35f);
                }
            }
            scalar57 = g_hero.anim_frame;
            if ((scalar57 >= 4.0f) && (scalar57 <= 7.0f)) {
                EmitHeroRandomizedMotionEffects(7, 0, 0);
            }
        }
        short_val1 = g_hero.takeoff_frame;
        value20 = g_hero.state_timer;
        if (value20 == short_val1) {
            qcopy(g_hero.fall_look_point, g_hero.motion.pos);
        }
        if ((g_hero.frames_since_landing != 0) || ((value20 < short_val1) && (value89 = g_hero.state.current, (value89 != HERO_STATE_HIGH_JUMP)) && (value89 != HERO_STATE_PACK_LONG_JUMP) && (value89 != HERO_STATE_JUMP_12) && (value89 != HERO_STATE_WALL_JUMP) && (value89 != HERO_STATE_LEDGE_JUMP) && (value89 != HERO_STATE_JUMP_137) && (value89 != HERO_STATE_CLANK_LEDGE_JUMP))) {
            if (g_hero.jump_from_ice != 0) {
                hero_steer_reference_point();
                if ((g_hero.state.current == HERO_STATE_PACK_JUMP) && (g_hero.state_timer < 0xA) && (g_hero.motion.forward_speed < 0.116666675f)) {
                    g_hero.motion.velocity[0] = (f32) (g_hero.motion.velocity[0] + (FastCos(g_hero.motion.rot[2]) * 0.011666667f));
                    g_hero.motion.velocity[1] = (f32) (g_hero.motion.velocity[1] + (FastSin(g_hero.motion.rot[2]) * 0.011666667f));
                    qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.velocity);
                }
            } else {
                hero_steer_heading(0, 0.015f, 0.2f, 0.2501639f);
                scalar77 = g_hero.ground_speed;
                if ((u8) g_hero.frames_since_landing >= 2U) {
                    g_hero.ground_speed = (f32) (scalar77 * 0.4f);
                }
                if (g_hero.locked_on != 0) {
                    hero_compute_push_direction(g_hero.lock_yaw);
                } else {
                    hero_compute_push_direction(99999.0f);
                }
                g_hero.ground_speed = scalar77;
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
                    qcopy(vec_a, g_hero.motion.pos);
                    cam_offset_point_in_view_space((s32)((VecQuad*)vec_a), (s32)((VecQuad*)vec_a), 0.5f);
                    cam_offset_point_by_side_direction((s32) ((VecQuad*)vec_b), (s32)((VecQuad*)vec_a), 0.95f);
                    if (CollLine((s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_b), 4, (s32) g_hero.moby, 0) != 0) {
                        g_hero.jump_blocked_ahead = 1;
                    }
                }
            }
        } else {
            hero_update_airborne_steering();
            if (g_hero.state.current == HERO_STATE_WATER_JUMP) {
                ptr27 = g_hero.motion.velocity;
                scalar106 = vec_length_xy((s32) ptr27);
                if (scalar106 > 0.06166667f) {
                    scalar106 = 0.06166667f;
                }
                vec_set_length_xy((s32) ptr27, (s32) ptr27, scalar106);
            }
        }
        scalar58 = g_hero.ground_z;
        scalar102 = g_hero.smoothed_ground_z;
        if (scalar102 < scalar58) {
            scalar36 = scalar102 + 0.10000001f;
            g_hero.smoothed_ground_z = scalar36;
            if (scalar58 < scalar36) {
                g_hero.smoothed_ground_z = scalar58;
            }
        }
        scalar59 = g_hero.motion.pos[2];
        if (scalar59 < g_hero.smoothed_ground_z) {
            g_hero.smoothed_ground_z = scalar59;
        }
        if ((g_hero.takeoff_frame < g_hero.state_timer) && (cam_get_view_space_height((s32) g_hero.motion.velocity) < 0.001f) && ((g_hero.velocity_keys_active == 0) || (g_hero.state_timer > g_hero.velocity_keys_end_frame)) && ((g_hero.state.current != HERO_STATE_DOUBLE_JUMP) || (g_hero.state_timer >= 0x12))) {
            scalar60 = g_hero.fall_gravity;
            g_hero.past_jump_apex = 1U;
            if (scalar60 != 0.0f) {
                g_hero.jump_gravity = scalar60;
            }
        }
        if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
            hero_apply_mode_pose_offsets();
        }
        if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            UpdateHeroMotionResponseParameters();
        }
        value90 = g_hero.state.current;
        if ((value90 == HERO_STATE_PACK_LONG_JUMP) || (value90 == HERO_STATE_THRUSTER_JUMP)) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xD) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
            moby_update_transform_history_followers((s32) ((char *)&g_hero + 0x18E0), (g_hero.state_timer < 0xE) ? 0 : 2);
        }
        if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
            if (g_hero.state_timer >= 9) {
                if (g_hero.anim_frame < 28.0f) {
                    hero_build_relative_point((s32)((VecQuad*)vec_a), 1, 0.8f, 0.0f, 0.3f);
                    value34 = coll_process_hit(0.9f, (s32)((VecQuad*)vec_a), 0, (s32) g_hero.moby, 0);
                    if (value34 != 0) {
                        FastVecScale((s32) ((VecQuad*)vec_b), (s32) g_hero.motion.displacement, 7.0f);
                        for (value65 = 0; value65 < value34; value65++) {
                            if (moby_is_in_special_class_range(((s32 *)g_special_moby_table)[value65]) != 0) {
                                moby_queue_hit(((s32 *)g_special_moby_table)[value65], (s32) g_hero.moby, 0x10000, (s32) &g_hero.motion, (s32) ((VecQuad*)vec_b), 1.0f);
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
        scalar149 = cam_get_view_space_vector_length((s32)g_hero.motion.velocity);
        scalar107 = 0.0011111111f;
        if ((g_hero.air_frames == 0) && (g_hero.state_timer >= 0xB)) {
            scalar107 = 0.0027777778f;
        }
        scalar149 = scalar149 - scalar107;
        if (scalar149 < 0.0f) {
            scalar149 = 0.0f;
        }
        if (g_hero.on_magnet_ground != 0) {
            hero_try_surface_push_response(3.7f, 0.0f, 0.35f);
        }
        ptr58 = g_hero.motion.velocity;
        cam_set_view_space_vector_length((s32) ptr58, (s32) ptr58, scalar149);
        hero_apply_mode_transform((s32) ptr58, (s32) ptr58, 0.004f);
        break;
    case HERO_STATE_SURFACE_HURT:                                      /* switch 1 */
        qzero(g_drive_velocity_view);
        g_hero.motion.velocity[2] = -0.38333336f;
        break;
    case HERO_STATE_APPROACH_TARGET_POSE:                                      /* switch 1 */
        FastVecSub((s32)((VecQuad*)vec_a), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        g_hero.motion.move_yaw = fast_arc_tan(vec_a[0], vec_a[1]);
        scalar38 = vec_length_xy((s32)((VecQuad*)vec_a));
        if (scalar38 > 0.2f) {
            hero_ptr_b = &g_hero;
            hero_ptr_b->stick_magnitude = 1.0f;
            g_hero.motion.move_yaw = fast_arc_tan(vec_a[0], vec_a[1]);
            g_hero.target_speed = scalar38;
            if (scalar38 < g_hero_l20_speed_params[0][2]) {
                g_hero.target_speed = g_hero_l20_speed_params[0][1] * 0.016666668f;
            } else {
                g_hero.target_speed = g_hero_l20_speed_params[1][1] * 0.016666668f;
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
            hero_slide_along_wall(1);
        }
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.displacement, 0.0069444445f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
        break;
    case HERO_STATE_BRAKE_AT_TARGET_POSITION:                                      /* switch 1 */
        FastVecSub((s32)((VecQuad*)vec_a), (s32)g_hero.target_pose, (s32)g_hero.motion.pos);
        if (FastVecDot((s32)((VecQuad*)vec_a), (s32)g_hero.motion.momentum) < 0.0f) {
            vec_clear_128((s32)g_hero.motion.momentum);
        }
        vec_clear_128((s32)g_hero.motion.velocity);
        hero_shrink_vector_by_amount(0.0075000003f);
        hero_slide_along_wall(0);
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
    case HERO_STATE_QUICKSAND_STUCK:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        if (((f32) g_hero.sink_jump_count * 0.5f) < (g_hero.sink_surface_z - g_hero.motion.pos[2])) {
            g_hero.motion.velocity[2] = -0.004166667f;
        } else {
            g_hero.motion.velocity[2] = -0.016666668f;
        }
        break;
    case HERO_STATE_BURN_DEATH:                                      /* switch 1 */
        part_emit_hero_radial_particles();
        /* fallthrough */
    case HERO_STATE_DEADLY_GROUND_SINK:                                      /* switch 1 */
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
        hero_slide_along_wall(0);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
            hero_cancel_velocity_into_wall();
            break;
        }
        hero_apply_mode_transform((s32) (g_hero.motion.velocity), (s32) (g_hero.motion.velocity), 0.015000001f);
        break;
    case HERO_STATE_CLANK_ATTACK:                                      /* switch 1 */
        g_hero.target_speed = 0.0f;
        ptr52 = (s32) &g_hero_l20_action_table[g_hero.attack_record];
        value10 = (*(s32*)((s8 *)(ptr52) + 4));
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
            scalar61 = g_hero.anim_frame;
            if ((f32) (*(s32*)((s8 *)(ptr52) + 0x1C)) <= scalar61) {
                if (scalar61 <= (f32) (*(s32*)((s8 *)(ptr52) + 0x20))) {
                    value26 = (((*(s32*)((s8 *)(ptr52) + 4)) ^ 1) == 0) ? 0 : 2;
                    moby_transform_joint_to_world((s32) g_hero.moby, value26, (s32) ((VecQuad*)vec_b));
                    moby_transform_joint_to_world((s32) g_hero.moby, value26 | 1, (s32) ((VecQuad*)vec_c));
                    FastVecAdd((s32)((VecQuad*)vec_a), (s32) ((VecQuad*)vec_b), (s32) ((VecQuad*)vec_c));
                    FastVecScale((s32)((VecQuad*)vec_a), (s32)((VecQuad*)vec_a), 0.5f);
                    coll_sweep_from_object((s32) g_hero.moby, (s32)((VecQuad*)vec_a), 0x10000, 0.25f, 1.0f, 1.0f, 0, 1, 0);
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
        ApproachHeroVelocity(0.0069444445f);
        scalar4 = 0.005f;
        ptr3 = g_hero.motion.resolved_velocity_z;
        hero_apply_mode_transform((s32)g_hero.motion.velocity, (s32) ptr3, scalar4);
        break;
    case HERO_STATE_CLANK_FALL:                                      /* switch 1 */
        hero_resolve_stick_direction(0.050000004f, 0);
        if (g_hero.move_lock_timer == 0) {
            hero_update_airborne_steering();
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
        scalar138 = 0.16580631f;
        scalar130 = 0.033f;
        if (g_hero.run_quick_turn != 0) {
            scalar138 = 0.19489513f;
            scalar130 = 0.037f;
        }
        hero_steer_heading(0, scalar130, 0.15f, scalar138);
        hero_approach_speed(0.005f, 0.0055555557f);
        if (g_hero.motion.flat_speed < 0.011666667f) {
            g_hero.run_turning = 1U;
            if ((math_fabs(g_hero.motion.yaw_error) > 1.7453294f) && (g_hero.stick_magnitude > 0.8f)) {
                g_hero.run_quick_turn = 1U;
            }
        }
        scalar79 = ReadPadFloatHistory(0);
        if ((FastDiffRots(scalar79, ReadPadFloatHistory(2)) > 2.617994f) && (math_fabs(g_hero.motion.yaw_error) > 1.2217306f) && (g_hero.stick_magnitude > 0.8f)) {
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
                scalar171 = 0.050000004f - (math_fabs(g_hero.motion.yaw_error) * 0.02122066f);
                if (scalar171 < 0.0f) {
                    scalar171 = 0.0f;
                }
                if (scalar171 < g_hero.target_speed) {
                    g_hero.target_speed = scalar171;
                }
            }
        }
        if (g_hero.run_turning != 0) {
            hero_compute_push_direction(g_hero.motion.move_yaw);
        } else {
            hero_compute_push_direction(99999.0f);
        }
        hero_slide_along_wall(1);
        if (g_hero.air_frames != 0) {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.resolved_velocity_z, 0.0069444445f);
            hero_cancel_velocity_into_wall();
        } else {
            hero_apply_mode_transform((s32) g_hero.motion.velocity, (s32) g_hero.motion.velocity, 0.015000001f);
        }
        break;
    case HERO_STATE_CLANK_HURT:                                      /* switch 1 */
        scalar51 = vec_length_xy((s32)g_hero.motion.velocity);
        if (g_hero.air_frames != 0) {
            scalar51 = scalar51 * 0.99f;
        } else {
            scalar51 = scalar51 * 0.92f;
        }
        func_L00_002EE4D8((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, scalar51);
        ptr53 = ((void*)((char *)&g_hero + 0xF0)) - 0xF0;
        (*(s32*)((s8 *)(ptr53) + 0xF8)) = 0;
        if ((*(s16*)((s8 *)(ptr53) + 0x34E)) != 0) {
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
        FastVecSub((s32) ((VecQuad*)vec_g), (s32)g_hero.ledge_hang_pos, (s32)g_hero.unk_550);
        vec_clear_128((s32) g_hero.motion.velocity);
        if (g_hero.state.current == HERO_STATE_CLANK_LEDGE_SHIMMY_YAW_PLUS_90) {
            FastVecCross((s32) vec_e, (s32) g_hero.gravity_dir, (s32) ((VecQuad*)vec_g));
        } else {
            FastVecCross((s32) vec_e, (s32) ((VecQuad*)vec_g), (s32) g_hero.gravity_dir);
        }
        vec_scale_to_length((s32) vec_e, (s32) vec_e, 0.2f);
        FastVecAdd((s32) vec_f, (s32)g_hero.motion.pos, (s32) vec_e);
        if ((hero_find_ledge_grab((s32)&g_hero.motion, (s32)g_hero.motion.rot, 0) != 0) && (hero_find_ledge_grab((s32) vec_f, (s32)g_hero.motion.rot, (s32)((VecQuad*)vec_a)) != 0)) {
            FastVecSub((s32)g_hero.motion.velocity, (s32)((VecQuad*)vec_a), (s32)g_hero.motion.pos);
            vec_scale_to_length((s32)g_hero.motion.velocity, (s32)g_hero.motion.velocity, g_hero_l20_speed_scale_table[FloatToInt(g_hero.anim_frame)] * 0.5f);
            break;
        }
        break;
    case HERO_STATE_CRANK:                                      /* switch 1 */
        if ((*(u8*)((s8 *)((char *)g_hero.moby) + 0x43)) == 0x44) {
            hero_steer_heading(0, 0.137f, 0.25f, 0.20362177f);
        } else {
            hero_steer_heading(0, 1.0f, 0.1f, 0.40724355f);
        }
        break;
    case 0x60:                                      /* switch 1 */
    case HERO_STATE_CUTSCENE:                                      /* switch 1 */
        vec_clear_128((s32)g_hero.motion.velocity);
        break;
    }
    if (saved_sub_state != g_hero.state.step) {
        g_hero.step_frames = 0;
    }
    if (saved_anim_id != (hero_object->next_seq)) {
        g_hero.anim_seq_frames = 0;
    }
}

