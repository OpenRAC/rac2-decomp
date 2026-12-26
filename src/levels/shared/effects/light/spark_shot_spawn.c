#include "common.h"
#include "structs/moby.h"

typedef struct {
    f32 velocity[4];
    s16 timer;
    s16 count;
    u8 *owner;
    s32 value;
} SpawnVars;

extern void moby_init_child_from_parent(u8 *, u8 *);
extern f32 fast_arc_tan(f32, f32);
extern f32 vec_length_xy(void *);
extern f32 g_spark_shot_speed_scale __attribute__((sda));

/* Creates a shot (moby class 2674) at a position, aimed along a direction, owned by another object. */
u8 *spark_shot_spawn(u8 *owner, void *position, f32 *velocity, s32 value)
{
    Moby *object = CreateMoby(0xA72 /* moby class 2674 */);
    SpawnVars *vars;
    if (object != 0) {
        vars = object->pvars;
        moby_init_child_from_parent(object, owner);
        qcopy(object->position, position);
        object->rot[2] = fast_arc_tan(velocity[0], velocity[1]);
        object->rot[1] = -fast_arc_tan(vec_length_xy(velocity), velocity[2]);
        qcopy(vars, velocity);
        vars->value = value;
        vars->timer = 0x5A;
        vars->owner = owner;
        vars->count = 0;
        object->scale = *(f32 *)(object->pclass + 0x24) * g_spark_shot_speed_scale;
    }
    return object;
}
