#include "common.h"
#include "structs/gs_packet.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "structs/menu.h"
/* Menu list draw: one text row per entry with selection colours, check boxes and an
   optional second line. Rows are reread through the list base each time; the
   check-box globals are macro-addressed. */
typedef struct { short fields[12]; } MenuTextRectangle;
extern char *g_active_menu_object;
extern char g_font_glyphs_small[], g_font_glyphs_large[], g_font_glyphs_medium[];
extern unsigned char g_item_enabled_flags[] MACRO_ADDR, g_language MACRO_ADDR;
extern void SetupGifPaging(int);


/* Draws a menu's text list, one row per entry plus an optional second line, highlighting and
   scrolling to the selected row and drawing check boxes when the menu flags ask for them.
   Returns 1 once after flag 0x8000 (which it then clears), otherwise 2. */
int menu_list_draw(MenuList *menu)
{
    MenuTextRectangle rectangle, initial;
    short *row;
    int height = 12, texture = 1, lineHeight, spacing, top;
    int count, index, selected, enabled, text;
    int active = *(char **)(g_active_menu_object + 0xE8) == menu;
    char *font = g_font_glyphs_small;
    unsigned long textureWord;
    int colour;
    if (menu->flags & 4) { height = 14; font = g_font_glyphs_large; texture = 3; }
    if (menu->flags & 8) { height = 11; font = g_font_glyphs_medium; texture = 2; }
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX);
    lineHeight = height + 2;
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(4) | GS_DEPTH_OFF);
    SetupGifPaging(0);
    row = *(short **)(&menu->items);
    count = 0;
    while (row[0]) { row += 6; count++; }
    if (menu->flags & 16) spacing = height + 3;
    else spacing = menu->screen.height / (count + 1);
    top = spacing - height / 2;
    memset(&initial, 0, 24);
    initial.fields[0] = 4;
    initial.fields[1] = menu->screen.height - 4;
    initial.fields[3] = menu->screen.width - 2;
    initial.fields[5] = top - menu->scroll;
    initial.fields[8] = lineHeight;
    rectangle = initial;
    textureWord = GetEffectTextureDescriptor(texture);
    for (index = 0; (*(short **)(&menu->items))[index * 6]; index++) {
        selected = active && menu->selected == index;
        enabled = (*(short **)(&menu->items))[index * 6 + 1] != 0;
        if (menu->flags & 2) colour = (int)0x80F0F0F0u;
        else if (selected) colour = enabled ? (int)0x8020FFFFu : (int)0x80006060u;
        else colour = enabled ? (int)0x80F0F0F0u : (int)0x80303030u;
        if (!(menu->flags & 0x10000) && selected && rectangle.fields[5] < 4)
            menu->scroll -= 4;
        text = GetLocalizedString((*(short **)(&menu->items))[index * 6]);
        rectangle.fields[4] = (menu->flags & 0xA00) ? 32 : 4;
        if (menu->flags & 0x400) {
            rectangle.fields[9] = 1;
            rectangle.fields[4] = menu->screen.width >> 1;
        }
        if (selected) gfx_disable_screen_flag();
        FontPrintWindow(rectangle.fields, colour, text, -1, textureWord, font);
        if (selected) gfx_enable_screen_flag();
        if (menu->flags & 0x200)
            DrawMenuCheckBox(15, rectangle.fields[5] + 9, g_item_enabled_flags[index] != 0);
        if (menu->flags & 0x800)
            DrawMenuCheckBox(15, rectangle.fields[5] + 9, g_language == *(int *)(*(short **)(&menu->items) + index * 6 + 2));
        rectangle.fields[5] += rectangle.fields[7];
        if ((*(short **)(&menu->items))[index * 6 + 4]) {
            text = GetLocalizedString((*(short **)(&menu->items))[index * 6 + 4]);
            rectangle.fields[4] = 20;
            if (menu->flags & 0x20) {
                int x, y;
                rectangle.fields[4] = menu->screen.width >> 1;
                x = rectangle.fields[2] + rectangle.fields[4];
                y = rectangle.fields[0] + rectangle.fields[5] + 2;
                gfx_draw_screen_line(x - 8, y, x + 8, y, (colour & 0xFFFFFF) | 0x50000000, 0);
                rectangle.fields[5] += 6;
            }
            FontPrintWindow(rectangle.fields, colour, text, -1, textureWord, font);
            rectangle.fields[5] += spacing;
        }
        rectangle.fields[5] += rectangle.fields[7] + 2;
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
