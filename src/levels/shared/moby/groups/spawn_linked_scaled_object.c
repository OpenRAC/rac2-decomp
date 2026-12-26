#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));

extern f32 math_random_angle(void);
extern void set_identity_rotation_rows(void *);
extern void part_init_effect_slots(void *);
extern int g_linked_object_spawn_counter;

/* Creates a moby of class 3642 linked to the owner at the given position, with a size scale; a nonzero flag gives it a staggered timer. */
char *SpawnLinkedScaledObject(char *owner, TI128 *pos, int staggered, f32 scale) {
    Moby *created = (char *)CreateMoby(0xE3A /* moby class 3642 */);
    if (created != 0) {
        u8 *ctl = created->pvars;
        *(short *)(ctl + 0x2A) = staggered;
        if ((short)staggered != 0) {
            int counter = g_linked_object_spawn_counter;
            g_linked_object_spawn_counter = counter + 1;
            created->state_time = (counter + 2) % 31;
        }
        /* This order also preserves the retail flag-store scheduling. */
        created->update_dist = 0xFF;
        created->flags |= 0x108;
        created->draw_dist = 0x50;
        created->in_view = 1;
        created->state = 0;
        created->scale = *(f32 *)((u32)((u8 *)created->pclass) + 0x24) * scale;
        *(u32 *)(ctl + 0x20) = (u32)owner;
        *(f32 *)(ctl + 0x4C) = math_random_angle();
        qcopy(created->position, pos);
        created->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        set_identity_rotation_rows(created->rot_rows);
        part_init_effect_slots(created);
    }
    return created;
}
