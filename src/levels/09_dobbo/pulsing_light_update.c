#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int FastDecTimer(unsigned short *);
extern int fast_dec_word_timer(char *);
extern float IntToFloat(int);
extern int fast_bsphere_check(void *, float);
extern float math_random_float_range(float, float);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(char *, char *, char *);
extern unsigned char *g_moby_record_table MACRO_ADDR;
extern void gfx_free_point_light(int);
extern void DeleteMoby(void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern int part_l00_alloc_effect_slot_2(void *, float, float, float, float, float);
extern unsigned char g_sound_effect_table[];


/* Runs a pulsing point light: steps through color and radius keyframes, blending from one to the
   next, and places the light at its saved spot or attached moby plus an optional offset. Removes
   the moby when its lifetime timer runs out. */
void pulsing_l09_light_update(Moby *moby)
{
    unsigned char *pvars, *keyframe, *light, *attached_moby;
    Vec4 light_sphere, origin, offset;
    int keyframe_frames;
    float red, green, blue, radius, elapsed, duration, blend, next_red, next_green, next_blue, next_radius, mixed_red, mixed_green, mixed_blue, mixed_radius;

    if (!moby)
        return;
    pvars = moby->pvars;
    if (!pvars)
        return;
    if (*(short *)(pvars + 0x28) != -1 && FastDecTimer((unsigned short *)(pvars + 0x28))) {
        if (*(signed char *)(pvars + 0x2E) != -1) {
            gfx_free_point_light(*(signed char *)(pvars + 0x2E));
            *(signed char *)(pvars + 0x2E) = -1;
        }
        DeleteMoby(moby);
        return;
    }
    switch (moby->state) {
    case 0:
        moby->update_dist = 255;
        qcopy(pvars + 0x10, moby->position);
        *(int *)(pvars + 0xC) = *(int *)(pvars + 0x24);
        *(signed char *)(pvars + 0x2E) = -1;
        if (*(int *)(pvars + 0x20) != -1)
            *(unsigned char **)(pvars + 0x34) = g_moby_record_table + (*(int *)(pvars + 0x20) << 8);
        pvars[0x2D] = 0;
        *(int *)(pvars + 0x30) = pvars[0x2F];
        moby->state = 1;
        break;
    case 1:
        if (fast_dec_word_timer((char *)(pvars + 0x30)))
            moby->state = 2;
        break;
    case 2:
        /* Keyframes are 5 bytes each: red, green and blue in hundredths, radius, and length in
           frames. The one after the last is the first when the light loops (flag 0x4000), else
           the last again. */
        keyframe = pvars + 0x38 + pvars[0x2D] * 5;
        red = IntToFloat(*keyframe++) * 0.01f;
        green = IntToFloat(*keyframe++) * 0.01f;
        blue = IntToFloat(*keyframe++) * 0.01f;
        radius = IntToFloat(*keyframe++);
        keyframe_frames = *keyframe++;
        elapsed = IntToFloat(*(int *)(pvars + 0x30));
        duration = IntToFloat(keyframe_frames);
        blend = elapsed / duration;
        if (pvars[0x2C] < pvars[0x2D] + 1) {
            if (*(int *)(pvars + 0x24) & 0x4000)
                keyframe = pvars + 0x38;
            else
                keyframe -= 5;
        }
        next_red = IntToFloat(*keyframe++) * 0.01f;
        next_green = IntToFloat(*keyframe++) * 0.01f;
        next_blue = IntToFloat(*keyframe++) * 0.01f;
        next_radius = IntToFloat(*keyframe);
        mixed_red = red + (next_red - red) * blend;
        mixed_green = green + (next_green - green) * blend;
        mixed_blue = blue + (next_blue - blue) * blend;
        mixed_radius = radius + (next_radius - radius) * blend;
        qcopy(&light_sphere, moby->position);
        light_sphere.f[3] = mixed_radius;
        if (fast_bsphere_check(&light_sphere, 255.0f) != -1) {
            attached_moby = *(unsigned char **)(pvars + 0x34);
            if ((*(int *)(pvars + 0x24) & 0x1000000) && attached_moby && !((*(unsigned short *)(attached_moby + 0x34) ^ 1) & 1))
                goto stop;
            if (attached_moby)
                qcopy_nc(&origin, attached_moby + 0x10);
            else
                qcopy_nc(&origin, pvars + 0x10);
            /* Flags: 0x800000 no offset; 0x100000 random offset (with 0x200000 inside a box,
               else a random fraction of the vector); 0x400000 turns the offset with the attached
               moby. */
            if (!(*(int *)(pvars + 0x24) & 0x800000)) {
                if (*(int *)(pvars + 0x24) & 0x100000) {
                    if (*(int *)(pvars + 0x24) & 0x200000) {
                        offset.f[0] = math_random_float_range(-*(float *)(pvars + 0), *(float *)(pvars + 0));
                        offset.f[1] = math_random_float_range(-*(float *)(pvars + 4), *(float *)(pvars + 4));
                        offset.f[2] = math_random_float_range(-*(float *)(pvars + 8), *(float *)(pvars + 8));
                    } else {
                        int saved = *(int *)(pvars + 0xC);
                        *(int *)(pvars + 0xC) = 0;
                        FastVecScale(&offset, pvars, math_random_float_range(*(float *)(pvars + 0xC), 1.0f));
                        *(int *)(pvars + 0xC) = saved;
                    }
                } else {
                    int saved = *(int *)(pvars + 0xC);
                    *(int *)(pvars + 0xC) = 0;
                    qcopy(&offset, pvars);
                    *(int *)(pvars + 0xC) = saved;
                }
                if ((*(int *)(pvars + 0x24) & 0x400000) && *(unsigned char **)(pvars + 0x34))
                    matrix_mul_vec3(&offset, &offset, *(unsigned char **)(pvars + 0x34) + 0xC0);
                FastVecAdd((char *)moby->position, (char *)&origin, (char *)&offset);
            } else {
                qcopy(moby->position, &origin);
            }
            if (*(signed char *)(pvars + 0x2E) == -1) {
                pvars[0x2E] = part_l00_alloc_effect_slot_2(moby->position, mixed_radius, IntToFloat(pvars[0x2A]) * 0.01f, mixed_red, mixed_green, mixed_blue);
            } else {
                light = g_sound_effect_table + (*(signed char *)(pvars + 0x2E) << 5);
                qcopy(light + 0x10, moby->position);
                *(float *)(light + 0x1C) = mixed_radius;
                *(float *)(light + 0) = mixed_red;
                *(float *)(light + 4) = mixed_green;
                *(float *)(light + 8) = mixed_blue;
                *(float *)(light + 0xC) = IntToFloat(pvars[0x2A]) * 0.01f;
            }
        } else {
        stop:
            if (*(signed char *)(pvars + 0x2E) != -1) {
                gfx_free_point_light(*(signed char *)(pvars + 0x2E));
                *(signed char *)(pvars + 0x2E) = -1;
            }
        }
        if (++*(int *)(pvars + 0x30) >= keyframe_frames) {
            *(int *)(pvars + 0x30) = 0;
            if (++pvars[0x2D] > pvars[0x2C]) {
                if (*(int *)(pvars + 0x24) & 0x4000)
                    pvars[0x2D] = 0;
                else
                    moby->state = 3;
            }
        }
        break;
    case 3:
        if (*(signed char *)(pvars + 0x2E) != -1) {
            gfx_free_point_light(*(signed char *)(pvars + 0x2E));
            *(signed char *)(pvars + 0x2E) = -1;
            DeleteMoby(moby);
        }
        break;
    }
}
