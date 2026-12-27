#include "common.h"
#include "structs/glow_rings.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"

extern unsigned char g_glow_ring_effect_away_point[];

/* Each frame, spawns four fading glow particles in a row beside the object, with colours that pulse and phases that cycle (PAL: this release's copy of the glow ring update). */
void glow_ring_effect_update_pal(Moby *object)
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
            state->timer[i] = 0xD4;
        v = math_fabs(0.5f - IntToFloat(0xD4 - state->timer[i]) * 0.004716981f);
        color = FastTweenColor(0x4040FFFF, 0x1040FFFF, v);
        part_spawn_fading(sprite_position, color, FloatToInt(state->spin[i]) & 0xFF, 0x35, 1, 2, 0, state->size[i]);
        FastVecAdd(sprite_position, sprite_position, sprite_step);
    }
}
