#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PadReadClampedStickVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ f32 stick_y;
    /* 0x54 */ f32 stick_x;
} PadReadClampedStickVars;

/* func_US2_00330BE8, the USA v2.00 copy of func_0032FDD0: the same C, where the
   first axis is negated only while the byte D_US2_001A7A4C is clear, as in
   func_US2_00327AB0. */

extern unsigned char g_level_status_byte MACRO_ADDR;
extern void vec_clear_128(float *stick);
extern float FastVecLength(float *stick);
extern float g_stick_length MACRO_ADDR;

/* Reads the pad stick, negates and clamps it to the unit range and stores its length (v2.00 copy). */
void pad_read_clamped_stick_us2(Moby *moby)
{
    float stick[2];
    PadReadClampedStickVars *vars = moby->pvars;
    float stick_x, stick_y, clamped_y;

    if (g_level_status_byte != 0) {
        Hero *hero = &g_hero;
        vars->stick_x = hero->stick_x;
    } else {
        Hero *hero = &g_hero;
        vars->stick_x = -hero->stick_x;
    }
    {
        Hero *hero = &g_hero;
        stick_x = vars->stick_x;
        stick_y = -hero->stick_y;
    }
    vars->stick_y = stick_y;

    if (stick_x > 1.0f) {
        vars->stick_x = 1.0f;
    } else if (stick_x < -1.0f) {
        vars->stick_x = -1.0f;
    }

    clamped_y = vars->stick_y;
    if (clamped_y > 1.0f) {
        vars->stick_y = 1.0f;
    } else if (clamped_y < -1.0f) {
        vars->stick_y = -1.0f;
    }
    vec_clear_128(stick);
    stick[0] = vars->stick_y;
    stick[1] = vars->stick_x;
    g_stick_length = FastVecLength(stick);
}
