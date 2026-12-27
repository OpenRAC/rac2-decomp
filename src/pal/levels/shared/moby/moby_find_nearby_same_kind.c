#include "common.h"
#include "vector_math.h"
#include "structs/moby.h"
extern int g_level_frame_count_l00[] __attribute__((sda));
extern char *g_moby_list_head_l00[] __attribute__((sda));
extern float g_same_kind_min_distance __attribute__((sda));
extern int pickup_start_fly_if_idle_pal(char *a, char *b);

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 pad_21[0x3];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 *unk_28;
} MobyFindNearbySameKindEntry;

/* walks the object list once the shared flag is set, stopping at either special state and
   otherwise acting on the entries whose handle reports type 0x13 */
void moby_find_nearby_same_kind_pal(Moby *target)
{
    MobyFindNearbySameKindEntry *entry;

    if ((g_level_frame_count_l00[0] & 1) == 0)
        return;

    for (entry = g_moby_list_head_l00[0]; entry != 0; entry = entry->unk_28) {
        unsigned char state = entry->state;

        if (state == 0xFE)
            return;
        if (state == 0xFD)
            return;
        if (entry == 0 || entry->unk_24 == 0 || *(short *)(entry->unk_24 + 70) != 0x13)
            continue;
        if (fast_vec_dist((u8 *)entry + 16, target->position) < g_same_kind_min_distance)
            pickup_start_fly_if_idle_pal(entry, target);
    }
}
