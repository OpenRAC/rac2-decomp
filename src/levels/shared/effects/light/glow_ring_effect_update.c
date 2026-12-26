#include "include_asm.h"
#include "names.h"
/* Glow ring: four pulsing sprites along the actor's facing (no lift). */
extern unsigned char g_glow_ring_effect_away_point[];
extern void FastVecSub(float *, void *, float *);
extern void vec_scale_to_length(float *, float *, float);
extern void FastVecAdd(float *, float *, float *);
extern int fast_dec_word_timer(void *);
extern float IntToFloat(int);
extern float math_fabs(float);
extern int FastTweenColor(unsigned int, unsigned int, float);
extern int FloatToInt(float);
extern void *part_spawn_fading(void *, void *, int, int, int, int, int, float);

typedef struct { float phase[4]; float rate[4]; int alpha[4]; float size[4]; } GlowState;
/* Draws four fading sprites in a row just beyond the object on the line from a reference point
   (probably the camera), 0.1 units apart. Each sprite's angle advances at its own rate and wraps
   at 255, and its color pulses as its own countdown from 255 runs. */
void glow_ring_effect_update(unsigned char *object)
{
    GlowState *state = *(GlowState **)(object + 0x68);
    float sprite_position[4];
    float sprite_step[4];
    int i;

    FastVecSub(sprite_position, g_glow_ring_effect_away_point, (float *)(object + 0x10));
    vec_scale_to_length(sprite_position, sprite_position, -0.3f);
    vec_scale_to_length(sprite_step, sprite_position, 0.1f);
    FastVecAdd(sprite_position, sprite_position, (float *)(object + 0x10));

    for (i = 0; i < 4; i++) {
        float v = state->phase[i] + state->rate[i];
        void *color;
        state->phase[i] = v;
        if (v >= 255.0f)
            state->phase[i] = v - 255.0f;
        else if (v <= 0.0f)
            state->phase[i] = v + 255.0f;
        if (fast_dec_word_timer(&state->alpha[i]))
            state->alpha[i] = 0xFF;
        v = math_fabs(0.5f - IntToFloat(0xFF - state->alpha[i]) * 0.0039215689f);
        color = FastTweenColor(0x4040FFFF, 0x1040FFFF, v);
        part_spawn_fading(sprite_position, color, FloatToInt(state->phase[i]) & 0xFF, 0x35, 1, 2, 0, state->size[i]);
        FastVecAdd(sprite_position, sprite_position, sprite_step);
    }
}
