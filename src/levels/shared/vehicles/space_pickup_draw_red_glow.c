#include "common.h"
#include "structs/glow_rings.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"

/* Glow ring: four pulsing sprites along the actor's facing, each faded in. */
extern unsigned char g_pickup_glow_away_point[];

typedef struct { unsigned char pad[9]; unsigned char fade; } Sprite;

/* Draws four pulsing red glow sprites trailing behind the pickup. */
void space_pickup_draw_red_glow(Moby *moby)
{
    GlowRings *glow = moby->pvars;
    float position[4];
    float step[4];
    float origin[4];
    int i;

    *(VecQuad *)origin = *(VecQuad *)moby->position;
    origin[2] += 0.25f;
    FastVecSub(position, g_pickup_glow_away_point, origin);
    vec_scale_to_length(position, position, -0.3f);
    vec_scale_to_length(step, position, 0.1f);
    FastVecAdd(position, position, origin);

    for (i = 0; i < 4; i++) {
        float value = glow->spin[i] + glow->spin_speed[i];
        void *color;
        Sprite *sprite;
        glow->spin[i] = value;
        if (value >= 255.0f)
            glow->spin[i] = value - 255.0f;
        else if (value <= 0.0f)
            glow->spin[i] = value + 255.0f;
        if (fast_dec_word_timer(&glow->timer[i]))
            glow->timer[i] = 0xFF;
        value = math_fabs(0.5f - IntToFloat(0xFF - glow->timer[i]) * 0.0039215689f);
        color = FastTweenColor(0x50FF4040, 0x10FF4040, value);
        sprite = part_spawn_fading(position, color, FloatToInt(glow->spin[i]) & 0xFF, 0x35, 1, 2, 0, glow->size[i]);
        if (sprite)
            sprite->fade = FloatToInt(1.0f) + 0x60;
        FastVecAdd(position, position, step);
    }
}
