#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GrulchUpdatePulledInVars {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x2FC];
    /* 0x330 */ f32 unk_330;
    /* 0x334 */ u8 pad_334[0xC];
    /* 0x340 */ f32 unk_340;
} GrulchUpdatePulledInVars;

/* func_PAL_L17_003E90E8, the PAL copy of func_L17_003E48E0: the same C, where rename func_002A7470 becomes func_PAL_002A7E68; scale D_L17_001B0CE4. */
extern void FastVecSub(char *, char *, char *);

extern u8 g_grulch_anim_index;
extern u8 *g_grulch_target_hero;
extern f32 g_grulch_pull_speed __attribute__((sda));
extern f32 g_grulch_pull_drift_speed __attribute__((sda));
extern f32 g_grulch_pull_min_scale __attribute__((sda));
extern int g_grulch_pull_decay __attribute__((sda));
extern f32 g_grulch_pull_minimum __attribute__((sda));
extern void anim_start_blended_pal(void *, int, int, int);
extern float fast_arc_tan(float, float);
extern float fast_subtract_rotations(float, float);
extern float FastAddRotations(float, float);
extern float FastVecLength(void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float FastCos(float);
extern float FastSin(float);
extern float IntToFloat(int);

/* Grulch while it is being pulled toward the target hero (PAL: 50 Hz values): moves it in, shrinks it, and returns 1 when the pull is over. */
int grulch_update_pulled_in_pal(Moby *object) {
    float delta[4];
    GrulchUpdatePulledInVars *data = object->pvars;
    float heading, length, step, ratio, angle, minimum, scale, decay;
    u8 *target;
    int result;
    if (object->next_seq != g_grulch_anim_index)
        anim_start_blended_pal(object, g_grulch_anim_index, 0, 8);
    if (g_grulch_target_hero) {
        heading = fast_arc_tan(object->position[0] - *(float *)(g_grulch_target_hero + 0x10),
                               object->position[1] - *(float *)(g_grulch_target_hero + 0x14));
        angle = FastAddRotations(object->rot[2],
            fast_subtract_rotations(heading, object->rot[2]) * 0.1f);
        target = g_grulch_target_hero + 0x10;
        object->rot[2] = angle;
        FastVecSub((char *)delta, (char *)target, object->position);
        delta[2] -= data->unk_330;
        length = FastVecLength(delta);
        if (length != 0.0f) {
            float fraction;
            step = g_grulch_pull_speed * 0.020000001f;
            if (length < step)
                step = length;
            fraction = step / length;
            FastVecScale(delta, delta, fraction);
            FastVecAdd(object->position, object->position, delta);
            delta[0] = FastCos(FastAddRotations(heading, 1.5707964897155762f)) * 0.020000001f * g_grulch_pull_drift_speed;
            delta[1] = FastSin(FastAddRotations(heading, 1.5707964897155762f)) * 0.020000001f * g_grulch_pull_drift_speed;
            delta[2] = 0.0f;
            FastVecAdd(object->position, object->position, delta);
        }
        decay = IntToFloat((((int)(g_grulch_pull_decay) * 5 + 2) / 6));
        minimum = g_grulch_pull_minimum;
        object->scale -= data->unk_340 / decay;
        if (object->scale < minimum)
            object->scale = minimum;
        ratio = object->scale / data->unk_340;
        if (ratio > 1.0f)
            ratio = 1.0f;
        scale = g_grulch_pull_min_scale + (data->unk_30 - g_grulch_pull_min_scale) * ratio;
        {
            u8 *hero = g_grulch_target_hero;
            data->unk_330 = scale;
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
