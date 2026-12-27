#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/spark_trail.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"


extern void part_l00_spawn_spark_spray_2(void *);

/* Creates a short-lived trail object and sprays sparks at its position. */
void *spark_trail_create(char *origin, char *direction, VecQuad *position, char *owner)
{
    Moby *object = CreateMoby(MOBY_CLASS_SPARK_TRAIL);

    if (object != 0) {
        SparkTrailVars *vars = object->pvars;
        float tmp[4];

        object->update_dist = 0xFF;
        object->draw_dist = 0xFF;
        object->in_view = 1;
        object->state = 0;
        object->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        vec_scale_to_length(vars->velocity, direction, PER_SEC(8));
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
