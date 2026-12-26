#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "pvars/rotating_effect.h"
#include "game/particles.h"

/* Glow ring: four pulsing sprites along the actor's facing. */
extern unsigned char g_glow_ring_pulse_away_point[];

typedef struct { char pad[0x14]; float phase[4]; float phase_step[4]; int timer[4]; float size[4]; } GlowState;
/* Animates four pulsing sprites spaced along the line that runs through a point just above the
   moby, directed away from a fixed level point. Each sprite advances its own phase (kept within
   0 to 255) and blends between two blues as its countdown timer runs; the timer probably
   restarts at 255 when it runs out. */
void glow_ring_update(Moby *moby)
{
    RotatingEffectVars *glow = moby->pvars;
    float sprite_pos[4];
    float sprite_step[4];
    float origin[4];
    int i;

    *(VecQuad *)origin = *(VecQuad *)moby->position;
    origin[2] += 0.25f;
    FastVecSub(sprite_pos, g_glow_ring_pulse_away_point, origin);
    vec_scale_to_length(sprite_pos, sprite_pos, -0.3f);
    vec_scale_to_length(sprite_step, sprite_pos, 0.1f);
    FastVecAdd(sprite_pos, sprite_pos, origin);

    for (i = 0; i < 4; i++) {
        float value = glow->phase_14[i] + glow->rate[i];
        void *color;
        glow->phase_14[i] = value;
        if (value >= 255.0f)
            glow->phase_14[i] = value - 255.0f;
        else if (value <= 0.0f)
            glow->phase_14[i] = value + 255.0f;
        if (fast_dec_word_timer(&glow->alpha[i]))
            glow->alpha[i] = 0xFF;
        value = math_fabs(0.5f - IntToFloat(0xFF - glow->alpha[i]) * 0.0039215689f);
        color = FastTweenColor(0x4040FFFF, 0x1040FFFF, value);
        part_spawn_fading(sprite_pos, color, FloatToInt(glow->phase_14[i]) & 0xFF, 0x35, 1, 2, 0, glow->size[i]);
        FastVecAdd(sprite_pos, sprite_pos, sprite_step);
    }
}
