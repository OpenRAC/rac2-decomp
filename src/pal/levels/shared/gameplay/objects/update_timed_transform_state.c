#include "common.h"
#include "globals/hero_moby_default.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "enums/level.h"
#include "structs/camera.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/gameplay.h"
/* UpdateTimedTransformState_pal, the PAL copy of UpdateTimedTransformState: the same C, where rename UpdateSteeringInput becomes UpdateSteeringInput_pal; rename cam_update_chase_position becomes cam_update_chase_position_pal; rename UpdateDrivenMobyTransform becomes UpdateDrivenMobyTransform_pal; rename hero_record_play_counters becomes hero_record_play_counters_pal; rename ship_respawn_at_best_saved_slot becomes ship_respawn_at_best_saved_slot_pal; scale g_ship_crash_recovery_time - 20. */
#include "structs/moby.h"
#include "structs/hero.h"

extern HeroMobyDefault g_hero_moby_default NOT_SDA;
extern int g_occl_fallback_mode_l05;
extern float g_cam_yaw_param_first __attribute__((sda));
extern float g_cam_yaw_param_second __attribute__((sda));
extern float g_cam_yaw_param_third __attribute__((sda));
extern float g_cam_pitch_param_first __attribute__((sda));
extern float g_cam_pitch_param_second __attribute__((sda));
extern float g_cam_pitch_param_third __attribute__((sda));
extern float g_cam_chase_goal_rate __attribute__((sda));
extern float g_black_fade_l05, g_white_fade_l05;
/* These views address the same fade words through $gp. */
extern float g_ship_fade_level_a_sda SDATA(D_L05_001B1F60);
extern float g_ship_fade_level_b_sda SDATA(D_L05_001B1F64);
extern int g_ship_enable_flag __attribute__((sda));
extern int g_ship_state __attribute__((sda));
extern int g_ship_transition_timer __attribute__((sda));
extern int g_ship_crash_recovery_time __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
/* Incomplete sda arrays keep absolute addresses together without claiming
 * the complete extent of the saved transforms. */
extern char g_ship_record_position[] __attribute__((sda));
extern char g_ship_saved_euler[] __attribute__((sda));
extern char g_ship_saved_position[] __attribute__((sda));
extern char g_ship_saved_matrix_row0[] __attribute__((sda));
extern char g_ship_saved_matrix_row1[] __attribute__((sda));
extern char g_ship_saved_matrix_row2[] __attribute__((sda));
extern char g_ship_l05_rumble_waves[];

extern void UpdateSteeringInput_pal(void *, void *, void *);
extern void ship_apply_steering_rotation(void *, void *, void *);
extern void cam_update_chase_position_pal(void *);
extern void UpdateDrivenMobyTransform_pal(void *);
extern void hero_record_play_counters_pal(void);
extern void ship_update_record_transform(void *, float);
extern void ship_respawn_at_best_saved_slot_pal(void *);
extern float hero_get_clamped_stat(void);
extern int hero_get_state_value_c(void);


