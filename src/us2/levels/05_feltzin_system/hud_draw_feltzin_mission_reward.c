#include "common.h"

/* func_US2_L05_00421F7C: the Feltzin System copy of the v2.00 HUD panel routine that
   func_US2_L15_00431C88 (src/us2/levels/15_gorn/gorn_reward_panel_draw.c) and func_US2_L10_004254C8 draw for
   their levels: the same C, with this level's data and 0x11F5 as the zero-count text id. See
   func_US2_L15_00431C88 for the label_y idiom.

   Level 05's names are its USA v1.01 addresses. D_L05_001A904C, D_L05_001B2D80/2D84 and D_L05_001B1350
   are read at the same places by carried level 05 code in both releases. D_L05_001B13EC, D_L05_001B13F8
   and D_L05_001B3578 (v2.00 0x001B138C, 0x001B1398, 0x001B34F8) have no carried use; their names
   follow the shift of their neighbours in level 05 (+0x60 around 0x001B1390, +0x80 around 0x001B34F0). */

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

s32 hud_draw_feltzin_mission_reward_us2(void) {
    char buf[128];
    f32 center = IntToFloat(g_screen_width) * 0.5f;
    void *sprite;
    char *text;
    s32 x, y, count, index;

    if (g_feltzin_mission_data != 0) {
        sprite = image_table_find(g_feltzin_mission_data + 0x8710, 0x45);
        gfx_draw_scaled_object(sprite, center, (f32)label_y(sprite, 200.0f, g_screen_l05_scale, 0.5f, 1), 0x60442D00, 1.0f, 0.0f);
        sprite = image_table_find(g_feltzin_mission_data + 0x8710, 0x44);
        gfx_draw_scaled_object(sprite, center, (f32)label_y(sprite, 200.0f, g_screen_l05_scale, 0.5f, 1), 0x55F0C070, 1.0f, 0.0f);
        sprintf(buf, GetLocalizedString(0x2e08), g_feltzin_selected_entry + 1);
        text = GetLocalizedString(0x2e29);
        x = FloatToInt(center);
        y = screen_coord(g_label_mode, 46.0f, -2.0f);
        text_draw_centered_medium(x, y, 0x80F0F0F0, text, func_001157AC(text));
        text = GetLocalizedString(0x3061);
        {
            s32 ty = label_y(text, 131.0f, g_screen_l05_scale, 0.5f, 1);
            text_print_wrapped_default(117, ty, 280, 400, 0x80F0F0F0, (u8 *)text, func_001157AC(text));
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
            sprintf(buf, GetLocalizedString(0x2e5c), count);
        {
            s32 ty = label_y(text, 210.0f, g_screen_l05_scale, 0.5f, 1);
            text_print_wrapped_default(117, ty, 280, 400, 0x80F0F0F0, (u8 *)text, func_001157AC(text));
        }
        y = screen_coord(g_label_mode, 294.0f, 3.0f);
        text_draw_medium(117, y, 0x80F0F0F0, GetLocalizedString(0x3062), -1);
        if (g_language == 5) {
            y = screen_coord(g_label_mode, 294.0f, 3.0f);
            text_draw_medium(260, y, 0x80F0F0F0, GetLocalizedString(0x3063), -1);
        } else if (g_language == 4) {
            y = screen_coord(g_label_mode, 294.0f, 3.0f);
            text_draw_medium(268, y, 0x80F0F0F0, GetLocalizedString(0x3063), -1);
        } else if (g_language == 2) {
            y = screen_coord(g_label_mode, 294.0f, 3.0f);
            text_draw_medium(256, y, 0x80F0F0F0, GetLocalizedString(0x3063), -1);
        } else {
            y = screen_coord(g_label_mode, 294.0f, 3.0f);
            text_draw_medium(274, y, 0x80F0F0F0, GetLocalizedString(0x3063), -1);
        }
    }
    return 1;
}
