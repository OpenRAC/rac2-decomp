#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"

#include "structs/hero.h"
extern int ref_L13_0040A480_00(void *);

/* func_L13_0040A3B0 is matched in L13_0040A3B0.c (built with -frac2-zero-ti-barrier). */


/* Turns a moby toward the hero (PAL). */
void moby_turn_toward_hero_pal(Moby *moby)
{
    char to_hero[16];
    FastVecSub(to_hero, g_hero.motion.pos, moby->position);
    creature_turn_toward_target(moby, (void *)ref_L13_0040A480_00(moby), to_hero, 0);
}

