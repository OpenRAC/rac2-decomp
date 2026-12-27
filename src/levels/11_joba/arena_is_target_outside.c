#include "common.h"
#include "structs/path.h"
#include "moby_classes.h"
#include "pvars/joba_arena.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/math.h"
#include "game/collision.h"
#include "globals/path_entry_data.h"
extern LevelPath *g_paths_l11[];
extern u8 *arena_get_center_point(u8 *);

/* Rejects a target using the state polygons and class-dependent height limits. */
/* Says whether a target should be ignored because it is outside the arena or too low. */
s32 arena_is_target_outside(Moby *controller, Moby *target, s32 skip_outer_zone) {
    float pos[4] __attribute__((aligned(16)));
    JobaArenaVars *state = controller->pvars;
    s16 result = !coll_point_inside_record_volume(target->position, state->outside_volume);
    if (target->oclass != MOBY_CLASS_RATCHET && (target->flags & MOBY_NO_UPDATE)) return 0;
    if (result) return result;
    if (!skip_outer_zone) {
        if (target->oclass == MOBY_CLASS_TUMBLE_AND_FIRE_STATES) {
            qcopy(pos, target->position);
            pos[2] -= 0.8f;
            result = (s16)coll_point_inside_record_volume(pos, state->arena_volume);
        } else result = (s16)coll_point_inside_record_volume(target->position, state->arena_volume);
    }
    if (result) return result;
    if (state->crowd_mood == 3) {
        float *height = (float *)arena_get_center_point(controller);
        result = (s16)(target->position[2] < height[2] + (target == g_hero.moby ? 0.5f : 3.0f));
    }
    if (result) return result;
    if (state->crowd_mood == 2 || state->crowd_mood == 4) {
        LevelPath *poly = g_paths_l11[state->area_path];
        if (target->position[2] < ((float *)arena_get_center_point(controller))[2] + 0.5f)
            result = !point_in_path_xy(target->position, poly->points, poly->count);
    }
    return result;
}
