#include "common.h"
#include "pvars/spawner3098.h"
extern s32 g_moby_array[] MACRO_ADDR;
extern s32 moby_count_group_not_in_state(s32, s32);
extern s32 GetFirstMobyInGroup(s32 *, s32, s32, s32);

/* Counts the entries in two lists, stores the total, and returns which slot the first found entry is in (-1 if none). */
s32 list_count_entries(s32 unused, Spawner3098Vars *obj)
{
    s32 total;
    s32 found;
    s32 slot = -1;
    total = moby_count_group_not_in_state(obj->group_134, -1);
    total += moby_count_group_not_in_state(obj->group_138, -1);
    obj->alive_count = total;
    found = 0;
    if (GetFirstMobyInGroup(&found, obj->group_134, 1, 1) == 0 || GetFirstMobyInGroup(&found, obj->group_138, 1, 1) == 0) {
        slot = (found - g_moby_array[0]) >> 8;
    }
    return slot;
}
