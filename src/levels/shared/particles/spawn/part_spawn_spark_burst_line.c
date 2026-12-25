#include "structs/particle.h"
#include "vector_math.h"

/* KEPT: built with -frac2-sticky-volatile-refs; see docs/build/compiler-notes.md. */

typedef int TI128 __attribute__((mode(TI)));
typedef union {
    TI128 q;
    float f[4];
} Vec4;

/* Not a colour: the frames that a trail takes to fade in, stays and takes to fade out, when the caller gives none. */
extern int g_spark_rgb __attribute__((sda));
/* Not a position: the smallest size of a trail. */
extern float g_spark_position_range[] SDATA(D_L02_001A8D78) __attribute__((nosda));
extern float g_spark_position_range_max __attribute__((nosda)); /* its largest size */
/* Each trail starts with a mix of the first two colours and ends with a mix of the second two. */
extern int g_spark_first_color_a __attribute__((sda));
extern int g_spark_first_color_b __attribute__((nosda));
extern int g_spark_second_color_a __attribute__((nosda));
extern int g_spark_second_color_b __attribute__((nosda));
extern int g_spark_trail_param __attribute__((sda)); /* the texture */

extern void lerp_vector(void *out, void *from, void *to, float amount);
/* The w of each velocity is the size. */
extern Particle *part_spawn_trail(void *position, void *start_velocity, void *end_velocity, int start_color,
                                  int end_color, int in_frames, int mid_frames, int out_frames, int texture);

/* Throws count trails from a position. Each flies off with a random velocity between two given ones, is slowed by
   gravity (units a second, each second) and gets 0.7 to 1.3 times the given frames. */
void part_spawn_spark_burst_line(void *position, void *velocity_from, void *velocity_to, int count, int *frames,
                                 float gravity)
{
    Vec4 velocity;
    Vec4 start_velocity;
    Vec4 end_velocity;
    float gravity_step = gravity * 0.00027777778f;
    float time_scale, blend;
    int in_frames, mid_frames, out_frames, start_color, end_color, i;
    int *base_frames = &g_spark_rgb;

    if (frames) {
        base_frames = frames;
    }
    for (i = 0; i < count; i++) {
        time_scale = math_random_float_range(0.7f, 1.3f);
        in_frames = FloatToInt((float)base_frames[0] * time_scale);
        mid_frames = FloatToInt((float)base_frames[1] * time_scale);
        out_frames = FloatToInt((float)base_frames[2] * time_scale);
        lerp_vector(&velocity, velocity_from, velocity_to, math_random_float_range(0.0f, 1.0f));
        qcopy(&start_velocity, &velocity);
        start_velocity.f[3] = math_random_float_range(g_spark_position_range[0], g_spark_position_range_max);
        vec_clear_128(&end_velocity);
        end_velocity.f[2] = -gravity_step * (float)(in_frames + mid_frames + out_frames);
        FastVecAdd(&end_velocity, &end_velocity, &velocity);
        end_velocity.f[3] = start_velocity.f[3];
        blend = math_random_float_range(0.0f, 1.0f);
        start_color = FastTweenColor(g_spark_first_color_a, g_spark_first_color_b, blend);
        blend = math_random_float_range(0.0f, 1.0f);
        end_color = FastTweenColor(g_spark_second_color_a, g_spark_second_color_b, blend);
        part_spawn_trail(position, &start_velocity, &end_velocity, start_color, end_color, in_frames, mid_frames,
                         out_frames, g_spark_trail_param);
    }
}
