#include "common.h"
#include "structs/moby.h"

/* Glow ring: four pulsing sprites along the actor's facing. */
typedef int Quadword __attribute__((mode(TI)));
extern unsigned char g_glow_ring_view_origin[];
extern void FastVecSub(float *, void *, float *);
extern void vec_scale_to_length(float *, float *, float);
extern void FastVecAdd(float *, float *, float *);
extern int fast_dec_word_timer(void *);
extern float IntToFloat(int);
extern float math_fabs(float);
extern int FastTweenColor(unsigned int, unsigned int, float);
extern int FloatToInt(float);
extern void *part_spawn_fading(void *, void *, int, int, int, int, int, float);

typedef struct { char pad[0x10]; float phase[4]; float phase_step[4]; int timer[4]; float size[4]; } GlowState;
/* Animates four pulsing sprites spaced along the line that runs through a point just above the
   moby, directed away from a fixed level point. Each sprite advances its own phase (kept within
   0 to 255) and blends between two blues as its countdown timer runs; the timer probably
   restarts at 255 when it runs out. Same as glow_ring_update, but its state block starts four
   bytes earlier in the pvars. */
void glow_ring_update_variant(Moby *moby)
{
    GlowState *glow = moby->pvars;
    float sprite_pos[4];
    float sprite_step[4];
    float origin[4];
    int i;

    *(Quadword *)origin = *(Quadword *)moby->position;
    origin[2] += 0.25f;
    FastVecSub(sprite_pos, g_glow_ring_view_origin, origin);
    vec_scale_to_length(sprite_pos, sprite_pos, -0.3f);
    vec_scale_to_length(sprite_step, sprite_pos, 0.1f);
    FastVecAdd(sprite_pos, sprite_pos, origin);

    for (i = 0; i < 4; i++) {
        float value = glow->phase[i] + glow->phase_step[i];
        void *color;
        glow->phase[i] = value;
        if (value >= 255.0f)
            glow->phase[i] = value - 255.0f;
        else if (value <= 0.0f)
            glow->phase[i] = value + 255.0f;
        if (fast_dec_word_timer(&glow->timer[i]))
            glow->timer[i] = 0xFF;
        value = math_fabs(0.5f - IntToFloat(0xFF - glow->timer[i]) * 0.0039215689f);
        color = FastTweenColor(0x4040FFFF, 0x1040FFFF, value);
        part_spawn_fading(sprite_pos, color, FloatToInt(glow->phase[i]) & 0xFF, 0x35, 1, 2, 0, glow->size[i]);
        FastVecAdd(sprite_pos, sprite_pos, sprite_step);
    }
}
