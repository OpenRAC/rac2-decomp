#include "common.h"
#include "enums/text_id_kr.h"
#include "structs/map_overlay.h"
#include "structs/gs_packet.h"
#include "game/render.h"
#include "game/text.h"
#include "game/gameplay.h"
#include "structs/render/mission_list_draw.h"

extern u64 GetEffectTextureDescriptor_kr(int);
extern int g_pause_menu_busy_flag __attribute__((sda));
extern int g_menu_flag_b __attribute__((sda));
extern MapOverlay g_map_overlay_state;
extern void SetupGifPaging(int);
extern int menu_list_active_entries_kr(int *, int *, int *, int);

/* Draws a scrolling list of checkable entries, one checkbox per row, highlighting the selected one. */
extern unsigned char g_font_glyphs_small[];
extern void text_draw_window_with_texture_kr(TextBox *box, u64 color, unsigned char *text, int length, float scale, u64 texture, unsigned char *glyphs);

int mission_list_draw_kr(Menu *menu)
{
    TextBox text_box, initial_box;
    int checked_mask;
    int x, y, count, i, selected, color, rows, iconY;
    int iconX, iconTop, limit;
    int *text_ids;
    unsigned char *text;
    MapOverlay *map_state;

    checked_mask = 0;
    y = 4;
    x = 4;
    SetupGifPaging(0);
    text_ids = (int *)0x70000000;
    count = menu_list_active_entries_kr(text_ids, &checked_mask, 0, 0);
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX);
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(16));
    if (!g_pause_menu_busy_flag) {
        x = menu->x;
        y = menu->y;
    }
    text_draw_small(x, y, 0x80FFA888, (signed char *)GetLocalizedString(TEXT_MISSIONS), -1);
    y += 20;
    memset(&initial_box, 0, 24);
    initial_box.bottom = menu->height;
    initial_box.right = menu->width;
    initial_box.line = 19;
    initial_box.top = y;
    initial_box.left = x;
    text_box = initial_box;
    if (g_menu_flag_b)
        gfx_draw_rounded_box(y, menu->height, x, menu->width, 64, 0x202020);
    for (i = 0; i < count; i++) {
        iconX = x + 4;
        iconY = y + 11;
        map_state = &g_map_overlay_state;
        selected = menu->selected[map_state->level] == i;
        color = selected ? 0x8020FFFF : 0x80FFA888;
        if (selected)
            gfx_disable_screen_flag();
        text_box.x = x + 16;
        text_box.y = y - menu->scroll;
        text = GetLocalizedString(text_ids[i]);
        text_draw_window_with_texture_kr(&text_box, color, text, -1, 0.8f, GetEffectTextureDescriptor_kr(1), g_font_glyphs_small);
        if (selected) {
            if ((s16)text_box.y < (limit = (s16)text_box.top + 4))
                menu->scroll -= 4;
            if ((s16)text_box.bottom - (s16)text_box.height - 4 < (s16)text_box.y)
                menu->scroll += 4;
            gfx_enable_screen_flag();
        }
        rows = (s16)text_box.height / (s16)text_box.line;
        if (rows == 2)
            iconY += 6;
        iconTop = iconY - menu->scroll;
        if ((s16)text_box.top + 4 <= iconTop && iconTop <= (s16)text_box.bottom - 4)
            DrawMenuCheckBox(iconX + 5, iconTop, (checked_mask >> i) & 1);
        y += rows * 19;
    }
    DoGifPaging();
    return 2;
}
