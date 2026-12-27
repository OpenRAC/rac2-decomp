#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"

/* This unit is built with -G8: trooper_legs_destroy_group needs the -G8 profile. Its register
   allocation differs from the -G0 one this cc1 makes (in a -G0 unit the address of
   g_moby_group_lists_l20[arg0] lands in $a1 instead of $v1, and the loads of g_moby_group_count_l20
   come out split instead of absolute). */

extern char *g_moby_group_lists_l20[];

extern int g_moby_group_count_l20;

extern Moby *g_moby_pool_start_l20;


/* Destroys every Megacorp Trooper Legs object in the given group. */
void trooper_legs_destroy_group(s32 group) {
    char *id_list = g_moby_group_lists_l20[group];
    s32 group_byte = group & 0xFF;
    Moby *member;

    if (group_byte == 0xFF) {
        return;
    }
    if (g_moby_group_count_l20 < group) {
        return;
    }
    if (id_list == 0) {
        return;
    }
    for (;;) {
        member = &g_moby_pool_start_l20[*(u16 *)id_list & 0x7FFF];

        if (member == 0) {
            return;
        }
        if (member->oclass == MOBY_CLASS_MEGACORP_TROOPER_LEGS) {
            if (member->state != MOBY_FREE) {
                if (member->state != MOBY_DELETED) {
                    *(int *)(member->pvars + 0x20) = 0;
                    shared_counter_release(member);
                    moby_destroy_linked(member);
                    DeleteMoby(member);
                }
            }
        }
        id_list += 2;
        if ((group & 0xFF) == 0xFF || g_moby_group_count_l20 < group) return;
        if (id_list == 0) {
            return;
        }
        if (*(s16 *)(id_list - 2) >= 0) {
            continue;
        }
        if (id_list == g_moby_group_lists_l20[group]) {
            continue;
        }
        break;
    }
    return;
}
