#include "common.h"
#include "enums/text_id_jp.h"
#include "structs/ui_kr.h"
#include "game/text.h"
#include "game/gameplay.h"
#include "game/render.h"

/* moves_page_draw_jp, the Japanese copy of moves_page_draw: the same C, where gfx_draw_scaled_object becomes the
   seven-argument gfx_draw_scaled_object_two_axes (1.0f added, 0.0f in a local), and strings 0x2D62, 0x2D4F become
   0xB73, 0xB60. Built with the flags of gfx_draw_scaled_object_two_axes's other callers in menu_draw_extras_page_list.c: without
   -fno-expensive-optimizations, 1.0f stays in $f21 across the calls instead of being reloaded. */
extern UiState *g_ui[] __attribute__((sda));
extern int g_popup_text_offset_x __attribute__((sda));
extern int g_popup_text_offset_y;
extern int g_popup_box_x __attribute__((sda));
extern int g_popup_box_y;
extern int g_popup_right_text_offset_x __attribute__((sda));
extern int g_popup_right_text_offset_y;
extern float g_menu_alpha_scale;
extern void SetupGifPaging(long);

int moves_page_draw_jp(void)
{
    float z;

    SetupGifPaging(0);
    if (g_ui[0] != 0) {
        z = 0.0f;
        gfx_draw_scaled_object_two_axes(image_table_find(g_ui[0]->images, 0x96), 0x60442D00,
                      (float)g_popup_box_x, (float)g_popup_box_y, 1.0f, g_menu_alpha_scale, z);
        gfx_draw_scaled_object_two_axes(image_table_find(g_ui[0]->images, 0x97), 0x60241700,
                      (float)g_popup_box_x, (float)g_popup_box_y, 1.0f, g_menu_alpha_scale, z);
        gfx_draw_scaled_object_two_axes(image_table_find(g_ui[0]->images, 0x98), 0x55F0C070,
                      (float)g_popup_box_x, (float)g_popup_box_y, 1.0f, g_menu_alpha_scale, z);
        text_draw_centered_small(g_popup_box_x + g_popup_text_offset_x, g_popup_box_y + g_popup_text_offset_y, 0x80F0F0F0,
                      GetLocalizedString(TEXT_MOVES), -1);
        text_draw_right_aligned_small(g_popup_box_x + g_popup_right_text_offset_x, g_popup_box_y + g_popup_right_text_offset_y, 0x80F0F0F0,
                      GetLocalizedString(TEXT_EXIT), -1);
    }
    DoGifPaging();
    return 0;
}
