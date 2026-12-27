#include "common.h"
#include "units.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "game/camera.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/moby.h"
#include "game/hero.h"


#include "common.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/pad.h"

/* cam_update_control_zone is a unit of its own: it reads $gp (hence -g8), and it is built with -g,
   whose line labels make the assembler pad its two divisions with two nops each, as retail
   has them (the same effect as flying_enemy_init_and_update). Each division stays on a line of its own.
   The structs are partial layouts measured from this function.
   Measured on this body:
   - the plain (unmarked) externs g_camera_defs_l26, g_spherical_world_l26, g_current_map_index and g_occl_fallback_mode_l26
     come out absolute (`lui`+op) outside delay slots and $gp-relative inside them, as retail;
     the floats marked sda are $gp-relative everywhere;
   - the entry address is an integer sum with the scaled index first, which gives retail's
     `addu $a2,$v1,$v0` (a pointer sum puts the table first);
   - the slot scan is a do-while: with a for loop, cc1 rolls the `< 0` break to the bottom and
     duplicates it before the loop;
   - each pair of interpolated values is computed before the two calls that take them;
   - the block that ends in `return` is written inside the loop: cc1 itself moves it behind
     the last clamp, where retail has it. */

typedef struct Vars {
    u8 pad00[0x20];
    s32 initialized;    /* 0x20 */
    f32 start_distance; /* 0x24 */
    s32 cuboids[6];     /* 0x28 */
    f32 near_distance;  /* 0x40 */
    f32 near_height;    /* 0x44 */
    f32 far_distance;   /* 0x48 */
    f32 far_height;     /* 0x4C */
    s32 steer_delay;    /* 0x50 */
} Vars;

typedef struct Entry {
    f32 x; /* 0x00 */
    f32 y; /* 0x04 */
    f32 z; /* 0x08 */
    u8 pad0C[0x10];
    Vars *vars; /* 0x1C */
} Entry;

typedef struct MobyView {
    u8 pad00[0x84];
    s16 zone_index; /* 0x84 */
} MobyView;


typedef struct CamSub {
    u8 pad000[0x250];
    s32 f250; /* 0x250 */
} CamSub;

typedef struct CameraView {
    u8 pad00[0x70];
    CamSub *f70; /* 0x70 */
    u8 pad74[0x12];
    s16 f86; /* 0x86 */
} CameraView;


extern Entry *g_camera_defs_l26;

extern s32 g_spherical_world_l26;

extern s32 g_current_map_index;


extern CameraSystem g_camera_l26;

extern s32 g_occl_fallback_mode_l26;

extern f32 g_cam_vehicle_turn_divisor_l26 __attribute__((sda));

extern f32 g_cam_zone_blend_distance __attribute__((sda));

extern f32 g_cam_zone_speed __attribute__((sda));

extern f32 g_cam_zone_param_a_near __attribute__((sda));

extern f32 g_cam_zone_param_b_near __attribute__((sda));

extern f32 g_cam_zone_param_a_far __attribute__((sda));

extern f32 g_cam_zone_param_b_far __attribute__((sda));

extern f32 g_cam_zone_follow_distance __attribute__((sda));

extern f32 g_cam_zone_follow_height __attribute__((sda));

extern f32 g_cam_zone_aim_offset_a __attribute__((sda));

extern f32 g_cam_zone_aim_offset_b __attribute__((sda));

extern f32 g_cam_zone_tuning_degrees __attribute__((sda));

extern f32 g_cam_zone_angle_degrees __attribute__((sda));

extern f32 g_cam_zone_gravity_distance __attribute__((sda));


/* Same body as cam_update_control_zone, with this function's own callees. */
/* Controls the camera while the hero is in this area: it eases the camera distance, height and tilt
   depending on how far the hero has moved and on what the hero is doing. */
