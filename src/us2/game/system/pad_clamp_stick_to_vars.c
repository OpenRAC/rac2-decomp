#include "common.h"
#include "pvars/spider_bot.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"

/* pad_clamp_stick_to_vars_us2, the USA v2.00 copy of pad_clamp_stick_to_vars: the same C, where the
   first axis is negated only while the byte g_level_status_byte is clear. */

extern unsigned char g_level_status_byte MACRO_ADDR;

/* Reads the pad stick, negates and clamps it to the unit range and stores the result and its length in the object's state (v2.00 copy). */
void pad_clamp_stick_to_vars_us2(Moby *moby)
{
    float stick[2];
    SpiderBotVars *vars = moby->pvars;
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
    vars->speed = FastVecLength(stick);
}
