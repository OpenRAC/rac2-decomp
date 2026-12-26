#include "common.h"
#include "structs/glow_rings.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"

/* glow_l05_ring_draw_3_pal, the PAL copy of space_pickup_draw_red_glow: the same C, where 0xFF becomes 0xD4;
   0.0039215689f becomes 0.004716981f; 0x50FF4040 becomes 0x502020FF; 0x10FF4040 becomes
   0x102020FF. */
extern unsigned char g_pickup_glow_away_point[];

typedef struct { unsigned char pad[9]; unsigned char fade; } Sprite;

/* Advances the four glow sprites of an L05 ring and spawns a fading particle for each, tinted by its alpha (PAL: 50 Hz alpha scale). */
void glow_l05_ring_draw_3_pal(Moby *object)
{
    GlowRings *st = object->pvars;
    float pos[4];
    float step[4];
    float origin[4];
    int i;

    *(VecQuad *)origin = *(VecQuad *)object->position;
    origin[2] += 0.25f;
    FastVecSub(pos, g_pickup_glow_away_point, origin);
    vec_scale_to_length(pos, pos, -0.3f);
    vec_scale_to_length(step, pos, 0.1f);
    FastVecAdd(pos, pos, origin);

    for (i = 0; i < 4; i++) {
        float value = st->spin[i] + st->spin_speed[i];
        void *color;
        Sprite *sprite;
        st->spin[i] = value;
        if (value >= 255.0f)
            st->spin[i] = value - 255.0f;
        else if (value <= 0.0f)
            st->spin[i] = value + 255.0f;
        if (fast_dec_word_timer(&st->timer[i]))
            st->timer[i] = 0xD4;
        value = math_fabs(0.5f - IntToFloat(0xD4 - st->timer[i]) * 0.004716981f);
        color = FastTweenColor(0x502020FF, 0x102020FF, value);
        sprite = part_spawn_fading(pos, color, FloatToInt(st->spin[i]) & 0xFF, 0x35, 1, 2, 0, st->size[i]);
        if (sprite)
            sprite->fade = FloatToInt(1.0f) + 0x60;
        FastVecAdd(pos, pos, step);
    }
}