void cam_update_hero_zone(MobyView *moby)
{
    Entry *entry = (Entry *)(moby->zone_index * 32 + (s32)g_camera_defs_l26);
    Vars *vars = entry->vars;
    s32 i;

    if (vars->initialized == 0) {
        if (g_spherical_world_l26 != 0 || (g_current_map_index == LEVEL_SNIVELAK && g_hero.state.current == HERO_STATE_BOUNCE_JUMP)) {
            f32 zone_pos[4];

            zone_pos[0] = entry->x;
            zone_pos[1] = entry->y;
            zone_pos[2] = entry->z;
            zone_pos[3] = 0.0f;
            vars->start_distance = fast_vec_dist(zone_pos, g_hero.motion.gravity_point);
            vars->initialized = 1;
        }
        return;
    }
    if (((CameraView *)g_camera_l26.current)->f86 != 0
        || (g_spherical_world_l26 == 0 && (g_current_map_index != LEVEL_SNIVELAK || g_hero.state.current != HERO_STATE_BOUNCE_JUMP))) {
        if (g_cam_zone_gravity_distance < gravity_get_center_distance(g_camera_l26.pos)) {
            g_occl_fallback_mode_l26 = 3;
        } else {
            g_occl_fallback_mode_l26 = 0;
        }
        cam_release_request_slot(moby);
        return;
    }
    if (cam_claim_request_slot(moby) <= 0) {
        return;
    }
    i = 0;
    do {
        if (vars->cuboids[i] < 0) {
            break;
        }
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboids[i]) != 0) {
            follow_camera_set_up_spring(0.04f, 0.2f);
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
    follow_camera_set_lateral_spring(g_cam_zone_speed, 0.2f);
    if (fast_dec_word_timer(&vars->steer_delay) != 0 && !(g_hero.motion.full_speed > 0.005f)) {
        follow_camera_turn_to_direction_at(g_hero.moby->rot_rows, DEG_PER_SEC(18), 0.0f);
    }
    if (math_fabs(g_pad_state.analog[0]) >= 0.3f || math_fabs(g_pad_state.analog[1]) >= 0.3f) {
        vars->steer_delay = 300;
    }
    if (g_hero.vehicle_mode == HERO_AS_GIANT_CLANK) {
        s32 frames;

        ((CameraView *)g_camera_l26.current)->f70->f250 = 2;
        frames = 0;
        if (g_hero.past_jump_apex != 0) {
            frames = FloatToInt(hero_find_collision_time(90.0f, g_hero.jump_gravity, -1.0f));
        }
        if (g_hero.state.current == HERO_STATE_GIANT_CLANK_JUMP && (g_hero.past_jump_apex == 0 || frames >= 20)) {
            follow_camera_set_lateral_spring(0.5f, 1.0f);
            follow_camera_set_up_spring(0.05f, 0.2f);
            moby_push_axis_to_linked_node(0.04f, 0.0f);
            follow_camera_set_look_height(0, g_cam_zone_aim_offset_b, 0.005f);
            follow_camera_set_distance(1, g_cam_zone_follow_distance, 0.01f);
            follow_camera_set_height(g_cam_zone_follow_height, 0.01f);
            g_cam_vehicle_turn_divisor_l26 = g_cam_zone_angle_degrees * DEG(1);
            follow_camera_set_auto_pitch(g_cam_zone_tuning_degrees * DEG(1));
        } else {
            f32 travel;
            f32 blend;
            f32 distance;
            f32 height;

            follow_camera_set_look_height(0, g_cam_zone_aim_offset_a, 0.03f);
            if (g_hero.state.control_mode == HERO_MODE_FALL) {
                follow_camera_set_up_spring(0.04f, 0.2f);
            } else {
                follow_camera_set_up_spring(0.015f, 0.2f);
            }
            travel = fast_vec_dist(g_hero.motion.pos, g_hero.motion.gravity_point) - vars->start_distance;
            if (g_cam_zone_blend_distance < travel) {
                travel = g_cam_zone_blend_distance;
            } else if (travel < 0.0f) {
                travel = 0.0f;
            }
            blend = travel / g_cam_zone_blend_distance;
            distance = (g_cam_zone_param_a_far - g_cam_zone_param_a_near) * blend + g_cam_zone_param_a_near;
            height = (g_cam_zone_param_b_far - g_cam_zone_param_b_near) * blend + g_cam_zone_param_b_near;
            follow_camera_set_distance(1, distance, 0.005f);
            follow_camera_set_height(height, 0.005f);
        }
        if (g_cam_zone_gravity_distance < gravity_get_center_distance(g_camera_l26.pos)) {
            g_occl_fallback_mode_l26 = 3;
        } else {
            g_occl_fallback_mode_l26 = 0;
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
            f32 travel;
            f32 blend;
            f32 distance;
            f32 height;

            travel = fast_vec_dist(g_hero.motion.pos, g_hero.motion.gravity_point) - vars->start_distance;
            if (g_cam_zone_blend_distance < travel) {
                travel = g_cam_zone_blend_distance;
            } else if (travel < 0.0f) {
                travel = 0.0f;
            }
            blend = travel / g_cam_zone_blend_distance;
            distance = (vars->far_distance - vars->near_distance) * blend + vars->near_distance;
            height = (vars->far_height - vars->near_height) * blend + vars->near_height;
            follow_camera_set_distance(0, distance, 0.003f);
            follow_camera_set_height(height, 0.003f);
        }
    }
}
