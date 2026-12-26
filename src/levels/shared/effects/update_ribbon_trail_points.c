#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateRibbonTrailPointsVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 pad_28[0x4];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
} UpdateRibbonTrailPointsVars;

typedef int Vec128_L11 __attribute__((mode(TI)));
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
    UpdateRibbonTrailPointsVars *state = object->pvars;
    char *source;
    int count;
    int i;

    if (state->unk_38 >= 20) state->unk_3C = 1;
    if (state->unk_3C || g_current_map_index == 4 || g_current_map_index == 11) {
        if (state->unk_38 >= 20 && 85.0f < g_hero.motion.pos[2]) return;
        qcopy(state, object->position);
        qcopy(state->unk_10, state);
        state->unk_20 += (6.0f - state->unk_20) * 0.07f + 12.0f;
        position[0] = 0.0f;
        position[1] = state->unk_20;
        position[2] = 0.0f;
        FastVecAdd(state->unk_10, state, position);
        qcopy(position, state->unk_10);
        if (g_current_map_index != 4 && g_current_map_index != 11) g_lightning_point_count = math_random_int_below(20);
        else g_lightning_point_count = 20;
        ResetBoltPointsToLine(object);
        lightning_rebuild_bolt_points(object);
        source = g_path_l11_table[state->unk_34];
        count = g_lightning_point_count;
        /* The table is not read back here, so the row's base can stay out of the loop. */
        for (i = count - 4; i < count; i++) {
            qcopy_nc(&((Vec128_L11 *)(g_ribbon_row_table + state->unk_38 * 640))[i], &((Vec128_L11 *)source)[i + 1]);
        }
        gfx_add_draw_callback_third(DrawObjectRibbonPair, object);
        if (!object->state) {
            state->unk_24 = gfx_add_point_light(state, 0, 0.0f, 0.0f);
            object->state = 1;
            state->unk_2C = g_lightning_point_count;
            state->unk_30 = -1;
        }
    }
}
