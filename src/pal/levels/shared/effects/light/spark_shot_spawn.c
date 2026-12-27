/* spark_shot_spawn_pal, the PAL copy of spark_shot_spawn: the same C with the 90-frame timer
   becomes 75. */
#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"

typedef struct {
    f32 velocity[4];
    s16 timer;
    s16 count;
    u8 *owner;
    s32 value;
} SpawnVars;

extern f32 g_spark_shot_speed_scale __attribute__((sda));

u8 *spark_shot_spawn_pal(u8 *owner, void *position, f32 *velocity, s32 value)
{
    Moby *object = CreateMoby(MOBY_CLASS_SPARK_SHOT);
    SpawnVars *vars;
    if (object != 0) {
        vars = object->pvars;
        moby_init_child_from_parent(object, owner);
        qcopy(object->position, position);
        object->rot[2] = fast_arc_tan(velocity[0], velocity[1]);
        object->rot[1] = -fast_arc_tan(vec_length_xy(velocity), velocity[2]);
        qcopy(vars, velocity);
        vars->value = value;
        vars->timer = 0x4B;
        vars->owner = owner;
        vars->count = 0;
        object->scale = object->pclass->scale * g_spark_shot_speed_scale;
    }
    return object;
}
