#include "include_asm.h"
#include "common.h"
#include "pvars/spider_bot.h"
#include "structs/moby.h"
#include "structs/hero.h"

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
    SpiderBotVars *data = object->pvars;

    if (g_pal_enable_flag != 0) {
        hero_a = &g_hero;
        data->stick_x = hero_a->stick_x;
    } else {
        hero_a = &g_hero;
        data->stick_x = -hero_a->stick_x;
    }
    hero_b = &g_hero;
    data->stick_y = -hero_b->stick_y;

    if (data->stick_x > 1.0f) {
        data->stick_x = 1.0f;
    } else if (data->stick_x < -1.0f) {
        data->stick_x = -1.0f;
    }

    if (data->stick_y > 1.0f) {
        data->stick_y = 1.0f;
    } else if (data->stick_y < -1.0f) {
        data->stick_y = -1.0f;
    }
    func_00282C88_1(buf);
    buf[0] = data->stick_y;
    buf[1] = data->stick_x;
    data->speed = FastVecLength(buf);
}
