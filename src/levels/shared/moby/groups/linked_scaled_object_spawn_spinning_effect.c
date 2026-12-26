#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));

extern void set_identity_rotation_rows(void *);
extern int g_linked_object_spawn_counter;

/* Creates a moby of class 3645 linked to the owner at the given position, with a size scale; a nonzero flag gives it a staggered timer. */
char *linked_scaled_object_spawn_spinning_effect(char *owner, TI128 *pos, int staggered, f32 scale) {
    Moby *created = CreateMoby(0xE3D /* moby class 3645 */);
    if (created != 0) {
        u8 *ctl = created->pvars;
        *(short *)(ctl + 0x2A) = staggered;
        if ((short)staggered != 0) {
            int counter = g_linked_object_spawn_counter;
            g_linked_object_spawn_counter = counter + 1;
            created->state_time = (counter + 2) % 31;
        }
        created->flags |= 0x108;
        created->update_dist = 0xFF;
        created->draw_dist = 0x50;
        created->in_view = 1;
        created->state = 0;
        created->scale = *(f32 *)((u32)((u8 *)created->pclass) + 0x24) * scale;
        *(u32 *)(ctl + 0x20) = (u32)owner;
        qcopy(created->position, pos);
        set_identity_rotation_rows(created->rot_rows);
    }
    return created;
}
