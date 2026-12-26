#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "globals/glow_ring_entry.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GlowRingVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 unk_18;
} GlowRingVars;

extern GlowRingEntry *g_glow_ring_entries[] __attribute__((sda));
extern void gfx_draw_two_strip_beam(void *, void *, int, int, int, int, float, float, float);

/* For every ring entry of the object (64 slots), steps its angle round the full
   turn and emits one spark at the entry's offset with a pulsing brightness. */
void glow_ring_emit_beams(Moby *object)
{
    float v[4] __attribute__((aligned(16)));
    GlowRingEntry *e;
    GlowRingVars *vars;
    float k;
    int n;
    int i;

    for (i = 0; i < 64; i++) {
        e = (GlowRingEntry *)(i * 0x30 + (int)g_glow_ring_entries[0]);
        if (e->owner != object)
            continue;
        e->angle = (2 * PI) - IntToFloat(e->step) * (2 * PI) / IntToFloat(e->steps - 1);
        vec_scale_to_length(v, e, e->scale);
        k = IntToFloat(math_random_int_range(0x30, 0x50));
        n = FloatToInt(FastCos(e->angle - PI) * (k * 0.5f) + k * 0.5f);
        vars = object->pvars;
        FastVecAdd(v, v, object->position);
        gfx_draw_two_strip_beam(object->position, v, 0x800000, n, 0x2F, 2, vars->unk_18 * 0.25f, 0.0f,
                      e->size);
    }
}
