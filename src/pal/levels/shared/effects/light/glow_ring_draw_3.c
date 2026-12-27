#include "common.h"
#include "structs/particle.h"
#include "structs/glow_rings.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"

/* glow_ring_draw_3_l05_pal, the PAL copy of space_pickup_draw_red_glow: the same C, where 0xFF becomes 0xD4;
   0.003921569f becomes 0.004716981f; 0x50FF4040 becomes 0x502020FF; 0x10FF4040 becomes
   0x102020FF. */
extern unsigned char g_pickup_glow_away_point[];


/* Advances the four glow sprites of an L05 ring and spawns a fading particle for each, tinted by its alpha (PAL: 50 Hz alpha scale). */
void glow_ring_draw_3_l05_pal(Moby *object)
{
    GlowRings *glow = object->pvars;
    float sprite_position[4];
    float sprite_step[4];
    float start[4];
    int i;

    vec_copy(start, object->position);
    start[2] += 0.25f;
    FastVecSub(sprite_position, g_pickup_glow_away_point, start);
    vec_scale_to_length(sprite_position, sprite_position, -0.3f);
    vec_scale_to_length(sprite_step, sprite_position, 0.1f);
    FastVecAdd(sprite_position, sprite_position, start);

    for (i = 0; i < 4; i++) {
        float value = glow->spin[i] + glow->spin_speed[i];
        void *color;
        Particle *sprite;
        glow->spin[i] = value;
        if (value >= 255.0f)
            glow->spin[i] = value - 255.0f;
        else if (value <= 0.0f)
            glow->spin[i] = value + 255.0f;
        if (fast_dec_word_timer(&glow->timer[i]))
            glow->timer[i] = 0xD4;
        value = math_fabs(0.5f - IntToFloat(0xD4 - glow->timer[i]) * 0.004716981f);
        color = FastTweenColor(0x502020FF, 0x102020FF, value);
        sprite = part_spawn_fading(sprite_position, color, FloatToInt(glow->spin[i]) & 0xFF, 0x35, 1, 2, 0, glow->size[i]);
        if (sprite)
            sprite->draw_range = FloatToInt(1.0f) + 0x60;
        FastVecAdd(sprite_position, sprite_position, sprite_step);
    }
}
