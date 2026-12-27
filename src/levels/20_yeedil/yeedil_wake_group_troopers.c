#include "common.h"
#include "structs/moby.h"

/* -G8: the group-index bound g_moby_group_count_l20 is read through $gp. */

extern int g_moby_group_count_l20 __attribute__((sda));
extern Moby *g_moby_pool_start_l20;
extern unsigned short *g_moby_group_lists_l20[];

/* For each entity of the object's group that has class 0xD0F and whose state has bit 0 set and
   word 0x420 equal to 1, sets the state byte to 2 and clears bit 1 of the entity's flags. */
/* Wakes up the troopers of this group that were waiting, switching them to their next state. */
void yeedil_wake_group_troopers(Moby *moby) {
    unsigned short *q;
    Moby *member;

    if (moby->group == MOBY_NO_GROUP)
        return;
    q = g_moby_group_lists_l20[moby->group];
    while (moby->group != MOBY_NO_GROUP && moby->group <= g_moby_group_count_l20 && q != 0 &&
           ((q != 0 && (short)q[-1] >= 0) || q == g_moby_group_lists_l20[moby->group])) {
        char *trooper_vars;

        member = &g_moby_pool_start_l20[*q & 0x7FFF];
        if (member == 0)
            break;
        if (member->oclass == MOBY_CLASS_MEGACORP_TROOPER_LEGS) {
            trooper_vars = member->pvars;
            if (trooper_vars != 0 && (trooper_vars[0x302] & 1) && *(int *)(trooper_vars + 0x420) == 1) {
                trooper_vars[0x302] = 2;
                member->flags &= ~MOBY_NO_UPDATE;
            }
        }
        q++;
    }
}
