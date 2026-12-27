#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "structs/flight_motion.h"

extern unsigned short *g_moby_group_lists_l05[];
extern Moby *g_moby_pool_start_l05 __attribute__((sda));

/* Count initialized entries in the tagged list; the last entry has bit15 set. */
int list_count_ready_objects(Moby *object) {
    void *head = g_moby_group_lists_l05[object->group];
    unsigned short *entry;
    int count = 0;
    int next;
    FlightMotion *state;
    if (head == 0) return 0;
    entry = (unsigned short *)head;
    do {
        state = moby_get_motion_data(&g_moby_pool_start_l05[*entry & 0x7FFF]);
        if (state) {
            next = count + 1;
            count = state->is_active != 1 ? count : next;
        }
    } while ((short)*entry++ >= 0);
    return count;
}