/* Dispatches the flight controller and its timed transform transitions. */
void UpdateTimedTransformState_pal(Camera *obj)
{
    int yaw_rate, pitch_rate;
    char *input = *(char **)((u8 *)obj + 0x70) + 0x50;
    float yaw_a = g_cam_yaw_param_first, yaw_b = g_cam_yaw_param_second, yaw_c = g_cam_yaw_param_third;
    float pitch_a = g_cam_pitch_param_first, pitch_b = g_cam_pitch_param_second, pitch_c = g_cam_pitch_param_third;

    *(float *)((u8 *)input + 0) = yaw_a;
    *(float *)((u8 *)input + 4) = yaw_b;
    *(float *)((u8 *)input + 8) = yaw_c;
    *(float *)((u8 *)input + 12) = pitch_a;
    *(float *)((u8 *)input + 16) = pitch_b;
    *(float *)((u8 *)input + 20) = pitch_c;
    g_occl_fallback_mode_l05 = 2;
    if (!(char)g_hero.hide_hero) {
        g_hero.moby->collision = 0;
        hero_set_objects_flag_bit();
        g_hero.hide_hero = 1;
    }
    if (!g_ship_enable_flag) {
        *(unsigned short *)((u8 *)(char *)g_hero_moby_default.object + 0x34) |= 0x41;
        *(unsigned short *)((u8 *)(char *)g_hero_moby_default.object + 0x34) &= 0xEFFF;
        *(int *)((u8 *)(char *)g_hero_moby_default.object + 0x98) = 0;
    }
    g_cam_chase_goal_rate = hero_get_clamped_stat();
    if (hero_get_state_value_c()) return;

    switch (g_ship_state) {
    case 0:
        UpdateSteeringInput_pal(obj, &yaw_rate, &pitch_rate);
        ship_apply_steering_rotation(obj, &yaw_rate, &pitch_rate);
        cam_update_chase_position_pal(obj);
        UpdateDrivenMobyTransform_pal(obj);
        break;
    case 1:
        UpdateSteeringInput_pal(obj, &yaw_rate, &pitch_rate);
        ship_apply_steering_rotation(obj, &yaw_rate, &pitch_rate);
        cam_update_chase_position_pal(obj);
        UpdateDrivenMobyTransform_pal(obj);
        g_ship_fade_level_a_sda = g_black_fade_l05 + 0.05f;
        if (g_ship_fade_level_a_sda >= 1.0f) {
            g_black_fade_l05 = 1.0f;
            g_ship_state = 4;
            qcopy(obj->pos, g_ship_record_position);
            euler_rotation_basis(obj, g_ship_saved_euler);
        }
        break;
    case 4:
        g_ship_fade_level_a_sda = g_black_fade_l05 - 0.05f;
        if (g_ship_fade_level_a_sda <= 0.0f) {
            g_black_fade_l05 = 0.0f;
            g_ship_state = 5;
        }
        break;
    case 5:
        if (fast_dec_word_timer(&g_ship_transition_timer)) g_ship_state = 3;
        break;
    case 3:
        g_ship_fade_level_a_sda = g_black_fade_l05 + 0.05f;
        if (g_ship_fade_level_a_sda >= 1.0f) {
            g_black_fade_l05 = 1.0f;
            g_ship_state = 2;
            qcopy(obj->pos, g_ship_saved_position);
            qcopy(obj, g_ship_saved_matrix_row0);
            qcopy(obj->basis[1], g_ship_saved_matrix_row1);
            qcopy(obj->basis[2], g_ship_saved_matrix_row2);
        }
        break;
    case 2:
        UpdateSteeringInput_pal(obj, &yaw_rate, &pitch_rate);
        ship_apply_steering_rotation(obj, &yaw_rate, &pitch_rate);
        cam_update_chase_position_pal(obj);
        UpdateDrivenMobyTransform_pal(obj);
        g_ship_fade_level_a_sda = g_black_fade_l05 - 0.05f;
        if (g_ship_fade_level_a_sda <= 0.0f) {
            g_ship_fade_level_a_sda = 0.0f;
            g_ship_state = 0;
        }
        break;
    case 6:
        qcopy(obj->pos, g_ship_record_position);
        euler_rotation_basis(obj, g_ship_saved_euler);
        if (fast_dec_word_timer(&g_ship_transition_timer)) {
            hero_record_play_counters_pal();
        } else {
            float t = PAL_SPEED(PER_SEC(8));
            if (g_current_map_index == LEVEL_YEEDIL) t = PAL_SPEED(PER_SEC(16));
            ship_update_record_transform(obj, t);
            if (PAL_FRAMES(g_ship_crash_recovery_time - 20) < g_ship_transition_timer) {
                actuator_play_waves(g_ship_l05_rumble_waves);
            }
        }
        break;
    case 7:
        g_ship_fade_level_b_sda = g_white_fade_l05 + 0.05f;
        if (g_ship_fade_level_b_sda >= 1.0f) {
            g_white_fade_l05 = 1.0f;
            g_ship_state = 8;
            ship_respawn_at_best_saved_slot_pal(obj);
        }
        break;
    case 8:
        g_ship_fade_level_b_sda = g_white_fade_l05 - 0.05f;
        if (g_ship_fade_level_b_sda <= 0.0f) {
            g_white_fade_l05 = 0.0f;
            g_ship_state = 0;
        }
        break;
    }
}
