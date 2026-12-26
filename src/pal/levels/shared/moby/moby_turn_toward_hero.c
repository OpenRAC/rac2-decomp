#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"

#include "structs/hero.h"
extern int ref_L13_0040A480_00(void *);


/* Turns a moby toward the hero (PAL). */
void moby_turn_toward_hero_pal(Moby *moby)
{
    char to_hero[16];
    FastVecSub(to_hero, g_hero.motion.pos, moby->position);
    creature_turn_toward_target(moby, (void *)ref_L13_0040A480_00(moby), to_hero, 0);
}
