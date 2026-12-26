#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"


extern int CollLine(void *a, void *b, int mode, void *self, int flag);
extern char *g_coll_hit_moby_view;
extern char g_coll_hit_position_view[];

/* Ask the shared helper to place a1's vector at self+0x10; on success, unless the
   level's current object is excluded (its +0xAA id is 0xFB0, or it is the object at
   g_hero_moby), copy the resident vector there and answer 1. */

/* Traces from the previous position to the moby's position and, on a hit, moves the moby to the
   hit point and returns 1. Returns 0 when nothing is hit, or when what was hit is a Thermanator
   or the hero. */
int moby_place_at_collision_point(Moby *moby, void *previous_pos)
{
    char *hit_moby;

    if (CollLine(previous_pos, moby->position, 0, moby, 0) != 0) {
        hit_moby = g_coll_hit_moby_view;
        if (hit_moby != 0 && (*(short *)(hit_moby + 0xAA) == MOBY_CLASS_THERMANATOR || hit_moby == g_hero.moby))
            return 0;
        qcopy(moby->position, g_coll_hit_position_view);
        return 1;
    }
    return 0;
}
