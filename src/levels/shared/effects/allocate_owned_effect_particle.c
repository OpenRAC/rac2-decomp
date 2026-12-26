#include "common.h"
#include "structs/blast_effect.h"
extern char *g_blast_l00_pool __attribute__((sda));
extern int math_random_int_range(int, int);
extern float math_random_float_range(float, float);
extern float math_random_signed_float_range(float, float);
extern float math_random_angle(void);
extern void math_apply_axis_rotation_to_quat(char *, char *, char *, float);
extern void vec_scale_to_length(char *, char *, float);
extern void FastVecAdd(char *, char *, char *);

/* Allocate an owner-tagged effect record and initialize its mode-specific fields. */
char *AllocateOwnedEffectParticle(BlastRecord *rec, int mode, float amount, char *pos)
{
    char offset_a[16] __attribute__((aligned(16)));
    char offset_b[16] __attribute__((aligned(16)));
    char *piece;
    char *base = g_blast_l00_pool;
    int i;
    int zero_int = 0;
    float zero = (float)zero_int;
    for (i = 0; i < 320; i++) {
        if (*(int *)(base + i * 128 + 124) != 0) continue;
        switch (mode) {
        case 0:
            if (++rec->kind_0_count == 150) {
                --rec->kind_0_count;
                return 0;
            }
            break;
        case 1:
            if (++rec->kind_1_count == 150) {
                --rec->kind_1_count;
                return 0;
            }
            break;
        }
        piece = g_blast_l00_pool + i * 128;
        *(char **)(piece + 0x7C) = rec;
        ++rec->piece_count;
        {
            int color = math_random_int_range(95, 127);
            *(int *)(piece + 0x78) = mode;
            *(int *)(piece + 0x60) = color;
            *(int *)(piece + 0x5C) = color;
        }
        if (mode == 0) {
            int color;
            math_apply_axis_rotation_to_quat(piece + 16, rec->side, rec, math_random_angle());
            *(float *)(piece + 0x3C) = *(float *)(piece + 0x38) = rec->scale * math_random_float_range(zero, 1.25f);
            *(float *)(piece + 0x40) = zero;
            color = math_random_int_range(0, 13);
            *(int *)(piece + 0x6C) = (color << 16) + (color << 8) + color;
            *(float *)(piece + 0x48) = *(float *)(piece + 0x44) = math_random_float_range(0.25f, 0.35f);
            *(float *)(piece + 0x4C) = math_random_float_range(0.75f, 1.0f);
            *(float *)(piece + 0x24) = zero;
            *(int *)(piece + 0x58) = *(int *)(piece + 0x54) = math_random_int_range(100, 120);
            qcopy(piece, *(char **)(piece + 0x7C) + 32);
            vec_scale_to_length(offset_a, piece + 16, math_random_float_range(0.15f, 0.75f));
            FastVecAdd(piece, offset_a, piece);
            *(int *)(piece + 0x70) = 2;
            goto zero_angle;
        } else if (mode == 1) {
            int color;
            math_apply_axis_rotation_to_quat(piece + 16, rec->side, rec, math_random_angle());
            *(float *)(piece + 0x38) = zero;
            *(float *)(piece + 0x3C) = zero;
            *(float *)(piece + 0x40) = zero;
            color = math_random_int_range(0, 13);
            *(int *)(piece + 0x6C) = (color << 16) + (color << 8) + color;
            *(float *)(piece + 0x48) = *(float *)(piece + 0x44) = math_random_float_range(0.25f, 0.5f);
            *(float *)(piece + 0x4C) = math_random_float_range(1.0f, 1.5f);
            *(float *)(piece + 0x24) = math_random_float_range(0.06666667f, 0.083333336f);
            *(int *)(piece + 0x58) = *(int *)(piece + 0x54) = math_random_int_range(100, 120);
            qcopy(piece, pos);
            *(int *)(piece + 0x70) = 2;
zero_angle:
            *(float *)(piece + 0x30) = zero;
        } else if (mode == 2) {
            int color;
            math_apply_axis_rotation_to_quat(piece + 16, rec->side, rec, amount);
            *(float *)(piece + 0x38) = zero;
            *(float *)(piece + 0x3C) = zero;
            *(float *)(piece + 0x40) = zero;
            color = math_random_int_range(1, 10);
            *(int *)(piece + 0x6C) = (color << 16) + (color << 8) + color;
            *(float *)(piece + 0x48) = *(float *)(piece + 0x44) = math_random_float_range(0.15f, 0.25f) * 0.5f;
            *(float *)(piece + 0x4C) = math_random_float_range(0.5f, 0.8f) * 1.15f;
            *(float *)(piece + 0x24) = 0.058333337f;
            *(int *)(piece + 0x58) = *(int *)(piece + 0x54) = 90;
            vec_scale_to_length(offset_a, *(char **)(piece + 0x7C), 0.2f);
            FastVecAdd(piece, *(char **)(piece + 0x7C) + 32, offset_a);
            vec_scale_to_length(offset_b, piece + 16, 0.75f);
            FastVecAdd(piece, offset_b, piece);
            *(float *)(piece + 0x30) = math_random_signed_float_range(0.052359886f, 0.10471977f);
            *(int *)(piece + 0x70) = mode;
        }
        *(float *)(piece + 0x20) = 0.00055555557f;
        *(int *)(piece + 0x68) = *(int *)(piece + 0x64) = 0x103080;
        *(float *)(piece + 0x2C) = *(float *)(piece + 0x28) = math_random_signed_float_range(0.3141593f, 0.35633811354637146f);
        *(float *)(piece + 0x34) = math_random_angle();
        *(int *)(piece + 0x74) = 0;
        return piece;
    }
    return 0;
}
