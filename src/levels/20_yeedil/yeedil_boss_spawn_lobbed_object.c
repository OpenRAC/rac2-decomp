#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"


extern float g_yeedil_lobbed_speed __attribute__((sda));
extern float g_yeedil_lobbed_accel __attribute__((sda));
extern float g_yeedil_lobbed_angle __attribute__((sda));

extern float weapon_compute_shot_launch_speed(char *, char *, float *, float, float);
extern void tumbling_debris_update(char *);

/* Creates an object of the given class at the owner and throws it in an arc toward the target. Returns the new object. */
char *yeedil_boss_spawn_lobbed_object(Moby *owner, int class_id, char *aim_target) {
    Moby *obj = (char *)CreateMoby(class_id);
    char *state;
    char *velocity;
    float speed;
    float acceleration;
    float flight_time;
    unsigned short flags;

    if (obj != 0) {
        moby_init_child_from_parent(obj, owner);
        qcopy(obj->rot, owner->rot);
        euler_rotation_basis(obj->rot_rows, obj->rot);
        flags = obj->flags;
        flags |= 0x100;
        flags &= 0xEFDF;
        state = obj->pvars;
        speed = g_yeedil_lobbed_speed * 0.0166666675f;
        acceleration = g_yeedil_lobbed_accel * 0.000277777785f;
        velocity = state + 0x10;
        obj->flags = flags;
        flight_time = 0.0f;
        FastVecSub(state, aim_target, obj->position);
        *(float *)(state + 8) = 0.0f;
        vec_scale_to_length(state, state, speed);
        FastVecCross(velocity, state, obj->rot_rows[2]);
        vec_set_direction_with_complement((float *)velocity, (float *)velocity, FastSin(g_yeedil_lobbed_angle * 0.000290888245f));
        *(float *)(state + 8) = weapon_compute_shot_launch_speed(obj->position, aim_target, &flight_time, speed, -acceleration);
        *(float *)(state + 0x20) = acceleration;
        *(int *)(state + 0x24) = FloatToInt(flight_time);
        *(void (**)(char *))&obj->update = tumbling_debris_update;
    }
    return obj;
}
