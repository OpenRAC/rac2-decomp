#include "common.h"
#include "vector_math.h"
#include "game/math.h"
#include "globals/glow_ring_entry.h"
extern GlowRingEntry *g_glow_ring_entries __attribute__((section(".data")));
/* Every frame, slowly turns the glow ring entries that belong to this object. When an entry's timer runs out it picks a new random direction. */
void glow_ring_update_entries(char *object)
{
    int i;
    GlowRingEntry *p;
    for (i = 0; i < 64; i++) {
        p = (GlowRingEntry *)(i * 48 + (unsigned int)g_glow_ring_entries);
        if (p->owner != object) continue;
        {
            float decrement = math_random_float_range(0.01f, 0.075f);
            p->size -= decrement;
            if (p->size <= -8.0f) p->size += 8.0f;
        }
        if (fast_dec_word_timer(&p->step)) {
            p->base[0] = math_random_float_range(-1.0f, 1.0f);
            p->base[1] = math_random_float_range(-1.0f, 1.0f);
            p->base[2] = math_random_float_range(-1.0f, 1.0f);
            p->angle = 0;
            p->steps = p->step = math_random_int_range(20, 50);
            p->sign = rand() & 1 ? -1.0f : 1.0f;
            p->one = 1.0f;
            vec_scale_to_length(p, p, 1.0f);
            p->scale = math_random_float_range(0.7f, 0.9f);
        }
    }
}
