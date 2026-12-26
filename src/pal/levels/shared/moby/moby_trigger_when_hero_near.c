#include "common.h"
#include "structs/hero.h"
#include "vector_math.h"

extern unsigned char g_hero_l03_state_block[];
extern void SetHeroMode_pal(int, int, void *);

/* Fires a trigger on the object when the hero is standing close to it. */
void moby_trigger_when_hero_near_pal(unsigned char *object) {
    Hero *hero = g_hero_l03_state_block;

    if (hero->vehicle_mode == 0)
        if (fast_vec_dist(&hero->motion, object + 0x10) < 1.7f)
            SetHeroMode_pal(1, 0x3F, object);
}
