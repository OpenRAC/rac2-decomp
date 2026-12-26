#include "common.h"
#include "structs/ui_us2.h"

/* func_US2_002D5A44, the v2.00 copy of func_002D4E48. */

extern void SetupGifPaging(s32);
extern void DoGifPaging(void);
extern void text_draw_right_aligned_small(s32, s32, u64, s32, s32);
extern void text_draw_centered_small(s32, s32, u64, s32, s32);
extern char *GetLocalizedString(s32);
extern void gfx_draw_scaled_object_two_axes(s32, s32, f32, f32, f32, f32, f32);
extern void *image_table_find(s32, s32);
extern UiState *g_ui;
extern s32 g_popup_text_offset_y;
extern s32 g_popup_box_y;
extern s32 g_popup_right_text_offset_y;
extern f32 g_menu_alpha_scale;
extern s32 g_popup_box_x __attribute__((sda));
extern s32 g_popup_text_offset_x __attribute__((sda));
extern s32 g_popup_right_text_offset_x __attribute__((sda));

/* Draws a pop-up box from three layered images with a centred text and a right-aligned button hint. (USA v2.00) */
s32 moves_page_draw_us2(void) {
    s32 text_y;
    s32 text_x;
    f32 zero;

    SetupGifPaging(0);
    if (g_ui != 0) {
        zero = 0.0f;
        gfx_draw_scaled_object_two_axes(image_table_find(g_ui->images, 0x96), 0x60442D00, (f32)g_popup_box_x, (f32)g_popup_box_y, 1.0f, g_menu_alpha_scale, zero);
        gfx_draw_scaled_object_two_axes(image_table_find(g_ui->images, 0x97), 0x60241700, (f32)g_popup_box_x, (f32)g_popup_box_y, 1.0f, g_menu_alpha_scale, zero);
        gfx_draw_scaled_object_two_axes(image_table_find(g_ui->images, 0x98), 0x55F0C070, (f32)g_popup_box_x, (f32)g_popup_box_y, 1.0f, g_menu_alpha_scale, zero);
        text_x = g_popup_box_x;
        text_x = text_x + g_popup_text_offset_x;
        text_y = g_popup_box_y;
        text_y = text_y + g_popup_text_offset_y;
        text_draw_centered_small(text_x, text_y, (u64)0x80F0F0F0, GetLocalizedString(0x2BF8), -1);
        text_x = g_popup_box_x;
        text_x = text_x + g_popup_right_text_offset_x;
        text_y = g_popup_box_y;
        text_y = text_y + g_popup_right_text_offset_y;
        text_draw_right_aligned_small(text_x, text_y, (u64)0x80F0F0F0, GetLocalizedString(0x2BE5), -1);
    }
    DoGifPaging();
    return 0;
}
