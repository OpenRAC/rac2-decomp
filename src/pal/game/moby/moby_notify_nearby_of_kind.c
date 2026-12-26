#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
extern int g_game_time;
extern char *g_moby_list_head;
extern float g_pickup_notify_radius __attribute__((sda));
extern int pickup_start_fly_if_idle(void *, void *);

/* Looks through the live objects and reacts to each one of a certain kind that is close to this object. */
void moby_notify_nearby_of_kind_pal(char *object)
{
    Moby *cursor;
    if (g_game_time & 1) {
        cursor = g_moby_list_head;
        while (cursor) {
            int kind = cursor->state;
            if (kind == 0xfe) return;
            if (kind == 0xfd) return;
            if (cursor && cursor->pclass &&
                *(short *)(*(char **)((char *)cursor + 0x24) + 0x46) == 0x13) {
                if (fast_vec_dist(cursor->position, object + 0x10) < g_pickup_notify_radius)
                    pickup_start_fly_if_idle(cursor, object);
            }
            cursor = cursor->next;
        }
    }
}
