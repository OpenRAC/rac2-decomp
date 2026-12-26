#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "pvars/mutant_firefly.h"
typedef struct State {
    char pad0[0x114];
    int f114;
    char pad118[0x230 - 0x118];
    int timer230;
    char pad234[0x238 - 0x234];
    int timer238;
    int timer23C;
    char pad240[0x290 - 0x240];
    int f290;
} State;

/* Counts down the moby's timers and fades its colour towards the glow colour or back to dark (PAL: 50 Hz timings). */
void firefly_update_timers_and_color_pal(Moby *moby)
{
    MutantFireflyVars *state = moby->pvars;
    int red, green, blue;
    unsigned int target;
    int color;

    if (moby->command != 0) {
        moby->command = 0;
        if (state->unk_238 < 167) {
            state->unk_238 = PAL_FRAMES(math_random_int_range(300, 360));
        }
    }
    if (state->aim.found != 1) {
        fast_dec_word_timer(&state->unk_238);
    }
    if (moby->state_time <= 0xFFFD) {
        moby->state_time = moby->state_time + 1;
    }
    fast_dec_word_timer(&state->wing_delay);
    fast_dec_word_timer(&state->call_delay);
    /* Pack the current colour as 0x80BBGGRR, then blend it towards the target. */
    get_moby_color(moby, &red, &green, &blue);
    {
        unsigned int alpha_green = (green << 8) | 0x80000000u;
        unsigned int alpha_blue_green = (blue << 16) | alpha_green;
        color = alpha_blue_green | red;
    }
    if (state->spark_effect != 0 && moby->state < 9) {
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
