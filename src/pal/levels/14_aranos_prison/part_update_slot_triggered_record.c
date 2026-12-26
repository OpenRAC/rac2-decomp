#include "common.h"
#include "pvars/lift_scene.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern float g_searchlight_effect_x __attribute__((sda));
extern float g_searchlight_effect_y __attribute__((sda));
extern void *cam_alloc_override_slot_pal(int size);
extern void cam_end_override(void *block);
extern int IsPointInCuboid(void *, int);
typedef struct {
    float x;
    float y;
} EffectPair;

/* Scans the four slot words at state+0x20; at the first one that is set and passes func_002ACBC8,
   makes sure the pool record at state+0x14 exists and writes D_L14_001B17B8/BC into its first two
   floats. If none passes, frees the record. */
void part_update_slot_triggered_record_pal(Moby *moby)
{
    LiftSceneVars *state = moby->pvars;
    int *slot = (int *)(state->cuboids);
    int i;

    for (i = 0; i < 4; i++, slot++) {
        if (*slot != -1 && IsPointInCuboid(&g_hero.motion, *slot) != 0) {
            if (state->searchlight == 0) {
                state->searchlight = cam_alloc_override_slot_pal(5);
            }
            (((EffectPair *)state->searchlight))->x = g_searchlight_effect_x;
            (((EffectPair *)state->searchlight))->y = g_searchlight_effect_y;
            return;
        }
    }

    if (state->searchlight != 0) {
        cam_end_override(state->searchlight);
        state->searchlight = 0;
    }
}
