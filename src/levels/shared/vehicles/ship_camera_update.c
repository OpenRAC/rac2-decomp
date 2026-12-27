#include "common.h"
#include "structs/ship_flight.h"
#include "globals/hero_moby_default.h"
#include "units.h"
#include "enums/level.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "game/moby.h"
#include "game/system.h"
#include "game/text.h"
#include "game/vehicles.h"

extern HeroMobyDefault g_hero_moby_default NOT_SDA;
extern int g_occl_fallback_mode_l05;
extern float g_ship_yaw_stiffness __attribute__((sda));
extern float g_ship_yaw_damping __attribute__((sda));
extern float g_ship_yaw_max_step __attribute__((sda));
extern float g_ship_pitch_stiffness __attribute__((sda));
extern float g_ship_pitch_damping __attribute__((sda));
extern float g_ship_pitch_max_step __attribute__((sda));
extern float g_ship_speed __attribute__((sda));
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
extern char g_ship_scene_position[] __attribute__((sda));
extern char g_ship_scene_rotation[] __attribute__((sda));
extern char g_ship_saved_position[] __attribute__((sda));
extern char g_ship_saved_matrix_row0[] __attribute__((sda));
extern char g_ship_saved_matrix_row1[] __attribute__((sda));
extern char g_ship_saved_matrix_row2[] __attribute__((sda));
extern char g_ship_rumble_waves_l05[];

/* Dispatches the flight controller and its timed transform transitions. */
/* Runs the player's ship each frame. It steers normally and handles the screen fades and resets between ship states. */
void ship_camera_update(Camera *obj)
{
    int yaw_rate, pitch_rate;
    ShipSteering *input = &((ShipCamState *)obj->state_buf)->steering;
    float yaw_param0 = g_ship_yaw_stiffness, yaw_param1 = g_ship_yaw_damping, yaw_param2 = g_ship_yaw_max_step;
    float pitch_param0 = g_ship_pitch_stiffness, pitch_param1 = g_ship_pitch_damping, pitch_param2 = g_ship_pitch_max_step;

    input->yaw_spring[0] = yaw_param0;
    input->yaw_spring[1] = yaw_param1;
    input->yaw_spring[2] = yaw_param2;
    input->pitch_spring[0] = pitch_param0;
    input->pitch_spring[1] = pitch_param1;
    input->pitch_spring[2] = pitch_param2;
    g_occl_fallback_mode_l05 = 2;
    if (!(char)g_hero.hide_hero) {
        g_hero.moby->collision = 0;
        hero_set_objects_flag_bit();
        g_hero.hide_hero = 1;
    }
    if (!g_ship_enable_flag) {
        g_hero_moby_default.object->flags |= 0x41;
        g_hero_moby_default.object->flags &= 0xEFFF;
        g_hero_moby_default.object->collision = 0;
    }
    g_ship_speed = space_get_ship_speed();
    if (space_is_ship_stopped()) return;

    switch (g_ship_state) {
    case SHIP_FLIES:
        ship_read_steering(obj, &yaw_rate, &pitch_rate);
        ship_apply_steering_rotation(obj, &yaw_rate, &pitch_rate);
        ship_camera_move(obj);
        ship_place_moby(obj);
        break;
    case SHIP_FADES_TO_SCENE:
        ship_read_steering(obj, &yaw_rate, &pitch_rate);
        ship_apply_steering_rotation(obj, &yaw_rate, &pitch_rate);
        ship_camera_move(obj);
        ship_place_moby(obj);
        g_ship_fade_level_a_sda = g_black_fade_l05 + 0.05f;
        if (g_ship_fade_level_a_sda >= 1.0f) {
            g_black_fade_l05 = 1.0f;
            g_ship_state = SHIP_SCENE_FADES_IN;
            qcopy(obj->pos, g_ship_scene_position);
            euler_rotation_basis(obj, g_ship_scene_rotation);
        }
        break;
    case SHIP_SCENE_FADES_IN:
        g_ship_fade_level_a_sda = g_black_fade_l05 - 0.05f;
        if (g_ship_fade_level_a_sda <= 0.0f) {
            g_black_fade_l05 = 0.0f;
            g_ship_state = SHIP_IN_SCENE;
        }
        break;
    case SHIP_IN_SCENE:
        if (fast_dec_word_timer(&g_ship_transition_timer)) g_ship_state = SHIP_FADES_FROM_SCENE;
        break;
    case SHIP_FADES_FROM_SCENE:
        g_ship_fade_level_a_sda = g_black_fade_l05 + 0.05f;
        if (g_ship_fade_level_a_sda >= 1.0f) {
            g_black_fade_l05 = 1.0f;
            g_ship_state = SHIP_FADES_BACK_IN;
            qcopy(obj->pos, g_ship_saved_position);
            qcopy(obj, g_ship_saved_matrix_row0);
            qcopy(obj->basis[1], g_ship_saved_matrix_row1);
            qcopy(obj->basis[2], g_ship_saved_matrix_row2);
        }
        break;
    case SHIP_FADES_BACK_IN:
        ship_read_steering(obj, &yaw_rate, &pitch_rate);
        ship_apply_steering_rotation(obj, &yaw_rate, &pitch_rate);
        ship_camera_move(obj);
        ship_place_moby(obj);
        g_ship_fade_level_a_sda = g_black_fade_l05 - 0.05f;
        if (g_ship_fade_level_a_sda <= 0.0f) {
            g_ship_fade_level_a_sda = 0.0f;
            g_ship_state = SHIP_FLIES;
        }
        break;
    case SHIP_CRASHED:
        qcopy(obj->pos, g_ship_scene_position);
        euler_rotation_basis(obj, g_ship_scene_rotation);
        if (fast_dec_word_timer(&g_ship_transition_timer)) {
            hero_record_play_counters();
        } else {
            float reset_speed = PER_SEC(8);
            if (g_current_map_index == LEVEL_YEEDIL) reset_speed = PER_SEC(16);
            ship_update_record_transform(obj, reset_speed);
            if (g_ship_crash_recovery_time - 20 < g_ship_transition_timer) {
                actuator_play_waves(g_ship_rumble_waves_l05);
            }
        }
        break;
    case SHIP_WARPS_OUT:
        g_ship_fade_level_b_sda = g_white_fade_l05 + 0.05f;
        if (g_ship_fade_level_b_sda >= 1.0f) {
            g_white_fade_l05 = 1.0f;
            g_ship_state = SHIP_WARPS_IN;
            ship_warp_to_far_cuboid(obj);
        }
        break;
    case SHIP_WARPS_IN:
        g_ship_fade_level_b_sda = g_white_fade_l05 - 0.05f;
        if (g_ship_fade_level_b_sda <= 0.0f) {
            g_white_fade_l05 = 0.0f;
            g_ship_state = SHIP_FLIES;
        }
        break;
    }
}
