#include "common.h"

/* func_PAL_L05_004259FC: the PAL copy of v2.00's func_US2_L05_00421F7C
 * (src/us2/levels/05_feltzin_system/hud_draw_feltzin_mission_reward.c), the Feltzin System copy of the HUD panel
 * routine that func_US2_L15_00431C88 draws for Gorn. The same C, with PAL's text ids. See
 * func_US2_L15_00431C88 for the label_y idiom; the data names are those of the v2.00 file. */

extern s32 g_screen_width MACRO_ADDR;
extern u8 g_extras_unlocked_flag MACRO_ADDR;
extern u8 g_language MACRO_ADDR;
extern u8 *g_feltzin_mission_data MACRO_ADDR;
extern f32 g_screen_l05_scale;
extern s32 g_label_mode MACRO_ADDR;
extern s32 g_feltzin_mission MACRO_ADDR;
extern s32 g_feltzin_selected_entry __attribute__((sda));
extern s32 g_feltzin_challenge_data[] SDATA(D_L05_001B1350);
extern s32 g_feltzin_reward_table[][3] SDATA(D_L05_001B13F8);

extern f32 IntToFloat(s32);
extern s32 FloatToInt(f32);
extern void *image_table_find(void *, s32);
extern void gfx_draw_scaled_object(void *, f32, f32, s32, f32, f32);
extern char *GetLocalizedString(s32);
extern s32 sprintf(char *, char *, ...);
extern s32 func_001157AC(char *);
extern s32 text_draw_centered_medium(s32, s32, u64, char *, s32);
extern s32 text_print_wrapped_default(s32, s32, s32, s32, u64, u8 *, s32);
extern void text_draw_medium(s32, s32, u64, char *, s32);

/* The shape of scaled_screen_coord in src/game/ui/menus/old_options_page_draw.c, with this level's display scale. */
static __inline__ s32 screen_coord(s32 mode, f32 value, f32 offset)
{
    f32 scaled = value * g_screen_l05_scale + 0.5f;

    if (mode == 1)
        return (s32)(scaled + offset);
    return (s32)scaled;
}

/* label_y, the HUD label idiom for text and sprite label y coordinates (accepted 7 November 2026; one
   shared definition, `active` the literal 1 at every call). Its tests do not change the result: flow
   deletes their stores and jump2 their jumps, but only after allocation and both scheduling passes,
   which see the block they end. */
static __inline__ int label_y(void *handle, float value, float scale, float half, int active)
{
    int mode = g_label_mode;
    float scaled = value * scale + half;
    int result = (int)scaled;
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

s32 hud_draw_feltzin_mission_reward_pal(void) {
    char buf[128];
    f32 center = IntToFloat(g_screen_width) * 0.5f;
    void *sprite;
    char *text;
    s32 center_x, text_y, count, index;

    if (g_feltzin_mission_data != 0) {
        sprite = image_table_find(g_feltzin_mission_data + 0x8710, 0x45);
        gfx_draw_scaled_object(sprite, center, (f32)label_y(sprite, 200.0f, g_screen_l05_scale, 0.5f, 1), 0x60442D00, 1.0f, 0.0f);
        sprite = image_table_find(g_feltzin_mission_data + 0x8710, 0x44);
        gfx_draw_scaled_object(sprite, center, (f32)label_y(sprite, 200.0f, g_screen_l05_scale, 0.5f, 1), 0x55F0C070, 1.0f, 0.0f);
        sprintf(buf, GetLocalizedString(0xE97), g_feltzin_selected_entry + 1);
        text = GetLocalizedString(0xEB8);
        center_x = FloatToInt(center);
        text_y = screen_coord(g_label_mode, 46.0f, -2.0f);
        text_draw_centered_medium(center_x, text_y, 0x80F0F0F0, text, func_001157AC(text));
        text = GetLocalizedString(0x10E3);
        {
            s32 wrap_y = label_y(text, 131.0f, g_screen_l05_scale, 0.5f, 1);
            text_print_wrapped_default(117, wrap_y, 280, 400, 0x80F0F0F0, (u8 *)text, func_001157AC(text));
        }
        index = g_feltzin_challenge_data[g_feltzin_mission] - 1;
        if (index >= 3)
            index = 2;
        count = g_feltzin_reward_table[g_feltzin_mission][index];
        if (g_extras_unlocked_flag != 0)
            count *= 10;
        text = buf;
        if (count == 0)
            sprintf(buf, GetLocalizedString(0x11F5));
        else
            sprintf(buf, GetLocalizedString(0xEEB), count);
        {
            s32 wrap_y = label_y(text, 210.0f, g_screen_l05_scale, 0.5f, 1);
            text_print_wrapped_default(117, wrap_y, 280, 400, 0x80F0F0F0, (u8 *)text, func_001157AC(text));
        }
        text_y = screen_coord(g_label_mode, 294.0f, 3.0f);
        text_draw_medium(117, text_y, 0x80F0F0F0, GetLocalizedString(0x10E4), -1);
        if (g_language == 5) {
            text_y = screen_coord(g_label_mode, 294.0f, 3.0f);
            text_draw_medium(260, text_y, 0x80F0F0F0, GetLocalizedString(0x10E5), -1);
        } else if (g_language == 4) {
            text_y = screen_coord(g_label_mode, 294.0f, 3.0f);
            text_draw_medium(268, text_y, 0x80F0F0F0, GetLocalizedString(0x10E5), -1);
        } else if (g_language == 2) {
            text_y = screen_coord(g_label_mode, 294.0f, 3.0f);
            text_draw_medium(256, text_y, 0x80F0F0F0, GetLocalizedString(0x10E5), -1);
        } else {
            text_y = screen_coord(g_label_mode, 294.0f, 3.0f);
            text_draw_medium(274, text_y, 0x80F0F0F0, GetLocalizedString(0x10E5), -1);
        }
    }
    return 1;
}
