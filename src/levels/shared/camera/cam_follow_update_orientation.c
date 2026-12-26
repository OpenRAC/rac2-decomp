#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/vector.h"

#ifndef RAC2_T_V4_F0FBA48D3
#define RAC2_T_V4_F0FBA48D3
#endif

extern void func_00282CF0_2(void *b, void *c, void *d);

extern void vec_scale_to_length(void *dst, void *src, float x);

extern void FastVecAdd(void *c, void *c2, void *s);

extern void func_00282CF0_2(void *b, void *c, void *p);

extern void vec_scale_to_length(void *dst, void *src, float y);

extern void FastVecAdd(void *b, void *p, void *s);

extern void func_00282CF0_2(void *b, void *s, void *e);

extern char D_L00_001BF220_1[];

extern void func_00282CF0_7(char *local, char *data);

extern float func_00282DB0_1(char *local, char *p);

extern float g_follow_cam_lerp_factor __attribute__((sda));

extern void func_00282CF0_4(float *out, char *a, char *b);

extern void lerp_vector(float *out, char *a, char *b, float k);

extern float FastVecLength(void *v);

extern void func_00282F20_3(float *out, float *in, float k);

extern char *g_weapon_view_state;

extern void func_00282CF0_8(char *dst, char *a, char *b);

extern void follow_camera_turn_to_point(Camera *a0, char *a1, float t);

extern float follow_camera_turn_to_direction(char *a0, char *a1, float t);

/* func_L00_004224D0 is in L00_004224D0-main-g8.c (-G8, -frac2-qcopy). */

