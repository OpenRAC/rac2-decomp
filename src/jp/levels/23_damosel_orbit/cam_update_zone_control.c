#include "common.h"
#include "units.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/pad.h"
#include "game/camera.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/moby.h"
#include "game/hero.h"
extern void moby_push_axis_to_linked_node_jp(float, float y);
extern void follow_camera_set_up_spring_jp(float first, float second);

/* cam_update_zone_control_l23_jp is a unit of its own: it reads $gp (hence -g8), and it is built with -g,
   whose line labels make the assembler pad its two divisions with two nops each, as retail
   has them (the same effect as flying_enemy_init_and_update). Each division stays on a line of its own.
   Measured on this body:
   - the plain (unmarked) externs g_camera_defs_l23, g_spherical_world_l23, g_current_map_index and g_control_zone_mode
     come out absolute (`lui`+op) outside delay slots and $gp-relative inside them, as retail;
     the floats marked sda are $gp-relative everywhere;
   - the entry address is an integer sum with the scaled index first, which gives retail's
     `addu $a2,$v1,$v0` (a pointer sum puts the table first);
   - the slot scan is a do-while: with a for loop, cc1 rolls the `< 0` break to the bottom and
     duplicates it before the loop;
   - each pair of interpolated values is computed before the two calls that take them;
   - the block that ends in `return` is written inside the loop: cc1 itself moves it behind
     the last clamp, where retail has it. */

extern CameraDef *g_camera_defs_l23;

extern s32 g_spherical_world_l23;

extern s32 g_current_map_index;

extern CameraSystem g_camera_l23;

extern s32 g_control_zone_mode;

extern f32 g_control_zone_angle_rad __attribute__((sda));

extern f32 g_control_zone_blend_dist __attribute__((sda));

extern f32 g_cam_zone_speed_l23 __attribute__((sda));

extern f32 g_cam_zone_param_a_near_l23 __attribute__((sda));

extern f32 g_cam_zone_param_b_near_l23 __attribute__((sda));

extern f32 g_cam_zone_param_a_far_l23 __attribute__((sda));

extern f32 g_cam_zone_param_b_far_l23 __attribute__((sda));

extern f32 g_cam_zone_follow_distance_l23 __attribute__((sda));

extern f32 g_cam_zone_follow_height_l23 __attribute__((sda));

extern f32 g_cam_zone_aim_offset_a_l23 __attribute__((sda));

extern f32 g_cam_zone_aim_offset_b_l23 __attribute__((sda));

extern f32 g_control_zone_tuning_deg __attribute__((sda));

extern f32 g_control_zone_angle_deg __attribute__((sda));

extern f32 g_control_zone_gravity_dist __attribute__((sda));

/* Controls the camera while the player is in this zone: it blends the camera distance and angles
   by how far the player has moved, and hands the camera back when the player leaves. */
