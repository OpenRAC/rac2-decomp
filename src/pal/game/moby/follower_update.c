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
extern void follower_clamp_range_spawn_sparks_pal(char *), follower_check_hazard_contact_pal(char *), follower_move_toward_target(char *), follower_limit_speed(char *), UpdateBankedOrientation(char *);
extern s64 follower_try_place_at_saved_spot(char *);
extern void follower_start_random_push_pal(char *), follower_start_push_from_target_pal(char *);
extern CameraSystem g_camera_l05;

/* Update the movement state and target position of this object. */
void follower_update_pal(Moby *obj)
{
    float v[4], v1[4], v2[4], v3[4], v4[4];
    VecQuad axes[2];
    float v7[4], v8[4], v9[4], probe[4], tmp[4];
    FlightMotion *motion = moby_get_motion_data(obj);
    Camera *player;
    char *parent;
    float direction;
    if (!motion) return;
    axes[0] = 0;
    axes[1] = 0;
    ((float *)axes)[2] = 1.0f;
    ((float *)&axes[1])[0] = 1.0f;
    qcopy(motion->last_position, obj->position);
    if (follower_get_state(obj) != 8) FastVecAdd(obj->position, motion->velocity, obj->position);
    follower_clamp_range_spawn_sparks_pal(obj);
    follower_check_hazard_contact_pal(obj);
    follower_move_toward_target(obj);
    follower_limit_speed(obj);
    UpdateBankedOrientation(obj);
    player = g_camera_l05.current;
    switch (follower_get_state(obj)) {
    case 7:
        vec_scale_to_length(v, *(char **)(&motion->target) + 0xC0, -50.0f);
        FastVecAdd(v, *(char **)(&motion->target) + 0x10, v);
        follower_set_push_vector(obj, v);
        if (follower_has_reached_target(obj)) {
            follower_set_state(obj, 8);
            motion->state_timer = 750;
            direction = (rand() & 1) ? -1.0f : 1.0f;
            motion->circle_direction = direction;
            motion->circle_angle = direction < 0.0f ? (PI / 2) : -(PI / 2);
            motion->circle_radius = math_random_float_range(5.0f, 15.0f);
        }
        break;
    case 8: {
            float *basis;
            v[2] = 0;
            v[0] = FastSin(motion->circle_angle) * motion->circle_radius;
            v[1] = -FastCos(motion->circle_angle) * motion->circle_radius;
            v[3] = 0;
            motion->circle_angle = FastAddRotations(motion->circle_angle, motion->circle_direction * PAL_SPEED(PER_SEC(DEG(45))));
            qcopy(v9, player->basis[2]);
            basis = v7;
            FastVecCross(v8, &axes[1], v9);
            vec_scale_to_length(v8, v8, 1.0f);
            FastVecCross(basis, v9, v8);
            matrix_mul_vec3(v, v, basis);
            FastVecAdd(obj->position, *(char **)(&motion->target) + 0x10, v);
            follower_set_push_vector(obj, v);
            if (follower_try_place_at_saved_spot(obj))follower_set_state(obj, 9);
            if (follower_has_reached_target(obj)) {
                qcopy(probe, obj->position);
                probe[3] = 5;
                if (fast_bsphere_check(probe, 256.0f) == -1) {
                    moby_release_motion_slot(obj);
                    follower_set_state(obj, 1);
                }
            }
            break;
        }
    case 9:
        qcopy(probe, obj->position);
        probe[3] = 5;
        if (fast_bsphere_check(probe, 256.0f) == -1) {
            moby_release_motion_slot(obj);
            follower_set_state(obj, 1);
        }
        break;
    case 4:
        if (!*(char **)(&motion->target)) {
            moby_release_motion_slot(obj);
            follower_set_state(obj, 1);
            break;
        }
        vec_scale_to_length(v, *(char **)(&motion->target) + 0xC0, 25.0f);
        if (motion->has_side_offset) {
            matrix_mul_vec3(tmp, motion->side_offset, *(char **)(&motion->target) + 0xC0);
            FastVecAdd(v, tmp, v);
        }
        FastVecAdd(v, *(char **)(&motion->target) + 0x10, v);
        follower_set_push_vector(obj, v);
        if (follower_has_reached_target(obj)) {
            follower_set_state(obj, 5);
            motion->state_timer = PAL_FRAMES(math_random_int_range(300, 600));
        }
        break;
    case 5:
        if (!*(char **)(&motion->target)) {
            moby_release_motion_slot(obj);
            follower_set_state(obj, 1);
            break;
        }
        vec_scale_to_length(v, *(char **)(&motion->target) + 0xC0, 5.0f);
        if (motion->has_side_offset) {
            matrix_mul_vec3(tmp, motion->side_offset, *(char **)(&motion->target) + 0xC0);
            FastVecAdd(v, tmp, v);
        }
        FastVecAdd(v, *(char **)(&motion->target) + 0x10, v);
        follower_set_push_vector(obj, v);
        if (follower_has_reached_target(obj)) {
            moby_release_motion_slot(obj);
            follower_set_state(obj, 1);
        }
        break;
    case 6:
        if (!*(char **)(&motion->target)) {
            moby_release_motion_slot(obj);
            follower_set_state(obj, 1);
            break;
        }
        vec_scale_to_length(v, *(char **)(&motion->target) + 0xC0, 10.0f);
        vec_scale_to_length(v1, *(char **)(&motion->target) + 0xE0, 0.05f);
        if (motion->has_side_offset) {
            matrix_mul_vec3(tmp, motion->side_offset, *(char **)(&motion->target) + 0xC0);
            FastVecAdd(v, tmp, v);
        }
        FastVecAdd(v, v1, v);
        FastVecAdd(v, *(char **)(&motion->target) + 0x10, v);
        follower_set_push_vector(obj, v);
        if (follower_has_reached_target(obj)) {
            moby_release_motion_slot(obj);
            follower_set_state(obj, 1);
        }
        break;
    case 3:
        parent = *(char **)(&motion->leader);
        qcopy(v2, parent + 0xC0);
        FastVecCross(v3, v2, axes);
        vec_scale_to_length(v3, v3, 1.0f);
        FastVecCross(v4, v3, v2);
        matrix_mul_vec3(v, motion, v2);
        FastVecAdd(v, parent + 0x10, v);
        follower_set_push_vector(obj, v);
        break;
    case 1: if (follower_has_reached_target(obj))follower_start_random_push_pal(obj);
        break;
    case 13: if (follower_has_reached_target(obj))follower_start_push_from_target_pal(obj);
        break;
    }
}
