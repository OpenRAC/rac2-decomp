#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/collision.h"

#include "structs/vector.h"
typedef struct { Vec4 v; f32 x10; s16 h14; s16 h16; u8 b18; u8 pad[3]; s32 x1C; } FadeSplitMotion;
typedef struct { u8 pad[2]; u8 b2; u8 pad3; u32 x4; u8 b8; u8 pad9; s16 hA; f32 fC; Vec4 pos; FadeSplitMotion e; } FadeSplitParticle;
typedef struct { Vec4 v; s32 x10; s32 x14; u8 pad[4]; f32 x1C; s32 x20; } FadeSplitCollision;
extern unsigned char *g_part_tex_smoke_table;
void part_kill(void *);
int FastDecTimer(short *);

/* Adapted from RAC1 effect_particle_updates.c; measured against RAC2 retail. */
/* Fading split spark: when its timer runs out it breaks into smaller smoke puffs;
   otherwise it moves, bounces off walls and fades by distance. (PAL: 50 Hz timings) */
void part_update_fading_split_spark_pal(FadeSplitParticle *particle) {
    Vec4 next, from;
    FadeSplitCollision info;
    FadeSplitMotion *spark = &particle->e;
    FadeSplitParticle *child;
    f32 spread, neg_spread, alpha, value;
    s32 hit;
    u8 flags;
    u8 *pictures;

    if (particle->hA != 0 && FastDecTimer(&particle->hA)) {
        spark->b18 |= 0x88;
        spread = particle->fC * PER_SEC_SQ(0.004f);
        particle->fC *= 0.8f;
        neg_spread = -spread;
        FastVecScale((char *)&next, spark, math_random_float_range(0.5f, 0.7f));
        from.f[0] = particle->pos.f[0] + math_random_float_range(neg_spread, spread);
        from.f[1] = particle->pos.f[1] + math_random_float_range(neg_spread, spread);
        from.f[2] = particle->pos.f[2] + math_random_float_range(neg_spread, spread);
        next.f[0] += math_random_float_range(-spark->v.f[0] * 0.2f, spark->v.f[0] * 0.2f);
        next.f[1] += math_random_float_range(-spark->v.f[1] * 0.2f, spark->v.f[1] * 0.2f);
        next.f[2] += math_random_float_range(-spark->v.f[2] * 0.2f, 0.0f);
        child = (FadeSplitParticle *)part_spawn_smoke_pal((char *)&from, (char *)&next, (spark->b18 & 0x10) | 0x88, spark->x1C);
        if (child) {
            child->hA = 2;
            child->fC = particle->fC;
        }
        FastVecScale(spark, spark, math_random_float_range(0.5f, 0.7f));
        spark->v.f[0] += math_random_float_range(-spark->v.f[0] * 0.2f, spark->v.f[0] * 0.2f);
        spark->v.f[1] += math_random_float_range(-spark->v.f[1] * 0.2f, spark->v.f[1] * 0.2f);
        spark->v.f[2] += math_random_float_range(-spark->v.f[2] * 0.2f, 0.0f);
        particle->pos.f[0] += math_random_float_range(neg_spread, spread);
        particle->pos.f[1] += math_random_float_range(neg_spread, spread);
        particle->pos.f[2] += math_random_float_range(neg_spread, spread);
    }
    pictures = g_part_tex_smoke_table;
    { int index = particle->b2 - pictures[0];
    particle->b2 = pictures[(particle->hA + spark->h16 + index) & 7]; }
    FastVecAdd((char *)&next, (char *)&particle->pos, spark);
    hit = 0;
    if (spark->h14 > 2) {
        FastVecSub(&from, &particle->pos, spark);
    } else {
        from.q = particle->pos.q;
    }
    FastVecScale((char *)&info, (char *)&info, 0.01f);
    flags = spark->b18;
    if (flags & 8) {
        if (!(particle->x4 & 0xFF000000)) goto kill;
        spark->b18 = flags | 8;
        if (!math_random_int_below(3) && !(spark->b18 & 0x10)) hit = CollLine(&from, &next, 0, (void *)spark->x1C, 0) != 0;
    } else {
        info.x10 = spark->x1C;
        info.x1C = 1.0f;
        info.v.q = spark->v.q;
        info.x14 = 1;
        info.x20 = 1;
        if (!math_random_int_below(3) && !(spark->b18 & 0x10)) hit = CollLine(&from, &next, 0, (void *)spark->x1C, &info) != 0;
    }
    if (hit) spark->b18 |= 8;
    else qcopy(&particle->pos, &next);
    if (spark->b18 & 8) {
        spark->h16++;
        particle->fC -= 26000.002f;
        if (particle->fC <= 0.0f) {
        kill:
            part_kill(particle);
            return;
        }
    } else {
        particle->fC += 20800.002f;
    }
    value = IntToFloat(spark->h14);
    alpha = value * 0.0004266667f + 0.08f;
    if (alpha < 0.0f) alpha = 0.0f;
    if (0.08f < alpha) alpha = 0.08f;
    if (spark->b18 & 8) alpha /= (f32)spark->h16 * 0.14285715f + 1.0f;
    particle->x4 = (particle->x4 & 0xFFFFFF) | (FloatToInt(alpha * 256.0f) << 24);
    spark->v.f[2] += PAL_ACCEL(0.008f);
    if (spark->h14 > 21 || (spark->b18 & 8)) {
        spark->v.f[0] *= 0.95f;
        spark->v.f[1] *= 0.95f;
    }
    { u8 turn_flags = spark->b18;
    value = -1.0f;
    if (turn_flags & 1) value = 1.0f;
    if (turn_flags & 8) {
        spark->v.f[2] += PAL_ACCEL(0.008f);
        spark->x10 += value * (-0.012f) / IntToFloat(spark->h16);
    } else {
        spark->x10 += value * (-0.012f);
    } }
    if (1.0f < spark->x10) spark->x10 -= 1.0f;
    if (spark->x10 < 0.0f) spark->x10 += 1.0f;
    particle->b8 = (s32)(spark->x10 * 256.0f);
}