void cam_update_zone_control_l23_jp(Camera *camera)
{
    CameraDef *entry = (CameraDef *)(camera->def_index * 32 + (s32)g_camera_defs_l23);
    PlanetCameraInfo *vars = (PlanetCameraInfo *)entry->info;
    s32 i;

    if (vars->started == 0) {
        if (g_spherical_world_l23 != 0 || (g_current_map_index == LEVEL_SNIVELAK && g_hero.state.current == HERO_STATE_BOUNCE_JUMP)) {
            f32 zone_pos[4];

            zone_pos[0] = entry->position[0];
            zone_pos[1] = entry->position[1];
            zone_pos[2] = entry->position[2];
            zone_pos[3] = 0.0f;
            vars->start_distance = fast_vec_dist(zone_pos, g_hero.motion.gravity_point);
            vars->started = 1;
        }
        return;
    }
    if (g_camera_l23.current->id != 0
        || (g_spherical_world_l23 == 0 && (g_current_map_index != LEVEL_SNIVELAK || g_hero.state.current != HERO_STATE_BOUNCE_JUMP))) {
        if (g_control_zone_gravity_dist < gravity_get_center_distance(g_camera_l23.pos)) {
            g_control_zone_mode = 3;
        } else {
            g_control_zone_mode = 0;
        }
        cam_release_request_slot(camera);
        return;
    }
    if (cam_claim_request_slot(camera) <= 0) {
        return;
    }
    i = 0;
    do {
        if (vars->cuboids[i] < 0) {
            break;
        }
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboids[i]) != 0) {
            follow_camera_set_up_spring_jp(0.04f, 0.2f);
            follow_camera_set_distance(0, vars->near_distance, 0.003f);
            follow_camera_set_height(vars->near_height, 0.003f);
            return;
        }
        i++;
    } while (i < 6);
    if (g_hero.vehicle_mode == HERO_AS_GIANT_CLANK) {
        if (g_hero.locked_on != 0 || g_hero.state.current == HERO_STATE_GIANT_CLANK_JUMP
            || math_fabs(g_pad_state.analog[0]) >= 0.3f || math_fabs(g_pad_state.analog[1]) >= 0.3f) {
            follow_camera_no_pull_back();
            set_follow_camera_orbit_clamp_mode(0);
        }
    } else {
        follow_camera_no_pull_back();
        set_follow_camera_orbit_clamp_mode(0);
    }
    follow_camera_start_slide();
    follow_camera_set_lateral_spring(g_cam_zone_speed_l23, 0.2f);
    if (fast_dec_word_timer(&vars->steer_delay) != 0 && !(g_hero.motion.full_speed > 0.005f)) {
        follow_camera_turn_to_direction_at(g_hero.moby->rot_rows, DEG_PER_SEC(18), 0.0f);
    }
    if (math_fabs(g_pad_state.analog[0]) >= 0.3f || math_fabs(g_pad_state.analog[1]) >= 0.3f) {
        vars->steer_delay = 300;
    }
    if (g_hero.vehicle_mode == HERO_AS_GIANT_CLANK) {
        s32 frames;

        ((FollowCameraState *)g_camera_l23.current->state_buf)->control.mode = 2;
        frames = 0;
        if (g_hero.past_jump_apex != 0) {
            frames = FloatToInt(hero_find_collision_time_l00(90.0f, g_hero.jump_gravity, -1.0f));
        }
        if (g_hero.state.current == HERO_STATE_GIANT_CLANK_JUMP && (g_hero.past_jump_apex == 0 || frames >= 20)) {
            follow_camera_set_lateral_spring(0.5f, 1.0f);
            follow_camera_set_up_spring_jp(0.05f, 0.2f);
            moby_push_axis_to_linked_node_jp(0.04f, 0.0f);
            follow_camera_set_look_height(0, g_cam_zone_aim_offset_b_l23, 0.005f);
            follow_camera_set_distance(1, g_cam_zone_follow_distance_l23, 0.01f);
            follow_camera_set_height(g_cam_zone_follow_height_l23, 0.01f);
            g_control_zone_angle_rad = g_control_zone_angle_deg * DEG(1);
            follow_camera_set_auto_pitch(g_control_zone_tuning_deg * DEG(1));
        } else {
            f32 travel;
            f32 blend;
            f32 distance;
            f32 height;

            follow_camera_set_look_height(0, g_cam_zone_aim_offset_a_l23, 0.03f);
            if (g_hero.state.control_mode == HERO_MODE_FALL) {
                follow_camera_set_up_spring_jp(0.04f, 0.2f);
            } else {
                follow_camera_set_up_spring_jp(0.015f, 0.2f);
            }
            travel = fast_vec_dist(g_hero.motion.pos, g_hero.motion.gravity_point) - vars->start_distance;
            if (g_control_zone_blend_dist < travel) {
                travel = g_control_zone_blend_dist;
            } else if (travel < 0.0f) {
                travel = 0.0f;
            }
            blend = travel / g_control_zone_blend_dist;
            distance = (g_cam_zone_param_a_far_l23 - g_cam_zone_param_a_near_l23) * blend + g_cam_zone_param_a_near_l23;
            height = (g_cam_zone_param_b_far_l23 - g_cam_zone_param_b_near_l23) * blend + g_cam_zone_param_b_near_l23;
            follow_camera_set_distance(1, distance, 0.005f);
            follow_camera_set_height(height, 0.005f);
        }
        if (g_control_zone_gravity_dist < gravity_get_center_distance(g_camera_l23.pos)) {
            g_control_zone_mode = 3;
        } else {
            g_control_zone_mode = 0;
        }
    } else if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
        follow_camera_set_up_spring_jp(0.05f, 0.2f);
        moby_push_axis_to_linked_node_jp(0.04f, 0.0f);
        if (g_current_map_index == LEVEL_SNIVELAK) {
            follow_camera_set_look_height(0, 0.5f, 0.04f);
            follow_camera_set_distance(0, 4.0f, 0.002f);
            follow_camera_set_height(2.0f, 0.04f);
        } else {
            follow_camera_set_look_height(0, 1.0f, 0.04f);
            follow_camera_set_distance(0, 2.0f, 0.002f);
            follow_camera_set_height(7.0f, 0.04f);
        }
    } else {
        if (g_hero.state.control_mode == HERO_MODE_FALL) {
            follow_camera_set_up_spring_jp(0.04f, 0.2f);
        } else {
            follow_camera_set_up_spring_jp(0.015f, 0.2f);
        }
        if (g_hero.state.control_mode == HERO_MODE_GLIDE) {
            follow_camera_set_distance(0, 4.0f, 0.003f);
            follow_camera_set_height(6.0f, 0.003f);
        } else {
            f32 travel;
            f32 blend;
            f32 distance;
            f32 height;

            travel = fast_vec_dist(g_hero.motion.pos, g_hero.motion.gravity_point) - vars->start_distance;
            if (g_control_zone_blend_dist < travel) {
                travel = g_control_zone_blend_dist;
            } else if (travel < 0.0f) {
                travel = 0.0f;
            }
            blend = travel / g_control_zone_blend_dist;
            distance = (vars->far_distance - vars->near_distance) * blend + vars->near_distance;
            height = (vars->far_height - vars->near_height) * blend + vars->near_height;
            follow_camera_set_distance(0, distance, 0.003f);
            follow_camera_set_height(height, 0.003f);
        }
    }
}
