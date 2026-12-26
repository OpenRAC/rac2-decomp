#include "common.h"

/* func_PAL_L10_00429070, the PAL copy of func_L10_004239A0: the same C with PAL's string ids, where the
   last option label's x depends on the language byte D_PAL_001A7C3C (260 for 5, 268 for 4, 256 for 2,
   274 otherwise), each arm drawing the label as USA does. It draws a Hrugis Cloud HUD panel: two
   sprites, the counter line, a wrapped text box, the count line (its own text when the count is zero)
   and two option labels.

   Every sprite and box label y goes through label_y, the HUD label idiom (see its comment). Its
   tests have no effect on the result and leave no instruction, but retail shows them: after each y
   conversion retail ends a block, and the display-mode compare holds the 1 that the next real
   screen_coord mode test reads. The box text goes to func_L05_00303000, which returns the height
   used. */

extern s32 g_screen_width MACRO_ADDR;
extern u8 g_extras_unlocked_flag MACRO_ADDR;
extern u8 *g_hud_sprite_table_base MACRO_ADDR;
extern f32 g_screen_l10_scale;
extern s32 g_screen_layout_mode MACRO_ADDR;
extern s32 g_reward_kind MACRO_ADDR;
extern u8 g_pal_region_mode MACRO_ADDR;
extern s32 g_selected_mission_index __attribute__((sda));
extern s32 g_mission_completion_counts[] SDATA(D_L10_001B1390);
extern s32 g_reward_table_first[][3] SDATA(D_L10_001B1448);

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
    f32 scaled = value * g_screen_l10_scale + 0.5f;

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
    int mode = g_screen_layout_mode;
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

/* Draws the Hrugis Cloud mission reward panel (PAL). */
s32 menu_draw_reward_panel_pal(void) {
    char buf[128];
    f32 center = IntToFloat(g_screen_width) * 0.5f;
    void *sprite;
    char *text;
    s32 x, y, count, index;

    if (g_hud_sprite_table_base != 0) {
        sprite = image_table_find(g_hud_sprite_table_base + 0x8710, 0x45);
        gfx_draw_scaled_object(sprite, center, (f32)label_y(sprite, 200.0f, g_screen_l10_scale, 0.5f, 1), 0x60442D00, 1.0f, 0.0f);
        sprite = image_table_find(g_hud_sprite_table_base + 0x8710, 0x44);
        gfx_draw_scaled_object(sprite, center, (f32)label_y(sprite, 200.0f, g_screen_l10_scale, 0.5f, 1), 0x55F0C070, 1.0f, 0.0f);
        sprintf(buf, GetLocalizedString(0xe97), g_selected_mission_index + 1);
        text = GetLocalizedString(0xeb8);
        x = FloatToInt(center);
        y = screen_coord(g_screen_layout_mode, 46.0f, -2.0f);
        text_draw_centered_medium(x, y, 0x80F0F0F0, text, func_001157AC(text));
        text = GetLocalizedString(0x10e3);
        {
            s32 ty = label_y(text, 131.0f, g_screen_l10_scale, 0.5f, 1);
            text_print_wrapped_default(117, ty, 280, 400, 0x80F0F0F0, (u8 *)text, func_001157AC(text));
        }
        index = g_mission_completion_counts[g_reward_kind] - 1;
        if (index >= 3)
            index = 2;
        count = g_reward_table_first[g_reward_kind][index];
        if (g_extras_unlocked_flag != 0)
            count *= 10;
        text = buf;
        if (count == 0)
            sprintf(buf, GetLocalizedString(0x11FB));
        else
            sprintf(buf, GetLocalizedString(0xeeb), count);
        {
            s32 ty = label_y(text, 210.0f, g_screen_l10_scale, 0.5f, 1);
            text_print_wrapped_default(117, ty, 280, 400, 0x80F0F0F0, (u8 *)text, func_001157AC(text));
        }
        y = screen_coord(g_screen_layout_mode, 294.0f, 3.0f);
        text_draw_medium(117, y, 0x80F0F0F0, GetLocalizedString(0x10e4), -1);
        if (g_pal_region_mode == 5) {
            y = screen_coord(g_screen_layout_mode, 294.0f, 3.0f);
            text_draw_medium(260, y, 0x80F0F0F0, GetLocalizedString(0x10e5), -1);
        } else if (g_pal_region_mode == 4) {
            y = screen_coord(g_screen_layout_mode, 294.0f, 3.0f);
            text_draw_medium(268, y, 0x80F0F0F0, GetLocalizedString(0x10e5), -1);
        } else if (g_pal_region_mode == 2) {
            y = screen_coord(g_screen_layout_mode, 294.0f, 3.0f);
            text_draw_medium(256, y, 0x80F0F0F0, GetLocalizedString(0x10e5), -1);
        } else {
            y = screen_coord(g_screen_layout_mode, 294.0f, 3.0f);
            text_draw_medium(274, y, 0x80F0F0F0, GetLocalizedString(0x10e5), -1);
        }
    }
    return 1;
}
