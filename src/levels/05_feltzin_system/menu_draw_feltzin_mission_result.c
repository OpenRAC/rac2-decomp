#include "common.h"
#include "enums/text_id.h"
#include "hud_scale.h"
#include "structs/ui.h"
#include "structs/pad.h"
#include "game/text.h"
#include "vector_math.h"
#include "game/render.h"

/* menu_draw_feltzin_mission_result: draws a Feltzin System menu panel: two sprites, two button icons, the
   header line, then for the selected entry (g_feltzin_selected_entry) its title, a wrapped text box, the
   reward line and one option label, or a locked-entry line; then three option labels. The same code as
   menu_draw_mission_reward and gorn_challenge_menu_draw, with this level's data and text ids.

   Each do-while(0) group holds real statements (allowed, docs/build/compiler-notes.md); it ends the scheduling
   block after the reward row's y. */

extern s32 sprintf(char *, char *, ...);
/* Retail builds the colour with the 64-bit ori/dsll/ori form, so the caller passes a u64, as
   FontPrintWrapped (which the wrapper forwards to) takes it; the wrapper's matched C still says int. */
extern s32 g_screen_width;
extern u8 g_challenge_mode_count;
extern s32 g_current_game_mode_l05;
extern UiState *g_ui_l05;
extern f32 g_hud_scale_l05;
extern s32 g_label_mode;
extern s32 g_level_frame_count_l05;
extern s32 g_feltzin_reward_table_b[] __attribute__((sda)), g_feltzin_reward_table_c[] __attribute__((sda)), g_feltzin_reward_table_d[] __attribute__((sda));
extern s32 g_white_fade_l05 __attribute__((sda));
extern s32 g_feltzin_selected_entry __attribute__((sda));
extern s32 g_feltzin_challenge_data[] __attribute__((sda));
extern s32 g_feltzin_challenge_data_gp[] SDATA(D_L05_001B1350);
extern s32 g_feltzin_reward_table[] SDATA(D_L05_001B13F8);

/* MenuY with hud_label_y's two dead handle tests, for the two sprite rows (allowed by owner ruling,
   7 November 2026, as the dead-test helper). The tests do not change the result; they end blocks
   that allocation and both scheduling passes see. */
