#include "common.h"
#include "structs/ui_pal.h"
#include "structs/pad.h"
#include "game/text.h"
#include "vector_math.h"
#include "game/render.h"

/* menu_draw_mission_reward_pal: the PAL copy of v2.00's menu_draw_mission_reward_us2 (src/us2/levels/
   10_hrugis_cloud/menu_draw_mission_reward.c), itself the v2.00 copy of menu_draw_mission_reward: draws this
   level's menu panel (two sprites, two button icons, the header line, the selected entry's title,
   text box, reward line and option label or a locked-entry line, then three option labels). The
   same C and flags, with PAL's text ids and titles that depend on PAL's language byte
   g_pal_region_mode. Entries 0 and 2 draw theirs with DrawCenteredScaledText when it is 3 or 4 (at 0.85
   and 0.8, or 0.75 for 4) and entry 3 when it is 4 (at 0.75), one pixel up in display mode 1;
   otherwise with text_draw_centered_medium, two pixels up in that mode. Each such title is held in its own
   block-local title. In entries 1 and 2 the option labels for languages 4, 2 and the others all
   read the scale gp-relative, so reorg keeps one load in the first test's delay slot, as retail.

   As in v2.00, the language byte of the option labels is read as g_language_settings[4]: an element at an
   offset is a two-word load, which keeps it out of the entry-0 reward branch's delay slot
   (docs/contributing/matching-blockers.md). The y values go through the HUD label helpers, whose
   tests have no effect on the result; each do-while(0) group holds real statements. The unit
   builds with -malign-loops=2. */

extern s32 g_screen_width;
extern s32 g_current_game_mode_alt MACRO_ADDR;
extern u8 g_extras_unlocked_flag;
extern u8 g_language_settings[] __attribute__((sda)); /* the language byte is [4] */
extern unsigned char g_pal_region_mode;
extern UiState *g_ui_l10;
extern f32 g_hud_scale_l10;
extern s32 g_hud_mode_l10 MACRO_ADDR;
extern f32 g_screen_l10_scale_gp SDATA(D_L10_001B2D84);
extern s32 g_level_frame_count_l10;
extern s32 g_white_fade_l10 __attribute__((sda));
extern s32 g_feltzin_selected_entry_l10 __attribute__((sda));
extern s32 g_feltzin_challenge_data_l10[] MACRO_ADDR;
extern s32 g_reward_table_first[][3] MACRO_ADDR;
extern s32 g_mission_completion_counts_gp[] SDATA(D_L10_001B1390);
extern s32 g_reward_table_first_gp[][3] SDATA(D_L10_001B1448);

extern s32 sprintf(char *, char *, ...);

static __inline__ s32 screen_coord(s32 mode, f32 value, f32 offset)
{
    f32 scaled = value * g_hud_scale_l10 + 0.5f;

    if (mode == 1)
        return (s32)(scaled + offset);
    return (s32)scaled;
}

static __inline__ s32 screen_coord_gp(s32 mode, f32 value, f32 offset)
{
    f32 scaled = value * g_screen_l10_scale_gp + 0.5f;

    if (mode == 1)
        return (s32)(scaled + offset);
    return (s32)scaled;
}

static __inline__ int label_y(void *handle, float value, float scale, float half, int active)
{
    int mode = g_hud_mode_l10;
    float scaled = value * scale + half;
    int result = scaled;
    void *copy;

    if (mode == active)
        scaled = scale;
    if (handle != 0)
        scaled = scale;
    copy = handle;
    if (copy != 0)
        scaled = half;
    return result;
}

static __inline__ int label_y3(void *handle, float value, float scale, float half, int active)
{
    int mode = g_hud_mode_l10;
    float scaled = value * scale + half;
    int result = scaled;
    void *copy;

    if (handle != 0)
        scaled = scale;
    copy = handle;
    if (copy != 0)
        scaled = half;
    if (mode == active)
        scaled = scale;
    return result;
}

