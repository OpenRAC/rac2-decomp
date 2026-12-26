#include "common.h"
#include "units.h"
#include "structs/blast_effect.h"
#include "vector_math.h"
extern char *g_blast_l00_pool __attribute__((sda));

/* Allocate an owner-tagged effect record and initialize its mode-specific fields. */
char *AllocateOwnedEffectParticle(BlastRecord *rec, int mode, float amount, char *pos)
{
    char offset_a[16] __attribute__((aligned(16)));
    char offset_b[16] __attribute__((aligned(16)));
    BlastPiece *piece;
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
        piece->owner = rec;
        ++rec->piece_count;
        {
            int color = math_random_int_range(95, 127);
            piece->kind = mode;
            piece->alpha = color;
            piece->alpha_start = color;
        }
        if (mode == 0) {
            int color;
            math_apply_axis_rotation_to_quat(piece->direction, rec->side, rec, math_random_angle());
            piece->offset = piece->offset_start = rec->scale * math_random_float_range(zero, 1.25f);
            piece->offset_end = zero;
            color = math_random_int_range(0, 13);
            piece->color_end = (color << 16) + (color << 8) + color;
            piece->size = piece->size_start = math_random_float_range(0.25f, 0.35f);
            piece->size_end = math_random_float_range(0.75f, 1.0f);
            piece->speed = zero;
            piece->life = piece->timer = math_random_int_range(100, 120);
            qcopy(piece, *(char **)((char *)piece + 0x7C) + 32);
            vec_scale_to_length(offset_a, piece->direction, math_random_float_range(0.15f, 0.75f));
            FastVecAdd(piece, offset_a, piece);
            *(int *)((char *)piece + 0x70) = 2;
            goto zero_angle;
        } else if (mode == 1) {
            int color;
            math_apply_axis_rotation_to_quat(piece->direction, rec->side, rec, math_random_angle());
            piece->offset_start = zero;
            piece->offset = zero;
            piece->offset_end = zero;
            color = math_random_int_range(0, 13);
            piece->color_end = (color << 16) + (color << 8) + color;
            piece->size = piece->size_start = math_random_float_range(0.25f, 0.5f);
            piece->size_end = math_random_float_range(1.0f, 1.5f);
            piece->speed = math_random_float_range(PER_SEC(4), PER_SEC(5));
            piece->life = piece->timer = math_random_int_range(100, 120);
            qcopy(piece, pos);
            *(int *)((char *)piece + 0x70) = 2;
zero_angle:
            piece->spin_end = zero;
        } else if (mode == 2) {
            int color;
            math_apply_axis_rotation_to_quat(piece->direction, rec->side, rec, amount);
            piece->offset_start = zero;
            piece->offset = zero;
            piece->offset_end = zero;
            color = math_random_int_range(1, 10);
            piece->color_end = (color << 16) + (color << 8) + color;
            piece->size = piece->size_start = math_random_float_range(0.15f, 0.25f) * 0.5f;
            piece->size_end = math_random_float_range(0.5f, 0.8f) * 1.15f;
            piece->speed = PER_SEC(3.5f);
            piece->life = piece->timer = 90;
            vec_scale_to_length(offset_a, piece->owner, 0.2f);
            FastVecAdd(piece, *(char **)((char *)piece + 0x7C) + 32, offset_a);
            vec_scale_to_length(offset_b, piece->direction, 0.75f);
            FastVecAdd(piece, offset_b, piece);
            piece->spin_end = math_random_signed_float_range(PER_SEC(DEG(180)), PER_SEC(DEG(360)));
            *(int *)((char *)piece + 0x70) = mode;
        }
        *(float *)((char *)piece + 0x20) = 0.00055555557f;
        piece->color = piece->color_start = 0x103080;
        piece->spin = piece->spin_start = math_random_signed_float_range(DEG(18), 0.3563381f);
        piece->angle = math_random_angle();
        piece->state = 0;
        return piece;
    }
    return 0;
}
