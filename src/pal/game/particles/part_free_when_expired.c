#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/particles.h"
#include "structs/particle.h"

#define BUBBLE_FADE_TIME 14 /* frames */

void part_kill(void *);

/* Frees the particle when its timer runs out. */
void part_free_when_expired_pal(Particle *particle)
{
  int lVar1;

  lVar1 = FastDecTimer(&particle->timer);
  if (lVar1 != 0) {
    part_kill(particle);
  }
  return;
}

extern void vec_set_length_xy(char *, char *, float);
extern void ApproachValue(float *, float, float);
extern CameraSystem g_camera;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
} PartUpdateBubbleState;

/* Advances one object: the halfword at offset 10 is capped at 12 and, when the
   sub-object's float at 0x30 is below the object's float at 0x18, the word at
   offset 4 is cleared; the packed byte in that word is then rescaled by the
   halfword, the float at offset 12 grows by 840.0f and is limited by the
   sub-object's float at 0x3C, the object's vector is moved by the sub-object's
   motion triple and the last pair of floats is written back from the angle
   kept in the sub-object. */
void part_update_bubble_pal(Particle *particle)
{
    PartUpdateBubbleState *state = particle->data;
    float step[3];
    float f0;
    float f1;
    float sway;
    float f3;
    float side;
    unsigned int color;

    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
        return;
    }
    f1 = particle->position[2];
    if (state->unk_10 < f1) {
        *(int *)&state->unk_08 = 0;
        if (particle->timer >= 11) {
            particle->timer = 10;
        }
    }
    if (state->unk_10 < particle->position[2] + 1.04f) {
        if (math_random_int_below(20) == 0) {
            if (particle->timer >= 11) {
                particle->timer = 10;
            }
        }
    }
    if (particle->timer < 12) {
        color = particle->color;
        particle->color = (((int)(color >> 24) * (int)particle->timer / 12) << 24) | (color & 0xFFFFFF);
    }
    f0 = particle->size;
    f0 = f0 + PAL_SPEED(840.00006f);
    particle->size = f0;
    f1 = state->unk_0C;
    if (f1 < f0) {
        particle->size = f1;
    }
    step[0] = *(float *)state;
    step[1] = state->unk_04;
    step[2] = state->unk_08;
    f0 = vec_length_xy(step);
    vec_set_length_xy((char *)step, (char *)step, f0 * 0.96400005f);
    FastVecAdd(particle->position, particle->position, step);
    ApproachValue(&step[2], 0.026f, 0.002f);
    state->unk_04 = step[1];
    *(float *)state = step[0];
    state->unk_08 = step[2];
    f0 = FastAddRotations(state->unk_14, state->unk_18);
    state->unk_14 = f0;
    side = FastAddRotations(g_camera.rot[2], DEG(90));
    f3 = FastSin(state->unk_14);
    sway = f3 * state->unk_1C;
    f0 = FastCos(side);
    step[0] = f0 * sway;
    step[1] = FastSin(side) * sway;
    step[2] = 0.0f;
    FastVecAdd(particle->position, particle->position, step);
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

    particle = part_alloc(PARTICLE_WATER_DROP);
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
