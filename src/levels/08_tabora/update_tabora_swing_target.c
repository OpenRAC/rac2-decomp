#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateTaboraSwingTargetVars {
    /* 0x00 */ u8 pad_00[0x164];
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ u8 pad_168[0x8];
    /* 0x170 */ f32 unk_170[4];
    /* 0x180 */ f32 unk_180[4];
    /* 0x190 */ u8 pad_190[0x26];
    /* 0x1B6 */ s16 unk_1B6;
    /* 0x1B8 */ u8 pad_1B8[0x20];
    /* 0x1D8 */ s32 shape_index;
    /* 0x1DC */ s32 shape_c;
    /* 0x1E0 */ s32 shape_b;
    /* 0x1E4 */ u8 pad_1E4[0x4];
    /* 0x1E8 */ s32 unk_1E8;
} UpdateTaboraSwingTargetVars;

extern s32 coll_test_point_against_shapes(void *, s32, s32, s32, s32);
extern s32 func_001163B0(void);
extern float math_random_float_range(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecAdd(void *, void *, void *);
extern char *g_moby_array[] MACRO_ADDR;

/* A swinging camera target: unless it is still easing in, it either holds its rest
   point, follows the hero, or jumps to a random point on its anchor's ring. */
void UpdateTaboraSwingTarget(Moby *obj)
{
    UpdateTaboraSwingTargetVars *vars = obj->pvars;
    char *target = vars->unk_180;
    float lo, hi, r;
    float c;
    char *anchor;

    if (coll_test_point_against_shapes(target, vars->shape_index, vars->shape_b,
                          vars->shape_c, -1) != 0)
        return;
    if ((func_001163B0() & 1) || vars->unk_164 == 2 || vars->unk_1B6 != 0) {
        if (vars->unk_1E8 == -1 || (func_001163B0() & 1)) {
            qcopy(vars->unk_180, vars->unk_170);
        } else {
            lo = -3.1415927f;
            hi = 3.1415927f;
            r = 3.0f;
            vars->unk_180[0] = FastCos(math_random_float_range(lo, hi)) * r;
            c = FastSin(math_random_float_range(lo, hi));
            anchor = g_moby_array[0] + (vars->unk_1E8 << 8) + 0x10;
            vars->unk_180[1] = c * r;
            vars->unk_180[2] = 0.0f;
            FastVecAdd(vars->unk_180, vars->unk_180, anchor);
        }
    } else {
        qcopy(target, g_hero.motion.pos);
    }
    vars->unk_180[2] += 6.5f;
}
