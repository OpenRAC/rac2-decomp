#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/hero.h"

#include "structs/moby.h"
extern float g_yeedil_lobbed_speed __attribute__((sda));
extern float g_yeedil_lobbed_accel __attribute__((sda));
extern float g_yeedil_lobbed_angle __attribute__((sda));
extern void tumbling_debris_update(char *);

/* Creates an object of the given class at the owner and throws it in an arc toward the target. Returns the new object. (PAL) */
Moby *yeedil_boss_spawn_lobbed_object_pal(Moby *owner, int class_id, char *aim_target) {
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
        speed = g_yeedil_lobbed_speed * PAL_SPEED(PER_SEC(1));
        acceleration = g_yeedil_lobbed_accel * PAL_ACCEL(PER_SEC_SQ(1));
        velocity = state + 0x10;
        obj->flags = flags;
        flight_time = 0.0f;
        FastVecSub(state, aim_target, obj->position);
        *(float *)(state + 8) = 0.0f;
        vec_scale_to_length(state, state, speed);
        FastVecCross(velocity, state, obj->rot_rows[2]);
        vec_set_direction_with_complement((float *)velocity, velocity, FastSin(g_yeedil_lobbed_angle * PAL_SPEED(DEG_PER_SEC(1))));
        *(float *)(state + 8) = weapon_compute_shot_launch_speed(obj->position, aim_target, &flight_time, speed, -acceleration);
        *(float *)(state + 0x20) = acceleration;
        *(int *)(state + 0x24) = FloatToInt(flight_time);
        *(void (**)(char *))&obj->update = tumbling_debris_update;
    }
    return obj;
}
