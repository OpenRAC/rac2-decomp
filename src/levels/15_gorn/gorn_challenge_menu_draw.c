#include "common.h"
#include "enums/text_id.h"
#include "hud_scale.h"
#include "structs/ui.h"
#include "structs/pad.h"
#include "game/text.h"
#include "vector_math.h"
#include "game/render.h"

/* gorn_challenge_menu_draw: draws a Gorn menu panel: two sprites, two button icons, the header line, then for
   the selected entry (g_feltzin_selected_entry_l15) its title, a wrapped text box, the reward line and one
   option label, or a locked-entry line; then three option labels. The same code as menu_draw_mission_reward
   and menu_draw_feltzin_mission_result, with this level's data and text ids.

   Each do-while(0) group holds real statements (allowed, docs/build/compiler-notes.md); it ends the scheduling
   block after the reward row's y. */

extern s32 sprintf(char *, char *, ...);
/* Retail builds the colour with the 64-bit ori/dsll/ori form, so the caller passes a u64, as
   FontPrintWrapped (which the wrapper forwards to) takes it; the wrapper's matched C still says int. */
extern s32 g_screen_width;
extern u8 g_challenge_mode_count;
extern s32 g_current_game_mode_l15;
extern UiState *g_ui_l15;
extern f32 g_hud_scale_l15;
extern s32 g_hud_mode_l15;
extern s32 g_level_frame_count_l15;
extern s32 g_gorn_reward_table_first[] __attribute__((sda)), g_gorn_reward_table_second[] __attribute__((sda)), g_gorn_reward_table_third[] __attribute__((sda));
extern s32 g_white_fade_l15 __attribute__((sda));
extern s32 g_feltzin_selected_entry_l15 __attribute__((sda));
extern s32 g_feltzin_challenge_data_l15[] __attribute__((sda));
extern s32 g_challenge_completed_a_gp[] SDATA(D_L15_001B1520);
extern s32 g_gorn_reward_table[] SDATA(D_L15_001B15D8);

/* MenuY with hud_label_y's two dead handle tests, for the two sprite rows (allowed by owner ruling,
   7 November 2026, as the dead-test helper). The tests do not change the result; they end blocks
   that allocation and both scheduling passes see. */
static __inline__ s32 MenuSpriteY(void *handle, f32 y, f32 adjustment) {
    f32 scaled = y * g_hud_scale_l15 + 0.5f;
    s32 result;
    void *copy;
    if (g_hud_mode_l15 == 1)
        result = (s32)(scaled + adjustment);
    else
        result = scaled;
    if (handle != 0)
        scaled = y;
    copy = handle;
    if (copy != 0)
        scaled = adjustment;
    return result;
}
/* Converts a menu row y to screen pixels using the display scale, rounding to nearest; adds
   adjustment in screen mode 1. */
static __inline__ s32 MenuY(f32 y, f32 adjustment) {
    f32 scaled = y * g_hud_scale_l15 + 0.5f;
    if (g_hud_mode_l15 == 1)
        return (s32)(scaled + adjustment);
    return (s32)scaled;
}

HUD_LABEL_Y(g_hud_scale_l15, g_hud_mode_l15)

