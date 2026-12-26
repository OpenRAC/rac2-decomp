#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern char *g_hero_moby_default NOT_SDA;
extern int g_ship_mode_word;
extern float g_cam_yaw_param_first __attribute__((sda));
extern float g_cam_yaw_param_second __attribute__((sda));
extern float g_cam_yaw_param_third __attribute__((sda));
extern float g_cam_pitch_param_first __attribute__((sda));
extern float g_cam_pitch_param_second __attribute__((sda));
extern float g_cam_pitch_param_third __attribute__((sda));
extern float g_cam_chase_goal_rate __attribute__((sda));
extern float g_ship_fade_level_a, g_ship_fade_level_b;
/* These views address the same fade words through $gp. */
extern float D_L05_001B1F60_sda SDATA(D_L05_001B1F60);
extern float D_L05_001B1F64_sda SDATA(D_L05_001B1F64);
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

extern void hero_set_objects_flag_bit(void);
extern void UpdateSteeringInput(void *, void *, void *);
extern void ship_apply_steering_rotation(void *, void *, void *);
extern void cam_update_chase_position(void *);
extern void UpdateDrivenMobyTransform(void *);
extern void euler_rotation_basis(void *, void *);
extern void hero_record_play_counters(void);
extern void ship_update_record_transform(void *, float);
extern int actuator_play_waves(void *);
extern void ship_respawn_at_best_saved_slot(void *);
extern float hero_get_clamped_stat(void);
extern int hero_get_state_value_c(void);
extern int fast_dec_word_timer(void *);

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define U(p, o) (*(unsigned short *)((char *)(p) + (o)))

/* Dispatches the flight controller and its timed transform transitions. */
/* Runs the player's ship each frame. It steers normally and handles the screen fades and resets between ship states. */
void UpdateTimedTransformState(char *obj)
{
    int yaw_rate, pitch_rate;
    char *input = P(obj, 0x70) + 0x50;
    float yaw_param0 = g_cam_yaw_param_first, yaw_param1 = g_cam_yaw_param_second, yaw_param2 = g_cam_yaw_param_third;
    float pitch_param0 = g_cam_pitch_param_first, pitch_param1 = g_cam_pitch_param_second, pitch_param2 = g_cam_pitch_param_third;

    F(input, 0) = yaw_param0;
    F(input, 4) = yaw_param1;
    F(input, 8) = yaw_param2;
    F(input, 12) = pitch_param0;
    F(input, 16) = pitch_param1;
    F(input, 20) = pitch_param2;
    g_ship_mode_word = 2;
    if (!(char)g_hero.hide_hero) {
        g_hero.moby->collision = 0;
        hero_set_objects_flag_bit();
        g_hero.hide_hero = 1;
    }
    if (!g_ship_enable_flag) {
        U(g_hero_moby_default, 0x34) |= 0x41;
        U(g_hero_moby_default, 0x34) &= 0xEFFF;
        I(g_hero_moby_default, 0x98) = 0;
    }
    g_cam_chase_goal_rate = hero_get_clamped_stat();
    if (hero_get_state_value_c()) return;

    switch (g_ship_state) {
    case 0:
        UpdateSteeringInput(obj, &yaw_rate, &pitch_rate);
        ship_apply_steering_rotation(obj, &yaw_rate, &pitch_rate);
        cam_update_chase_position(obj);
        UpdateDrivenMobyTransform(obj);
        break;
    case 1:
        UpdateSteeringInput(obj, &yaw_rate, &pitch_rate);
        ship_apply_steering_rotation(obj, &yaw_rate, &pitch_rate);
        cam_update_chase_position(obj);
        UpdateDrivenMobyTransform(obj);
        D_L05_001B1F60_sda = g_ship_fade_level_a + 0.05f;
        if (D_L05_001B1F60_sda >= 1.0f) {
            g_ship_fade_level_a = 1.0f;
            g_ship_state = 4;
            qcopy(obj + 0x30, g_ship_record_position);
            euler_rotation_basis(obj, g_ship_saved_euler);
        }
        break;
    case 4:
        D_L05_001B1F60_sda = g_ship_fade_level_a - 0.05f;
        if (D_L05_001B1F60_sda <= 0.0f) {
            g_ship_fade_level_a = 0.0f;
            g_ship_state = 5;
        }
        break;
    case 5:
        if (fast_dec_word_timer(&g_ship_transition_timer)) g_ship_state = 3;
        break;
    case 3:
        D_L05_001B1F60_sda = g_ship_fade_level_a + 0.05f;
        if (D_L05_001B1F60_sda >= 1.0f) {
            g_ship_fade_level_a = 1.0f;
            g_ship_state = 2;
            qcopy(obj + 0x30, g_ship_saved_position);
            qcopy(obj, g_ship_saved_matrix_row0);
            qcopy(obj + 0x10, g_ship_saved_matrix_row1);
            qcopy(obj + 0x20, g_ship_saved_matrix_row2);
        }
        break;
    case 2:
        UpdateSteeringInput(obj, &yaw_rate, &pitch_rate);
        ship_apply_steering_rotation(obj, &yaw_rate, &pitch_rate);
        cam_update_chase_position(obj);
        UpdateDrivenMobyTransform(obj);
        D_L05_001B1F60_sda = g_ship_fade_level_a - 0.05f;
        if (D_L05_001B1F60_sda <= 0.0f) {
            D_L05_001B1F60_sda = 0.0f;
            g_ship_state = 0;
        }
        break;
    case 6:
        qcopy(obj + 0x30, g_ship_record_position);
        euler_rotation_basis(obj, g_ship_saved_euler);
        if (fast_dec_word_timer(&g_ship_transition_timer)) {
            hero_record_play_counters();
        } else {
            float reset_speed = 0.13333334f;
            if (g_current_map_index == 20) reset_speed = 0.26666668f;
            ship_update_record_transform(obj, reset_speed);
            if (g_ship_crash_recovery_time - 20 < g_ship_transition_timer) {
                actuator_play_waves(g_ship_l05_rumble_waves);
            }
        }
        break;
    case 7:
        D_L05_001B1F64_sda = g_ship_fade_level_b + 0.05f;
        if (D_L05_001B1F64_sda >= 1.0f) {
            g_ship_fade_level_b = 1.0f;
            g_ship_state = 8;
            ship_respawn_at_best_saved_slot(obj);
        }
        break;
    case 8:
        D_L05_001B1F64_sda = g_ship_fade_level_b - 0.05f;
        if (D_L05_001B1F64_sda <= 0.0f) {
            g_ship_fade_level_b = 0.0f;
            g_ship_state = 0;
        }
        break;
    }
}
