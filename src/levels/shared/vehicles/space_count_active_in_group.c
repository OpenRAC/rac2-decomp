#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "structs/flight_motion.h"

extern unsigned short *g_moby_group_lists_l05[];
extern Moby *g_moby_pool_start_l05 __attribute__((sda));

/* How many enemies of the group that this moby leads are active. */
int space_count_active_in_group(Moby *object) {
    void *head = g_moby_group_lists_l05[object->group];
    unsigned short *entry;
    int count = 0;
    int next;
    FlightMotion *state;
    if (head == 0) return 0;
    entry = (unsigned short *)head;
    do {
        state = moby_get_flight_motion(&g_moby_pool_start_l05[*entry & 0x7FFF]);
        if (state) {
            next = count + 1;
            count = state->is_active != 1 ? count : next;
        }
    } while ((short)*entry++ >= 0);
    return count;
}
