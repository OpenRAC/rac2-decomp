#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/collision.h"

#include "structs/vector.h"
typedef struct SplitMotion {
    f32 x, y, z, w;
    f32 t;
    s16 f14;
    s16 f16;
    u8 f18;
    char pad19[3];
    void *f1C;
} SplitMotion;
typedef struct SplitParticle {
    u8 b00;
    char pad01;
    u8 b02;
    char pad03;
    u32 f04;
    u8 f08;
    char pad09;
    s16 h0A;
    f32 f0C;
    Vec4 posv;
    SplitMotion pv;
} SplitParticle;
typedef struct { Vec4 v; void *f10; s32 f14; s32 f18; f32 f1C; s32 f20; char pad[0xC]; } SplitCollision;
extern char *part_spawn_scaled_smoke_pal(void *, void *, int, void *, int, int);
extern CollisionHit g_collision_hit;
extern unsigned char *g_part_tex_smoke_table;
void part_kill(void *);
int FastDecTimer(short *);

/* Adapted from RAC1 effect_particle_updates.c; measured against RAC2 retail. */
/* Updates a spark that splits into smoke puffs when its timer ends, bounces off surfaces and fades (PAL: 50 Hz timings). */
void part_update_splitting_spark_pal(SplitParticle *particle) {
    Vec4 next;
    Vec4 from;
    SplitCollision info;
    f32 off[4];
    SplitMotion *spark;
    SplitParticle *child;
    u8 *pictures;
    u8 flags;
    s32 turn_flags;
    s64 hit;
    s32 k, t;
    f32 f, direction, s;

    spark = &particle->pv;
    if (particle->h0A != 0 && FastDecTimer(&particle->h0A) != 0) {
        f32 spread, lo, hi, sc, zero, nsp;
        spark->f18 |= 0x88;
        lo = 0.5f;
        spread = particle->f0C / (IntToFloat((u8)spark->pad19[0]) * 28125.0f);
        hi = 0.7f;
        sc = 0.2f;
        particle->f0C = particle->f0C * 0.8f;
        zero = 0.0f;
        f = math_random_float_range(lo, hi);
        nsp = -spread;
        FastVecScale(next.f, spark, f);
        from.f[0] = particle->posv.f[0] + math_random_float_range(nsp, spread);
        from.f[1] = particle->posv.f[1] + math_random_float_range(nsp, spread);
        from.f[2] = particle->posv.f[2] + math_random_float_range(nsp, spread);
        next.f[0] = next.f[0] + math_random_float_range(-particle->pv.x * sc, particle->pv.x * sc);
        next.f[1] = next.f[1] + math_random_float_range(-spark->y * sc, spark->y * sc);
        next.f[2] = next.f[2] + math_random_float_range(-spark->z * sc, zero);
        child = (SplitParticle *)part_spawn_scaled_smoke_pal(from.f, next.f, (spark->f18 & 0x10) | 0x88, spark->f1C, (u8)spark->pad19[0], 128);
        if (child != 0) {
            child->h0A = 2;
            child->f0C = particle->f0C;
        }
        FastVecScale(spark, spark, math_random_float_range(lo, hi));
        particle->pv.x = particle->pv.x + math_random_float_range(-particle->pv.x * sc, particle->pv.x * sc);
        spark->y = spark->y + math_random_float_range(-spark->y * sc, spark->y * sc);
        spark->z = spark->z + math_random_float_range(-spark->z * sc, zero);
        particle->posv.f[0] = particle->posv.f[0] + math_random_float_range(nsp, spread);
        particle->posv.f[1] = particle->posv.f[1] + math_random_float_range(nsp, spread);
        particle->posv.f[2] = particle->posv.f[2] + math_random_float_range(nsp, spread);
    }
    pictures = g_part_tex_smoke_table;
    { int index = particle->b02 - pictures[0];
    particle->b02 = pictures[(particle->h0A + spark->f16 + index) & 7]; }
    FastVecAdd(next.f, particle->posv.f, spark);
    hit = 0;
    k = spark->f14;
    if (2 < k) {
        FastVecSub(from.f, particle->posv.f, spark);
    } else {
        from.q = particle->posv.q;
    }
    FastVecScale((char *)&info, (char *)&info, 0.01f);
    flags = spark->f18;
    if (flags & 8) {
        if ((particle->f04 & 0xFF000000) == 0) goto kill;
        spark->f18 = flags | 8;
        if (!(spark->f18 & 0x10)) hit = CollLine(from.f, next.f, 4, spark->f1C, 0) != 0;
    } else {
        info.f10 = spark->f1C;
        info.f14 = 0x10001;
        info.f1C = 1.0f;
        info.v.q = *(VecQuad *)spark;
        if (flags & 0x40) vec_clear_128(&info);
        info.f20 = 1;
        if (!(spark->f18 & 0x10)) hit = CollLine(from.f, next.f, 0, spark->f1C, &info) != 0;
    }
    if (hit) {
        vec_scale_to_length(off, g_collision_hit.normal.f, 1.0f);
        reflect_vector(spark, spark, g_collision_hit.normal.f);
        FastVecScale(spark, spark, 0.02f);
        vec_scale_to_length(off, g_collision_hit.normal.f, 0.055f);
        FastVecAdd(particle->posv.f, g_collision_hit.point.i, off);
        if (particle->f0C < 200000.0f && (spark->f18 & 8) == 0) {
            particle->f0C = particle->f0C + particle->f0C;
        }
        spark->f18 |= 8;
    } else {
        qcopy(particle->posv.f, next.f);
    }
    if (spark->f18 & 8) {
        f32 n;
        spark->f16++;
        n = particle->f0C - (IntToFloat((u8)spark->pad19[0]) * 8437.5f - IntToFloat((u8)spark->pad19[0]) * 937.5f) * PAL_ACCEL(0.06944445f);
        particle->f0C = n;
        if (n <= 0.0f) {
        kill:
            part_kill(particle);
            return;
        }
    } else {
        particle->f0C = particle->f0C + (IntToFloat((u8)spark->pad19[0]) * 8437.5f - IntToFloat((u8)spark->pad19[0]) * 937.5f) * PAL_ACCEL(0.055555556f);
    }
    f = IntToFloat(spark->f14);
    s = f * 0.0004266667f + 0.08f;
    if (s < 0.0f) s = 0.0f;
    if (0.08f < s) s = 0.08f;
    if (spark->f18 & 8) {
        s = s / ((f32)spark->f16 * 0.14285715f + 1.0f);
    }
    particle->f04 = (particle->f04 & 0xFFFFFF) | (FloatToInt(s * 256.0f) << 24);
    spark->z = spark->z + PAL_ACCEL(0.008f);
    t = spark->f14;
    if (21 < t || (spark->f18 & 8)) {
        spark->x = spark->x * 0.95f;
        spark->y = spark->y * 0.95f;
    }
    turn_flags = spark->f18;
    direction = -1.0f;
    if (turn_flags & 1) direction = 1.0f;
    if (turn_flags & 8) {
        spark->z = spark->z + PAL_ACCEL(0.008f);
        f = IntToFloat(spark->f16);
        spark->t = spark->t + direction * (-0.012f) / f;
    } else {
        spark->t = spark->t + direction * (-0.012f);
    }
    if (1.0f < spark->t) spark->t = spark->t - 1.0f;
    if (spark->t < 0.0f) spark->t = spark->t + 1.0f;
    particle->f08 = (s32)(spark->t * 256.0f);
}
