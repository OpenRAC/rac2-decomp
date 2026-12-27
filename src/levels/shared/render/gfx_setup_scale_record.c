#include "common.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
extern char *g_tie_table __attribute__((section(".sdata")));
extern char *g_tie_matrix_table __attribute__((section(".sdata")));
extern char *g_tie_class_table[];
typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 pad_10[0xC];
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 pad_20[0xC];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 pad_30[0xC];
    /* 0x3C */ f32 unk_3C;
} GfxSetupScaleRecordBlk;

/* Sets up a size and scale record from a matrix block, and can mark it as done. */
void gfx_setup_scale_record(int index, int flag)
{
    char *rec = g_tie_table + index * 32;
    GfxSetupScaleRecordBlk *blk = g_tie_matrix_table + index * 64;
    float a, m;
    matrix_mul_vec3(rec, g_tie_class_table[(unsigned char)rec[0x1D]] + 0x50, blk);
    a = FastVecLength(blk);
    a = math_max_float(a, FastVecLength((u8 *)blk + 0x10));
    m = math_max_float(a, FastVecLength((u8 *)blk + 0x20));
    *(float *)(rec + 0xC) = *(float *)(g_tie_class_table[(unsigned char)rec[0x1D]] + 0x5C) * m;
    scale_vector(rec, rec, blk->unk_3C);
    FastVecAdd(rec, rec, (u8 *)blk + 0x30);
    blk->unk_0C = 1.0f / FastVecLength(blk);
    blk->unk_1C = 1.0f / FastVecLength((u8 *)blk + 0x10);
    blk->unk_2C = 1.0f / FastVecLength((u8 *)blk + 0x20);
    if (flag != 0)
        rec[0x1E] = 1;
}
