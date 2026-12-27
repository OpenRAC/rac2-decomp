#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"

#include "structs/vector.h"
#include "structs/flight_motion.h"
#include "game/gameplay.h"

extern s64 follower_try_place_at_saved_spot(char *);
extern void follower_start_random_push_pal(char *), follower_start_push_from_target_pal(char *);
extern CameraSystem g_camera_l05;

/* Update the movement state and target position of this object. */
void follower_update_pal(Moby *owner)
{
    float move_vec[4], v1[4], frame[4], v3[4], v4[4];
    VecQuad axes[2];
    float v7[4], v8[4], v9[4], probe[4], rotated[4];
    FlightMotion *vars = moby_get_motion_data(owner);
    Camera *cam;
    char *parent;
    float spin_dir;
    if (!vars) return;
    axes[0] = 0;
    axes[1] = 0;
    ((float *)axes)[2] = 1.0f;
    ((float *)&axes[1])[0] = 1.0f;
    qcopy(vars->last_position, owner->position);
    if (follower_get_state(owner) != 8) FastVecAdd(owner->position, vars->velocity, owner->position);
    follower_clamp_range_spawn_sparks_pal(owner);
    follower_check_hazard_contact_pal(owner);
    follower_move_toward_target(owner);
    follower_limit_speed(owner);
    UpdateBankedOrientation(owner);
    cam = g_camera_l05.current;
    switch (follower_get_state(owner)) {
    case 7:
        vec_scale_to_length(move_vec, *(char **)(&vars->target) + 0xC0, -50.0f);
        FastVecAdd(move_vec, *(char **)(&vars->target) + 0x10, move_vec);
        follower_set_push_vector(owner, move_vec);
        if (follower_has_reached_target(owner)) {
            follower_set_state(owner, 8);
            vars->state_timer = 750;
            spin_dir = (rand() & 1) ? -1.0f : 1.0f;
            vars->circle_direction = spin_dir;
            vars->circle_angle = spin_dir < 0.0f ? (PI / 2) : -(PI / 2);
            vars->circle_radius = math_random_float_range(5.0f, 15.0f);
        }
        break;
    case 8: {
            float *basis;
            move_vec[2] = 0;
            move_vec[0] = FastSin(vars->circle_angle) * vars->circle_radius;
            move_vec[1] = -FastCos(vars->circle_angle) * vars->circle_radius;
            move_vec[3] = 0;
            vars->circle_angle = FastAddRotations(vars->circle_angle, vars->circle_direction * PAL_SPEED(PER_SEC(DEG(45))));
            qcopy(v9, cam->basis[2]);
            basis = v7;
            FastVecCross(v8, &axes[1], v9);
            vec_scale_to_length(v8, v8, 1.0f);
            FastVecCross(basis, v9, v8);
            matrix_mul_vec3(move_vec, move_vec, basis);
            FastVecAdd(owner->position, *(char **)(&vars->target) + 0x10, move_vec);
            follower_set_push_vector(owner, move_vec);
            if (follower_try_place_at_saved_spot(owner))follower_set_state(owner, 9);
            if (follower_has_reached_target(owner)) {
                qcopy(probe, owner->position);
                probe[3] = 5;
                if (fast_bsphere_check(probe, 256.0f) == -1) {
                    moby_release_motion_slot(owner);
                    follower_set_state(owner, 1);
                }
            }
            break;
        }
        break;
    case 9:
        qcopy(probe, owner->position);
        probe[3] = 5;
        if (fast_bsphere_check(probe, 256.0f) == -1) {
            moby_release_motion_slot(owner);
            follower_set_state(owner,1);
        }
        break;
    case 4:
        if (!*(char **)(&vars->target)) {
            moby_release_motion_slot(owner);
            follower_set_state(owner, 1);
            break;
        }
        vec_scale_to_length(move_vec, *(char **)(&vars->target) + 0xC0, 25.0f);
        if (vars->has_side_offset) {
            matrix_mul_vec3(rotated, vars->side_offset, *(char **)(&vars->target) + 0xC0);
            FastVecAdd(move_vec, rotated, move_vec);
        }
        FastVecAdd(move_vec, *(char **)(&vars->target) + 0x10, move_vec);
        follower_set_push_vector(owner, move_vec);
        if (follower_has_reached_target(owner)) {
            follower_set_state(owner, 5);
            vars->state_timer = PAL_FRAMES(math_random_int_range(300, 600));
        }
        break;
    case 5:
        if (!*(char **)(&vars->target)) {
            moby_release_motion_slot(owner);
            follower_set_state(owner, 1);
            break;
        }
        vec_scale_to_length(move_vec, *(char **)(&vars->target) + 0xC0, 5.0f);
        if (vars->has_side_offset) {
            matrix_mul_vec3(rotated, vars->side_offset, *(char **)(&vars->target) + 0xC0);
            FastVecAdd(move_vec, rotated, move_vec);
        }
        FastVecAdd(move_vec, *(char **)(&vars->target) + 0x10, move_vec);
        follower_set_push_vector(owner, move_vec);
        if (follower_has_reached_target(owner)) {
            moby_release_motion_slot(owner);
            follower_set_state(owner, 1);
        }
        break;
    case 6:
        if (!*(char **)(&vars->target)) {
            moby_release_motion_slot(owner);
            follower_set_state(owner, 1);
            break;
        }
        vec_scale_to_length(move_vec, *(char **)(&vars->target) + 0xC0, 10.0f);
        vec_scale_to_length(v1, *(char **)(&vars->target) + 0xE0, 0.05f);
        if (vars->has_side_offset) {
            matrix_mul_vec3(rotated, vars->side_offset, *(char **)(&vars->target) + 0xC0);
            FastVecAdd(move_vec, rotated, move_vec);
        }
        FastVecAdd(move_vec, v1, move_vec);
        FastVecAdd(move_vec, *(char **)(&vars->target) + 0x10, move_vec);
        follower_set_push_vector(owner, move_vec);
        if (follower_has_reached_target(owner)) {
            moby_release_motion_slot(owner);
            follower_set_state(owner, 1);
        }
        break;
    case 3:
        parent = *(char **)(&vars->leader);
        qcopy(frame, parent + 0xC0);
        FastVecCross(v3, frame, axes);
        vec_scale_to_length(v3, v3, 1.0f);
        FastVecCross(v4, v3, frame);
        matrix_mul_vec3(move_vec, vars, frame);
        FastVecAdd(move_vec, parent + 0x10, move_vec);
        follower_set_push_vector(owner, move_vec);
        break;
    case 1: if (follower_has_reached_target(owner))follower_start_random_push_pal(owner);
        break;
    case 13: if (follower_has_reached_target(owner))follower_start_push_from_target_pal(owner);
        break;
    }
}
