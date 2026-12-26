#include "common.h"
#include "structs/moby.h"


typedef struct {
    s32 pad;
    s32 first;
    s32 second;
    s32 extra;
} Entry;

/* caches the table slot the moby's vars selects, then clears the flag at the head of its
   sub-moby */
void water_select_table_slot(Moby *moby, Entry *entries, s32 *table)
{
    u8 *vars = moby->pvars;

    if (vars[0x14] == 0)
        *(s32 **)&moby->collision = &table[entries[*(s32 *)(vars + 0x1C)].first];
    else
        *(s32 **)&moby->collision = &table[entries[*(s32 *)(vars + 0x1C)].second];
    *(s32 *)((u8 *)moby->pclass + 0x10) = 0;
}
