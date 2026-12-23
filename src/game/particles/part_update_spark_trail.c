#include "include_asm.h"
#include "common.h"

typedef int TI __attribute__((mode(TI)));

typedef struct {
    u8 f0;
    u8 f1;
    u8 shade;
    u8 f3;
    u32 color;
    u8 life;
    u8 f9;
    s16 age;
    u32 color2;
    f32 pos[4];
    f32 prev[4];
    f32 vel[4];
} Spark;

extern u8 *g_part_tex_spark_trail_table[];

extern s32 FastDecTimer(s16 *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float IntToFloat(int);
extern int FloatToInt(float);
extern int math_random_int_below(int);
extern void part_kill(void *);

/* Updates a spark that flies along, leaves a short streak behind it and fades out. */
void part_update_spark_trail(Spark *spark) {
    f32 old[4] __attribute__((aligned(16)));
    f32 step[4] __attribute__((aligned(16)));
    f32 *vel = spark->vel;
    f32 *pos;
    f32 fraction;
    u32 alpha;

    if (FastDecTimer(&spark->age)) {
        part_kill(spark);
        return;
    }
    pos = spark->pos;
    spark->shade = g_part_tex_spark_trail_table[0][math_random_int_below(2)];
    qcopy(old, pos);
    FastVecAdd(pos, pos, vel);
    FastVecSub(step, pos, old);
    vec_scale_to_length(step, step, 0.9f);
    FastVecSub(spark->prev, pos, step);
    spark->prev[3] = 2.0f;
    vel[2] = vel[2] - vel[3];
    if (spark->age < spark->life) {
        fraction = IntToFloat(spark->age);
        fraction = fraction / IntToFloat(spark->life);
        alpha = FloatToInt(fraction * 127.0f) << 24;
        spark->color = alpha | (spark->color & 0xFFFFFF);
        spark->color2 = alpha | (spark->color2 & 0xFFFFFF);
    }
}
