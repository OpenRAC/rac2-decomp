#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "pvars/large_spark_trail.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/render.h"
extern int g_large_spark_trail_lifetime __attribute__((sda));
extern void SpawnParticleTrailBurst_pal(void *);
extern void large_spark_trail_draw_ribbon(void);

/* The allocator hands out a 0xD9C-byte object; the object is set up (flag halfword, three
   header bytes), the second argument's vector is copied into it, the object is normalised
   twice and added to the first argument, and the level's own copy of SpawnParticleTrailBurst runs
   on it. */
char *large_spark_trail_create_pal(char *origin, char *direction, VecQuad *position, int owner)
{
    VecQuad local;
    Moby *object;
    char *position_ptr;
    LargeSparkTrailVars *vars;
    char *velocity;
    int lifetime;
    float lifetime_float;

    object = (char *)CreateMoby(MOBY_CLASS_LARGE_SPARK_TRAIL);
    if (object != 0) {
        object->update_dist = 0xFF;
        vars = object->pvars;
        object->draw_dist = 0xFF;
        object->in_view = 1;
        object->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        object->state = 0;
        velocity = ((char *)vars->velocity);
        position_ptr = object->position;
        vec_scale_to_length(velocity, direction, PAL_SPEED(PER_SEC(20)));
        *(VecQuad *)position_ptr = *position;
        vec_scale_to_length(&local, velocity, -0.25f);
        FastVecAdd(vars->position, origin, &local);
        lifetime = (int)PAL_FRAMES(g_large_spark_trail_lifetime);
        vars->lifetime = lifetime;
        lifetime_float = IntToFloat(lifetime);
        vars->owner = owner;
        vars->life_step = 1.0f / lifetime_float;
        SpawnParticleTrailBurst_pal(position_ptr);
        gfx_register_overlay_draw_callback(large_spark_trail_draw_ribbon, object);
    }
    return object;
}
