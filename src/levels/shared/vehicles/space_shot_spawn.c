#include "common.h"

/* The fields of the spawned object and of its state that this function fills. */
typedef struct {
    float velocity[4];          /* 0x00 */
    int a2;                     /* 0x10 */
    int zero;                   /* 0x14 */
    int lifetime;               /* 0x18 */
    float rate;                 /* 0x1C */
    char *owner;                /* 0x20 */
    int variant;                /* 0x24 */
    int value;                  /* 0x28 */
} SpawnState;

typedef struct {
    char pad00[0x10];
    float pos[4];               /* 0x10 */
    unsigned char state;        /* 0x20 */
    char pad21[0xB];
    float scale;                /* 0x2C */
    unsigned char dist;         /* 0x30 */
    unsigned char drawn;        /* 0x31 */
    unsigned short drawDist;    /* 0x32 */
    char pad34[0x34];
    SpawnState *st;     /* 0x68 */
    char pad6C[0x54];
    float m0[4];                /* 0xC0 */
    float m1[4];                /* 0xD0 */
    float m2[4];                /* 0xE0 */
} SpawnObject;

extern SpawnObject *CreateMoby(int);
extern int FloatToInt(float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern float g_effect_time_scale __attribute__((sda));
extern float g_effect_count_divisor __attribute__((sda));
extern int g_effect_state_value __attribute__((sda));

/* Creates a shot moby (class 0x1173, or 0x12D8 for the variant) at `position`, flying along
   `direction` and owned by `owner`, sets its velocity and lifetime and builds its orientation
   from the owner's up row. Returns the shot, or 0. */
SpawnObject *space_shot_spawn(float *position, float *direction, int a2, SpawnObject *owner, int variant)
{
    SpawnObject *shot;

    if (variant != 0)
        shot = CreateMoby(0x12D8);
    else
        shot = CreateMoby(0x1173);
    if (shot != 0) {
        SpawnState *pvars;
        float speed;
        float one;
        int lifetime;

        shot->drawn = 1;
        shot->state = 1;
        shot->dist = 0xFF;
        pvars = shot->st;
        shot->drawDist = 0x1FF;
        speed = g_effect_time_scale * (1.0f / 60.0f);
        pvars->variant = variant;
        one = 1.0f;
        lifetime = FloatToInt(g_effect_count_divisor);
        pvars->lifetime = lifetime;
        pvars->value = g_effect_state_value;
        pvars->a2 = a2;
        pvars->owner = (char *)owner;
        pvars->zero = 0;
        pvars->rate = one / g_effect_count_divisor;
        qcopy(shot->pos, position);
        shot->scale = shot->scale * 0.5f;
        vec_scale_to_length(pvars, direction, speed);
        vec_scale_to_length(shot->m0, pvars, one);
        FastVecCross(shot->m1, shot->m0, owner->m2);
        vec_scale_to_length(shot->m1, shot->m1, one);
        FastVecCross(shot->m2, shot->m1, shot->m0);
    }
    return shot;
}
