#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
/* part_spawn_spark_burst_line_pal, the PAL copy of part_spawn_spark_burst_line: the same C, where the gravity factor 0.00027777778f
   becomes 0.00040000002f and the three colour arguments are scaled for 50 Hz. Needs -frac2-sticky-volatile-refs
   (reorg stops at the copy's volatile asm); see docs/build/compiler-notes.md. */
#include "structs/vector.h"
extern int g_spark_rgb __attribute__((sda));
extern float g_spark_position_range[] SDATA(D_L02_001A8D78) __attribute__((nosda));
extern int g_spark_first_color_a __attribute__((sda));
extern int g_spark_trail_texture __attribute__((sda));
extern float g_spark_size_max __attribute__((nosda));
extern int g_spark_first_color_b __attribute__((nosda));
extern int g_spark_second_color_a __attribute__((nosda));
extern int g_spark_second_color_b __attribute__((nosda));

/* Throws a burst of colored sparks along a line between two points. Each spark gets a random brightness, position on the line and speed (PAL: 50 Hz scaling). */
void part_spawn_spark_burst_line_pal(void *owner, void *from, void *velocity_to, int count, int *colour, float speed) {
    Vec4 velocity;
    Vec4 start_velocity;
    Vec4 end_velocity;
    float gravity = speed * PAL_ACCEL(PER_SEC_SQ(1));
    float time_scale, blend;
    int in_frames, mid_frames, out_frames, start_color, end_color, i;
    int *rgb = &g_spark_rgb;
    if (colour) rgb = colour;
    for (i = 0; i < count; i++) {
        time_scale = math_random_float_range(0.7f, 1.3f);
        in_frames = FloatToInt(((float)rgb[0] * time_scale * 5.0f + 2.0f) * (1.0f / 6.0f));
        mid_frames = FloatToInt(((float)rgb[1] * time_scale * 5.0f + 2.0f) * (1.0f / 6.0f));
        out_frames = FloatToInt(((float)rgb[2] * time_scale * 5.0f + 2.0f) * (1.0f / 6.0f));
        lerp_vector(&velocity, from, velocity_to, math_random_float_range(0.0f, 1.0f));
        qcopy(&start_velocity, &velocity);
        start_velocity.f[3] = math_random_float_range(g_spark_position_range[0], g_spark_size_max);
        vec_clear_128(&end_velocity);
        end_velocity.f[2] = -gravity * (float)(in_frames + mid_frames + out_frames);
        FastVecAdd(&end_velocity, &end_velocity, &velocity);
        end_velocity.f[3] = start_velocity.f[3];
        blend = math_random_float_range(0.0f, 1.0f);
        start_color = FastTweenColor(g_spark_first_color_a, g_spark_first_color_b, blend);
        blend = math_random_float_range(0.0f, 1.0f);
        end_color = FastTweenColor(g_spark_second_color_a, g_spark_second_color_b, blend);
        part_spawn_trail(owner, &start_velocity, &end_velocity, start_color, end_color, in_frames, mid_frames, out_frames, g_spark_trail_texture);
    }
}
