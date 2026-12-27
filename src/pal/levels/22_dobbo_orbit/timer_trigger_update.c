#include "common.h"

#include "pvars/timer_trigger.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern s32 fast_dec_word_timer(s32 *a, void *b);
extern s32 subtitle_request_voice_line_pal(s32 a, s32 b);
extern struct { s32 w0; s32 w1; s32 w2; } g_timer_hud_words;

/* Timer trigger: counts down while its state is active and restarts the timer on the trigger event. (PAL) */
void timer_trigger_update_pal(Moby *moby) {
    TimerTriggerVars *vars;
    TimerTriggerVars *hud_state;

    vars = moby->pvars;
    if (moby->state == 0) {
        moby->state = 1;
        moby->update_dist = 0xFF;
        vars->unk_00 = 0x5DC;
    }
    if (moby->state == 1) {
        hud_state = (void *) g_timer_hud_words.w0;
        if ((fast_dec_word_timer(vars, moby) != 0) && ((hud_state->unk_08) == 0)) {
            if ((hud_state->unk_0C) == 0) {
                subtitle_request_voice_line_pal(0x9FD, 0x54);
                vars->unk_00 = 0x5DC;
            }
        }
    }
}
