#include "common.h"
#include "structs/glow_rings.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"

/* glow_ring_draw_pulsing_sprites_2_pal, the PAL copy of space_pickup_draw_red_glow: the same C, where 0xFF becomes 0xD4;
   0.0039215689f becomes 0.004716981f; 0x50FF4040 becomes 0x5040FF40; 0x10FF4040 becomes
   0x1040FF40. */
extern unsigned char g_pickup_glow_away_point[];

typedef struct { unsigned char pad[9]; unsigned char fade; } Sprite;

/* Draws four pulsing glow sprites trailing behind the object, each fading in and out (PAL: 50 Hz scale). */
void glow_ring_draw_pulsing_sprites_2_pal(Moby *actor)
{
    GlowRings *state = actor->pvars;
    float sprite_pos[4];
    float step[4];
    float origin[4];
    int i;

    *(VecQuad *)origin = *(VecQuad *)actor->position;
    origin[2] += 0.25f;
    FastVecSub(sprite_pos, g_pickup_glow_away_point, origin);
    vec_scale_to_length(sprite_pos, sprite_pos, -0.3f);
    vec_scale_to_length(step, sprite_pos, 0.1f);
    FastVecAdd(sprite_pos, sprite_pos, origin);

    for (i = 0; i < 4; i++) {
        float v = state->spin[i] + state->spin_speed[i];
        void *color;
        Sprite *sprite;
        state->spin[i] = v;
        if (v >= 255.0f)
            state->spin[i] = v - 255.0f;
        else if (v <= 0.0f)
            state->spin[i] = v + 255.0f;
        if (fast_dec_word_timer(&state->timer[i]))
            state->timer[i] = 0xD4;
        v = math_fabs(0.5f - IntToFloat(0xD4 - state->timer[i]) * 0.004716981f);
        color = FastTweenColor(0x5040FF40, 0x1040FF40, v);
        sprite = part_spawn_fading(sprite_pos, color, FloatToInt(state->spin[i]) & 0xFF, 0x35, 1, 2, 0, state->size[i]);
        if (sprite)
            sprite->fade = FloatToInt(1.0f) + 0x60;
        FastVecAdd(sprite_pos, sprite_pos, step);
    }
}
