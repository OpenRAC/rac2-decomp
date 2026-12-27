#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/large_spark_trail.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"


/* The allocator, the two vector helpers and the int-to-float helper the retail calls;
   each sits at another address in the other levels, so the level's own copies are named
   here with the address they have in level 00. */

extern int g_large_spark_trail_lifetime __attribute__((sda));

/* The bodies the retail calls reach, at 0x3FD178, 0x2E6EF8 and 0x3FCDB0 in level 00. */
extern void ref_L00_003FCA40_00(void *);
extern void ref_L00_003FCA40_01(void *, void *);
extern void ref_L00_003FCA40_02(void);

/* The allocator hands out a 0xD9C-byte object; the object is set up (flag halfword, three
   header bytes), the second argument's vector is copied into it, the object is normalised
   twice and added to the first argument, and the level's own copy of SpawnParticleTrailBurst runs
   on it. */
/* Creates a short-lived trail object from a start point, direction and position, and returns it. */
char *large_spark_trail_create(char *origin, char *direction, VecQuad *position, int owner)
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
        vec_scale_to_length(velocity, direction, PER_SEC(20));
        *(VecQuad *)position_ptr = *position;
        vec_scale_to_length(&local, velocity, -0.25f);
        FastVecAdd(vars->position, origin, &local);
        lifetime = (int)g_large_spark_trail_lifetime;
        vars->lifetime = lifetime;
        lifetime_float = IntToFloat(lifetime);
        vars->owner = owner;
        vars->life_step = 1.0f / lifetime_float;
        ref_L00_003FCA40_00(position_ptr);
        ref_L00_003FCA40_01(ref_L00_003FCA40_02, object);
    }
    return object;
}
