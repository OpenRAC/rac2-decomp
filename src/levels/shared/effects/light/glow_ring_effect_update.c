#include "common.h"
#include "structs/glow_rings.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"

/* Glow ring: four pulsing sprites along the actor's facing (no lift). */
extern unsigned char g_glow_ring_effect_away_point[];

/* Draws four fading sprites in a row just beyond the object on the line from a reference point
   (probably the camera), 0.1 units apart. Each sprite's angle advances at its own rate and wraps
   at 255, and its color pulses as its own countdown from 255 runs. */
void glow_ring_effect_update(Moby *object)
{
    GlowRings *state = object->pvars;
    float sprite_position[4];
    float sprite_step[4];
    int i;

    FastVecSub(sprite_position, g_glow_ring_effect_away_point, object->position);
    vec_scale_to_length(sprite_position, sprite_position, -0.3f);
    vec_scale_to_length(sprite_step, sprite_position, 0.1f);
    FastVecAdd(sprite_position, sprite_position, object->position);

    for (i = 0; i < 4; i++) {
        float v = state->spin[i] + state->spin_speed[i];
        void *color;
        state->spin[i] = v;
        if (v >= 255.0f)
            state->spin[i] = v - 255.0f;
        else if (v <= 0.0f)
            state->spin[i] = v + 255.0f;
        if (fast_dec_word_timer(&state->timer[i]))
            state->timer[i] = 0xFF;
        v = math_fabs(0.5f - IntToFloat(0xFF - state->timer[i]) * 0.0039215689f);
        color = FastTweenColor(0x4040FFFF, 0x1040FFFF, v);
        part_spawn_fading(sprite_position, color, FloatToInt(state->spin[i]) & 0xFF, 0x35, 1, 2, 0, state->size[i]);
        FastVecAdd(sprite_position, sprite_position, sprite_step);
    }
}
