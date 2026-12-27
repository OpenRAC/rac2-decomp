#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "globals/ref_l000032e4f000.h"


extern int g_level_frame_count;
extern Moby *g_moby_list_head;
extern float g_pickup_notify_radius __attribute__((sda));
extern int pickup_start_fly_if_idle(void *, void *);


/* Looks through the live objects and reacts to each one of a certain kind that is close to this object. */
void moby_notify_nearby_of_kind_pal(Moby *object)
{
    Moby *cursor;
    if (g_level_frame_count & 1) {
        cursor = g_moby_list_head;
        while (cursor) {
            int kind = cursor->state;
            if (kind == 0xfe) return;
            if (kind == 0xfd) return;
            if (cursor && cursor->pclass &&
                ((Moby *)cursor)->pclass->type == 0x13) {
                if (fast_vec_dist(cursor->position, object->position) < g_pickup_notify_radius)
                    pickup_start_fly_if_idle(cursor, object);
            }
            cursor = cursor->next;
        }
    }
}
