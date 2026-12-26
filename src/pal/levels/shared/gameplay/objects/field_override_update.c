#include "include_asm.h"

#include "common.h"
#include "pvars/field_override.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern int IsPointInCuboid(char *, int);
extern int moby_count_group_not_in_state(int, int);
extern void *cam_alloc_override_slot_pal(int);
extern void cam_end_override(void *);
extern void field_override_apply_fields(char *);

/* Starts the settings override when the player gets close and its condition is met, and undoes it
 * again when the condition stops being true. (PAL) */
void field_override_update_pal(Moby *object)
{
    FieldOverrideVars *state = object->pvars;

    if (IsPointInCuboid(&g_hero.motion, state->cuboid_index) != 0 && state->unk_28 == 0 && moby_count_group_not_in_state(state->unk_40, -1) != 0) {
        state->unk_2C = (int)cam_alloc_override_slot_pal(5);
        state->unk_28 = 1;
        field_override_apply_fields(object);
    } else if (state->unk_28 != 0) {
        if (!IsPointInCuboid(&g_hero.motion, state->cuboid_index) || !moby_count_group_not_in_state(state->unk_40, -1)) {
            cam_end_override((void *)state->unk_2C);
            state->unk_28 = 0;
        }
    }
}

