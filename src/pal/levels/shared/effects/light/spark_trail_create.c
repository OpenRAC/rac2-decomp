#include "common.h"
#include "pvars/spark_trail.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float IntToFloat(int);
extern void part_l00_spawn_spark_spray_2_pal(void *);

/* Creates a short-lived trail object and sprays sparks at its position (PAL: same as v1.01). */
void *spark_trail_create_pal(char *origin, char *direction, VecQuad *position, char *owner)
{
    Moby *object = CreateMoby(0xD5E);

    if (object != 0) {
        SparkTrailVars *vars = object->pvars;
        float offset[4];

        object->update_dist = 0xFF;
        object->draw_dist = 0xFF;
        object->in_view = 1;
        object->state = 0;
        object->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        vec_scale_to_length(vars->velocity, direction, 0.16000001f);
        *(VecQuad *)object->position = *position;
        vec_scale_to_length(offset, vars->velocity, -1.5f);
        FastVecAdd(vars->position, origin, offset);
        vars->life = 0x11;
        vars->life_step = 1.0f / IntToFloat(0x11);
        vars->owner = owner;
        part_l00_spawn_spark_spray_2_pal(object->position);
    }
    return object;
}
