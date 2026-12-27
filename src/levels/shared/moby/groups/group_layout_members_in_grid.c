#include "common.h"
#include "structs/flight_motion.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
extern int moby_get_link_value(char *);
extern unsigned short *g_moby_group_lists_l05[];
extern Moby *g_moby_pool_start_l05 MACRO_ADDR;
extern signed char g_group_grid_layout[];
/* Spreads the listed child objects out in a grid pattern around the parent, picking one of two layouts at random. */
void group_layout_members_in_grid(Moby *obj)
{
    unsigned short *entry;
    FlightMotion *child;
    FlightMotion *parent;
    int off, choice, ordinal, i, count, row;

    short entry_word;
    if (g_moby_group_lists_l05[obj->group] == 0) return;
    parent = moby_get_motion_data(obj);
    ordinal = 1;
    choice = rand() % 2;
    entry = g_moby_group_lists_l05[obj->group];
    do {
        off = (*entry & 0x7fff) << 8;
        child = moby_get_motion_data((u8 *)g_moby_pool_start_l05 + off);
        if (moby_is_in_use((u8 *)g_moby_pool_start_l05 + off) &&
            !moby_get_link_value((u8 *)g_moby_pool_start_l05 + off) &&
            child->group_id == parent->group_id) {
            float left = -10.5f, right = 10.5f;
            child->formation_place = ordinal++;
            count = -1;
            for (i = 0; i < 25; i++) {
                if (g_group_grid_layout[i + choice * 25 + (parent->member_count - 3) * 50]) {
                    if (++count == child->formation_place) {
                        *(int *)&child->formation_offset[2] = 0;
                        row = i / 5;
                        child->formation_offset[0] = IntToFloat(row) * left;
                        child->formation_offset[1] = IntToFloat(i - (i / 5) * 5 - 2) * right;
                        break;
                    }
                }
            }
        }
        entry_word = *(short *)entry;
        entry++;
        if (entry_word < 0) break;
        if (ordinal == parent->member_count) break;
    } while (entry_word >= 0);
}
