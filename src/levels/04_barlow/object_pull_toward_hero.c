#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BarlowObjectPullVars {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x1EC];
    /* 0x220 */ f32 unk_220;
    /* 0x224 */ u8 pad_224[0xC];
    /* 0x230 */ f32 unk_230;
} BarlowObjectPullVars;

extern void FastVecSub(char *, char *, char *);

extern u8 g_pull_anim_index;
extern u8 *g_hero_l04_moby;
extern f32 g_pull_step_speed __attribute__((sda));
extern f32 g_pull_side_speed __attribute__((sda));
extern f32 g_pull_base_scale __attribute__((sda));
extern int g_pull_decay_value __attribute__((sda));
extern f32 g_pull_min_value __attribute__((sda));
extern void anim_start_blended(void *, int, int, int);
extern float fast_arc_tan(float, float);
extern float fast_subtract_rotations(float, float);
extern float FastAddRotations(float, float);
extern float FastVecLength(void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float FastCos(float);
extern float FastSin(float);
extern float IntToFloat(int);

/* Pulls the object toward the hero while it shrinks. Returns 1 when the hero is gone or can no longer be followed. */
int object_pull_toward_hero(Moby *object) {
    float delta[4];
    BarlowObjectPullVars *data = object->pvars;
    float heading, length, step, ratio, angle, minimum, scale, decay;
    u8 *target;
    int result;
    if (object->next_seq != g_pull_anim_index)
        anim_start_blended(object, g_pull_anim_index, 0, 10);
    if (g_hero_l04_moby) {
        heading = fast_arc_tan(object->position[0] - *(float *)(g_hero_l04_moby + 0x10),
                               object->position[1] - *(float *)(g_hero_l04_moby + 0x14));
        angle = FastAddRotations(object->rot[2],
            fast_subtract_rotations(heading, object->rot[2]) * 0.1f);
        target = g_hero_l04_moby + 0x10;
        object->rot[2] = angle;
        FastVecSub((char *)delta, (char *)target, object->position);
        delta[2] -= data->unk_220;
        length = FastVecLength(delta);
        if (length != 0.0f) {
            float fraction;
            step = g_pull_step_speed * 0.01666666753590107f;
            if (length < step)
                step = length;
            fraction = step / length;
            FastVecScale(delta, delta, fraction);
            FastVecAdd(object->position, object->position, delta);
            delta[0] = FastCos(FastAddRotations(heading, 1.5707964897155762f)) * 0.01666666753590107f * g_pull_side_speed;
            delta[1] = FastSin(FastAddRotations(heading, 1.5707964897155762f)) * 0.01666666753590107f * g_pull_side_speed;
            delta[2] = 0.0f;
            FastVecAdd(object->position, object->position, delta);
        }
        decay = IntToFloat(g_pull_decay_value);
        minimum = g_pull_min_value;
        object->scale -= data->unk_230 / decay;
        if (object->scale < minimum)
            object->scale = minimum;
        ratio = object->scale / data->unk_230;
        if (ratio > 1.0f)
            ratio = 1.0f;
        scale = g_pull_base_scale + (data->unk_30 - g_pull_base_scale) * ratio;
        {
            u8 *hero = g_hero_l04_moby;
            data->unk_220 = scale;
            if (!hero || hero[0x20] == 0x5A || (s8)hero[0x20] < 0)
                result = 1;
            else
                result = 0;
            goto done;
        }
    }
    result = 1;
done:
    return result;
}
