#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "pvars/mutant_firefly.h"

/* Counts down the moby's timers and fades its colour towards the glow colour or back to dark (PAL: 50 Hz timings). */
void firefly_update_timers_and_color_pal(Moby *moby)
{
    MutantFireflyVars *vars = moby->pvars;
    int red, green, blue;
    unsigned int target;
    int color;

    if (moby->command != 0) {
        moby->command = 0;
        if (vars->alert_time < 167) {
            vars->alert_time = PAL_FRAMES(math_random_int_range(300, 360));
        }
    }
    if (vars->aim.found != 1) {
        fast_dec_word_timer(&vars->alert_time);
    }
    if (moby->state_time <= 0xFFFD) {
        moby->state_time = moby->state_time + 1;
    }
    fast_dec_word_timer(&vars->wing_delay);
    fast_dec_word_timer(&vars->call_delay);
    /* Pack the current colour as 0x80BBGGRR, then blend it towards the target. */
    get_moby_color(moby, &red, &green, &blue);
    {
        unsigned int alpha_green = (green << 8) | 0x80000000;
        unsigned int alpha_blue_green = (blue << 16) | alpha_green;
        color = alpha_blue_green | red;
    }
    if (vars->spark_effect != 0 && moby->state < FIREFLY_IS_HIT) {
        target = 0x8040E0F0;
        color = FastTweenColor(color, target, PAL_SPEED(0.05f));
    } else {
        target = 0x00404040;
        color = FastTweenColor(color, target, PAL_SPEED(0.08f));
    }
    red = color & 0xFF;
    green = (color >> 8) & 0xFF;
    blue = (color >> 16) & 0xFF;
    set_moby_color(moby, red, green, blue);
}
