#include "common.h"
#include "pvars/desert_dune_monster.h"
#include "structs/moby.h"

extern char *func_00328C40(int *a, s32 b, s32 c, s32 d);
extern char *func_00328D28(int *a, s32 b, s32 c, s32 d);
extern void group_advance_turn(char *a);

/* Walks the 0x21 slot's entry list: one record per step, each clamps its byte 0x20D down
   against the context's, and the walk ends when the helper reports the list empty. */
/* Removes this creature from its group: the others behind it move up one place and the group gets one smaller. */
void group_remove_member(Moby *object)
{
    DesertDuneMonsterVars *state;
    s32 cursor;

    if (object->group == MOBY_NO_GROUP)
        return;
    state = object->pvars;
    cursor = 0;
    func_00328C40(&cursor, object->group, 0, 0);
    while (cursor != 0) {
        DesertDuneMonsterVars *q = object->pvars;
        if (q->turn_in_group >= state->turn_in_group)
            q->turn_in_group = q->turn_in_group - 1;
        func_00328D28(&cursor, cursor, 0, 0);
    }
    *(s32 *)(state->group_size) = *(s32 *)(state->group_size) - 1;
    group_advance_turn(object);
}
