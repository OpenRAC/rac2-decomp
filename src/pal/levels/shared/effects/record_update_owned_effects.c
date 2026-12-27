#include "common.h"
#include "game/render.h"
#include "vector_math.h"
#include "globals/effect_entry.h"

extern EffectEntry g_effect_records[24];
extern void gfx_draw_jittered_curve_pal(char *, char *);

/* Walks the twenty-four records, and for each one the object owns updates it and, while it is
   not active, lays the three colours over its vector. */
void record_update_owned_effects_pal(char *owner)
{
    int i;
    for (i = 0; i < 24; i++) {
        EffectEntry *record = &g_effect_records[i];
        float *position = &record->unk_000[12];
        if (record->owner == owner) {
            gfx_draw_jittered_curve_pal(owner, (char *)record);
            if (record->active == 0) {
                gfx_draw_billboard_quad(position, 0x31, 0x3F0000FF, 1, math_random_float_range(0.065f, 0.1f) * 5.0f, 1.25f, 0.0f);
                gfx_draw_billboard_quad(position, 0x31, 0x5F7F7F7F, 1, math_random_float_range(0.0325f, 0.06f) * 5.0f, 1.24f, 0.0f);
                gfx_draw_billboard_quad(position, 0xB, 0x1000003F, 1, math_random_float_range(0.07f, 0.15f) * 5.0f, 1.23f, 0.0f);
            }
        }
    }
}
