#include "common.h"
#include "structs/hero.h"
#include "vector_math.h"

extern unsigned char g_hero_l03[];
extern void SetHeroMode_pal(int, int, void *);

/* Fires a trigger on the object when the hero is standing close to it. */
void moby_trigger_when_hero_near_pal(unsigned char *object) {
    Hero *hero = g_hero_l03;

    if (hero->vehicle_mode == HERO_AS_RATCHET)
        if (fast_vec_dist(&hero->motion, object + 0x10) < 1.7f)
            SetHeroMode_pal(1, 0x3F, object);
}
