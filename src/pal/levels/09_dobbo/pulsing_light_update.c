#include "names.h"
/* func_PAL_L09_0039EEE0, the PAL copy of func_L09_0039BA18: the same C, where the start delay and each frame length get the 50 Hz scale. */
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


/* Updates a pulsing light with a looping sound: fades its colour and pitch between two settings and plays its sound at the right spot. */
void pulsing_l09_light_update_pal(Moby *moby)
{
    unsigned char *vars, *key_data, *sound;
    Moby *target;
    Vec4 pos, origin, delta;
    int length;
    float r, g, b, pitch, num, den, t, nr, ng, nb, np, r2, g2, b2, pitch2;

    if (!moby)
        return;
    vars = moby->pvars;
    if (!vars)
        return;
    if (*(short *)(vars + 0x28) != -1 && FastDecTimer((unsigned short *)(vars + 0x28))) {
        if (*(signed char *)(vars + 0x2E) != -1) {
            gfx_free_point_light(*(signed char *)(vars + 0x2E));
            *(signed char *)(vars + 0x2E) = -1;
        }
        DeleteMoby(moby);
        return;
    }
    switch (moby->state) {
    case 0:
        moby->update_dist = 255;
        qcopy(vars + 0x10, moby->position);
        *(int *)(vars + 0xC) = *(int *)(vars + 0x24);
        *(signed char *)(vars + 0x2E) = -1;
        if (*(int *)(vars + 0x20) != -1)
            *(unsigned char **)(vars + 0x34) = g_moby_record_table + (*(int *)(vars + 0x20) << 8);
        *(int *)(vars + 0x30) = ((s32)(vars[0x2F]) * 5 + 2) / 6;
        vars[0x2D] = 0;
        moby->state = 1;
        break;
    case 1:
        if (fast_dec_word_timer((char *)(vars + 0x30)))
            moby->state = 2;
        break;
    case 2:
        key_data = vars + 0x38 + vars[0x2D] * 5;
        r = IntToFloat(*key_data++) * 0.01f;
        g = IntToFloat(*key_data++) * 0.01f;
        b = IntToFloat(*key_data++) * 0.01f;
        pitch = IntToFloat(*key_data++);
        length = ((s32)(*key_data++) * 5 + 2) / 6;
        num = IntToFloat(*(int *)(vars + 0x30));
        den = IntToFloat(length);
        t = num / den;
        if (vars[0x2C] < vars[0x2D] + 1) {
            if (*(int *)(vars + 0x24) & 0x4000)
                key_data = vars + 0x38;
            else
                key_data -= 5;
        }
        nr = IntToFloat(*key_data++) * 0.01f;
        ng = IntToFloat(*key_data++) * 0.01f;
        nb = IntToFloat(*key_data++) * 0.01f;
        np = IntToFloat(*key_data);
        r2 = r + (nr - r) * t;
        g2 = g + (ng - g) * t;
        b2 = b + (nb - b) * t;
        pitch2 = pitch + (np - pitch) * t;
        qcopy(&pos, moby->position);
        pos.f[3] = pitch2;
        if (fast_bsphere_check(&pos, 255.0f) != -1) {
            target = *(unsigned char **)(vars + 0x34);
            if ((*(int *)(vars + 0x24) & 0x1000000) && target && !((target->flags ^ 1) & 1))
                goto stop;
            if (target)
                qcopy_nc(&origin, target->position);
            else
                qcopy_nc(&origin, vars + 0x10);
            if (!(*(int *)(vars + 0x24) & 0x800000)) {
                if (*(int *)(vars + 0x24) & 0x100000) {
                    if (*(int *)(vars + 0x24) & 0x200000) {
                        delta.f[0] = math_random_float_range(-*(float *)(vars + 0), *(float *)(vars + 0));
                        delta.f[1] = math_random_float_range(-*(float *)(vars + 4), *(float *)(vars + 4));
                        delta.f[2] = math_random_float_range(-*(float *)(vars + 8), *(float *)(vars + 8));
                    } else {
                        int saved = *(int *)(vars + 0xC);
                        *(int *)(vars + 0xC) = 0;
                        FastVecScale(&delta, vars, math_random_float_range(*(float *)(vars + 0xC), 1.0f));
                        *(int *)(vars + 0xC) = saved;
                    }
                } else {
                    int saved = *(int *)(vars + 0xC);
                    *(int *)(vars + 0xC) = 0;
                    qcopy(&delta, vars);
                    *(int *)(vars + 0xC) = saved;
                }
                if ((*(int *)(vars + 0x24) & 0x400000) && *(unsigned char **)(vars + 0x34))
                    matrix_mul_vec3(&delta, &delta, *(unsigned char **)(vars + 0x34) + 0xC0);
                FastVecAdd((char *)moby->position, (char *)&origin, (char *)&delta);
            } else {
                qcopy(moby->position, &origin);
            }
            if (*(signed char *)(vars + 0x2E) == -1) {
                vars[0x2E] = part_l00_alloc_effect_slot_2(moby->position, pitch2, IntToFloat(vars[0x2A]) * 0.01f, r2, g2, b2);
            } else {
                sound = g_sound_effect_table + (*(signed char *)(vars + 0x2E) << 5);
                qcopy(sound + 0x10, moby->position);
                *(float *)(sound + 0x1C) = pitch2;
                *(float *)(sound + 0) = r2;
                *(float *)(sound + 4) = g2;
                *(float *)(sound + 8) = b2;
                *(float *)(sound + 0xC) = IntToFloat(vars[0x2A]) * 0.01f;
            }
        } else {
        stop:
            if (*(signed char *)(vars + 0x2E) != -1) {
                gfx_free_point_light(*(signed char *)(vars + 0x2E));
                *(signed char *)(vars + 0x2E) = -1;
            }
        }
        if (++*(int *)(vars + 0x30) >= length) {
            *(int *)(vars + 0x30) = 0;
            if (++vars[0x2D] > vars[0x2C]) {
                if (*(int *)(vars + 0x24) & 0x4000)
                    vars[0x2D] = 0;
                else
                    moby->state = 3;
            }
        }
        break;
    case 3:
        if (*(signed char *)(vars + 0x2E) != -1) {
            gfx_free_point_light(*(signed char *)(vars + 0x2E));
            *(signed char *)(vars + 0x2E) = -1;
            DeleteMoby(moby);
        }
        break;
    }
}
