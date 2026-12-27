#include "common.h"
#include "pvars/muckdweller.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/moby.h"

extern void muckdweller_mark_nearby_objects(u8 *, void *, void *);
extern void muckdweller_clear_marked_objects(void *, void *);

/* moby_move_keeping_transform around the other move step (enemy_update_wander_heading, with the state's
   block at +0x1C0). */
void moby_move_keeping_transform_alt(Moby *object, void *arg)
{
    MuckdwellerVars *state = object->pvars;
    float matrix[16] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    float extra[4] __attribute__((aligned(16)));

    if (state->avoids_others)
        muckdweller_mark_nearby_objects(object, matrix, extra);
    qcopy(position, object->position);
    enemy_update_wander_heading(object, arg, &state->move.radius);
    moby_follow_attached(object, position);
    if (state->avoids_others)
        muckdweller_clear_marked_objects(matrix, extra);
}