static __inline__ s32 MenuSpriteY(void *handle, f32 y, f32 adjustment) {
    f32 scaled = y * g_hud_scale_l05 + 0.5f;
    s32 result;
    void *copy;
    if (g_label_mode == 1)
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
/* Scales a menu row's y position to a whole screen pixel, adding the adjustment when the display
   mode is 1. */
static __inline__ s32 MenuY(f32 y, f32 adjustment) {
    f32 scaled = y * g_hud_scale_l05 + 0.5f;
    if (g_label_mode == 1)
        return (s32)(scaled + adjustment);
    return (s32)scaled;
}

HUD_LABEL_Y(g_hud_scale_l05, g_label_mode)

/* Draws the mission result menu: the selected mission's title, description and bolt reward,
   or a message that it is still locked, plus the button labels. */
s32 menu_draw_feltzin_mission_result(void) {
    char buf[128];
    f32 center, pulse, image_y;
    s32 sprite, pulse_phase, color, blink, x, header_x, reward;
    char *text;

    center = IntToFloat(g_screen_width) * 0.5f;
    if (g_current_game_mode_l05) return 1;
    if (g_ui_l05) {
    g_white_fade_l05 = 0;
    sprite = image_table_find(g_ui_l05->images, 0x45);
    gfx_draw_scaled_object((void *)sprite, center, (f32)hud_label_y((void *)sprite, 200.0f), 0x60442D00, 1.0f, 0.0f);
    sprite = image_table_find(g_ui_l05->images, 0x44);
    gfx_draw_scaled_object((void *)sprite, center, (f32)hud_label_y((void *)sprite, 200.0f), 0x55F0C070, 1.0f, 0.0f);
    pulse_phase = g_level_frame_count_l05 % 50;
    if (pulse_phase >= 25) pulse = 1.0f - (pulse_phase - 25) * 0.04f;
    else pulse = pulse_phase * 0.04f;
    blink = FastTweenColor(0x80FFDE8D, 0x60442D00, pulse);
    color = (g_pad_state.held & PAD_RIGHT) ? 0x80007FFF : blink;
    sprite = image_table_find(g_ui_l05->images, 0x4A);
    image_y = (f32)MenuSpriteY((void *)sprite, 291.0f, 2.0f);
    gfx_draw_scaled_object_two_axes((char *)sprite, color, 259.0f, image_y, 1.0f, 1.0f, 0.0f);
    color = (g_pad_state.held & PAD_LEFT) ? 0x80007FFF : blink;
    sprite = image_table_find(g_ui_l05->images, 0x4B);
    image_y = (f32)MenuSpriteY((void *)sprite, 291.0f, 2.0f);
    gfx_draw_scaled_object_two_axes((char *)sprite, color, 251.0f, image_y, 1.0f, 1.0f, 0.0f);
    sprintf(buf, GetLocalizedString(TEXT_CHALLENGE), g_feltzin_selected_entry + 1);
    header_x = FloatToInt(center);
    { s32 len;
    len = strlen(buf);
    text_draw_centered_large(header_x, 46, 0x80F0F0F0ULL, buf, len); }
    x = FloatToInt(center);
    /* One case per mission; each of the last three is locked until the earlier ones have a
       non-zero record. */
    switch (g_feltzin_selected_entry) {
    case 0:
        text = GetLocalizedString(TEXT_DEFEAT_THE_THUG_SHIPS);
        {
            s32 row = MenuY(101.0f, -2.0f);
            text_draw_centered_small(x, row, 0x80F0F0F0ULL, text, strlen(text));
        }
        text = GetLocalizedString(TEXT_DESTROY_ALL_THUGS_4_LESS_SHIPS);
        {
            s32 len;
            s32 row;
            row = hud_label_y(text, 131.0f);
            len = strlen(text);
            text_print_wrapped_default(117, row, 280, 400, 0x80F0F0F0ULL, text, len);
        }
        {
            s32 tier = g_feltzin_challenge_data_gp[0];
            if (tier >= 3) tier = 2;
            reward = g_feltzin_reward_table[tier];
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
        if (g_feltzin_challenge_data_gp[0]) {
            text = GetLocalizedString(TEXT_DESTROY_30_SPACE_WASPS_IN_2_MINUTES);
            {
                s32 row = MenuY(101.0f, -2.0f);
                text_draw_centered_medium(x, row, 0x80F0F0F0ULL, text, strlen(text));
            }
            {
                s32 len;
                s32 row;
                s32 desc_len, desc_row;
                text = GetLocalizedString(TEXT_DESTROY_THE_SPACE_WASPS);
                desc_row = hud_label_y(text, 131.0f);
                do {
                    desc_len = strlen(text);
                    text_print_wrapped_default(117, desc_row, 280, 400, 0x80F0F0F0ULL, text, desc_len);
                    {
                        s32 tier = g_feltzin_challenge_data[1];
                        if (tier >= 3) tier = 2;
                        reward = g_feltzin_reward_table_b[tier];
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
                row = hud_label_y((void *)x, 170.0f);
                len = strlen(text);
                text_draw_centered_large(x, row, 0x80F0F0F0ULL, text, len);
            }
        }
        break;
    case 2:
        if (g_feltzin_challenge_data_gp[0] && g_feltzin_challenge_data[1]) {
            text = GetLocalizedString(TEXT_FIGHT_THE_ACE_THUG_SHIPS);
            {
                s32 row = MenuY(101.0f, -2.0f);
                text_draw_centered_small(x, row, 0x80F0F0F0ULL, text, strlen(text));
            }
            {
                s32 len;
                s32 row;
                s32 desc_len, desc_row;
                text = GetLocalizedString(TEXT_ONLY_THE_THUGS_BEST_PILOTS_REMAIN_TAKE_OUT);
                desc_row = hud_label_y(text, 131.0f);
                do {
                    desc_len = strlen(text);
                    text_print_wrapped_default(117, desc_row, 280, 400, 0x80F0F0F0ULL, text, desc_len);
                    {
                        s32 tier = g_feltzin_challenge_data[2];
                        if (tier >= 3) tier = 2;
                        reward = g_feltzin_reward_table_c[tier];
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
                row = hud_label_y((void *)x, 170.0f);
                len = strlen(text);
                text_draw_centered_large(x, row, 0x80F0F0F0ULL, text, len);
            }
        }
        break;
    case 3:
        if (g_feltzin_challenge_data_gp[0] && g_feltzin_challenge_data[1] && g_feltzin_challenge_data[2]) {
            text = GetLocalizedString(TEXT_RACE_THROUGH_THE_ASTEROIDS);
            {
                s32 row = MenuY(101.0f, -2.0f);
                text_draw_centered_small(x, row, 0x80F0F0F0ULL, text, strlen(text));
            }
            text = GetLocalizedString(TEXT_ACE_BUNYON_ASTEROID_RACE);
            {
                s32 len;
                s32 row;
                s32 desc_len, desc_row;
                desc_row = hud_label_y(text, 131.0f);
                do {
                    desc_len = strlen(text);
                    text_print_wrapped_default(117, desc_row, 280, 400, 0x80F0F0F0ULL, text, desc_len);
                    {
                        s32 tier = g_feltzin_challenge_data[3];
                        if (tier >= 3) tier = 2;
                        reward = g_feltzin_reward_table_d[tier];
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
                row = hud_label_y((void *)x, 170.0f);
                len = strlen(text);
                text_draw_centered_large(x, row, 0x80F0F0F0ULL, text, len);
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
