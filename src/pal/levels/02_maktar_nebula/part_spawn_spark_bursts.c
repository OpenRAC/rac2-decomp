#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"

extern char g_spark_burst_vectors[8] __attribute__((sda));
extern float g_spark_burst_speed_min __attribute__((sda));
extern float g_spark_burst_speed_max;
extern u32 g_spark_burst_a_word0 __attribute__((sda));
extern u32 g_spark_burst_a_word1;
extern u32 g_spark_burst_b_word0;
extern u32 g_spark_burst_b_word1;
extern u32 g_spark_burst_c_word0;
extern u32 g_spark_burst_c_word1;
extern u32 g_spark_burst_a_color __attribute__((sda));
extern u32 g_spark_burst_b_color;
extern u32 g_spark_burst_c_color;
extern s32 g_level_frame_count_l02;


/* part_spawn_spark_bursts_pal, the PAL copy of part_spawn_spark_bursts: the same C, where 1/60 becomes 1/50
   and the three picks of math_random_int_range are scaled to 50 Hz. Retail shows no interblock motion in
   this loop: i and p step in its last block, so this unit builds with -fno-sched-interblock and
   p steps at the end of the body. */
void part_spawn_spark_bursts_pal(char *moby, char *offsetVec) {
    float position[4];
    float sparkVelocity[4];
    float tempVec[4];
    float *velocity_ptr = sparkVelocity;
    char *burst_vec = g_spark_burst_vectors;
    s32 i;
    float speed;

    for (i = 1; i >= 0; i--) {
        matrix_mul_vec3(position, burst_vec, moby + 0xC0);
        FastVecAdd(position, position, moby + 0x10);
        *(VecQuad *)tempVec = 0;
        speed = math_random_float_range(g_spark_burst_speed_min, g_spark_burst_speed_max);
        tempVec[2] = -(speed * PAL_SPEED(PER_SEC(1)));
        vec_copy(sparkVelocity, tempVec);
        FastVecAdd(sparkVelocity, sparkVelocity, offsetVec);
        if (g_level_frame_count_l02 & 1) {
            part_spawn_scaling(position, velocity_ptr, g_spark_burst_a_word0, g_spark_burst_a_word1, PAL_FRAMES(math_random_int_range(0x12, 0x16)), g_spark_burst_a_color, -10, 1);
        } else {
            part_spawn_scaling(position, velocity_ptr, g_spark_burst_b_word0, g_spark_burst_b_word1, PAL_FRAMES(math_random_int_range(0x14, 0x18)), g_spark_burst_b_color, -10, 1);
        }
        part_spawn_scaling(position, velocity_ptr, g_spark_burst_c_word0, g_spark_burst_c_word1, PAL_FRAMES(math_random_int_range(0xA, 0xF)), g_spark_burst_c_color, -10, 1);
        burst_vec += 0x10;
    }
}
