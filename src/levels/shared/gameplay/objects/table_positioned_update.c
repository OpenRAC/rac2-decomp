#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TablePositionedVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 pad_10[0x4];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ void *unk_18;
} TablePositionedVars;

typedef int TI128 __attribute__((mode(TI)));

extern char *g_positioned_entry_table[];
extern char *g_moby_group_entries MACRO_ADDR;
extern void moby_set_state(void *, int, int);

/* when the object is idle, retargets it at its state's table entry: takes the slot's limit
   and the entry's position, restarts the timer and switches to state 1 */
void table_positioned_update(Moby *object)
{
    TablePositionedVars *vars = object->pvars;
    char *entry;

    if (object->state != 0)
        return;
    object->update_dist = 0x80;
    vars->unk_0C = -1.0f;
    vars->unk_08 = *(s32 *)(g_moby_group_entries + (*(s32 *)vars << 8) + 0x68);
    entry = g_positioned_entry_table[vars->unk_04];
    vars->unk_18 = entry;
    vars->unk_14 = 0;
    *(TI128 *)object->position = *(TI128 *)(entry + 0x10);
    moby_set_state(object, 1, -1);
}