static __inline__ s32 sprite_y(void *handle, f32 y, f32 adjustment)
{
    f32 scaled = y * g_hud_scale_l10 + 0.5f;
    s32 result;
    void *copy;

    if (g_hud_mode_l10 == 1)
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

s32 menu_draw_mission_reward_pal(void) {
    char text_buf[128];
    f32 screen_center_x, pulse, image_y;
    void *sprite;
    char *text;
    s32 x, y, blink_frame, hx;
    
    u32 blink_color, color;

    screen_center_x = IntToFloat(g_screen_width) * 0.5f;
    if (g_current_game_mode_alt != 0)
        return 1;
    if ((unsigned char *)g_ui_l10 != 0) {
        g_white_fade_l10 = 0;
        sprite = image_table_find(g_ui_l10->images, 0x45);
        gfx_draw_scaled_object(sprite, screen_center_x, (f32)label_y(sprite, 200.0f, g_hud_scale_l10, 0.5f, 1), 0x60442D00, 1.0f, 0.0f);
        sprite = image_table_find(g_ui_l10->images, 0x44);
        gfx_draw_scaled_object(sprite, screen_center_x, (f32)label_y(sprite, 200.0f, g_hud_scale_l10, 0.5f, 1), 0x55F0C070, 1.0f, 0.0f);
        blink_frame = g_level_frame_count_l10 % 50;
        if (blink_frame >= 25)
            pulse = 1.0f - (f32)(blink_frame - 25) * 0.04f;
        else
            pulse = (f32)blink_frame * 0.04f;
        blink_color = FastTweenColor(0x80FFDE8D, 0x60442D00, pulse);
        color = (g_pad_state.held & PAD_RIGHT) ? 0x80007FFF : blink_color;
        sprite = image_table_find(g_ui_l10->images, 0x4A);
        image_y = (f32)sprite_y(sprite, 291.0f, 2.0f);
        gfx_draw_scaled_object_two_axes(sprite, color, 259.0f, image_y, 1.0f, 1.0f, 0.0f);
        color = (g_pad_state.held & PAD_LEFT) ? 0x80007FFF : blink_color;
        sprite = image_table_find(g_ui_l10->images, 0x4B);
        image_y = (f32)sprite_y(sprite, 291.0f, 2.0f);
        gfx_draw_scaled_object_two_axes(sprite, color, 251.0f, image_y, 1.0f, 1.0f, 0.0f);
        sprintf(text_buf, GetLocalizedString(0xE97), g_feltzin_selected_entry_l10 + 1);
        {
            s32 len;

            hx = FloatToInt(screen_center_x);
            len = strlen(text_buf);
            text_draw_centered_large(hx, 46, 0x80F0F0F0, text_buf, len);
        }
        x = FloatToInt(screen_center_x);
        switch (g_feltzin_selected_entry_l10) {
        case 0:
        {
            s32 index;

            {
                char *title = GetLocalizedString(0xF06);

                if (g_pal_region_mode == 3 || g_pal_region_mode == 4) {
                    f32 scale = 0.85f;

                    if (g_pal_region_mode == 4)
                        scale = 0.75f;
                    y = screen_coord(g_hud_mode_l10, 101.0f, -1.0f);
                    DrawCenteredScaledText(x, y, 0x80F0F0F0, title, strlen(title), scale);
                } else {
                    y = screen_coord(g_hud_mode_l10, 101.0f, -2.0f);
                    text_draw_centered_medium(x, y, 0x80F0F0F0, title, strlen(title));
                }
            }
            text = GetLocalizedString(0xF0B);
            {
                s32 row = label_y(text, 131.0f, g_hud_scale_l10, 0.5f, 1);
                text_print_wrapped_default(117, row, 280, 400, 0x80F0F0F0, text, strlen(text));
            }
            index = g_mission_completion_counts_gp[0];
            if (index >= 3)
                index = 2;
            color = g_reward_table_first_gp[0][index];
            if (g_extras_unlocked_flag != 0)
                color *= 10;
            if (color != 0) {
                s32 len, row;
                do {
                    sprintf(text_buf, GetLocalizedString(0xF04), color);
                    row = label_y(text_buf, 242.0f, g_hud_scale_l10, 0.5f, 1);
                } while (0);
                len = strlen(text_buf);
                text_print_wrapped_default(117, row, 280, 400, 0x80F0F0F0ULL, text_buf, len);
            }
            if (g_language_settings[4] == 5) {
                text_draw_medium(168, screen_coord(g_hud_mode_l10, 294.0f, 3.0f), 0x80F0F0F0, GetLocalizedString(0xE64), -1);
            } else if (g_language_settings[4] == 4) {
                text_draw_medium(164, screen_coord(g_hud_mode_l10, 294.0f, 3.0f), 0x80F0F0F0, GetLocalizedString(0xE64), -1);
            } else if (g_language_settings[4] == 2) {
                text_draw_medium(160, screen_coord(g_hud_mode_l10, 294.0f, 3.0f), 0x80F0F0F0, GetLocalizedString(0xE64), -1);
            } else {
                text_draw_medium(181, screen_coord(g_hud_mode_l10, 294.0f, 3.0f), 0x80F0F0F0, GetLocalizedString(0xE64), -1);
            }
        }
            break;
        case 1:
            if (g_mission_completion_counts_gp[0] != 0) {
                s32 index;
    
                text = GetLocalizedString(0xF07);
                y = screen_coord(g_hud_mode_l10, 101.0f, -2.0f);
                text_draw_centered_small(x, y, 0x80F0F0F0, text, strlen(text));
                text = GetLocalizedString(0xF0C);
                {
                    s32 len, row, desc_len, desc_row;
                    desc_row = label_y(text, 131.0f, g_hud_scale_l10, 0.5f, 1);
                    do {
                        desc_len = strlen(text);
                        text_print_wrapped_default(117, desc_row, 280, 400, 0x80F0F0F0, text, desc_len);
                        index = g_feltzin_challenge_data_l10[1];
                        if (index >= 3)
                            index = 2;
                        color = g_reward_table_first[1][index];
                        if (g_extras_unlocked_flag != 0)
                            color *= 10;
                        sprintf(text_buf, GetLocalizedString(0xF04), color);
                        row = label_y3(text_buf, 242.0f, g_hud_scale_l10, 0.5f, 1);
                    } while (0);
                    len = strlen(text_buf);
                    text_print_wrapped_default(117, row, 280, 400, 0x80F0F0F0, text_buf, len);
                }
                if (g_language_settings[4] == 5) {
                    text_draw_medium(168, screen_coord(g_hud_mode_l10, 294.0f, 3.0f), 0x80F0F0F0, GetLocalizedString(0xE64), -1);
                } else if (g_language_settings[4] == 4) {
                    text_draw_medium(164, screen_coord_gp(g_hud_mode_l10, 294.0f, 3.0f), 0x80F0F0F0, GetLocalizedString(0xE64), -1);
                } else if (g_language_settings[4] == 2) {
                    text_draw_medium(160, screen_coord_gp(g_hud_mode_l10, 294.0f, 3.0f), 0x80F0F0F0, GetLocalizedString(0xE64), -1);
                } else {
                    text_draw_medium(181, screen_coord_gp(g_hud_mode_l10, 294.0f, 3.0f), 0x80F0F0F0, GetLocalizedString(0xE64), -1);
                }
            } else {
                text = GetLocalizedString(0xE98);
                text_draw_centered_large(x, label_y(text, 170.0f, g_hud_scale_l10, 0.5f, 1), 0x80F0F0F0, text, strlen(text));
            }
            break;
        case 2:
            if (g_mission_completion_counts_gp[0] != 0 && g_feltzin_challenge_data_l10[1] != 0) {
                s32 index;
    
                {
                    char *title = GetLocalizedString(0xF09);

                    if (g_pal_region_mode == 3 || g_pal_region_mode == 4) {
                        f32 scale = 0.8f;

                        if (g_pal_region_mode == 4)
                            scale = 0.75f;
                        y = screen_coord(g_hud_mode_l10, 101.0f, -1.0f);
                        DrawCenteredScaledText(x, y, 0x80F0F0F0, title, strlen(title), scale);
                    } else {
                        y = screen_coord(g_hud_mode_l10, 101.0f, -2.0f);
                        text_draw_centered_medium(x, y, 0x80F0F0F0, title, strlen(title));
                    }
                }
                text = GetLocalizedString(0xF0D);
                {
                    s32 len, row, desc_len, desc_row;
                    desc_row = label_y(text, 131.0f, g_hud_scale_l10, 0.5f, 1);
                    do {
                        desc_len = strlen(text);
                        text_print_wrapped_default(117, desc_row, 280, 400, 0x80F0F0F0, text, desc_len);
                        index = g_feltzin_challenge_data_l10[2];
                        if (index >= 3)
                            index = 2;
                        color = g_reward_table_first[2][index];
                        if (g_extras_unlocked_flag != 0)
                            color *= 10;
                        sprintf(text_buf, GetLocalizedString(0xF04), color);
                        row = label_y3(text_buf, 242.0f, g_hud_scale_l10, 0.5f, 1);
                    } while (0);
                    len = strlen(text_buf);
                    text_print_wrapped_default(117, row, 280, 400, 0x80F0F0F0, text_buf, len);
                }
                if (g_language_settings[4] == 5) {
                    text_draw_medium(168, screen_coord(g_hud_mode_l10, 294.0f, 3.0f), 0x80F0F0F0, GetLocalizedString(0xE64), -1);
                } else if (g_language_settings[4] == 4) {
                    text_draw_medium(164, screen_coord_gp(g_hud_mode_l10, 294.0f, 3.0f), 0x80F0F0F0, GetLocalizedString(0xE64), -1);
                } else if (g_language_settings[4] == 2) {
                    text_draw_medium(160, screen_coord_gp(g_hud_mode_l10, 294.0f, 3.0f), 0x80F0F0F0, GetLocalizedString(0xE64), -1);
                } else {
                    text_draw_medium(181, screen_coord_gp(g_hud_mode_l10, 294.0f, 3.0f), 0x80F0F0F0, GetLocalizedString(0xE64), -1);
                }
            } else {
                text = GetLocalizedString(0xE98);
                text_draw_centered_large(x, label_y(text, 170.0f, g_hud_scale_l10, 0.5f, 1), 0x80F0F0F0, text, strlen(text));
            }
            break;
        case 3:
            if (g_mission_completion_counts_gp[0] != 0 && g_feltzin_challenge_data_l10[1] != 0 && g_feltzin_challenge_data_l10[2] != 0) {
                s32 index;
    
                {
                    char *title = GetLocalizedString(0xF0A);

                    if (g_pal_region_mode == 4) {
                        y = screen_coord(g_hud_mode_l10, 101.0f, -1.0f);
                        DrawCenteredScaledText(x, y, 0x80F0F0F0, title, strlen(title), 0.75f);
                    } else {
                        y = screen_coord(g_hud_mode_l10, 101.0f, -2.0f);
                        text_draw_centered_medium(x, y, 0x80F0F0F0, title, strlen(title));
                    }
                }
                text = GetLocalizedString(0xF0F);
                {
                    s32 len, row, desc_len, desc_row;
                    desc_row = label_y(text, 131.0f, g_hud_scale_l10, 0.5f, 1);
                    do {
                        desc_len = strlen(text);
                        text_print_wrapped_default(117, desc_row, 280, 400, 0x80F0F0F0, text, desc_len);
                        index = g_feltzin_challenge_data_l10[3];
                        if (index >= 3)
                            index = 2;
                        color = g_reward_table_first[3][index];
                        if (g_extras_unlocked_flag != 0)
                            color *= 10;
                        sprintf(text_buf, GetLocalizedString(0xF04), color);
                        row = label_y3(text_buf, 242.0f, g_hud_scale_l10, 0.5f, 1);
                    } while (0);
                    len = strlen(text_buf);
                    text_print_wrapped_default(117, row, 280, 400, 0x80F0F0F0, text_buf, len);
                }
                if (g_language_settings[4] == 5) {
                    text_draw_medium(168, screen_coord(g_hud_mode_l10, 294.0f, 3.0f), 0x80F0F0F0, GetLocalizedString(0xE64), -1);
                } else if (g_language_settings[4] == 4) {
                    text_draw_medium(164, screen_coord_gp(g_hud_mode_l10, 294.0f, 3.0f), 0x80F0F0F0, GetLocalizedString(0xE64), -1);
                } else if (g_language_settings[4] == 2) {
                    text_draw_medium(160, screen_coord_gp(g_hud_mode_l10, 294.0f, 3.0f), 0x80F0F0F0, GetLocalizedString(0xE64), -1);
                } else {
                    text_draw_medium(181, screen_coord_gp(g_hud_mode_l10, 294.0f, 3.0f), 0x80F0F0F0, GetLocalizedString(0xE64), -1);
                }
            } else {
                text = GetLocalizedString(0xE98);
                text_draw_centered_large(x, label_y(text, 170.0f, g_hud_scale_l10, 0.5f, 1), 0x80F0F0F0, text, strlen(text));
            }
            break;
        }
        text_draw_medium(119, screen_coord(g_hud_mode_l10, 294.0f, 3.0f), 0x80F0F0F0, GetLocalizedString(0xE65), -1);
        text_draw_medium(356, screen_coord(g_hud_mode_l10, 294.0f, 3.0f), 0x80F0F0F0, GetLocalizedString(0xE66), -1);
        if (g_language_settings[4] == 5)
            text_draw_medium(285, screen_coord(g_hud_mode_l10, 294.0f, 3.0f), 0x80F0F0F0, GetLocalizedString(0xE67), -1);
        else
            text_draw_medium(279, screen_coord(g_hud_mode_l10, 294.0f, 3.0f), 0x80F0F0F0, GetLocalizedString(0xE67), -1);
    }
    return 1;
}
