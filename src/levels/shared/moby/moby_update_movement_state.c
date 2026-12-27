#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "structs/flight_motion.h"
#include "game/moby.h"
#include "game/math.h"

extern void follower_clamp_range_spawn_sparks(char *), follower_check_hazard_contact(char *), follower_move_toward_target(char *), follower_limit_speed(char *), UpdateBankedOrientation(char *);
extern s64 follower_try_place_at_saved_spot(char *);
extern CameraSystem g_camera_l05;


/* Moves a follower by its velocity, runs the shared follower updates and picks its target point
   by follower state: 3 holds an offset in the frame of another moby, 4 to 6 aim ahead of its
   target moby, 7 aims behind it, 8 circles it, and 9 (like 8 once the target point is reached)
   releases the follower when it is off screen. */
void moby_update_movement_state(Moby *moby)
{
    float target_point[4], up_offset[4], leader_forward[4], leader_side[4], leader_up[4];
    VecQuad axes[2];
    float basis_rows[4], basis_side[4], basis_up[4], bounds[4], rotated_offset[4];
    FlightMotion *motion = moby_get_motion_data(moby);
    Camera *hero;
    char *leader;
    float direction;
    if (!motion) return;
    axes[0] = 0;
    axes[1] = 0;
    ((float *)axes)[2] = 1.0f;
    ((float *)&axes[1])[0] = 1.0f;
    qcopy(motion->last_position, moby->position);
    if (follower_get_state(moby) != 8) FastVecAdd(moby->position, motion->velocity, moby->position);
    follower_clamp_range_spawn_sparks(moby);
    follower_check_hazard_contact(moby);
    follower_move_toward_target(moby);
    follower_limit_speed(moby);
    UpdateBankedOrientation(moby);
    hero = g_camera_l05.current;
    switch (follower_get_state(moby)) {
    case 7:
        vec_scale_to_length(target_point, *(char **)(&motion->target) + 0xC0, -50.0f);
        FastVecAdd(target_point, *(char **)(&motion->target) + 0x10, target_point);
        follower_set_push_vector(moby, target_point);
        if (follower_has_reached_target(moby)) {
            follower_set_state(moby, 8);
            motion->state_timer = 900;
            direction = (rand() & 1) ? -1.0f : 1.0f;
            motion->circle_direction = direction;
            motion->circle_angle = direction < 0.0f ? (PI / 2) : -(PI / 2);
            motion->circle_radius = math_random_float_range(5.0f, 15.0f);
        }
        break;
    case 8: {
            float *basis;
            target_point[2] = 0;
            target_point[0] = FastSin(motion->circle_angle) * motion->circle_radius;
            target_point[1] = -FastCos(motion->circle_angle) * motion->circle_radius;
            target_point[3] = 0;
            motion->circle_angle = FastAddRotations(motion->circle_angle, motion->circle_direction * PER_SEC(DEG(45)));
            qcopy(basis_up, hero->basis[2]);
            basis = basis_rows;
            FastVecCross(basis_side, &axes[1], basis_up);
            vec_scale_to_length(basis_side, basis_side, 1.0f);
            FastVecCross(basis, basis_up, basis_side);
            matrix_mul_vec3(target_point, target_point, basis);
            FastVecAdd(moby->position, *(char **)(&motion->target) + 0x10, target_point);
            follower_set_push_vector(moby, target_point);
            if (follower_try_place_at_saved_spot(moby))follower_set_state(moby, 9);
            if (follower_has_reached_target(moby)) {
                qcopy(bounds, moby->position);
                bounds[3] = 5;
                if (fast_bsphere_check(bounds, 256.0f) == -1) {
                    moby_release_motion_slot(moby);
                    follower_set_state(moby, 1);
                }
            }
            break;
        }
    case 9:
        qcopy(bounds, moby->position);
        bounds[3] = 5;
        if (fast_bsphere_check(bounds, 256.0f) == -1) {
            moby_release_motion_slot(moby);
            follower_set_state(moby, 1);
        }
        break;
    case 4:
        if (!*(char **)(&motion->target)) {
            moby_release_motion_slot(moby);
            follower_set_state(moby, 1);
            break;
        }
        vec_scale_to_length(target_point, *(char **)(&motion->target) + 0xC0, 25.0f);
        if (motion->has_side_offset) {
            matrix_mul_vec3(rotated_offset, motion->side_offset, *(char **)(&motion->target) + 0xC0);
            FastVecAdd(target_point, rotated_offset, target_point);
        }
        FastVecAdd(target_point, *(char **)(&motion->target) + 0x10, target_point);
        follower_set_push_vector(moby, target_point);
        if (follower_has_reached_target(moby)) {
            follower_set_state(moby, 5);
            motion->state_timer = math_random_int_range(300, 600);
        }
        break;
    case 5:
        if (!*(char **)(&motion->target)) {
            moby_release_motion_slot(moby);
            follower_set_state(moby, 1);
            break;
        }
        vec_scale_to_length(target_point, *(char **)(&motion->target) + 0xC0, 5.0f);
        if (motion->has_side_offset) {
            matrix_mul_vec3(rotated_offset, motion->side_offset, *(char **)(&motion->target) + 0xC0);
            FastVecAdd(target_point, rotated_offset, target_point);
        }
        FastVecAdd(target_point, *(char **)(&motion->target) + 0x10, target_point);
        follower_set_push_vector(moby, target_point);
        if (follower_has_reached_target(moby)) {
            moby_release_motion_slot(moby);
            follower_set_state(moby, 1);
        }
        break;
    case 6:
        if (!*(char **)(&motion->target)) {
            moby_release_motion_slot(moby);
            follower_set_state(moby, 1);
            break;
        }
        vec_scale_to_length(target_point, *(char **)(&motion->target) + 0xC0, 10.0f);
        vec_scale_to_length(up_offset, *(char **)(&motion->target) + 0xE0, 0.05f);
        if (motion->has_side_offset) {
            matrix_mul_vec3(rotated_offset, motion->side_offset, *(char **)(&motion->target) + 0xC0);
            FastVecAdd(target_point, rotated_offset, target_point);
        }
        FastVecAdd(target_point, up_offset, target_point);
        FastVecAdd(target_point, *(char **)(&motion->target) + 0x10, target_point);
        follower_set_push_vector(moby, target_point);
        if (follower_has_reached_target(moby)) {
            moby_release_motion_slot(moby);
            follower_set_state(moby, 1);
        }
        break;
    case 3:
        leader = *(char **)(&motion->leader);
        qcopy(leader_forward, leader + 0xC0);
        FastVecCross(leader_side, leader_forward, axes);
        vec_scale_to_length(leader_side, leader_side, 1.0f);
        FastVecCross(leader_up, leader_side, leader_forward);
        matrix_mul_vec3(target_point, motion, leader_forward);
        FastVecAdd(target_point, leader + 0x10, target_point);
        follower_set_push_vector(moby, target_point);
        break;
    case 1: if (follower_has_reached_target(moby))follower_start_random_push(moby);
        break;
    case 13: if (follower_has_reached_target(moby))follower_start_push_from_target(moby);
        break;
    }
}
