#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PadClampStickToVarsVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0x18];
    /* 0x30 */ f32 unk_30;
} PadClampStickToVarsVars;

extern unsigned char g_pal_enable_flag MACRO_ADDR;
extern void func_00282C88_1(float *buf);
extern float FastVecLength(float *buf);

/* func_PAL_00328438, the PAL copy of func_00326CB8: the same C, where the first value is negated
   only when the byte D_PAL_001A7ACC is zero. */
void pad_clamp_stick_to_vars_pal(Moby *object)
{
    float buf[2];
    Hero *hero_a;
    Hero *hero_b;
    PadClampStickToVarsVars *data = object->pvars;

    if (g_pal_enable_flag != 0) {
        hero_a = &g_hero;
        data->unk_14 = hero_a->stick_x;
    } else {
        hero_a = &g_hero;
        data->unk_14 = -hero_a->stick_x;
    }
    hero_b = &g_hero;
    data->unk_10 = -hero_b->stick_y;

    if (data->unk_14 > 1.0f) {
        data->unk_14 = 1.0f;
    } else if (data->unk_14 < -1.0f) {
        data->unk_14 = -1.0f;
    }

    if (data->unk_10 > 1.0f) {
        data->unk_10 = 1.0f;
    } else if (data->unk_10 < -1.0f) {
        data->unk_10 = -1.0f;
    }
    func_00282C88_1(buf);
    buf[0] = data->unk_10;
    buf[1] = data->unk_14;
    data->unk_30 = FastVecLength(buf);
}
