#include "common.h"
#include "structs/moby.h"

typedef int Quadword __attribute__((mode(TI)));
extern void FastVecAdd(void *out, void *target, void *source);
extern void vec_add_object_direction_scaled(void *target, void *source, float value);
extern int CollLine(void *out, void *target, int size, void *owner, int mode);
extern float g_projectile_hit_push_scale __attribute__((sda));

/* Copies the object's 16-byte block into the local copy, hands it to the shared
   test and, when the test accepts it, marks the object. */
void projectile_l00_move_check_hit_pal(Moby *owner)
{
    char *target = owner->position;
    char *source = owner->pvars;
    char local[16];

    *(Quadword *)local = *(Quadword *)target;
    FastVecAdd(target, target, source);
    vec_add_object_direction_scaled(target, source, g_projectile_hit_push_scale * 4.0000003e-05f);
    if (CollLine(local, target, 0x10, owner, 0) != 0)
        *&owner->state = 8;
}
