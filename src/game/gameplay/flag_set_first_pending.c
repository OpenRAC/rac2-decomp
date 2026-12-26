#include "common.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "structs/hero.h"
#include "structs/vector.h"



extern float func_00282E80_1(char *, float *);

extern float func_00282C48_6(float);

/* Sets the first pending flag on the object and reports whether it was newly set. */
s32 flag_set_first_pending(Moby *moby) {
 u8 flags=moby->pending_flags;
 if(((flags^1)&1)!=0) {moby->pending_flags=flags|1;return 1;}
 return 0;
}

/* Sets the second pending flag and reports whether it was newly set. */
s32 flag_set_second_pending(Moby *moby) {
    u8 flags = moby->pending_flags;
    if ((flags & 2) == 0) {
        moby->pending_flags = flags | 2;
        return 1;
    }
    return 0;
}

/* Tells whether the third pending flag on the object is set. */
s32 flag_is_third_pending_set(Moby *moby) {
    return moby->pending_flags & 4;
}

extern float vec_distance_xy(char *, float *);
extern float fast_vec_dist(char *, char *);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern int g_ground_check_inhibit __attribute__((sda));

/* Rates how good a target is to aim at: its distance, made worse when it is off to the side, and worse again for the player. */
float weapon_rate_aim_target(Moby *object, char *target)
{
    char *position = object->position;
    char *destination = target + 0x10;
    float distance;
    float value = vec_distance_xy(position, (float *)destination);
    if (g_ground_check_inhibit != 0)
        value = fast_vec_dist(position, destination);
    distance = value;
    if (g_ground_check_inhibit == 0) {
        float angle = fast_arc_tan(*(float *)(target + 0x10) - object->position[0],
                                  *(float *)(target + 0x14) - object->position[1]);
        angle = FastDiffRots(angle, object->rot[2]);
        distance = distance + angle * distance;
    }
    if (target == (char *)(int)g_hero.moby)
        distance += 42.0f;
    return distance;
}

/* func_002B39A0 is matched in 002B39A0-g8.c. */

/* Calls a callee on (second pointer, first pointer + 16); if the result is not below the first float argument it returns 0, otherwise it evaluates a second callee on (a float at second+8 minus a float at first+24) and returns 1 when that is below the second float argument, else 0. */
/* Checks that the target is close enough in the flat distance and also close enough in height. */
int weapon_is_target_in_range(Moby *moby, char *point, float maxRange, float maxHeight)
{
    float distance = func_00282E80_1(point, moby->position);

    if (!(distance < maxRange))
        return 0;
    if (func_00282C48_6(*(float *)(point + 8) - moby->position[2]) < maxHeight)
        return 1;
    return 0;
}



typedef struct {
    int reserved;
    int value;
    char remainder[0xA428];
} Record;
extern Record g_effect_record_table_2[];

/* Tells whether the saved record at the given index holds the given value. */
int save_is_record_value(int value, int index) {
    return g_effect_record_table_2[index].value == value;
}

typedef struct {
    VecQuad initial, previous, current, delta;
    VecQuad matrix[4];
    float angles[4];
    VecQuad change[4];
} PoseWorkspace;
extern void euler_to_matrix(void *, void *);
extern void transform_vector(void *, void *, void *);
extern void multiply_matrix(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void mat_get_euler_angles(float *, float *);

/* Turns the object by the given angles so that a chosen point stays where it is, moving the object to make up for it. */
void moby_rotate_about_point(char *self, VecQuad *point, float x, float y, float z)
{
    PoseWorkspace work;
    work.initial = *point;
    euler_to_matrix(work.matrix, self + 0xF0);
    transform_vector(&work.previous, &work.initial, work.matrix);
    work.angles[0] = x;
    work.angles[1] = y;
    work.angles[2] = z;
    euler_to_matrix(work.change, work.angles);
    multiply_matrix(work.matrix, work.matrix, work.change);
    transform_vector(&work.current, &work.initial, work.matrix);
    FastVecSub(&work.delta, &work.previous, &work.current);
    FastVecAdd(self + 0x10, self + 0x10, &work.delta);
    mat_get_euler_angles((float *)work.matrix, (float *)(self + 0xF0));
}


/* func_002B41A8 is matched in 002B41A8.c. */

/* func_002B44C0 is defined in 002B44C0-sway-g0.c. */

extern int g_requested_setting_a __attribute__((sda));

/* Stores a value in a global setting. */
void request_set_setting_a(int value) {
    g_requested_setting_a = value;
}

extern int g_requested_setting_b __attribute__((sda));

/* Stores a value in a second global setting. */
void request_set_setting_b(int value) {
    g_requested_setting_b = value;
}

extern int g_requested_game_mode __attribute__((sda));

/* Tells whether the current request slot is the given one. */
int request_is_current_slot(int value) {
    return g_requested_game_mode == value;
}

/* func_002B49E0 is matched in 002B49E0-g8.c. */

/* func_002B4B70 is matched in 002B4B70-g8.c. */



/* func_002B4C18 is matched in 002B3868-g8.c (small data through $gp). */

extern char *moby_get_controller(void *);
extern float FastAddRotations(float, float);
extern int FastDecTimer(short *);
extern int math_random_int_range(int, int);
extern int moby_step_controller(void *, void *, float);

/* Turns toward the target by a limited angle (with an optional side-to-side swing), then runs the movement step. */
int moby_turn_toward_target_and_step(Moby *self, float *target, float amount)
{
    MoveController *data = moby_get_controller(self);
    float angle;
    if (data == 0)
        return 8;
    angle = fast_arc_tan(target[0] - self->position[0],
                         target[1] - self->position[1]);
    angle = FastAddRotations(angle, amount);
    if (data->weave_angle != 0.0f) {
        angle = FastAddRotations(angle, data->weave_angle);
        if (FastDecTimer((short *)&data->weave_timer)) {
            data->weave_angle = -data->weave_angle;
            data->weave_timer = math_random_int_range(data->weave_min_frames, data->weave_max_frames);
        }
    }
    return moby_step_controller(self, target, angle);
}


/* func_002B50E0 is matched in 002B50E0.c. */

extern int moby_step_controller(void *, void *, float);

/* Runs the movement step on an object using its own position and heading. */
int moby_step_at_own_position(Moby *moby) {
    return moby_step_controller(moby, moby->position, moby->rot[2]);
}
