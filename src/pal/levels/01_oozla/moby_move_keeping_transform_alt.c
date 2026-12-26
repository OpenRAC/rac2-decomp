#include "common.h"

#include "pvars/muckdweller.h"
#include "structs/moby.h"
extern void muckdweller_mark_nearby_objects(u8 *, void *, void *);
extern void enemy_update_wander_heading_pal(void *, void *, void *);
extern void moby_follow_attached_pal(u8 *, void *);
extern void muckdweller_clear_marked_objects(void *, void *);

/* moby_move_keeping_transform around the other move step (enemy_update_wander_heading_pal, with the state's
   block at +0x1C0). */
void moby_move_keeping_transform_alt_pal(Moby *moby, void *target)
{
    MuckdwellerVars *state = moby->pvars;
    float matrix[16] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    float extra[4] __attribute__((aligned(16)));

    if (state->unk_3E4)
        muckdweller_mark_nearby_objects(moby, matrix, extra);
    qcopy(position, moby->position);
    enemy_update_wander_heading_pal(moby, target, &state->move.radius);
    moby_follow_attached_pal(moby, position);
    if (state->unk_3E4)
        muckdweller_clear_marked_objects(matrix, extra);
}

extern s32 moby_l01_turn_toward_target_pal(u8 *, void *);

/* Runs the shared move step (moby_l01_turn_toward_target_pal) with the object's position saved before
   it; when the state's flag at +0x3E4 is set, the transform is saved before and restored
   after. */
s32 moby_move_keeping_transform_pal(Moby *moby, void *target)
{
    MuckdwellerVars *state = moby->pvars;
    float matrix[16] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    float extra[4] __attribute__((aligned(16)));
    s32 result;

    if (state->unk_3E4)
        muckdweller_mark_nearby_objects(moby, matrix, extra);
    qcopy(position, moby->position);
    result = moby_l01_turn_toward_target_pal(moby, target);
    moby_follow_attached_pal(moby, position);
    if (state->unk_3E4)
        muckdweller_clear_marked_objects(matrix, extra);
    return result;
}
