#include "common.h"
#include "units.h"
#include "game/camera.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/moby.h"
#include "game/hero.h"
#include "enums/level.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/pad.h"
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

/* Same body as cam_update_zone_control_l23, with this function's own callees. */
void cam_update_zone_control_l22_pal(Camera *camera)
{
    CameraDef *ride_entry = (CameraDef *)(camera->def_index * 32 + (s32)g_camera_defs_l23);
    PlanetCameraInfo *pvars = (PlanetCameraInfo *)ride_entry->info;
    s32 i;

    if (pvars->started == 0) {
        if (g_spherical_world_l23 != 0 || (g_current_map_index == LEVEL_SNIVELAK && g_hero.state.current == HERO_STATE_BOUNCE_JUMP)) {
            f32 entry_position[4];

            entry_position[0] = ride_entry->position[0];
            entry_position[1] = ride_entry->position[1];
            entry_position[2] = ride_entry->position[2];
            entry_position[3] = 0.0f;
            pvars->start_distance = fast_vec_dist(entry_position, g_hero.motion.gravity_point);
            pvars->started = 1;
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
        if (pvars->cuboids[i] < 0) {
            break;
        }
        if (IsPointInCuboid(g_hero.motion.pos, pvars->cuboids[i]) != 0) {
            follow_camera_set_up_spring(0.04f, 0.2f);
            follow_camera_set_distance(0, pvars->near_distance, 0.003f);
            follow_camera_set_height(pvars->near_height, 0.003f);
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
    if (fast_dec_word_timer(&pvars->steer_delay) != 0 && !(g_hero.motion.full_speed > 0.005f)) {
        follow_camera_turn_to_direction_at(g_hero.moby->rot_rows, DEG_PER_SEC(18), 0.0f);
    }
    if (math_fabs(g_pad_state.analog[0]) >= 0.3f || math_fabs(g_pad_state.analog[1]) >= 0.3f) {
        pvars->steer_delay = 250;
    }
    if (g_hero.vehicle_mode == HERO_AS_GIANT_CLANK) {
        s32 frames_to_collision;

        ((FollowCameraState *)g_camera_l23.current->state_buf)->control.mode = 2;
        frames_to_collision = 0;
        if (g_hero.past_jump_apex != 0) {
            frames_to_collision = FloatToInt(hero_find_collision_time_l00(90.0f, g_hero.jump_gravity, -1.0f));
        }
        if (g_hero.state.current == HERO_STATE_GIANT_CLANK_JUMP && (g_hero.past_jump_apex == 0 || frames_to_collision >= 17)) {
            follow_camera_set_lateral_spring(0.5f, 1.0f);
            follow_camera_set_up_spring(0.05f, 0.2f);
            moby_push_axis_to_linked_node(0.04f, 0.0f);
            follow_camera_set_look_height(0, g_cam_zone_aim_offset_b_l23, 0.005f);
            follow_camera_set_distance(1, g_cam_zone_follow_distance_l23, 0.01f);
            follow_camera_set_height(g_cam_zone_follow_height_l23, 0.01f);
            g_control_zone_angle_rad = g_control_zone_angle_deg * DEG(1);
            follow_camera_set_auto_pitch(g_control_zone_tuning_deg * DEG(1));
        } else {
            f32 distance_travelled;
            f32 progress;
            f32 camera_distance;
            f32 camera_height;

            follow_camera_set_look_height(0, g_cam_zone_aim_offset_a_l23, 0.03f);
            if (g_hero.state.control_mode == HERO_MODE_FALL) {
                follow_camera_set_up_spring(0.04f, 0.2f);
            } else {
                follow_camera_set_up_spring(0.015f, 0.2f);
            }
            distance_travelled = fast_vec_dist(g_hero.motion.pos, g_hero.motion.gravity_point) - pvars->start_distance;
            if (g_control_zone_blend_dist < distance_travelled) {
                distance_travelled = g_control_zone_blend_dist;
            } else if (distance_travelled < 0.0f) {
                distance_travelled = 0.0f;
            }
            progress = distance_travelled / g_control_zone_blend_dist;
            camera_distance = (g_cam_zone_param_a_far_l23 - g_cam_zone_param_a_near_l23) * progress + g_cam_zone_param_a_near_l23;
            camera_height = (g_cam_zone_param_b_far_l23 - g_cam_zone_param_b_near_l23) * progress + g_cam_zone_param_b_near_l23;
            follow_camera_set_distance(1, camera_distance, 0.005f);
            follow_camera_set_height(camera_height, 0.005f);
        }
        if (g_control_zone_gravity_dist < gravity_get_center_distance(g_camera_l23.pos)) {
            g_control_zone_mode = 3;
        } else {
            g_control_zone_mode = 0;
        }
    } else if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
        follow_camera_set_up_spring(0.05f, 0.2f);
        moby_push_axis_to_linked_node(0.04f, 0.0f);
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
            follow_camera_set_up_spring(0.04f, 0.2f);
        } else {
            follow_camera_set_up_spring(0.015f, 0.2f);
        }
        if (g_hero.state.control_mode == HERO_MODE_GLIDE) {
            follow_camera_set_distance(0, 4.0f, 0.003f);
            follow_camera_set_height(6.0f, 0.003f);
        } else {
            f32 distance_travelled;
            f32 progress;
            f32 camera_distance;
            f32 camera_height;

            distance_travelled = fast_vec_dist(g_hero.motion.pos, g_hero.motion.gravity_point) - pvars->start_distance;
            if (g_control_zone_blend_dist < distance_travelled) {
                distance_travelled = g_control_zone_blend_dist;
            } else if (distance_travelled < 0.0f) {
                distance_travelled = 0.0f;
            }
            progress = distance_travelled / g_control_zone_blend_dist;
            camera_distance = (pvars->far_distance - pvars->near_distance) * progress + pvars->near_distance;
            camera_height = (pvars->far_height - pvars->near_height) * progress + pvars->near_height;
            follow_camera_set_distance(0, camera_distance, 0.003f);
            follow_camera_set_height(camera_height, 0.003f);
        }
    }
}
