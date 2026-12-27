#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/hit_info.h"
#include "vector_math.h"

typedef struct {
    float v[4];
    char *source;
    int flags;
    u8 kind;
    u8 sub;
    u16 id;
    int arg1C;
    int arg20;
} AreaMessage;

extern int g_level_frame_count_l00;
extern char *g_moby_list_head_l00 __attribute__((sda));
extern float g_blast_message_radius __attribute__((sda));
extern int coll_process_hit(void *, float, int, void *, void *);
extern void moby_update_empty_3_any(void *, void *);

/* Broadcasts an area message from the object, then hands the object to every kind-0x13
   object of the list within the same radius. */
void blast_broadcast_area_message(Moby *object)
{
    AreaMessage msg;
    Moby *cursor;

    if (g_level_frame_count_l00 & 1) {
        msg.source = object;
        msg.flags = 0x10000;
        msg.kind = 8;
        msg.sub = 0;
        msg.id = (u16)object->oclass;
        msg.arg1C = 0;
        vec_clear_128(&msg);
        msg.v[3] = HIT_PUSH_MARK;
        msg.arg20 = 0;
        coll_process_hit(object->position, g_blast_message_radius, 0, g_hero.moby, &msg);
        if (g_level_frame_count_l00 & 1) {
            cursor = g_moby_list_head_l00;
            while (cursor) {
                int kind = cursor->state;
                if (kind == 0xfe) return;
                if (kind == 0xfd) return;
                if (cursor && cursor->pclass &&
                    cursor->pclass->type == 0x13) {
                    if (fast_vec_dist(cursor->position, object->position) < g_blast_message_radius)
                        moby_update_empty_3_any(cursor, object);
                }
                cursor = cursor->next;
            }
        }
    }
}
