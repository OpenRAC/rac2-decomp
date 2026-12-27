#include "common.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/math.h"
/* prison_animated_quads_draw_pal, the PAL copy of DrawAnimatedPrisonQuads: the same C, where rename gfx_draw_rotated_billboard becomes part_draw_spark_quads_pal; wrap fast_dec_word_timer(s+0x50+i*4) PAL_FRAMES({e}); wrap PAL_FRAMES(fast_dec_word_timer(s+0x50+i*4)) (((int; wrap (int)((float)*(int *)(s+0x10) / ((PrisonVisualState *)s; wrap ((int)(PAL_FRAMES(fast_dec_word_timer(s+0x50+i*4)); lit 5 becomes 6; lit 6 becomes 5; rewrap (int)((float)*(int *)(s+0x10) / ((PrisonVisualState *; rename part_draw_spark_quads_pal becomes gfx_draw_rotated_billboard; rename part_draw_spark_quads becomes part_draw_spark_quads_pal. */
#include "structs/moby.h"
#include "pvars/prison_spark.h"
extern void gfx_draw_rotated_billboard(void *, int, int, int, float, float, float);
extern void part_draw_spark_quads_pal(void *);

/* Draws the pulse effect's billboards: the base, two rotating fading sprites and the spark quads. (PAL: 50 Hz timings) */
void prison_animated_quads_draw_pal(Moby *moby)
{
    PrisonSparkVars *vars = moby->pvars;
    int i;
    unsigned int color;
    float progress, scale, angle;
    gfx_draw_rotated_billboard(moby->position, vars->core_texture, vars->core_color, 1,
        vars->core_scale * vars->size, vars->size*0.5f, 0.0f);
    for (i=0; i<2; i++) {
        if ((PAL_FRAMES((int)(fast_dec_word_timer(&vars->ring_timer[i])) * 6 + 2) / 5))
            vars->ring_timer[i] = PAL_FRAMES((float)vars->ring_frames / vars->ring_rate[i]);
        progress = 1.0f - (float)vars->ring_timer[i] /
            (float)(PAL_FRAMES((float)vars->ring_frames / vars->ring_rate[i]));
        if (vars->ring_peak < progress) {
            color = vars->ring_end_color[i];
            color = (color & 0xffffff) + (((int)((1.0f-progress)/(1.0f-vars->ring_peak)*80.0f)+48)<<24);
        } else {
            color = FastTweenColor(vars->ring_start_color[i], vars->ring_end_color[i], progress / vars->ring_peak);
            color = (color & 0xffffff) + (((int)(progress / vars->ring_peak*80.0f)+48)<<24);
        }
        scale = vars->size * vars->ring_scale;
        angle = math_wrap_angle_full_turn(progress * (vars->ring_turns[i] * 6.2831855f));
        gfx_draw_rotated_billboard(moby->position, vars->ring_texture, color, 1, scale, vars->size*0.5f, angle + -3.1415927f);
    }
    vars->glow_angle = FastAddRotations(vars->glow_angle, 0.007f);
    gfx_draw_rotated_billboard(moby->position, vars->glow_texture, vars->glow_color, 1,
        vars->glow_scale* vars->size, vars->size*0.5f, vars->glow_angle);
    part_draw_spark_quads_pal(moby);
}

void part_draw_spark_quads_pal(void *arg);
