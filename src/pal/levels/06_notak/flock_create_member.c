#include "include_asm.h"

#include "common.h"
#include "pvars/flock_member.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern float math_random_float_range(float, float);
extern void func_002A0F48(char *);

/* Creates one flying child for a spawner, with a random spin, its launch motion and the spawner as owner (PAL: 50 Hz timings). */
char *flock_create_member_pal(char *owner, VecQuad *position, VecQuad *motion, int kind, int slot_index)
{
    FlockMemberVars *record;
    Moby *created;
    float angle;
    u8 slot_byte = (u8)slot_index;
    u8 kind_byte = (u8)kind;

    created = (char *)CreateMoby(0x75E);
    if (created != 0) {
        record = created->pvars;
        record->owner = owner;
        qcopy(created->position, position);
        qcopy(record, motion);
        {
            angle = math_random_float_range(-3.1415927f, 3.1415927f);
            created->rot[0] = angle;
            angle = math_random_float_range(-3.1415927f, 3.1415927f);
            created->rot[1] = angle;
        }
        record->unk_18 = 0x1A1;
        record->unk_14 = 0;
        created->update_dist = 0xFF;
        created->draw_dist = 0x40;
        created->in_view = 1;
        created->state = 0;
        angle = *(float *)((int)((u8 *)created->pclass) + 0x24) * 0.3f;
        created->scale = angle;
        record->slot_byte = slot_byte;
        record->kind_byte = kind_byte;
        record->unk_1B = 0;
        func_002A0F48(created);
    }
    return created;
}

