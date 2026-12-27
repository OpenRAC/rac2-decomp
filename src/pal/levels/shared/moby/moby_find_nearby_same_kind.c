#include "common.h"
#include "vector_math.h"
#include "structs/moby.h"
extern int g_level_frame_count_l00[] __attribute__((sda));
extern char *g_moby_list_head_l00[] __attribute__((sda));
extern float g_same_kind_min_distance __attribute__((sda));
extern int pickup_start_fly_if_idle_pal(char *a, char *b);

/* walks the object list once the shared flag is set, stopping at either special state and
   otherwise acting on the entries whose handle reports type 0x13 */
void moby_find_nearby_same_kind_pal(Moby *target)
{
    char *entry;

    if ((g_level_frame_count_l00[0] & 1) == 0)
        return;

    for (entry = g_moby_list_head_l00[0]; entry != 0; entry = *(char **)(entry + 0x28)) {
        unsigned char state = *(unsigned char *)(entry + 0x20);

        if (state == 0xFE)
            return;
        if (state == 0xFD)
            return;
        if (entry == 0 || *(int *)(entry + 0x24) == 0 || *(short *)(*(int *)(entry + 0x24) + 70) != 0x13)
            continue;
        if (fast_vec_dist(entry + 16, target->position) < g_same_kind_min_distance)
            pickup_start_fly_if_idle_pal(entry, target);
    }
}
