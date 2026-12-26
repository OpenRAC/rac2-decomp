#include "common.h"
#include "pvars/spin_shrink.h"
#include "structs/moby.h"
#include "structs/vector.h"


extern void set_identity_rotation_rows(void *);
extern int g_linked_object_spawn_counter;

/* Creates a moby of class 3643 linked to the owner at the given position, with a size scale; a nonzero flag gives it a staggered timer. */
char *linked_scaled_object_spawn_spin_shrink(char *owner, VecQuad *pos, int staggered, f32 scale) {
    Moby *created = CreateMoby(0xE3B /* moby class 3643 */);
    if (created != 0) {
        SpinShrinkVars *ctl = created->pvars;
        ctl->staggered = staggered;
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
        ctl->owner = (u32)owner;
        qcopy(created->position, pos);
        set_identity_rotation_rows(created->rot_rows);
    }
    return created;
}