/* Draws the Gorn challenge menu panel: title, description, reward text and the option labels. */
s32 gorn_challenge_menu_draw(void) {
    char buf[128];
    f32 center, pulse, imageY;
    s32 sprite, remainder, color, blink, center_x, headerX, reward;
    char *text;

    center = IntToFloat(g_screen_width) * 0.5f;
    if (g_current_game_mode_l15) return 1;
    if (g_ui_l15) {
    g_white_fade_l15 = 0;
    sprite = image_table_find(g_ui_l15->images, 0x45);
    gfx_draw_scaled_object((void *)sprite, center, (f32)hud_label_y((void *)sprite, 200.0f), 0x60442D00, 1.0f, 0.0f);
    sprite = image_table_find(g_ui_l15->images, 0x44);
    gfx_draw_scaled_object((void *)sprite, center, (f32)hud_label_y((void *)sprite, 200.0f), 0x55F0C070, 1.0f, 0.0f);
    remainder = g_level_frame_count_l15 % 50;
    if (remainder >= 25) pulse = 1.0f - (remainder - 25) * 0.04f;
    else pulse = remainder * 0.04f;
    blink = FastTweenColor(0x80FFDE8D, 0x60442D00, pulse);
    color = (g_pad_state.held & PAD_RIGHT) ? 0x80007FFF : blink;
    sprite = image_table_find(g_ui_l15->images, 0x4A);
    imageY = (f32)MenuSpriteY((void *)sprite, 291.0f, 2.0f);
    gfx_draw_scaled_object_two_axes((char *)sprite, color, 259.0f, imageY, 1.0f, 1.0f, 0.0f);
    color = (g_pad_state.held & PAD_LEFT) ? 0x80007FFF : blink;
    sprite = image_table_find(g_ui_l15->images, 0x4B);
    imageY = (f32)MenuSpriteY((void *)sprite, 291.0f, 2.0f);
    gfx_draw_scaled_object_two_axes((char *)sprite, color, 251.0f, imageY, 1.0f, 1.0f, 0.0f);
    sprintf(buf, GetLocalizedString(TEXT_CHALLENGE), g_feltzin_selected_entry_l15 + 1);
    headerX = FloatToInt(center);
    { s32 len;
    len = strlen(buf);
    text_draw_centered_large(headerX, 46, 0x80F0F0F0ULL, buf, len); }
    center_x = FloatToInt(center);
    switch (g_feltzin_selected_entry_l15) {
    case 0:
        text = GetLocalizedString(TEXT_DEFEAT_THE_THUG_FLEET);
        {
            s32 row = MenuY(101.0f, -2.0f);
            text_draw_centered_small(center_x, row, 0x80F0F0F0ULL, text, strlen(text));
        }
        text = GetLocalizedString(TEXT_ANGELA_WAS_CAPTURED);
        {
            s32 len;
            s32 row;
            row = hud_label_y(text, 131.0f);
            len = strlen(text);
            text_print_wrapped_default(117, row, 280, 400, 0x80F0F0F0ULL, text, len);
        }
        {
            s32 index = g_challenge_completed_a_gp[0];
            if (index >= 3) index = 2;
            reward = g_gorn_reward_table[index];
        }
        if (g_challenge_mode_count) reward *= 10;
        if (reward) {
        {
            s32 len;
            s32 row;
            do {
                sprintf(buf, GetLocalizedString(TEXT_REWARD), reward);
                row = hud_label_y(buf, 242.0f);
            } while (0);
            len = strlen(buf);
            text_print_wrapped_default(117, row, 280, 400, 0x80F0F0F0ULL, buf, len);
        }
        }
        text_draw_medium(181, MenuY(294.0f, 3.0f), 0x80F0F0F0ULL, GetLocalizedString(TEXT_SELECT_2F3F), -1);
        break;
    case 1:
        if (g_challenge_completed_a_gp[0]) {
            text = GetLocalizedString(TEXT_FIGHT_THE_BANDITS);
            {
                s32 row = MenuY(101.0f, -2.0f);
                text_draw_centered_small(center_x, row, 0x80F0F0F0ULL, text, strlen(text));
            }
            {
                s32 len;
                s32 row;
                s32 len1, row1;
                text = GetLocalizedString(TEXT_THIS_SECTOR_IS_NOTORIOUS_FOR_BANDIT_SHIPS);
                row1 = hud_label_y(text, 131.0f);
                do {
                    len1 = strlen(text);
                    text_print_wrapped_default(117, row1, 280, 400, 0x80F0F0F0ULL, text, len1);
                    {
                        s32 index = g_feltzin_challenge_data_l15[1];
                        if (index >= 3) index = 2;
                        reward = g_gorn_reward_table_first[index];
                    }
                    if (g_challenge_mode_count) reward *= 10;
                    sprintf(buf, GetLocalizedString(TEXT_REWARD), reward);
                    row = hud_label_y(buf, 242.0f);
                } while (0);
                len = strlen(buf);
                text_print_wrapped_default(117, row, 280, 400, 0x80F0F0F0ULL, buf, len);
            }
            text_draw_medium(181, MenuY(294.0f, 3.0f), 0x80F0F0F0ULL, GetLocalizedString(TEXT_SELECT_2F3F), -1);
        } else {
            text = GetLocalizedString(TEXT_LOCKED);
            {
                s32 len;
                s32 row;
                row = hud_label_y((void *)center_x, 170.0f);
                len = strlen(text);
                text_draw_centered_large(center_x, row, 0x80F0F0F0ULL, text, len);
            }
        }
        break;
    case 2:
        if (g_challenge_completed_a_gp[0] && g_feltzin_challenge_data_l15[1]) {
            text = GetLocalizedString(TEXT_DEFEAT_THE_GHOST_SHIP);
            {
                s32 row = MenuY(101.0f, -2.0f);
                text_draw_centered_small(center_x, row, 0x80F0F0F0ULL, text, strlen(text));
            }
            {
                s32 len;
                s32 row;
                s32 len1, row1;
                text = GetLocalizedString(TEXT_GHOST_SHIPS);
                row1 = hud_label_y(text, 131.0f);
                do {
                    len1 = strlen(text);
                    text_print_wrapped_default(117, row1, 280, 400, 0x80F0F0F0ULL, text, len1);
                    {
                        s32 index = g_feltzin_challenge_data_l15[2];
                        if (index >= 3) index = 2;
                        reward = g_gorn_reward_table_second[index];
                    }
                    if (g_challenge_mode_count) reward *= 10;
                    sprintf(buf, GetLocalizedString(TEXT_REWARD), reward);
                    row = hud_label_y(buf, 242.0f);
                } while (0);
                len = strlen(buf);
                text_print_wrapped_default(117, row, 280, 400, 0x80F0F0F0ULL, buf, len);
            }
            text_draw_medium(181, MenuY(294.0f, 3.0f), 0x80F0F0F0ULL, GetLocalizedString(TEXT_SELECT_2F3F), -1);
        } else {
            text = GetLocalizedString(TEXT_LOCKED);
            {
                s32 len;
                s32 row;
                row = hud_label_y((void *)center_x, 170.0f);
                len = strlen(text);
                text_draw_centered_large(center_x, row, 0x80F0F0F0ULL, text, len);
            }
        }
        break;
    case 3:
        if (g_challenge_completed_a_gp[0] && g_feltzin_challenge_data_l15[1] && g_feltzin_challenge_data_l15[2]) {
            text = GetLocalizedString(TEXT_RACE_THROUGH_THE_DOCKING_BAYS);
            {
                s32 row = MenuY(101.0f, -2.0f);
                text_draw_centered_small(center_x, row, 0x80F0F0F0ULL, text, strlen(text));
            }
            text = GetLocalizedString(TEXT_ACE_BUNYON_DOCKING_BAYS_RACE);
            {
                s32 len;
                s32 row;
                s32 len1, row1;
                row1 = hud_label_y(text, 131.0f);
                do {
                    len1 = strlen(text);
                    text_print_wrapped_default(117, row1, 280, 400, 0x80F0F0F0ULL, text, len1);
                    {
                        s32 index = g_feltzin_challenge_data_l15[3];
                        if (index >= 3) index = 2;
                        reward = g_gorn_reward_table_third[index];
                    }
                    if (g_challenge_mode_count) reward *= 10;
                    sprintf(buf, GetLocalizedString(TEXT_REWARD), reward);
                    row = hud_label_y(buf, 242.0f);
                } while (0);
                len = strlen(buf);
                text_print_wrapped_default(117, row, 280, 400, 0x80F0F0F0ULL, buf, len);
            }
            text_draw_medium(181, MenuY(294.0f, 3.0f), 0x80F0F0F0ULL, GetLocalizedString(TEXT_SELECT_2F3F), -1);
        } else {
            text = GetLocalizedString(TEXT_LOCKED);
            {
                s32 len;
                s32 row;
                row = hud_label_y((void *)center_x, 170.0f);
                len = strlen(text);
                text_draw_centered_large(center_x, row, 0x80F0F0F0ULL, text, len);
            }
        }
        break;
    }
    text_draw_medium(119, MenuY(294.0f, 3.0f), 0x80F0F0F0ULL, GetLocalizedString(TEXT_PREV), -1);
    text_draw_medium(356, MenuY(294.0f, 3.0f), 0x80F0F0F0ULL, GetLocalizedString(TEXT_NEXT), -1);
    text_draw_medium(279, MenuY(294.0f, 3.0f), 0x80F0F0F0ULL, GetLocalizedString(TEXT_EXIT_2F42), -1);
    }
    return 1;
}
