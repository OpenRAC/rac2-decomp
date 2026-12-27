#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
extern int g_level_frame_count;
extern Moby *g_moby_list_head;
extern float g_pickup_attract_radius __attribute__((sda));
extern int pickup_start_fly_if_idle(void *, void *);

/* Every other frame, makes each nearby class 19 moby start to fly away from the object (PAL: same as USA v1.01). */
void moby_push_nearby_away_pal(char *object)
{
    Moby *cursor;
    if (g_level_frame_count & 1) {
        cursor = g_moby_list_head;
        while (cursor) {
            int kind = cursor->state;
            if (kind == 0xfe) return;
            if (kind == 0xfd) return;
            if (cursor && cursor->pclass &&
                *(short *)(*(char **)((char *)cursor + 0x24) + 0x46) == 0x13) {
                if (fast_vec_dist(cursor->position, object + 0x10) < g_pickup_attract_radius)
                    pickup_start_fly_if_idle(cursor, object);
            }
            cursor = cursor->next;
        }
    }
}
