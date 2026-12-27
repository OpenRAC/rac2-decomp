#include "common.h"
#include "structs/path.h"
#include "enums/level.h"
#include "pvars/ribbon_trail_points.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"

extern int g_current_map_index;
extern int g_lightning_point_count __attribute__((sda));
extern LevelPath *g_paths_l11[];
extern char g_ribbon_row_table[];
extern void ResetBoltPointsToLine(void *);
extern void lightning_rebuild_bolt_points(char *);
extern void DrawObjectRibbonPair(char *);
extern int gfx_add_point_light(void *, float, float, int);

/* Advances the object's state and refreshes the last four points of its row in the level's
 * table of 640-byte entries, then registers the callback that draws them. */
/* This is the per-frame update of moby class 3808. */
void UpdateRibbonTrailPoints(Moby *object)
{
    float position[4] __attribute__((aligned(16)));
    RibbonTrailPointsVars *state = object->pvars;
    LevelPath *source;
    int count;
    int i;

    if (state->row >= 20) state->is_done = 1;
    if (state->is_done || g_current_map_index == LEVEL_BARLOW || g_current_map_index == LEVEL_JOBA) {
        if (state->row >= 20 && 85.0f < g_hero.motion.pos[2]) return;
        qcopy(state, object->position);
        qcopy(state->last_position, state);
        state->radius += (6.0f - state->radius) * 0.07f + 12.0f;
        position[0] = 0.0f;
        position[1] = state->radius;
        position[2] = 0.0f;
        FastVecAdd(state->last_position, state, position);
        qcopy(position, state->last_position);
        if (g_current_map_index != LEVEL_BARLOW && g_current_map_index != LEVEL_JOBA) g_lightning_point_count = math_random_int_below(20);
        else g_lightning_point_count = 20;
        ResetBoltPointsToLine(object);
        lightning_rebuild_bolt_points(object);
        source = g_paths_l11[state->path];
        count = g_lightning_point_count;
        /* The table is not read back here, so the row's base can stay out of the loop. */
        for (i = count - 4; i < count; i++) {
            qcopy_nc(&((VecQuad *)(g_ribbon_row_table + state->row * 640))[i], &source->points[i]);
        }
        gfx_add_draw_callback_third(DrawObjectRibbonPair, object);
        if (!object->state) {
            state->light = gfx_add_point_light(state, 0.0f, 0.0f, 0);
            object->state = 1;
            state->unk_2C = g_lightning_point_count;
            state->unk_30 = -1;
        }
    }
}
