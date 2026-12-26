#include "common.h"
#include "structs/gs_packet.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "structs/menu.h"

typedef struct { short fields[12]; } MenuTextRectangle;
extern char *g_active_menu_object;
extern char g_font_glyphs_small[], g_font_glyphs_large[], g_font_glyphs_medium[];
extern unsigned char g_item_enabled_flags[] MACRO_ADDR, g_language MACRO_ADDR;
extern void SetupGifPaging(int);


/* Draws a list of menu rows with the highlighted row in a different color. */
int menu_plain_list_draw_us2(MenuList *menu)
{
    MenuTextRectangle rectangle, initial;
    short *row;
    int height, texture = 1, line_height, spacing, top;
    int count, index, selected, enabled, text;
    int active = *(char **)(g_active_menu_object + 0xE8) == menu;
    char *font = g_font_glyphs_small;
    unsigned long texture_word;
    int colour;
    height = (menu->flags & 0x40000) ? 16 : 12;
    if (menu->flags & 4) {
        height = (menu->flags & 0x40000) ? 18 : 14;
        font = g_font_glyphs_large; texture = 3;
    }
    if (menu->flags & 8) {
        height = (menu->flags & 0x40000) ? 14 : 10;
        font = g_font_glyphs_medium; texture = 2;
    }
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX);
    line_height = height + 2;
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(4) | GS_DEPTH_OFF);
    SetupGifPaging(0);
    row = *(short **)(&menu->items);
    count = 0;
    while (row[0]) { row += 6; count++; }
    if (menu->flags & 16) spacing = height + 3;
    else spacing = menu->screen.height / (count + 1);
    top = spacing - height / 2 + menu->screen.y;
    memset(&initial, 0, 24);
    initial.fields[0] = menu->screen.y + 4;
    initial.fields[2] = menu->screen.x;
    initial.fields[1] = (long)(menu->screen.y - 4) + menu->screen.height;
    initial.fields[3] = menu->screen.x + menu->screen.width - 2;
    initial.fields[5] = top - menu->scroll;
    initial.fields[8] = line_height;
    rectangle = initial;
    texture_word = GetEffectTextureDescriptor(texture);
    for (index = 0; (*(short **)(&menu->items))[index * 6]; index++) {
        selected = active && menu->selected == index;
        enabled = (*(short **)(&menu->items))[index * 6 + 1] != 0;
        if (menu->flags & 2) colour = (int)0x80F0F0F0u;
        else if (selected) colour = enabled ? (int)0x8020FFFFu : (int)0x80006060u;
        else colour = enabled ? (int)0x80F0F0F0u : (int)0x80303030u;
        if (!(menu->flags & 0x10000) && selected && rectangle.fields[5] < rectangle.fields[0])
            menu->scroll -= 4;
        text = GetLocalizedString((*(short **)(&menu->items))[index * 6]);
        rectangle.fields[4] = (menu->flags & 0xA00) ? 32 : 4;
        if (menu->flags & 0x400) {
            rectangle.fields[9] = 1;
            rectangle.fields[4] = menu->screen.width >> 1;
        }
        if (selected) gfx_disable_screen_flag();
        FontPrintWindow(rectangle.fields, colour, text, -1, texture_word, font);
        if (selected) gfx_enable_screen_flag();
        if (menu->flags & 0x200)
            DrawMenuCheckBox(15, rectangle.fields[5] + 9, g_item_enabled_flags[index] != 0);
        if (menu->flags & 0x800)
            DrawMenuCheckBox(15, rectangle.fields[5] + 9, g_language == *(int *)(*(short **)(&menu->items) + index * 6 + 2));
        rectangle.fields[5] += rectangle.fields[7];
        if ((*(short **)(&menu->items))[index * 6 + 4]) {
            text = GetLocalizedString((*(short **)(&menu->items))[index * 6 + 4]);
            rectangle.fields[4] = 20;
            FontPrintWindow(rectangle.fields, colour, text, -1, texture_word, font);
            rectangle.fields[5] += spacing;
        }
        if (!(menu->flags & 0x80000))
            rectangle.fields[5] += 8;
        if (!(menu->flags & 0x10000) && selected) {
            int bottom = rectangle.fields[5] + rectangle.fields[7];
            if (bottom > rectangle.fields[1]) {
                if (menu->flags & 0x8000)
                    menu->scroll += bottom - rectangle.fields[1];
                else menu->scroll += 4;
            }
        }
    }
    DoGifPaging();
    if (menu->flags & 0x8000) {
        menu->flags ^= 0x8000;
        return 1;
    }
    return 2;
}
