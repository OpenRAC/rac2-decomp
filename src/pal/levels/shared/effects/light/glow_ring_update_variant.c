#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"

extern unsigned char g_glow_ring_pulse_away_point[];
typedef struct { char pad[0x10]; float phase[4]; float rate[4]; int alpha[4]; float size[4]; } GlowState;

/* Draws the glow ring: moves four pulsing sprites around the ring, fading their colour, and spawns one particle for each. */
void glow_ring_update_variant_pal(Moby *moby)
{
    GlowState *glow = moby->pvars;
    float sprite_pos[4];
    float sprite_step[4];
    float origin[4];
    int i;

    vec_copy(origin, moby->position);
    origin[2] += 0.25f;
    FastVecSub(sprite_pos, g_glow_ring_pulse_away_point, origin);
    vec_scale_to_length(sprite_pos, sprite_pos, -0.3f);
    vec_scale_to_length(sprite_step, sprite_pos, 0.1f);
    FastVecAdd(sprite_pos, sprite_pos, origin);

    for (i = 0; i < 4; i++) {
        float value = glow->phase[i] + glow->rate[i];
        void *color;
        glow->phase[i] = value;
        if (value >= 255.0f)
            glow->phase[i] = value - 255.0f;
        else if (value <= 0.0f)
            glow->phase[i] = value + 255.0f;
        if (fast_dec_word_timer(&glow->alpha[i]))
            glow->alpha[i] = 0xD4;
        value = math_fabs(0.5f - IntToFloat(0xD4 - glow->alpha[i]) * 0.004716981f);
        color = FastTweenColor(0x4040FFFF, 0x1040FFFF, value);
        part_spawn_fading(sprite_pos, color, FloatToInt(glow->phase[i]) & 0xFF, 0x35, 1, 2, 0, glow->size[i]);
        FastVecAdd(sprite_pos, sprite_pos, sprite_step);
    }
}
