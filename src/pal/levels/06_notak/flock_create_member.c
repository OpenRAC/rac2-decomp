#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern float math_random_float_range(float, float);
extern void func_002A0F48(char *);
typedef int TI128 __attribute__((mode(TI)));

/* Creates one flying child for a spawner, with a random spin, its launch motion and the spawner as owner (PAL: 50 Hz timings). */
char *flock_create_member_pal(char *owner, TI128 *position, TI128 *motion, int kind, int slot_index)
{
    char *record;
    Moby *created;
    float angle;
    u8 slot_byte = (u8)slot_index;
    u8 kind_byte = (u8)kind;

    created = (char *)CreateMoby(0x75E);
    if (created != 0) {
        record = created->pvars;
        *(char **)(record + 0x10) = owner;
        qcopy(created->position, position);
        qcopy(record, motion);
        {
            angle = math_random_float_range(-3.1415927f, 3.1415927f);
            created->rot[0] = angle;
            angle = math_random_float_range(-3.1415927f, 3.1415927f);
            created->rot[1] = angle;
        }
        *(unsigned short *)(record + 0x18) = 0x1A1;
        *(int *)(record + 0x14) = 0;
        created->update_dist = 0xFF;
        created->draw_dist = 0x40;
        created->in_view = 1;
        created->state = 0;
        angle = *(float *)((int)((u8 *)created->pclass) + 0x24) * 0.3f;
        created->scale = angle;
        *(unsigned char *)(record + 0x1C) = slot_byte;
        *(unsigned char *)(record + 0x1A) = kind_byte;
        *(unsigned char *)(record + 0x1B) = 0;
        func_002A0F48(created);
    }
    return created;
}

