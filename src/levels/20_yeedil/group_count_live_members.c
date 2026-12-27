#include "common.h"
#include "structs/moby.h"

/* This unit is built with -G8: group_count_live_members needs the -G8 profile. Its register
   allocation differs from the -G0 one this cc1 makes: in a -G0 unit the address of
   g_moby_group_lists_l20[arg0] lands in $t0 instead of $v1 (the retail coalesces it with the
   shift), the loads of g_moby_group_count_l20 come out split instead of absolute. */

extern char *g_moby_group_lists_l20[];

extern int g_moby_group_count_l20;

extern Moby *g_moby_pool_start_l20;

/* Counts how many objects of a group are still alive (not in state 6). */
s32 group_count_live_members(s32 group) {
    char *id_list = g_moby_group_lists_l20[group];
    s32 group_byte = group & 0xFF;
    s32 count = 0;

    if (group_byte == 0xFF || g_moby_group_count_l20 < group || id_list == 0) goto end;
    for (;;) {
        Moby *member = &g_moby_pool_start_l20[*(u16 *)id_list & 0x7FFF];

        if (member == 0) {
            goto end;
        }
        if (member->state != 6) {
            count++;
        }
        id_list += 2;
        if ((group & 0xFF) == 0xFF || g_moby_group_count_l20 < group || id_list == 0) goto end;
        if (*(s16 *)(id_list - 2) >= 0) {
            continue;
        }
        if (id_list == g_moby_group_lists_l20[group]) {
            continue;
        }
        break;
    }
end:
    return count;
}
