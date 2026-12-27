#include "common.h"
#include "enums/text_id_us2.h"
#include "structs/ui_us2.h"
#include "game/render.h"
#include "game/gameplay.h"


/* controls_help_page_draw_us2, the v2.00 copy of controls_help_page_draw. */
extern void SetupGifPaging(s32);
extern void text_draw_centered_small(s32, s32, u64, s32, s32);
extern char *GetLocalizedString(s32);
extern void *image_table_find(s32, s32);
extern UiState *g_ui;
extern s32 g_popup_simple_offset_a;
extern s32 g_popup_simple_y;
extern s32 g_popup_simple_offset_b;
extern f32 g_menu_alpha_scale;
extern s32 g_001ABAB0 __attribute__((sda));
extern s32 g_001ABAA8 __attribute__((sda));
extern s32 g_001ABAB8 __attribute__((sda));
extern f32 g_001ABAC0 __attribute__((sda));

/* Draws a simple pop-up box from three layered images with two centred texts. (USA v2.00) */
s32 controls_help_page_draw_us2(void) {
    s32 y_pos;
    s32 x_pos;

    SetupGifPaging(0);
    if (g_ui != 0) {
        gfx_draw_scaled_object_two_axes(image_table_find(g_ui->images, 0x8B), 0x60442D00, (f32)g_001ABAB0, (f32)g_popup_simple_y, 1.0f, g_menu_alpha_scale, g_001ABAC0);
        gfx_draw_scaled_object_two_axes(image_table_find(g_ui->images, 0x8C), 0x55F0C070, (f32)g_001ABAB0, (f32)g_popup_simple_y, 1.0f, g_menu_alpha_scale, g_001ABAC0);
        gfx_draw_scaled_object_two_axes(image_table_find(g_ui->images, 0x8D), 0x80FFDE8D, (f32)g_001ABAB0, (f32)g_popup_simple_y, 1.0f, g_menu_alpha_scale, 0.0f);
        x_pos = g_001ABAB0;
        x_pos = x_pos + g_001ABAA8;
        y_pos = g_popup_simple_y;
        y_pos = y_pos + g_popup_simple_offset_a;
        text_draw_centered_small(x_pos, y_pos, (u64)0x80F0F0F0, GetLocalizedString(TEXT_CONTROLS), -1);
        x_pos = g_001ABAB0;
        x_pos = x_pos + g_001ABAB8;
        y_pos = g_popup_simple_y;
        y_pos = y_pos + g_popup_simple_offset_b;
        text_draw_centered_small(x_pos, y_pos, (u64)0x80F0F0F0, GetLocalizedString(TEXT_EXIT), -1);
    }
    DoGifPaging();
    return 0;
}
