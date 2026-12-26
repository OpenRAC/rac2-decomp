#include "include_asm.h"


#include "common.h"
#include "structs/hero.h"
extern void vec_transform_or_copy(char *, char *);
extern void FastVecScale(char *, char *, float);
extern void vec_scale_to_length(char *, char *, float);
extern void FastVecAdd(char *, char *, char *);
extern float math_random_float_range(float, float);
extern float IntToFloat(int);
extern int FloatToInt(float);
extern int FastDecTimer(char *);
extern float FastAddRotations(float, float);
extern float FastSin(float);
extern void part_kill(char *);
extern int g_game_time __attribute__((sda));
extern char g_active_camera[];
extern float fast_vec_dist(char *, char *);
extern void FastVecSub(char *, char *, char *);

/* Floating dust: slows, sways with the camera, is pushed away from the hero when close, and
   fades in and out by its remaining life. */
void part_update_floating_dust_pal(char *p)
{
    char *d, *position = p + 16, *hero, *base;
    float v[4], origin[4];
    float a, b;
    d = p + 32;
    vec_transform_or_copy(position, position);
    FastVecScale(d, d, 0.9f);
    *(float *)(d + 8) -= *(float *)(d + 0xC);
    FastVecAdd(position, position, d);
    hero = &g_hero.motion;
    if (fast_vec_dist(position, hero) < 1.05f) {
      base = hero - 128;
      if (*(float *)(base + 0x170) != 0) {
        qcopy(origin, hero);
        FastVecSub((char *)v, position, (char *)origin);
        a = math_random_float_range(0.1f, 2.0f);
        vec_scale_to_length((char *)v, (char *)v, *(float *)(base + 0x170) * 0.2f + a * 0.020000001f * 0.15f);
        *(unsigned char *)(p + 8) += (int)(*(short *)(d + 0x16) * *(float *)(base + 0x170) * 0.5f);
        FastVecAdd(position, position, (char *)v);
    }
    }
    if (g_game_time % 10 == 0) {
        *(float *)(d + 0x1C) = FastAddRotations(*(float *)(d + 0x1C), 1.0f);
        a = FastSin(*(float *)(d + 0x1C));
        vec_scale_to_length((char *)v, g_active_camera, a * 0.0075f);
        FastVecAdd(d, d, (char *)v);
    }
    if (*(short *)(d + 0x14) >= 160) {
        if (*(short *)(p + 0xA) < *(short *)(d + 0x14)) {
            a = IntToFloat(*(short *)(p + 0xA)); b = IntToFloat(*(short *)(d + 0x14));
            *(int *)(p + 4) = (FloatToInt((a /= b) * 128.0f) << 24) | 0x353535;
        } else *(int *)(p + 4) = 0x9F353535;
    } else {
        if (*(short *)(p + 0xA) < *(short *)(d + 0x14)) {
            a = IntToFloat(*(short *)(p + 0xA)); b = IntToFloat(*(short *)(d + 0x14));
            *(int *)(p + 4) = (FloatToInt((a /= b) * 64.0f) << 24) | 0x909090;
        } else *(int *)(p + 4) = 0x40909090;
    }
    *(unsigned char *)(p + 8) += *(unsigned char *)(d + 0x16);
    if (FastDecTimer(p + 10)) part_kill(p);
}


