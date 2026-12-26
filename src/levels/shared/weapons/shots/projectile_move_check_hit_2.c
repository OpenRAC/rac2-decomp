#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* The 128-bit integer mode is what reaches retail's lq/sq copies. */

extern float g_hit_check_projectile_speed __attribute__((sda));
extern void FastVecAdd(void *a, void *b, void *c);
extern void vec_add_object_direction_scaled(void *a, void *b, float c);
extern int CollLine(void *a, void *b, int c, void *d, int e);

/* The level's copy of func_00304AD0: same body, the $gp word is the level's. */
/* Moves the projectile forward and checks if it hit something; if so it switches to its hit state. */
void projectile_l00_move_check_hit_2(void *moby)
{
    Moby *owner = moby;
    void *target = owner->position;
    void *source = owner->pvars;
    VecQuad local;

    *(VecQuad *)&local = *(VecQuad *)target;
    FastVecAdd(target, target, source);
    vec_add_object_direction_scaled(target, source, g_hit_check_projectile_speed * 2.7777778e-05f);
    if (CollLine(&local, target, 0x10, owner, 0) != 0)
        owner->state = 8;
}
