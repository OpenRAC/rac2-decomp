#include "common.h"
#include "pvars/spark_trail.h"
#include "structs/moby.h"
#include "structs/vector.h"


extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float IntToFloat(int);
extern void part_l00_spawn_spark_spray_2(void *);

/* Creates a short-lived trail object and sprays sparks at its position. */
void *spark_trail_create(char *origin, char *direction, VecQuad *position, char *owner)
{
    Moby *object = CreateMoby(0xD5E /* moby class 3422 */);

    if (object != 0) {
        SparkTrailVars *vars = object->pvars;
        float tmp[4];

        object->update_dist = 0xFF;
        object->draw_dist = 0xFF;
        object->in_view = 1;
        object->state = 0;
        object->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        vec_scale_to_length(vars->velocity, direction, 0.13333334f);
        *(VecQuad *)object->position = *position;
        vec_scale_to_length(tmp, vars->velocity, -1.5f);
        FastVecAdd(vars->position, origin, tmp);
        vars->life = 0x14;
        vars->life_step = 1.0f / IntToFloat(0x14);
        vars->owner = owner;
        part_l00_spawn_spark_spray_2(object->position);
    }
    return object;
}
