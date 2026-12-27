#include "common.h"
#include "pvars/spark_burst2.h"
#include "units.h"
#include "structs/moby.h"
#include "game/math.h"
#include "game/render.h"
#include "vector_math.h"

extern int g_spark_glow_color_a_start __attribute__((sda));
extern int g_spark_glow_color_a_end[] NOT_SDA;
extern int g_spark_glow_color_b_start[] NOT_SDA;
extern int g_spark_glow_color_b_end[] NOT_SDA;
extern int g_spark_glow_color_c_start[] NOT_SDA;
extern int g_spark_glow_color_c_end[] NOT_SDA;
extern int g_spark_glow_color_d_start[] NOT_SDA;
extern int g_spark_glow_color_d_end[] NOT_SDA;

/* Draws four coloured glow sprites at the current point along the curved path of the spark burst. */
void spark_burst_draw_glows(Moby *object)
{
    float a[4], b[4], position[4];
    SparkBurst2Vars *state = object->pvars;
    float factor = FastSin(state->grow * PI);
    unsigned int color;
    float angle, fraction;
    FastVecAdd(a, state, state->unk_10);
    lerp_vector(a, state, a, factor);
    FastVecAdd(b, state->explosion_position, state->unk_30);
    lerp_vector(b, state->explosion_position, b, factor);
    lerp_vector(position, a, b, state->grow);
    fraction = math_random_float_range(0.0f, 1.0f);
    color = FastTweenColor(g_spark_glow_color_a_start, g_spark_glow_color_a_end[0], fraction);
    angle = math_random_angle();
    gfx_draw_billboard_quad(position, 0x31, color, 1, 1.0f, 0.0f, angle);
    fraction = math_random_float_range(0.0f, 1.0f);
    color = FastTweenColor(g_spark_glow_color_b_start[0], g_spark_glow_color_b_end[0], fraction);
    angle = math_random_angle();
    gfx_draw_billboard_quad(position, 0x31, color, 1, 0.6f, 0.0f, angle);
    fraction = math_random_float_range(0.0f, 1.0f);
    color = FastTweenColor(g_spark_glow_color_c_start[0], g_spark_glow_color_c_end[0], fraction);
    angle = math_random_angle();
    gfx_draw_billboard_quad(position, 0xb, color, 1, 1.4f, 0.0f, angle);
    fraction = math_random_float_range(0.0f, 1.0f);
    color = FastTweenColor(g_spark_glow_color_d_start[0], g_spark_glow_color_d_end[0], fraction);
    angle = math_random_angle();
    gfx_draw_billboard_quad(position, 0xb, color, 1, 0.9f, 0.0f, angle);
}
