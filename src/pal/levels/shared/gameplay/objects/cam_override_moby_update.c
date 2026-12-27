#include "common.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/camera.h"

#include "pvars/field_override.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/gameplay.h"

extern void *cam_alloc_override_slot_pal(int);

/* Starts the settings override when the player gets close and its condition is met, and undoes it
 * again when the condition stops being true. (PAL) */
void cam_override_moby_update_pal(Moby *object)
{
    FieldOverrideVars *state = object->pvars;

    if (IsPointInCuboid(g_hero.motion.pos, state->cuboid_index) != 0 && state->is_active == 0 && moby_count_group_not_in_state(state->watched_group, -1) != 0) {
        state->camera = cam_alloc_override_slot_pal(5);
        state->is_active = 1;
        cam_override_moby_apply(object);
    } else if (state->is_active != 0) {
        if (!IsPointInCuboid(g_hero.motion.pos, state->cuboid_index) || !moby_count_group_not_in_state(state->watched_group, -1)) {
            cam_end_override(state->camera);
            state->is_active = 0;
        }
    }
}
