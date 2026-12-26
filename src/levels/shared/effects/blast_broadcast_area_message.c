#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/hit_info.h"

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

extern int g_frame_l00_counter;
extern char *g_moby_l00_list_head __attribute__((sda));
extern float g_blast_message_radius __attribute__((sda));
extern void vec_clear_128(void *);
extern int coll_process_hit(void *, float, int, void *, void *);
extern float fast_vec_dist(void *, void *);
extern void ref_L00_003B3AF8_00(void *, void *);

/* Broadcasts an area message from the object, then hands the object to every kind-0x13
   object of the list within the same radius. */
void blast_broadcast_area_message(Moby *object)
{
    AreaMessage msg;
    char *cursor;

    if (g_frame_l00_counter & 1) {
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
        if (g_frame_l00_counter & 1) {
            cursor = g_moby_l00_list_head;
            while (cursor) {
                int kind = *(unsigned char *)(cursor + 0x20);
                if (kind == 0xfe) return;
                if (kind == 0xfd) return;
                if (cursor && *(char **)(cursor + 0x24) &&
                    *(short *)(*(char **)(cursor + 0x24) + 0x46) == 0x13) {
                    if (fast_vec_dist(cursor + 0x10, object->position) < g_blast_message_radius)
                        ref_L00_003B3AF8_00(cursor, object);
                }
                cursor = *(char **)(cursor + 0x28);
            }
        }
    }
}
