#include "common.h"
#include "vector_math.h"
#include "game/math.h"

#include "structs/moby.h"
#include "structs/vector.h"
extern float g_projectile_speed __attribute__((sda));
extern int CollLine(void *a, void *b, int c, void *d, int e);

/* Copies the owner's position, asks the vector unit whether it is inside the
   field, and marks the object when it is. */
void projectile_l00_move_check_hit_2_pal(void *obj)
{
    Moby *owner = obj;
    void *target = owner->position;
    void *source = owner->pvars;
    VecQuad local;

    *(VecQuad *)&local = *(VecQuad *)target;
    FastVecAdd(target, target, source);
    vec_add_object_direction_scaled(target, source, g_projectile_speed * 4.0000003e-05f);
    if (CollLine(&local, target, 0x10, owner, 0) != 0)
        owner->state = 8;
}
