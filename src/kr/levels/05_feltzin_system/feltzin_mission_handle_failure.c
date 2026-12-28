#include "common.h"
#include "pvars/feltzin_challenge.h"
#include "structs/moby.h"
#include "game/moby.h"

extern int ui_show_help_short_l00_kr(int, int);

extern s32 fast_dec_word_timer(u8 *a0);

extern void FadeToBlack(s32 a0);

extern char *GetLocalizedString(s32 a0);

extern void space_reset_enemy_kinds(void);

extern void pad_set_raw_input_value(unsigned int value);

extern void feltzin_challenge_reset(u8 *a0);

extern s32 g_feltzin_failure_flag __attribute__((sda));

void feltzin_mission_handle_failure_kr(Moby *actor, s32 mission)
{
    FeltzinChallengeVars *vars = actor->pvars;

    if (fast_dec_word_timer(&vars->first) == 0) {
        if (mission == 1)
            ui_show_help_short_l00_kr(GetLocalizedString(0x305F), -1);
        else if (mission == 3) {
            pad_set_raw_input_value(0xA);
            ui_show_help_short_l00_kr(GetLocalizedString(0x3074), -1);
        }
    } else {
        /* The two stores are written against the retail order: 0x48 first. */
        vars->first = 0x96;
        vars->delay = 0x1C20;
        FadeToBlack(0x1E);
        feltzin_challenge_reset(actor);
        space_reset_enemy_kinds();
        g_feltzin_failure_flag = 0;
    }
}
