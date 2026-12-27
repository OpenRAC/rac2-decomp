#include "common.h"
#include "enums/text_id.h"
#include "hud_scale.h"
#include "structs/ui.h"
#include "pvars/feltzin_challenge.h"
#include "structs/moby.h"
#include "game/text.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"

/* hud_draw_reward_panel_l05: draws a Feltzin System HUD panel: two sprites, the counter line, a wrapped
   text box, the count line (its own text when the count is zero) and two option labels. The same code as
   hud_draw_reward_panel_l10 and hud_draw_reward_panel_l15, with this level's data.

   The box text goes to text_print_wrapped_default, which returns the height used. */

extern s32 g_screen_width MACRO_ADDR;
extern u8 g_challenge_mode_count MACRO_ADDR;
extern UiState *g_ui_l05 MACRO_ADDR;
extern f32 g_hud_scale_l05;
extern s32 g_label_mode MACRO_ADDR;
extern s32 g_feltzin_mission MACRO_ADDR;
extern s32 g_feltzin_selected_entry __attribute__((sda));
extern s32 g_feltzin_challenge_data[] SDATA(D_L05_001B1350);
extern s32 g_feltzin_reward_table[][3] SDATA(D_L05_001B13F8);

extern s32 sprintf(char *, char *, ...);

/* The shape of scaled_screen_coord in src/game/ui/menus/old_options_page_draw.c, with this level's display scale. */
static __inline__ s32 screen_coord(s32 mode, f32 value, f32 offset)
{
    f32 scaled = value * g_hud_scale_l05 + 0.5f;

    if (mode == 1)
        return (s32)(scaled + offset);
    return (s32)scaled;
}

HUD_SCALE_Y(g_hud_scale_l05, g_label_mode)

/* Draws the Feltzin System mission reward panel on the HUD: the two panel sprites, the title
   with the selected entry's number, a wrapped text box, the reward amount (or a different line
   when it is zero) and two option labels. The reward is multiplied by 10 when extras are
   unlocked. Returns 1. */
s32 hud_draw_reward_panel_l05(void) {
    char line[128];
    f32 center_x = IntToFloat(g_screen_width) * 0.5f;
    void *sprite;
    char *text;
    s32 x, y, reward, tier;

    if ((unsigned char *)g_ui_l05 != 0) {
        sprite = image_table_find(g_ui_l05->images, 0x45);
        gfx_draw_scaled_object(sprite, center_x, (f32)hud_scale_y(200.0f), 0x60442D00, 1.0f, 0.0f);
        sprite = image_table_find(g_ui_l05->images, 0x44);
        gfx_draw_scaled_object(sprite, center_x, (f32)hud_scale_y(200.0f), 0x55F0C070, 1.0f, 0.0f);
        sprintf(line, GetLocalizedString(TEXT_CHALLENGE), g_feltzin_selected_entry + 1);
        text = GetLocalizedString(TEXT_CONGRATULATIONS_2F93);
        x = FloatToInt(center_x);
        y = screen_coord(g_label_mode, 46.0f, -2.0f);
        text_draw_centered_medium(x, y, 0x80F0F0F0, text, strlen(text));
        text = GetLocalizedString(TEXT_CHOOSE_A_NEW_CHALLENGE);
        {
            s32 ty = hud_scale_y(131.0f);
            text_print_wrapped_default(117, ty, 280, 400, 0x80F0F0F0, text, strlen(text));
        }
        tier = g_feltzin_challenge_data[g_feltzin_mission] - 1;
        if (tier >= 3)
            tier = 2;
        reward = g_feltzin_reward_table[g_feltzin_mission][tier];
        if (g_challenge_mode_count != 0)
            reward *= 10;
        text = line;
        if (reward == 0)
            sprintf(line, GetLocalizedString(TEXT_COORDINATES_FOR_NOTAK));
        else
            sprintf(line, GetLocalizedString(TEXT_YOU_WON_BOLTS), reward);
        {
            s32 ty = hud_scale_y(210.0f);
            text_print_wrapped_default(117, ty, 280, 400, 0x80F0F0F0, text, strlen(text));
        }
        y = screen_coord(g_label_mode, 294.0f, 3.0f);
        text_draw_medium(117, y, 0x80F0F0F0, GetLocalizedString(TEXT_NEW_CHALLENGE), -1);
        y = screen_coord(g_label_mode, 294.0f, 3.0f);
        text_draw_medium(274, y, 0x80F0F0F0, GetLocalizedString(TEXT_GALACTIC_MAP_31CD), -1);
    }
    return 1;
}

/* Built with -G8: the level's reset flag is reached through $gp in retail (level 5's $gp
   base is 0x1AEFF0, so `sw $zero,0x23F4($gp)` is 0x001B13E4). */

extern void feltzin_challenge_reset(u8 *a0);

extern s32 g_feltzin_failure_flag __attribute__((sda));

/* Either shuts the level's spawn state down and marks the reset flag, or asks the shared
   gadget lookup for one of the two fixed item strings and forwards it to the dispatcher. */
void feltzin_mission_handle_failure(Moby *actor, s32 mission)
{
    FeltzinChallengeVars *vars = actor->pvars;

    if (fast_dec_word_timer(&vars->first) == 0) {
        if (mission == 1)
            thrown_object_update(GetLocalizedString(TEXT_YOU_RAN_OUT_OF_TIME_MISSION_FAILED), -1);
        else if (mission == 3)
            thrown_object_update(GetLocalizedString(TEXT_YOU_LOST_THE_RACE), -1);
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
