#include "common.h"
#include "pvars/spider_bot.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"

extern unsigned char g_level_status_byte_kr MACRO_ADDR;

/* Reads the pad stick, negates and clamps it to the unit range and stores the result and its length in the object's state. */
void pad_clamp_stick_to_vars_kr(Moby *obj)
{
    float buf[2];
    SpiderBotVars *vars = obj->pvars;
    float stick_x, stick_y, clamped_y;

    if (g_level_status_byte_kr != 0) {
        vars->stick_x = g_hero.stick_x;
    } else {
        vars->stick_x = -g_hero.stick_x;
    }
    stick_x = vars->stick_x;
    stick_y = -g_hero.stick_y;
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
    vec_clear_128(buf);
    buf[0] = vars->stick_y;
    buf[1] = vars->stick_x;
    vars->speed = FastVecLength(buf);
}
