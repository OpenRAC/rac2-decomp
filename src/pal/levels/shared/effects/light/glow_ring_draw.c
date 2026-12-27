#include "common.h"
#include "structs/particle.h"
#include "structs/glow_rings.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"

/* glow_ring_draw_l05_pal, the PAL copy of space_pickup_draw_red_glow: the same C, where 0xFF becomes 0xD4;
   0.003921569f becomes 0.004716981f; 0x50FF4040 becomes 0x50207FFF; 0x10FF4040 becomes
   0x10207FFF. */
extern unsigned char g_pickup_glow_away_point[];


/* Advances the four glow sprites of an L05 ring and spawns a fading particle for each, tinted by its alpha (PAL: 50 Hz alpha scale). */
void glow_ring_draw_l05_pal(Moby *moby)
{
    GlowRings *rings = moby->pvars;
    float pos[4];
    float step[4];
    float start[4];
    int i;

    vec_copy(start, moby->position);
    start[2] += 0.25f;
    FastVecSub(pos, g_pickup_glow_away_point, start);
    vec_scale_to_length(pos, pos, -0.3f);
    vec_scale_to_length(step, pos, 0.1f);
    FastVecAdd(pos, pos, start);

    for (i = 0; i < GLOW_RING_COUNT; i++) {
        float value = rings->spin[i] + rings->spin_speed[i];
        void *color;
        Particle *glow;
        rings->spin[i] = value;
        if (value >= 255.0f)
            rings->spin[i] = value - 255.0f;
        else if (value <= 0.0f)
            rings->spin[i] = value + 255.0f;
        if (fast_dec_word_timer(&rings->timer[i]))
            rings->timer[i] = 0xD4;
        value = math_fabs(0.5f - IntToFloat(0xD4 - rings->timer[i]) * 0.004716981f);
        color = FastTweenColor(0x50207FFF, 0x10207FFF, value);
        glow = part_spawn_fading(pos, color, FloatToInt(rings->spin[i]) & 0xFF, PARTICLE_SIZE_ALPHA_TWEEN, 1, 2, 0, rings->size[i]);
        if (glow)
            glow->draw_range = FloatToInt(1.0f) + 0x60;
        FastVecAdd(pos, pos, step);
    }
}
