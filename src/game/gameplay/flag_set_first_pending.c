#include "common.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"


/* Returns 1 once after each moby_set_state: the time to set up the new state. */
s32 moby_enters_state(Moby *moby) {
 u8 flags=moby->state_flags;
 if(((flags^MOBY_STATE_STARTED)&MOBY_STATE_STARTED)!=0) {moby->state_flags=flags|MOBY_STATE_STARTED;return 1;}
 return 0;
}

/* Returns 1 once after the behavior (the step inside a state) was set. */
s32 moby_enters_behavior(Moby *moby) {
    u8 flags = moby->state_flags;
    if ((flags & MOBY_BEHAVIOR_STARTED) == 0) {
        moby->state_flags = flags | MOBY_BEHAVIOR_STARTED;
        return 1;
    }
    return 0;
}

/* Tells whether another moby or a trigger switched this one on (moby_switch). */
s32 moby_is_switched_on(Moby *moby) {
    return moby->state_flags & MOBY_SWITCHED_ON;
}

extern int g_spherical_world __attribute__((sda));

/* Rates how good a target is to aim at: its distance, made worse when it is off to the side, and worse again for the player. */
float weapon_rate_aim_target(Moby *object, Moby *target)
{
    char *position = object->position;
    char *destination = target->position;
    float distance;
    float value = vec_distance_xy(position, destination);
    if (g_spherical_world != 0)
        value = fast_vec_dist(position, destination);
    distance = value;
    if (g_spherical_world == 0) {
        float angle = fast_arc_tan(target->position[0] - object->position[0],
                                  target->position[1] - object->position[1]);
        angle = FastDiffRots(angle, object->rot[2]);
        distance = distance + angle * distance;
    }
    if (target == (char *)(int)g_hero.moby)
        distance += 42.0f;
    return distance;
}

/* Calls a callee on (second pointer, first pointer + 16); if the result is not below the first float argument it returns 0, otherwise it evaluates a second callee on (a float at second+8 minus a float at first+24) and returns 1 when that is below the second float argument, else 0. */
/* Checks that the target is close enough in the flat distance and also close enough in height. */
int weapon_is_target_in_range(Moby *moby, char *point, float maxRange, float maxHeight)
{
    float distance = vec_distance_xy(point, moby->position);

    if (!(distance < maxRange))
        return 0;
    if (math_fabs(*(float *)(point + 8) - moby->position[2]) < maxHeight)
        return 1;
    return 0;
}


typedef struct {
    int reserved;
    int value;
    char remainder[0xA428];
} FlagFirstPendingRecord;
extern FlagFirstPendingRecord g_effect_record_table_2[];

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

/* Turns the object by the given angles so that a chosen point stays where it is, moving the object to make up for it. */
void moby_rotate_about_point(Moby *self, VecQuad *point, float x, float y, float z)
{
    PoseWorkspace work;
    work.initial = *point;
    euler_to_matrix(work.matrix, self->rot);
    transform_vector(&work.previous, &work.initial, work.matrix);
    work.angles[0] = x;
    work.angles[1] = y;
    work.angles[2] = z;
    euler_to_matrix(work.change, work.angles);
    multiply_matrix(work.matrix, work.matrix, work.change);
    transform_vector(&work.current, &work.initial, work.matrix);
    FastVecSub(&work.delta, &work.previous, &work.current);
    FastVecAdd(self->position, self->position, &work.delta);
    mat_get_euler_angles((float *)work.matrix, self->rot);
}


extern int g_requested_setting_a __attribute__((sda));

/* Stores a value in a global setting. */
void request_set_setting_a(int value) {
    g_requested_setting_a = value;
}

extern int g_game_mode_delay __attribute__((sda));

/* Waits so many frames before a requested game mode starts. */
void game_mode_set_delay(int value) {
    g_game_mode_delay = value;
}

extern int g_requested_game_mode __attribute__((sda));

/* Tells whether the current request slot is the given one. */
int game_mode_is_requested(int value) {
    return g_requested_game_mode == value;
}


extern MoveController *moby_get_controller(void *);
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


extern int moby_step_controller(void *, void *, float);

/* Runs the movement step on an object using its own position and heading. */
int moby_step_at_own_position(Moby *moby) {
    return moby_step_controller(moby, moby->position, moby->rot[2]);
}
