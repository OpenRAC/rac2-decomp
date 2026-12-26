#include "common.h"
#include "structs/glow_rings.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"

extern unsigned char g_glow_ring_effect_away_point[];

/* Each frame, spawns four fading glow particles in a row beside the object, with colours that pulse and phases that cycle (PAL: this release's copy of the glow ring update). */
void glow_ring_effect_update_pal(Moby *moby)
{
    GlowRings *vars = moby->pvars;
    float point[4];
    float step[4];
    int i;

    FastVecSub(point, g_glow_ring_effect_away_point, moby->position);
    vec_scale_to_length(point, point, -0.3f);
    vec_scale_to_length(step, point, 0.1f);
    FastVecAdd(point, point, moby->position);

    for (i = 0; i < 4; i++) {
        float value = vars->spin[i] + vars->spin_speed[i];
        void *color;
        vars->spin[i] = value;
        if (value >= 255.0f)
            vars->spin[i] = value - 255.0f;
        else if (value <= 0.0f)
            vars->spin[i] = value + 255.0f;
        if (fast_dec_word_timer(&vars->timer[i]))
            vars->timer[i] = 0xD4;
        value = math_fabs(0.5f - IntToFloat(0xD4 - vars->timer[i]) * 0.004716981f);
        color = FastTweenColor(0x4040FFFF, 0x1040FFFF, value);
        part_spawn_fading(point, color, FloatToInt(vars->spin[i]) & 0xFF, 0x35, 1, 2, 0, vars->size[i]);
        FastVecAdd(point, point, step);
    }
}
