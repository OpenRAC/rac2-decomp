#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/particles.h"


void part_kill(void *);
int FastDecTimer(short *);

/* Frees the particle when its timer runs out. */
void part_free_when_expired_pal(void *particle)
{
  int lVar1;

  lVar1 = FastDecTimer((short *)((char *)particle + 0xA));
  if (lVar1 != 0) {
    part_kill(particle);
  }
  return;
}

extern void vec_set_length_xy(char *, char *, float);
extern void ApproachValue(float *, float, float);
extern CameraSystem g_camera;

/* Advances one object: the halfword at offset 10 is capped at 12 and, when the
   sub-object's float at 0x30 is below the object's float at 0x18, the word at
   offset 4 is cleared; the packed byte in that word is then rescaled by the
   halfword, the float at offset 12 grows by 840.0f and is limited by the
   sub-object's float at 0x3C, the object's vector is moved by the sub-object's
   motion triple and the last pair of floats is written back from the angle
   kept in the sub-object. */
void part_update_bubble_pal(char *particle)
{
    char *state = particle + 0x20;
    float step[3];
    float f0;
    float f1;
    float f2;
    float f3;
    float side;
    unsigned int color;

    if (FastDecTimer((short *)(particle + 0xA)) != 0) {
        part_kill(particle);
        return;
    }
    f1 = *(float *)(particle + 0x18);
    if (*(float *)(state + 0x10) < f1) {
        *(int *)(state + 8) = 0;
        if (*(short *)(particle + 0xA) >= 11) {
            *(short *)(particle + 0xA) = 10;
        }
    }
    if (*(float *)(state + 0x10) < *(float *)(particle + 0x18) + 1.04f) {
        if (math_random_int_below(20) == 0) {
            if (*(short *)(particle + 0xA) >= 11) {
                *(short *)(particle + 0xA) = 10;
            }
        }
    }
    if (*(short *)(particle + 0xA) < 12) {
        color = *(unsigned int *)(particle + 4);
        *(unsigned int *)(particle + 4) = (((int)(color >> 24) * (int)*(short *)(particle + 0xA) / 12) << 24) | (color & 0xFFFFFF);
    }
    f0 = *(float *)(particle + 0xC);
    f0 = f0 + PAL_SPEED(840.00006f);
    *(float *)(particle + 0xC) = f0;
    f1 = *(float *)(state + 0xC);
    if (f1 < f0) {
        *(float *)(particle + 0xC) = f1;
    }
    step[0] = *(float *)state;
    step[1] = *(float *)(state + 4);
    step[2] = *(float *)(state + 8);
    f0 = vec_length_xy(step);
    vec_set_length_xy((char *)step, (char *)step, f0 * 0.96400005f);
    FastVecAdd(particle + 0x10, particle + 0x10, step);
    ApproachValue(&step[2], 0.026f, 0.002f);
    *(float *)(state + 4) = step[1];
    *(float *)state = step[0];
    *(float *)(state + 8) = step[2];
    f0 = FastAddRotations(*(float *)(state + 0x14), *(float *)(state + 0x18));
    *(float *)(state + 0x14) = f0;
    side = FastAddRotations(g_camera.rot[2], DEG(90));
    f3 = FastSin(*(float *)(state + 0x14));
    f2 = f3 * *(float *)(state + 0x1C);
    f0 = FastCos(side);
    step[0] = f0 * f2;
    step[1] = FastSin(side) * f2;
    step[2] = 0.0f;
    FastVecAdd(particle + 0x10, particle + 0x10, step);
}

typedef struct {
    u8 pos[16];
    s32 kind;
    s32 life;
    f32 z;
    f32 rate;
} Spark;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u32 color;
    u8 f8;
    u8 f9;
    u8 padA[2];
    f32 fC;
    f32 pos[4];
    Spark s;
} Effect;
extern u8 *g_part_tex_spark_table[];

/* Spawns a spark particle at pos moving along dir, with a random size and rate. */
Effect *part_spawn_water_drop_pal(void *pos, void *dir, s32 mode, s32 frames) {
    Effect *particle;
    Spark *drop;

    particle = part_alloc(0x23);
    if (particle != 0) {
        qcopy(particle->pos, pos);
        drop = &particle->s;
        particle->color = 0x80808080;
        particle->f9 = FloatToInt(2.0f) + 0x10;
        particle->f1 = 0;
        particle->f3 = 0x44;
        particle->fC = math_random_float_range(10500.0f, 16800.0f);
        particle->f2 = *g_part_tex_spark_table[0];
        qcopy(drop->pos, dir);
        drop->life = frames;
        drop->kind = mode;
        drop->z = particle->pos[2];
        if (mode == 2) {
            drop->z = 0;
        }
        drop->rate = math_random_float_range(PAL_ACCEL(PER_SEC_SQ(10.5f)), PAL_ACCEL(0.005f));
    }
    return particle;
}
