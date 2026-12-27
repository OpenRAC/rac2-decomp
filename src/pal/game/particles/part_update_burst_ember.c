#include "common.h"
#include "units.h"
#include "vector_math.h"
#include "game/collision.h"


#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
extern int coll_process_hit(float, void *, int, struct Moby *, void *);
extern char *part_spawn_debris_two_mode_pal(void *, int, int, int, int, int, int, float, float);
extern unsigned char *g_part_tex_burst_ember_table;
extern char *g_particle_pool[] __attribute__((sda));
extern int g_level_frame_count[] __attribute__((sda));
extern int rand(void);
void part_kill(void *);
int FastDecTimer(short *);
extern int rand(void);
extern int coll_process_hit(float, void *, int, struct Moby *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ u8 pad_12[0x1];
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ f32 unk_1C;
} PartUpdateBurstEmberQ;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x2];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ f32 unk_0C;
} PartUpdateBurstEmberP;

/* Updates a burst ember in two modes: 0 emits debris and hurts the hero near it every ten
   frames; 1 is flying debris that fades its colour and size. */
void part_update_burst_ember_pal(PartUpdateBurstEmberP *p) {
 PartUpdateBurstEmberQ *q=(u8 *)p+32; Vec4 v; HitInfo c; int i; float f,a,speed;
 switch(q->unk_14) {
 case 0:
  for(i=0;i<q->unk_13;i++) {
   qcopy(&v,(u8 *)p+16);
   vec_add_random_offset(&v,0.05f);
   speed=1.0f;
   if(p->unk_0A<8)speed=IntToFloat(p->unk_0A)*0.125f;
   part_spawn_debris_two_mode_pal(&v,0,1,q->unk_10,q->unk_13,q->unk_15,q->unk_18,q->unk_1C,speed);
  }
  if(FastDecTimer(&p->unk_0A))part_kill(p);
  vec_clear_128(&c);
  { 
  c.source=g_hero.moby;c.flags=0x10000;c.kind=2;c.source_class=0x820;c.strength=1;c.damage=1.0f;c.has_push=0; }
  if((g_level_frame_count[0]+q->unk_17)%10==0)
   coll_process_hit(0.2f,(u8 *)p+16,16,c.source,&c);
  break;
 case 1:
  FastVecAdd((u8 *)p+16,(u8 *)p+16,q);
  a=IntToFloat(q->unk_15);
  f=(a-IntToFloat(p->unk_0A))/a;
  p->unk_04=FastTweenColor((q->unk_16<<24)|0x4060,0x8fafff,f);
  if(f<0.6f)p->unk_0C+=10836.001f;else p->unk_0C-=20160.0f;
  ((u8 *)p)[2]=g_part_tex_burst_ember_table[rand()&7];
  if(((((char *)(char *)p-g_particle_pool[0])>>6)&1))((u8 *)p)[8]++;else ((u8 *)p)[8]--;
  if(FastDecTimer(&p->unk_0A))part_kill(p);
  break;
 }
}

extern char *part_spawn_smoke_alt_pal(void *, void *, int, int);
typedef struct { Vec4 v; f32 x10; s16 h14; s16 h16; u8 b18; u8 pad[3]; s32 x1C; } FadeSplitMotion;
typedef struct { u8 pad[2]; u8 b2; u8 pad3; u32 x4; u8 b8; u8 pad9; s16 hA; f32 fC; Vec4 pos; FadeSplitMotion e; } FadeSplitParticle;
typedef struct { Vec4 v; s32 x10; s32 x14; u8 pad[4]; f32 x1C; s32 x20; } FadeSplitCollision;
extern unsigned char *g_part_tex_split_spark_low_table;

/* Adapted from RAC1 effect_particle_updates.c; measured against RAC2 retail. */
void part_update_split_spark_low_gravity_pal(FadeSplitParticle *particle) {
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
        child = (FadeSplitParticle *)part_spawn_smoke_alt_pal((char *)&from, (char *)&next, 0x88, spark->x1C);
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
    pictures = g_part_tex_split_spark_low_table;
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
        if (!math_random_int_below(3)) hit = CollLine(&from, &next, 0, (void *)spark->x1C, 0) != 0;
    } else {
        info.x10 = spark->x1C;
        info.x1C = 1.0f;
        info.v.q = spark->v.q;
        info.x14 = 1;
        info.x20 = 1;
        if (!math_random_int_below(3)) hit = CollLine(&from, &next, 0, (void *)spark->x1C, &info) != 0;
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
    spark->v.f[2] += 0.000288f;
    if (spark->h14 > 21 || (spark->b18 & 8)) {
        spark->v.f[0] *= 0.95f;
        spark->v.f[1] *= 0.95f;
    }
    { u8 turn_flags = spark->b18;
    value = -1.0f;
    if (turn_flags & 1) value = 1.0f;
    if (turn_flags & 8) {
        spark->v.f[2] += 0.000288f;
        spark->x10 += value * (-0.012f) / IntToFloat(spark->h16);
    } else {
        spark->x10 += value * (-0.012f);
    } }
    if (1.0f < spark->x10) spark->x10 -= 1.0f;
    if (spark->x10 < 0.0f) spark->x10 += 1.0f;
    particle->b8 = (s32)(spark->x10 * 256.0f);
}
