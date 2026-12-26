#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AranosPartVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ void *unk_14;
} AranosPartVars;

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
    AranosPartVars *state = moby->pvars;
    int *slot = (int *)((char *)state + 0x20);
    int i;

    for (i = 0; i < 4; i++, slot++) {
        if (*slot != -1 && IsPointInCuboid(&g_hero.motion, *slot) != 0) {
            if (state->unk_14 == 0) {
                state->unk_14 = cam_alloc_override_slot_pal(5);
            }
            (((EffectPair *)state->unk_14))->x = g_searchlight_effect_x;
            (((EffectPair *)state->unk_14))->y = g_searchlight_effect_y;
            return;
        }
    }

    if (state->unk_14 != 0) {
        cam_end_override(state->unk_14);
        state->unk_14 = 0;
    }
}
