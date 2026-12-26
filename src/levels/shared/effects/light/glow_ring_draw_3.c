#include "include_asm.h"
#include "names.h"
/* Glow ring: four pulsing sprites along the actor's facing, each faded in. */
typedef int Quadword __attribute__((mode(TI)));
extern unsigned char g_glow_green_ring_away_point[];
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
/* Draws four pulsing green glow sprites in a short line that starts just above the object and
   runs away from a reference point (probably the camera). Each sprite's phase advances by its
   own rate and wraps at 255. */
void glow_l05_ring_draw_3(unsigned char *object)
{
    GlowState *glow = *(GlowState **)(object + 0x68);
    float sprite_position[4];
    float sprite_step[4];
    float start[4];
    int i;

    *(Quadword *)start = *(Quadword *)(object + 0x10);
    start[2] += 0.25f;
    FastVecSub(sprite_position, g_glow_green_ring_away_point, start);
    vec_scale_to_length(sprite_position, sprite_position, -0.3f);
    vec_scale_to_length(sprite_step, sprite_position, 0.1f);
    FastVecAdd(sprite_position, sprite_position, start);

    for (i = 0; i < 4; i++) {
        float value = glow->phase[i] + glow->rate[i];
        void *color;
        Sprite *sprite;
        glow->phase[i] = value;
        if (value >= 255.0f)
            glow->phase[i] = value - 255.0f;
        else if (value <= 0.0f)
            glow->phase[i] = value + 255.0f;
        if (fast_dec_word_timer(&glow->alpha[i]))
            glow->alpha[i] = 0xFF;
        value = math_fabs(0.5f - IntToFloat(0xFF - glow->alpha[i]) * 0.0039215689f);
        color = FastTweenColor(0x5040FF40, 0x1040FF40, value);
        sprite = part_spawn_fading(sprite_position, color, FloatToInt(glow->phase[i]) & 0xFF, 0x35, 1, 2, 0, glow->size[i]);
        if (sprite)
            sprite->fade = FloatToInt(1.0f) + 0x60;
        FastVecAdd(sprite_position, sprite_position, sprite_step);
    }
}
