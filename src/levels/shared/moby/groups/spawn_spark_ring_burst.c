#include "common.h"

/* Own unit: -G8 -Wa,-G32 for the colour tables' $gp reads, -frac2-zero-ti-por for the
   velocity clear (as func_L11_00439640, whose burst this is a smaller copy of). */

typedef unsigned int u128 __attribute__((mode(TI)));

/* Spark colour tables, six words each; their place differs between levels 02 and 11. */
extern int g_spark_burst_start_colors[6] __attribute__((sda));
extern int g_spark_burst_end_colors[6] __attribute__((sda));

/* Three four-byte ring colours: retail reads byte 0 through $gp and bytes 1-3 as absolute
   loads, so each colour has both names (as in func_L11_00439640). */
extern u8 g_spark_burst_first_ring_red __attribute__((sda));
extern u8 g_spark_burst_second_ring_red __attribute__((sda));
extern u8 g_spark_burst_third_ring_red __attribute__((sda));
extern u8 g_spark_burst_first_ring_color[] MACRO_ADDR;
extern u8 g_spark_burst_second_ring_color[] MACRO_ADDR;
extern u8 g_spark_burst_third_ring_color[] MACRO_ADDR;

extern float math_random_float_range(float, float);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern char *part_spawn_firework_spark(void *, void *, int, int, float, int, int, int, int, float);
extern char *part_spawn_shockwave_ring(char *, char *, char *, int, float, u8, u8, u8, u8);

/* Called with a constant radius: each ring loads it afresh instead of sharing one register. */
static __inline__ void spawn_ring(char *obj, char *pos, char *velocity, float radius, int type,
                                  u8 red, u8 green, u8 blue, u8 alpha)
{
    part_spawn_shockwave_ring(obj, pos, velocity, type, radius, red, green, blue, alpha);
}

/* Bursts at pos: six sparks, three coloured rings, then a damage ring for an owner. */
void SpawnSparkRingBurst(char *obj, char *pos)
{
    float velocity[4];
    float scale, damage;
    float speed;
    int i, index, first, last, life;
    char *spark;

    *(u128 *)velocity = 0;
    velocity[2] = 0.13333334f;
    damage = 2.0f;
    scale = 1.0f;
    for (i = 0; i < 6; i++) {
        speed = math_random_float_range(8.0f, 10.0f) * (1.0f / 60.0f);
        index = math_random_int_below(6);
        first = g_spark_burst_start_colors[index];
        last = g_spark_burst_end_colors[index];
        life = math_random_int_range(15, 20);
        spark = part_spawn_firework_spark(pos, velocity, first, last, scale * 400000.0f, life,
                              math_random_int_range(30, 45), 0, 0, speed * scale);
        if (spark)
            spark[3] = 0x44;
    }
    spawn_ring(obj, pos, (char *)velocity, 4.0f, 16, g_spark_burst_first_ring_red,
               g_spark_burst_first_ring_color[1], g_spark_burst_first_ring_color[2], g_spark_burst_first_ring_color[3]);
    spawn_ring(obj, pos, (char *)velocity, 4.0f, 22, g_spark_burst_second_ring_red,
               g_spark_burst_second_ring_color[1], g_spark_burst_second_ring_color[2], g_spark_burst_second_ring_color[3]);
    spawn_ring(obj, pos, (char *)velocity, 4.0f, 30, g_spark_burst_third_ring_red,
               g_spark_burst_third_ring_color[1], g_spark_burst_third_ring_color[2], g_spark_burst_third_ring_color[3]);
    if (obj && damage > 0.0f)
        spawn_ring(obj, pos, (char *)velocity, damage, 27, 80, 50, 50, 20);
}