typedef struct { Vec4f row[3]; } Matrix;
typedef struct {
    Vec4f up, scaled, delta, endpoint, transformed, offset;
    Matrix basis;
    Vec4f difference;
} CameraScratch;
extern char *g_follow_camera_object;
extern int g_cam_collision_line_mask MACRO_ADDR;
extern Vec4f g_hero_l00_position;
extern Vec4f g_camera_up_vector;
extern void copy_matrix3x4(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern int CollLine(void *, void *, unsigned int, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);

/* Places the follow camera and rebuilds its direction vectors. When asked, it first moves the camera to its spot behind the hero, pulling it in if a wall is in the way. */
void cam_follow_update_orientation(int reposition)
{
    CameraScratch scratch;
    char *object = g_follow_camera_object;
    FollowCameraState *state = *(char **)(object + 0x70);
    FollowCameraOrbit *movement = &state->orbit;
    FollowCameraTarget *transform = &state->target;
    char *position;
    char *target;
    float length;
    if (reposition) {
        scratch.offset.x = -movement->distance;
        scratch.offset.y = 0.0f;
        scratch.offset.z = movement->height;
        scratch.offset.w = 0.0f;
        copy_matrix3x4(&scratch.basis, &g_hero);
        matrix_mul_vec3(&scratch.transformed, &scratch.offset, transform->moby->rot_rows);
        target = object + 0x30;
        FastVecAdd(target, transform, &scratch.transformed);
        FastVecScale(&scratch.scaled, transform->moby->rot_rows[2], transform->look_height);
        FastVecAdd(&scratch.endpoint, transform, &scratch.scaled);
        if (CollLine(&scratch.endpoint, target, g_cam_collision_line_mask, g_hero.moby, 0)) {
            FastVecSub(&scratch.difference, &g_hero_l00_position, &scratch.endpoint);
            length = FastVecLength(&scratch.difference);
            if (length == 0.0f) {
                qcopy(target, &scratch.endpoint);
            } else {
                FastVecScale(&scratch.difference, &scratch.difference, (length - 0.5f) / length);
                FastVecAdd(target, &scratch.endpoint, &scratch.difference);
            }
        }
    }
    position = object + 0x30;
    {
        float *previous = (float *)(object + 0x64);
        previous[0] = *(float *)position;
        previous[1] = *(float *)(position + 4);
        previous[2] = *(float *)(position + 8);
    }
    qcopy(&scratch.up, &g_camera_up_vector);
    vec_scale_to_length(&scratch.scaled, &scratch.up, transform->look_height);
    FastVecAdd(&scratch.endpoint, &scratch.scaled, transform);
    FastVecSub(&scratch.delta, &scratch.endpoint, position);
    vec_scale_to_length(object, &scratch.delta, 1.0f);
    qcopy(object + 0x20, &scratch.up);
    FastVecCross(object + 0x10, object, object + 0x20);
    vec_scale_to_length(object + 0x10, object + 0x10, 1.0f);
    FastVecCross(object + 0x20, object + 0x10, object);
    qcopy(object + 0x40, object);
}

/* func_L00_00423038 is in a separate compilation unit. */


/* func_L00_004233F8 is in L00_004233F8-g8.c. */


/* func_L00_004237C8 is in a separate compilation unit. */

/* func_L00_004239A8 is in L00_004239A8-g8.c. */

/* Camera check that does nothing and always answers no. */
int cam_check_noop(void)
{
    char unused[80];

    return 0;
}

/* reads a pointer from the field at +112 of the first argument, advances it by 176, then runs three 16-byte records and two float parameters through a fixed sequence of seven calls that alternate between three helpers */
void cam_compute_push_out(Camera *camera, void *result, void *point, void *direction,
                                      void *original, float push_amount, float blend)
{
    VecQuad delta, scaled, to_goal, blended;
    void *movement = (void *)((int)camera->state_buf);

    movement = (void *)((int)movement + 176);

    func_00282CF0_2(&delta, point, direction);
    vec_scale_to_length(&scaled, &delta, push_amount);
    FastVecAdd(point, point, &scaled);
    func_00282CF0_2(&to_goal, point, movement);
    vec_scale_to_length(&to_goal, &to_goal, blend);
    FastVecAdd(&blended, movement, &to_goal);
    func_00282CF0_2(result, &blended, original);
}

/* func_L00_00423CA8 is in L00_00423CA8-g8.c. */

/* Returns 0 unless the second argument equals 1; then it takes a pointer out of the first argument's field at +112, adds 352 to it, passes a 16-byte stack buffer and a data symbol to one routine, passes the same buffer and the shifted pointer to a second routine that returns a float, and returns 1 only when that float is below zero. */
int cam_is_step_behind_plane(int camera, int index)
{
    char vec[16];
    int movement_ptr;
    int result;

    if (index != 1) {
        result = 0;
    } else {
        movement_ptr = *(int *)(camera + 112) + 352;
        func_00282CF0_7(vec, D_L00_001BF220_1);
        result = func_00282DB0_1(vec, (char *)movement_ptr) < 0.0f ? 1 : 0;
    }
    return result;
}

/* func_L00_004240D8 is in L00_004240D8-g8-dbg.c. */

/* func_L00_004243C0 is in L00_004243C0-g8-dbg.c. */

extern char *g_follow_camera_object;

/* Checks whether the camera request slot holds this request and, if so, clears it. Returns -1 if the camera is not in the normal mode. */
int cam_release_request_slot(int request)
{
    Camera *camera = g_follow_camera_object;
    FollowCameraState *state;

    if (camera->id != 0) {
        return -1;
    }
    state = camera->state_buf;
    if (state->control.volume == request) {
        state->control.volume = 0;
        return 1;
    }
    return 0;
}

/* func_L00_00424978 is matched in L00_00424978.c (built with -mno-split-addresses). */

/* Sets a new camera goal value and its speed, and can also set the current value straight away. */
void follow_camera_set_distance(int also_set_current, float goal, float rate)
{
    Camera *camera = g_follow_camera_object;

    if (camera->id == 0) {
        FollowCameraState *state = camera->state_buf;
        FollowCameraOrbit *block = &state->orbit;

        block->distance_set = 1;
        block->distance_stiffness = rate;
        block->distance_goal = goal;
        if (also_set_current) {
            block->rest_distance = goal;
        }
    }
}

/* Stores the two incoming floats and a flag into the block at +352 of the owner object. */
void follow_camera_set_height(float first_value, float second_value)
{
    Camera *camera = g_follow_camera_object;

    if (camera->id == 0) {
        FollowCameraState *state = camera->state_buf;
        FollowCameraOrbit *block = &state->orbit;

        block->height_set = 1;
        block->height_goal = first_value;
        block->height_stiffness = second_value;
    }
}

/* Sets a flag and a value on the block at +96; the value is offset by a shared float when a0 is set. */
void follow_camera_set_look_height(int add_base, float offset, float speed)
{
    Camera *camera = g_follow_camera_object;

    if (camera->id == 0) {
        FollowCameraState *state = camera->state_buf;
        FollowCameraTarget *block = &state->target;

        block->look_height_set = 1;
        block->look_height_stiffness = speed;
        if (add_base) {
            block->look_height_goal = *(float *)(g_weapon_view_state + 0x110) + offset;
        } else {
            block->look_height_goal = offset;
        }
    }
}

/* Stores one float and two scaled by an arcsecond-sized constant into the block at +32. */
void follow_camera_set_view_offset(float distance, float yaw, float pitch)
{
    Camera *camera = g_follow_camera_object;

    if (camera->id == 0) {
        FollowCameraState *state = camera->state_buf;
        FollowCameraView *block = &state->view;

        block->side_offset = distance;
        block->yaw_limit = yaw * 4.848137450608192e-06f;
        block->pitch_limit = pitch * 4.848137450608192e-06f;
    }
}

/* Sets one camera tuning value. */
void follow_camera_set_auto_pitch(float value)
{
    Camera *camera = g_follow_camera_object;

    if (camera->id == 0) {
        FollowCameraState *state = camera->state_buf;
        state->turn.auto_pitch = value;
    }
}

/* Sets the camera's on/off value. */
void set_follow_camera_orbit_clamp_mode(int value)
{
    Camera *camera = g_follow_camera_object;

    if (camera->id == 0) {
        FollowCameraState *state = camera->state_buf;
        state->keep_orbit = (short)value;
    }
}

/* Stores each incoming float only when it is not zero. */
void follow_camera_set_lateral_spring(float first, float second)
{
    Camera *camera = g_follow_camera_object;

    if (camera->id == 0) {
        FollowCameraState *state = camera->state_buf;
        FollowCameraTarget *block = &state->target;

        if (first != 0.0f) {
            block->side_stiffness = first;
        }
        if (second != 0.0f) {
            block->side_damping = second;
        }
    }
}

/* Sets two camera speed values, skipping any that are zero. */
void follow_camera_set_up_spring(float first, float second)
{
    Camera *camera = g_follow_camera_object;

    if (camera->id == 0) {
        FollowCameraState *state = camera->state_buf;
        FollowCameraTarget *block = &state->target;

        if (first != 0.0f) {
            block->up_stiffness = first;
        }
        if (second != 0.0f) {
            block->up_damping = second;
        }
    }
}

/* Turns on a camera flag. */
void follow_camera_no_pull_back(void)
{
    Camera *camera = g_follow_camera_object;

    if (camera->id == 0) {
        FollowCameraState *state = camera->state_buf;
        state->control.no_pull_back = 1;
    }
}

/* Turns on a camera lock flag. */
void follow_camera_start_slide(void)
{
    Camera *camera = g_follow_camera_object;

    if (camera->id == 0) {
        FollowCameraState *state = camera->state_buf;
        state->target.sliding = 1;
    }
}

/* Turns on two input flags for the camera. */
void follow_camera_lock_stick(void)
{
    Camera *camera = g_follow_camera_object;

    if (camera->id == 0) {
        FollowCameraState *state = camera->state_buf;
        FollowCameraTurn *block = &state->turn;

        block->flags |= 3;
    }
}

extern char g_camera_move_state[];
extern float FastVecDot(void *, void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecSub(void *, void *, void *);
extern void FastVecCross(void *, void *, void *);
extern float FastArcSin(float);
extern float fast_subtract_rotations(float, float);
extern float math_fabs(float);
extern float cubic_hermite_scalar(float, float, float, float, float);

/* Turns the camera sideways to face a direction. It works out the signed angle between the camera and the target and stores a steering amount. */
float follow_camera_turn_to_direction(char *object, char *vector, float threshold)
{
    float temporary[4] __attribute__((aligned(16)));
    float first[4] __attribute__((aligned(16)));
    float second[4] __attribute__((aligned(16)));
    float cross[4] __attribute__((aligned(16)));
    FollowCameraState *state = *(char **)(object + 0x70);
    FollowCameraTurn *output = &state->turn;
    FollowCameraOrbit *direction = &state->orbit;
    CameraFollow *camera = g_camera_move_state;
    char *up = camera->up;
    float dot;
    float length;
    float angle;
    float signed_angle = 0.0f;
    float sign;
    float factor;
    FastVecScale(temporary, up, FastVecDot(vector, up));
    FastVecSub(first, vector, temporary);
    FastVecScale(temporary, up, FastVecDot(direction, up));
    FastVecSub(second, direction, temporary);
    dot = FastVecDot(first, second);
    length = FastVecLength(first);
    if (length == 0.0f) return 0.0f;
    length *= FastVecLength(second);
    if (length == 0.0f) return 0.0f;
    angle = 1.57079632679f - FastArcSin(dot / length);
    sign = -1.0f;
    FastVecCross(cross, first, up);
    if (FastVecDot(cross, second) >= 0.0f) sign = 1.0f;
    signed_angle = fast_subtract_rotations(3.14159265359f, angle);
    if (threshold != 0.0f && math_fabs(signed_angle) > threshold) return signed_angle;
    factor = cubic_hermite_scalar(-1.0f, 0.0f, 1.0f, 0.0f, signed_angle * 0.63661975f);
    if (factor > 1.0f) factor = 1.0f;
    output->auto_yaw = factor * sign;
    return signed_angle;
}

/* Builds a vector from a1 and the +96 source block, then feeds it to the inner routine. */
void follow_camera_turn_to_point(Camera *camera, char *target, float threshold)
{
    char direction[16];

    func_00282CF0_8(direction, target, ((char *)camera->state_buf) + 96);
    follow_camera_turn_to_direction(camera, direction, threshold);
}

/* Stores a non-zero value, then hands it to the inner routine. */
void follow_camera_turn_to_direction_at(char *target, float strength, float threshold)
{
    Camera *camera = g_follow_camera_object;

    if (camera->id == 0 && strength != 0.0f) {
        FollowCameraState *state = camera->state_buf;

        state->turn.yaw_speed = strength;
        follow_camera_turn_to_direction(camera, target, threshold);
    }
}

/* Stores the value, then builds a vector and hands it to the inner routine. */
void follow_camera_turn_to_point_at(char *target, float strength, float threshold)
{
    Camera *camera = g_follow_camera_object;

    if (camera->id == 0) {
        FollowCameraState *state = camera->state_buf;

        state->turn.yaw_speed = strength;
        follow_camera_turn_to_point(camera, target, threshold);
    }
}


/* func_L00_00425118 is in L00_00425118-g8.c. */

/* Builds three vectors from an owner block, blends the stored value toward the closest of the sampled vector length and the stored reference gap, and writes the remaining gap back. */
void follow_camera_keep_reach(Camera *camera)
{
    FollowCameraState *state = camera->state_buf;
    FollowCameraCollision *follow = &state->collision;
    FollowCameraOrbit *movement = &state->orbit;
    float offset[4];
    float reach, max_reach, current;

    if (state->keep_orbit <= 0) return;
    func_00282CF0_4(offset, state, state->target.origin);
    lerp_vector((float *)movement, movement, (char *)offset, g_follow_cam_lerp_factor);
    reach = FastVecLength((float *)movement);
    max_reach = movement->distance;
    if (max_reach < reach) {
        reach = max_reach;
        func_00282F20_3((float *)movement, (float *)movement, reach);
        current = movement->distance;
    } else {
        float min_reach = max_reach - follow->pull_in;
        if (reach < min_reach) {
            reach = min_reach;
            func_00282F20_3((float *)movement, (float *)movement, reach);
        }
        current = movement->distance;
    }
    follow->pull_in = current - reach;
}

/* func_L00_00425560 is in L00_004224D0-follow-g8.c. */

/* func_L00_00425A98 is in a separate compilation unit. */

/* func_L00_00425CD0 is in L00_004224D0-g8.c (-G8). */

/* Walks the 64x64 owner table and dispatches every type-5 entry of each populated block. */
/* One 0x30-byte entry of a collision-grid cell (layout as in L00_002D7940-grid.c);
 * entries of type 5 carry an index into the 0x80-byte records at D_L00_001B1F94. */
typedef struct GridCellEntry {
    unsigned char unknown_00[16];
    int type;
    int index;
    unsigned char unknown_18[24];
} GridCellEntry;

/* The grid base pointer uses the measured absolute macro-address form. */
extern char *g_collision_grid_data[] __attribute__((sda));
extern char *g_collision_sphere_table[] __attribute__((sda));

/* Visits every cell of the 64x64 collision grid and passes each type-5 entry's record to func_00282DF0. */
void coll_visit_grid_entries(void)
{
    int y, x, k;

    for (y = 0; y < 64; y++) {
        for (x = 0; x < 64; x++) {
            int idx = y * 64 + x;
            char *base = g_collision_grid_data[0];
            int cell = ((int *)base)[idx];

            if (cell == 0) {
                continue;
            }
            cell += (int)base;
            for (k = 0; k < *(int *)cell; k++) {
                GridCellEntry *entry = (GridCellEntry *)((char *)cell + 16) + k;

                if (entry->type == 5) {
                    FastVecLength(g_collision_sphere_table[0] + (entry->index << 7));
                }
            }
        }
    }
}
