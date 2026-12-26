#include "common.h"
#include "pvars/ribbon_trail_points.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern int g_current_map_index;
extern int g_lightning_point_count __attribute__((sda));
extern char *g_path_l11_table[];
extern char g_ribbon_row_table[];
extern int math_random_int_below(int);
extern void FastVecAdd(void *, void *, void *);
extern void ResetBoltPointsToLine(void *);
extern void lightning_rebuild_bolt_points(char *);
extern void DrawObjectRibbonPair(char *);
extern void gfx_add_draw_callback_third(void (*)(char *), void *);
extern int gfx_add_point_light(void *, int, float, float);

/* Advances the object's state and refreshes the last four points of its row in the level's
 * table of 640-byte entries, then registers the callback that draws them. */
/* This is the per-frame update of moby class 3808. */
void UpdateRibbonTrailPoints(Moby *object)
{
    float position[4] __attribute__((aligned(16)));
    RibbonTrailPointsVars *state = object->pvars;
    char *source;
    int count;
    int i;

    if (state->row >= 20) state->is_done = 1;
    if (state->is_done || g_current_map_index == 4 || g_current_map_index == 11) {
        if (state->row >= 20 && 85.0f < g_hero.motion.pos[2]) return;
        qcopy(state, object->position);
        qcopy(state->last_position, state);
        state->radius += (6.0f - state->radius) * 0.07f + 12.0f;
        position[0] = 0.0f;
        position[1] = state->radius;
        position[2] = 0.0f;
        FastVecAdd(state->last_position, state, position);
        qcopy(position, state->last_position);
        if (g_current_map_index != 4 && g_current_map_index != 11) g_lightning_point_count = math_random_int_below(20);
        else g_lightning_point_count = 20;
        ResetBoltPointsToLine(object);
        lightning_rebuild_bolt_points(object);
        source = g_path_l11_table[state->path];
        count = g_lightning_point_count;
        /* The table is not read back here, so the row's base can stay out of the loop. */
        for (i = count - 4; i < count; i++) {
            qcopy_nc(&((VecQuad *)(g_ribbon_row_table + state->row * 640))[i], &((VecQuad *)source)[i + 1]);
        }
        gfx_add_draw_callback_third(DrawObjectRibbonPair, object);
        if (!object->state) {
            state->light = gfx_add_point_light(state, 0, 0.0f, 0.0f);
            object->state = 1;
            state->unk_2C = g_lightning_point_count;
            state->unk_30 = -1;
        }
    }
}
