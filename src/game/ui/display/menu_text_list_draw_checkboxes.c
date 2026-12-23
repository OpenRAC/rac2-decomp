#include "names.h"
/* Menu list draw: one text row per entry with selection colours, check boxes and an
   optional second line. Rows are reread through the list base each time; the
   check-box globals are macro-addressed. */
#include "common.h"
typedef struct { short fields[12]; } MenuTextRectangle;
extern char *g_active_menu_object;
extern char g_font_glyphs_small[], g_font_glyphs_large[], g_font_glyphs_medium[];
extern unsigned char g_item_enabled_flags[] MACRO_ADDR, g_language MACRO_ADDR;
extern void VU1_addGSregister(unsigned int, unsigned long long);
extern void SetupGifPaging(int);
extern void *memset(void *, int, int);
extern unsigned long GetEffectTextureDescriptor(int);
extern char *GetLocalizedString(int);
extern void gfx_disable_screen_flag(void), gfx_enable_screen_flag(void), DoGifPaging(void);
extern void FontPrintWindow(short *, unsigned long, int, int, unsigned long, char *);
extern void DrawMenuCheckBox(int, int, int);
extern void gfx_draw_screen_line(int, int, int, int, int, int);


/* Draws a menu's text list, one row per entry plus an optional second line, highlighting and
   scrolling to the selected row and drawing check boxes when the menu flags ask for them.
   Returns 1 once after flag 0x8000 (which it then clears), otherwise 2. */
int menu_text_list_draw_checkboxes(char *menu)
{
    MenuTextRectangle rectangle, initial;
    short *row;
    int height = 12, texture = 1, lineHeight, spacing, top;
    int count, index, selected, enabled, text;
    int active = *(char **)(g_active_menu_object + 0xE8) == menu;
    char *font = g_font_glyphs_small;
    unsigned long textureWord;
    int colour;
    if (*(int *)(menu + 0x30) & 4) { height = 14; font = g_font_glyphs_large; texture = 3; }
    if (*(int *)(menu + 0x30) & 8) { height = 11; font = g_font_glyphs_medium; texture = 2; }
    VU1_addGSregister(66, 68);
    lineHeight = height + 2;
    VU1_addGSregister(71, 0x2004B);
    SetupGifPaging(0);
    row = *(short **)(menu + 0x34);
    count = 0;
    while (row[0]) { row += 6; count++; }
    if (*(int *)(menu + 0x30) & 16) spacing = height + 3;
    else spacing = *(int *)(menu + 0x24) / (count + 1);
    top = spacing - height / 2;
    memset(&initial, 0, 24);
    initial.fields[0] = 4;
    initial.fields[1] = *(int *)(menu + 0x24) - 4;
    initial.fields[3] = *(int *)(menu + 0x20) - 2;
    initial.fields[5] = top - *(int *)(menu + 0x44);
    initial.fields[8] = lineHeight;
    rectangle = initial;
    textureWord = GetEffectTextureDescriptor(texture);
    for (index = 0; (*(short **)(menu + 0x34))[index * 6]; index++) {
        selected = active && *(int *)(menu + 0x40) == index;
        enabled = (*(short **)(menu + 0x34))[index * 6 + 1] != 0;
        if (*(int *)(menu + 0x30) & 2) colour = (int)0x80F0F0F0u;
        else if (selected) colour = enabled ? (int)0x8020FFFFu : (int)0x80006060u;
        else colour = enabled ? (int)0x80F0F0F0u : (int)0x80303030u;
        if (!(*(int *)(menu + 0x30) & 0x10000) && selected && rectangle.fields[5] < 4)
            *(int *)(menu + 0x44) -= 4;
        text = GetLocalizedString((*(short **)(menu + 0x34))[index * 6]);
        rectangle.fields[4] = (*(int *)(menu + 0x30) & 0xA00) ? 32 : 4;
        if (*(int *)(menu + 0x30) & 0x400) {
            rectangle.fields[9] = 1;
            rectangle.fields[4] = *(int *)(menu + 0x20) >> 1;
        }
        if (selected) gfx_disable_screen_flag();
        FontPrintWindow(rectangle.fields, colour, text, -1, textureWord, font);
        if (selected) gfx_enable_screen_flag();
        if (*(int *)(menu + 0x30) & 0x200)
            DrawMenuCheckBox(15, rectangle.fields[5] + 9, g_item_enabled_flags[index] != 0);
        if (*(int *)(menu + 0x30) & 0x800)
            DrawMenuCheckBox(15, rectangle.fields[5] + 9, g_language == *(int *)(*(short **)(menu + 0x34) + index * 6 + 2));
        rectangle.fields[5] += rectangle.fields[7];
        if ((*(short **)(menu + 0x34))[index * 6 + 4]) {
            text = GetLocalizedString((*(short **)(menu + 0x34))[index * 6 + 4]);
            rectangle.fields[4] = 20;
            if (*(int *)(menu + 0x30) & 0x20) {
                int x, y;
                rectangle.fields[4] = *(int *)(menu + 0x20) >> 1;
                x = rectangle.fields[2] + rectangle.fields[4];
                y = rectangle.fields[0] + rectangle.fields[5] + 2;
                gfx_draw_screen_line(x - 8, y, x + 8, y, (colour & 0xFFFFFF) | 0x50000000, 0);
                rectangle.fields[5] += 6;
            }
            FontPrintWindow(rectangle.fields, colour, text, -1, textureWord, font);
            rectangle.fields[5] += spacing;
        }
        rectangle.fields[5] += rectangle.fields[7] + 2;
        if (!(*(int *)(menu + 0x30) & 0x10000) && selected) {
            int bottom = rectangle.fields[5] + rectangle.fields[7];
            if (bottom > rectangle.fields[1]) {
                if (*(int *)(menu + 0x30) & 0x8000)
                    *(int *)(menu + 0x44) += bottom - rectangle.fields[1];
                else *(int *)(menu + 0x44) += 4;
            }
        }
    }
    DoGifPaging();
    if (*(int *)(menu + 0x30) & 0x8000) {
        *(int *)(menu + 0x30) ^= 0x8000;
        return 1;
    }
    return 2;
}
