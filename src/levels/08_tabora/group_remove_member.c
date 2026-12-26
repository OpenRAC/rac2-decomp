#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TaboraGroupRemove2Vars {
    /* 0x00 */ u8 pad_00[0x20D];
    /* 0x20D */ u8 unk_20D;
} TaboraGroupRemove2Vars;

/* The private data of the object, as far as this file uses it. */
typedef struct TaboraGroupRemoveVars {
    /* 0x00 */ u8 pad_00[0x1FC];
    /* 0x1FC */ void *unk_1FC;
    /* 0x200 */ u8 pad_200[0xD];
    /* 0x20D */ u8 unk_20D;
} TaboraGroupRemoveVars;

extern char *func_00328C40(int *a, s32 b, s32 c, s32 d);
extern char *func_00328D28(int *a, s32 b, s32 c, s32 d);
extern void group_advance_turn(char *a);

/* Walks the 0x21 slot's entry list: one record per step, each clamps its byte 0x20D down
   against the context's, and the walk ends when the helper reports the list empty. */
/* Removes this creature from its group: the others behind it move up one place and the group gets one smaller. */
void group_remove_member(Moby *object)
{
    TaboraGroupRemoveVars *state;
    s32 cursor;

    if (object->group == MOBY_NO_GROUP)
        return;
    state = object->pvars;
    cursor = 0;
    func_00328C40(&cursor, object->group, 0, 0);
    while (cursor != 0) {
        TaboraGroupRemove2Vars *q = object->pvars;
        if (q->unk_20D >= state->unk_20D)
            q->unk_20D = q->unk_20D - 1;
        func_00328D28(&cursor, cursor, 0, 0);
    }
    *(s32 *)(state->unk_1FC) = *(s32 *)(state->unk_1FC) - 1;
    group_advance_turn(object);
}
