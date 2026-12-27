#include "common.h"
#include "vector_math.h"

extern char *g_blast_pool_l00 __attribute__((sda));

/* Allocate an owner-tagged effect record and initialize its mode-specific fields. */
char *AllocateOwnedEffectParticle_pal(char *rec, int mode, float amount, char *pos)
{
    char offset_a[16] __attribute__((aligned(16)));
    char offset_b[16] __attribute__((aligned(16)));
    char *piece;
    char *base = g_blast_pool_l00;
    int i;
    int zero_int = 0;
    float zero = (float)zero_int;
    for (i = 0; i < 320; i++) {
        if (*(int *)(base + i * 128 + 124) != 0) continue;
        switch (mode) {
        case 0:
            if (++*(int *)(rec + 0x40) == 150) {
                --*(int *)(rec + 0x40);
                return 0;
            }
            break;
        case 1:
            if (++*(int *)(rec + 0x44) == 150) {
                --*(int *)(rec + 0x44);
                return 0;
            }
            break;
        }
        piece = g_blast_pool_l00 + i * 128;
        *(char **)(piece + 0x7C) = rec;
        ++*(int *)(rec + 0x38);
        {
            int color = math_random_int_range(95, 127);
            *(int *)(piece + 0x78) = mode;
            *(int *)(piece + 0x60) = color;
            *(int *)(piece + 0x5C) = color;
        }
        if (mode == 0) {
            int color;
            math_apply_axis_rotation_to_quat(piece + 16, rec + 16, rec, math_random_angle());
            *(float *)(piece + 0x3C) = *(float *)(piece + 0x38) = *(float *)(rec + 0x3C) * math_random_float_range(zero, 1.25f);
            *(float *)(piece + 0x40) = zero;
            color = math_random_int_range(0, 13);
            *(int *)(piece + 0x6C) = (color << 16) + (color << 8) + color;
            *(float *)(piece + 0x48) = *(float *)(piece + 0x44) = math_random_float_range(0.25f, 0.35f);
            *(float *)(piece + 0x4C) = math_random_float_range(0.75f, 1.0f);
            *(float *)(piece + 0x24) = zero;
            *(int *)(piece + 0x58) = *(int *)(piece + 0x54) = math_random_int_range(83, 100);
            qcopy(piece, *(char **)(piece + 0x7C) + 32);
            vec_scale_to_length(offset_a, piece + 16, math_random_float_range(0.15f, 0.75f));
            FastVecAdd(piece, offset_a, piece);
            *(int *)(piece + 0x70) = 2;
            goto zero_angle;
        } else if (mode == 1) {
            int color;
            math_apply_axis_rotation_to_quat(piece + 16, rec + 16, rec, math_random_angle());
            *(float *)(piece + 0x38) = zero;
            *(float *)(piece + 0x3C) = zero;
            *(float *)(piece + 0x40) = zero;
            color = math_random_int_range(0, 13);
            *(int *)(piece + 0x6C) = (color << 16) + (color << 8) + color;
            *(float *)(piece + 0x48) = *(float *)(piece + 0x44) = math_random_float_range(0.25f, 0.5f);
            *(float *)(piece + 0x4C) = math_random_float_range(1.0f, 1.5f);
            *(float *)(piece + 0x24) = math_random_float_range(0.080000006f, 0.10000001f);
            *(int *)(piece + 0x58) = *(int *)(piece + 0x54) = math_random_int_range(83, 100);
            qcopy(piece, pos);
            *(int *)(piece + 0x70) = 2;
zero_angle:
            *(float *)(piece + 0x30) = zero;
        } else if (mode == 2) {
            int color;
            math_apply_axis_rotation_to_quat(piece + 16, rec + 16, rec, amount);
            *(float *)(piece + 0x38) = zero;
            *(float *)(piece + 0x3C) = zero;
            *(float *)(piece + 0x40) = zero;
            color = math_random_int_range(1, 10);
            *(int *)(piece + 0x6C) = (color << 16) + (color << 8) + color;
            *(float *)(piece + 0x48) = *(float *)(piece + 0x44) = math_random_float_range(0.15f, 0.25f) * 0.5f;
            *(float *)(piece + 0x4C) = math_random_float_range(0.5f, 0.8f) * 1.15f;
            *(float *)(piece + 0x24) = 0.07000001f;
            *(int *)(piece + 0x58) = *(int *)(piece + 0x54) = 75;
            vec_scale_to_length(offset_a, *(char **)(piece + 0x7C), 0.2f);
            FastVecAdd(piece, *(char **)(piece + 0x7C) + 32, offset_a);
            vec_scale_to_length(offset_b, piece + 16, 0.75f);
            FastVecAdd(piece, offset_b, piece);
            *(float *)(piece + 0x30) = math_random_signed_float_range(0.062831864f, 0.12566373f);
            *(int *)(piece + 0x70) = mode;
        }
        *(float *)(piece + 0x20) = 0.00080000004f;
        *(int *)(piece + 0x68) = *(int *)(piece + 0x64) = 0x103080;
        *(float *)(piece + 0x2C) = *(float *)(piece + 0x28) = math_random_signed_float_range(0.37699118f, 0.42760575f);
        *(float *)(piece + 0x34) = math_random_angle();
        *(int *)(piece + 0x74) = 0;
        return piece;
    }
    return 0;
}
