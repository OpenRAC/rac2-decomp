#include "names.h"
/* func_PAL_L05_004225D0, the PAL copy of func_L05_003CD598: the same C, where 0xFF becomes 0xD4;
   0.0039215689f becomes 0.004716981f; 0x50FF4040 becomes 0x5040FF40; 0x10FF4040 becomes
   0x1040FF40. */
#include "include_asm.h"
typedef int Quadword __attribute__((mode(TI)));
extern unsigned char g_pickup_glow_away_point[];
extern void FastVecSub(float *, void *, float *);
extern void vec_scale_to_length(float *, float *, float);
extern void FastVecAdd(float *, float *, float *);
extern int fast_dec_word_timer(void *);
extern float IntToFloat(int);
extern float math_fabs(float);
extern int FastTweenColor(unsigned int, unsigned int, float);
extern int FloatToInt(float);

typedef struct { unsigned char pad[9]; unsigned char fade; } Sprite;
extern Sprite *part_spawn_fading(void *, void *, int, int, int, int, int, float);

typedef struct { float phase[4]; float rate[4]; int alpha[4]; float size[4]; } GlowState;
/* Draws four pulsing glow sprites trailing behind the object, each fading in and out (PAL: 50 Hz scale). */
void glow_ring_draw_pulsing_sprites_2_pal(unsigned char *actor)
{
    GlowState *state = *(GlowState **)(actor + 0x68);
    float sprite_pos[4];
    float step[4];
    float origin[4];
    int i;

    *(Quadword *)origin = *(Quadword *)(actor + 0x10);
    origin[2] += 0.25f;
    FastVecSub(sprite_pos, g_pickup_glow_away_point, origin);
    vec_scale_to_length(sprite_pos, sprite_pos, -0.3f);
    vec_scale_to_length(step, sprite_pos, 0.1f);
    FastVecAdd(sprite_pos, sprite_pos, origin);

    for (i = 0; i < 4; i++) {
        float v = state->phase[i] + state->rate[i];
        void *color;
        Sprite *sprite;
        state->phase[i] = v;
        if (v >= 255.0f)
            state->phase[i] = v - 255.0f;
        else if (v <= 0.0f)
            state->phase[i] = v + 255.0f;
        if (fast_dec_word_timer(&state->alpha[i]))
            state->alpha[i] = 0xD4;
        v = math_fabs(0.5f - IntToFloat(0xD4 - state->alpha[i]) * 0.004716981f);
        color = FastTweenColor(0x5040FF40, 0x1040FF40, v);
        sprite = part_spawn_fading(sprite_pos, color, FloatToInt(state->phase[i]) & 0xFF, 0x35, 1, 2, 0, state->size[i]);
        if (sprite)
            sprite->fade = FloatToInt(1.0f) + 0x60;
        FastVecAdd(sprite_pos, sprite_pos, step);
    }
}
