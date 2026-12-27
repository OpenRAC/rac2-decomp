#include "common.h"
#include "pvars/desert_dune_monster.h"
#include "structs/moby.h"
#include "game/moby.h"

extern void group_advance_turn(char *a);

/* Removes this creature from its group: the others behind it move up one place and the group gets one smaller. */
void group_remove_member(Moby *object)
{
    DesertDuneMonsterVars *state;
    s32 cursor;

    if (object->group == MOBY_NO_GROUP)
        return;
    state = object->pvars;
    cursor = 0;
    GetFirstMobyInGroup(&cursor, object->group, 0, 0);
    while (cursor != 0) {
        DesertDuneMonsterVars *q = object->pvars;
        if (q->turn_in_group >= state->turn_in_group)
            q->turn_in_group = q->turn_in_group - 1;
        GetNextMobyInGroup(&cursor, cursor, 0, 0);
    }
    *(s32 *)(state->group_size) = *(s32 *)(state->group_size) - 1;
    group_advance_turn(object);
}
