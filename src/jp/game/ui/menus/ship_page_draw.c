#include "common.h"
#include "enums/text_id_jp.h"
#include "structs/ui_kr.h"
#include "game/text.h"
#include "game/render.h"
#include "game/ui.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "structs/menu.h"
#include "globals/preview_choices.h"

extern int text_draw_centered_small_jp(int, int y, u64 style, void *text, int length);

typedef struct { unsigned char bytes[16]; } MenuCorners;

extern MenuSystem g_menu_system;
extern PreviewChoices g_preview_choices[];
extern unsigned int g_ship_parts_shown[] __attribute__((sda));
extern int g_preview_selection __attribute__((sda));
extern int g_ui_screen_height_param __attribute__((sda));
extern int g_screen_width[] __attribute__((sda)), g_screen_height[] __attribute__((sda));
extern float g_ui_float_params[] __attribute__((sda));
extern MenuCorners g_options_menu_corners;
extern char g_str_scaled_object_format[];
extern UiState *g_ui[] __attribute__((sda));
extern int sprintf(char *, char *, ...);
extern void draw_preview_choice_icon_jp(int, int);
extern void SetupGifPaging(int);

static __inline__ void draw_logo(int id, int color, float zero)
{
    gfx_draw_scaled_object_two_axes(image_table_find(g_ui[0]->images, id), color, (float)(g_screen_width[0] / 2), (float)(g_ui_screen_height_param / 2), 1.0f, g_ui_float_params[0], zero);
}

int ship_page_draw_jp(void)
{
    MenuCorners corners = g_options_menu_corners;
    char text[32];
    int color = color_ping_pong(0x60241700, 0x55F0C070, 30, 0, 0);
    int x, index, i;
    char *fmt;
    float z;

    z = 0.0f;
    SetupGifPaging(0);
    draw_logo(0xD0, 0x60442D00, z);
    draw_logo(0xD1, 0x60241700, z);
    draw_logo(0xD2, 0x55F0C070, z);
    draw_logo(0xD3, 0x55F0C070, z);
    AppendScreenRectPacket(228, 326, 230, 387, color, 0);
    AppendScreenRectPacket(286, 326, 288, 387, color, 0);
    AppendScreenRectPacket(228, 325, 288, 327, color, 0);
    AppendScreenRectPacket(228, 386, 288, 388, color, 0);
    hud_draw_sprite_gradient(GetIconFrame(0xEAA8, 0), 16, 36, 192, 96, &corners);
    hud_draw_sprite_gradient(GetIconFrame(0xEAA8, 0), 400, 36, -192, 96, &corners);
    hud_draw_sprite_gradient(GetIconFrame(0xEAA8, 0), 16, 228, 192, -96, &corners);
    hud_draw_sprite_gradient(GetIconFrame(0xEAA8, 0), 400, 228, -192, -96, &corners);
    hud_draw_sprite(GetIconFrame(0xEAA8, 1), 402, 50, 89, 115, 64);
    text_draw_centered_small_jp(445, 116, 0x80F0F0F0ULL, GetLocalizedString(TEXT_ROTATE), -1);
    text_draw_centered_small_jp(445, 134, 0x80F0F0F0ULL, GetLocalizedString(TEXT_SHIP), -1);
    fmt = g_str_scaled_object_format;
    sprintf(text, fmt, GetLocalizedString(TEXT_SHIP));
    text_draw_centered_small(159, 18, 0x80F0F0F0ULL, text, -1);
    text_draw_centered_small(445, 187, 0x80F0F0F0ULL, GetLocalizedString(TEXT_EXIT), -1);
    x = 235;
    for (i = 0; i < 12; i++) {
        index = g_preview_selection - i;
        if (index >= 0 && index < 12) {
            while (index >= 0) {
                if ((g_ship_parts_shown[0] & g_preview_choices[index].selection_mask) == g_preview_choices[index].required_bits)
                    break;
                index--;
                i++;
            }
            if (index < 0)
                continue;
            draw_preview_choice_icon_jp(index, x);
        }
        x -= 56;
    }
    x = 291;
    for (i = 1; i < 12; i++) {
        index = g_preview_selection + i;
        if (index >= 0 && index < 12) {
            while (index < 12) {
                if ((g_ship_parts_shown[0] & g_preview_choices[index].selection_mask) == g_preview_choices[index].required_bits)
                    break;
                index++;
                i++;
            }
            if (index >= 12)
                continue;
            draw_preview_choice_icon_jp(index, x);
        }
        x += 56;
    }
    DoGifPaging();
    VU1_setScissor(30, 385, 50, 213);
    DrawMobysSetup();
    mem_fill_scratch_area();
    mem_save_scratch_area();
    tex_upload_object_textures(g_menu_system.preview_parts, g_menu_system.preview_part_count);
    mem_restore_scratch_area();
    tex_run_upload_and_setup();
    SetupGifPaging(0);
    render_environment_mapped_object(g_menu_system.preview_parts);
    DoGifPaging();
    VU1_setScissor(0, g_screen_width[0] - 1, 0, g_screen_height[0] - 1);
    return 0;
}
