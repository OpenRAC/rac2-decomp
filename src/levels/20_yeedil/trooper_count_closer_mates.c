#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/yeedil_trooper.h"
#include "vector_math.h"

extern char *g_moby_group_lists_l20[];
extern Moby *g_moby_pool_start_l20;
/* 0x1AEFF0 + 0x3FC8: read through $gp. */
extern int g_moby_group_count_l20 __attribute__((sda));

/* Counts the other objects of this object's group (the 0x7FFF-masked id list at
   g_moby_group_lists_l20[object[0x21]]) that are closer to g_hero_position than the object itself,
   skipping state 6; sets state+0x27C when fewer than two are.  The loop condition is
   the group-iteration form of group_sync_counter: its size keeps jump from duplicating the
   exit test, so the test stays at the bottom, entered by a branch, as in retail. */
/* Checks how many trooper friends are closer to the player than this one and records whether it is among the closest two. */
void trooper_count_closer_mates(Moby *object) {
    YeedilTrooperVars *state = object->pvars;
    float limit = vec_distance_xy(object->position, g_hero.motion.pos);
    unsigned short *p;
    Moby *e;
    int count = 0;

    for (p = (unsigned short *)g_moby_group_lists_l20[object->group];
         object->group != MOBY_NO_GROUP && object->group <= g_moby_group_count_l20 && p != 0 &&
         ((p != 0 && (short)p[-1] >= 0) || p == (unsigned short *)g_moby_group_lists_l20[object->group]);
         p++) {
        e = &g_moby_pool_start_l20[*p & 0x7FFF];
        if (e == 0)
            break;
        if (e != object && e->state != 6 && vec_distance_xy(e->position, g_hero.motion.pos) < limit)
            count++;
    }
    state->keeps_distance = count < 2;
}
