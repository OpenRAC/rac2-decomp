#include "common.h"
#include "enums/text_id_pal.h"

#include "structs/pad.h"
#include "structs/ui_pal.h"
extern s32 g_scroll_list_repeat_timer __attribute__((sda));
extern s32 g_paged_screen_title_y __attribute__((sda));
extern UiState *g_ui;
extern s32 g_screen_width;
extern f32 g_menu_alpha_scale;
void SetupGifPaging(s32);
void DoGifPaging(void);
void text_draw_right_aligned_small(s32, s32, u64, s32, s32);
s32 text_draw_centered_small(s32, s32, u64, s32, s32);
char *GetLocalizedString(s32);
s32 color_ping_pong(s32, s32, s32, s32, s32);
void gfx_draw_scaled_object_two_axes(s32, s32, f32, f32, f32, f32, f32);
void *image_table_find(s32, s32);
void text_draw_small(s32, s32, u64, s32, s32);

/* Draws a paged menu screen with a title, left and right page arrows (shown only when there is a page to go to) and the back and select hints. (PAL) */
s32 endorsements_page_draw_pal(void) {
    s32 arrow_color;
    s32 highlight_color;
    f32 depth;

    SetupGifPaging(0);
    depth = 0.0f;
    gfx_draw_scaled_object_two_axes(image_table_find(g_ui->images, 0xE5), 0x60442D00, (f32) (g_screen_width / 2), (f32) g_paged_screen_title_y, 1.0f, g_menu_alpha_scale, depth);
    gfx_draw_scaled_object_two_axes(image_table_find(g_ui->images, 0xE4), 0x55F0C070, (f32) (g_screen_width / 2), (f32) g_paged_screen_title_y, 1.0f, g_menu_alpha_scale, depth);
    highlight_color = color_ping_pong(0x60241700, 0x55F0C070, 0x19, 0, 0);
    if (g_scroll_list_repeat_timer > 0) {
        arrow_color = 0x80F0F0F0;
        if (!(g_pad_state.held_unmasked & PAD_LEFT)) {
            arrow_color = highlight_color;
        }
        gfx_draw_scaled_object_two_axes(image_table_find(g_ui->images, 0x4B), arrow_color, 216.0f, 373.0f, 1.0f, g_menu_alpha_scale * 0.8f, depth);
        text_draw_small(0x40, 0x171, 0x80F0F0F0, GetLocalizedString(TEXT_PREV), -1);
    }
    if (g_scroll_list_repeat_timer < 6) {
        arrow_color = 0x80F0F0F0;
        if (!(g_pad_state.held_unmasked & PAD_RIGHT)) {
            arrow_color = highlight_color;
        }
        gfx_draw_scaled_object_two_axes(image_table_find(g_ui->images, 0x4A), arrow_color, 295.0f, 373.0f, 1.0f, g_menu_alpha_scale * 0.8f, depth);
        text_draw_right_aligned_small(0x1C1, 0x171, 0x80F0F0F0, GetLocalizedString(TEXT_NEXT), -1);
    }
    text_draw_centered_small(g_screen_width / 2, 0x1D, 0x80F0F0F0, GetLocalizedString(TEXT_ENDORSEMENT_DEALS), -1);
    text_draw_centered_small(g_screen_width / 2, 0x173, 0x80F0F0F0, GetLocalizedString(TEXT_EXIT), -1);
    DoGifPaging();
    return 0;
}
