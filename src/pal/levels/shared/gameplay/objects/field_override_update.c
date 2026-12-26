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

    if (IsPointInCuboid(&g_hero.motion, state->cuboid_index) != 0 && state->is_active == 0 && moby_count_group_not_in_state(state->watched_group, -1) != 0) {
        state->camera = (int)cam_alloc_override_slot_pal(5);
        state->is_active = 1;
        field_override_apply_fields(object);
    } else if (state->is_active != 0) {
        if (!IsPointInCuboid(&g_hero.motion, state->cuboid_index) || !moby_count_group_not_in_state(state->watched_group, -1)) {
            cam_end_override((void *)state->camera);
            state->is_active = 0;
        }
    }
}

