#include "common.h"
#include "structs/gs_packet.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "structs/menu.h"
#include "structs/text/korean_font.h"
#include "enums/text_id_kr.h"

typedef struct { short fields[12]; } MenuTextRectangle;

extern KoreanGlyph g_font_glyphs_medium_kr[];
extern MenuList g_select_file_list_a_kr, g_select_file_list_b_kr;
extern int g_select_file_text_offset_kr __attribute__((sda));
extern void FontPrintWindow_kr(short *, unsigned long, int, int, unsigned long, KoreanGlyph *);
extern unsigned char g_skill_points[] MACRO_ADDR, g_language MACRO_ADDR;
extern void SetupGifPaging(int);

/* Draws a list of menu rows with the highlighted row in a different color. In two lists the first row is the Select
   File text, which is cut to 16 bytes. */
int menu_plain_list_draw_kr(MenuList *object)
{
    MenuTextRectangle rectangle, initial;
    char buffer[32];
    short *row;
    int height, texture = 1, lineHeight, spacing, top;
    int count, index, selected, enabled, text;
    int active = g_menu_system.current->focus == object;
    KoreanGlyph *font = g_font_glyphs_medium_kr;
    unsigned long textureWord;
    int colour;

    height = (object->flags & 0x40000) ? 22 : 18;
    if (object->flags & 4) {
        height = (object->flags & 0x40000) ? 22 : 18;
        font = g_font_glyphs_medium_kr;
        texture = 1;
    }
    if (object->flags & 8) {
        height = (object->flags & 0x40000) ? 22 : 18;
        font = g_font_glyphs_medium_kr;
        texture = 1;
    }
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX);
    lineHeight = height + 2;
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(4) | GS_DEPTH_OFF);
    SetupGifPaging(0);
    row = *(short **)(&object->items);
    count = 0;
    while (row[0]) {
        row += 6;
        count++;
    }
    if (object->flags & 16) spacing = height + 3;
    else spacing = object->screen.height / (count + 1);
    top = spacing - height / 2 + object->screen.y;
    memset(&initial, 0, 24);
    initial.fields[0] = object->screen.y + 4;
    initial.fields[2] = object->screen.x;
    initial.fields[1] = (long)(object->screen.y - 4) + object->screen.height;
    initial.fields[3] = object->screen.x + object->screen.width - 2;
    initial.fields[5] = top - object->scroll;
    initial.fields[8] = lineHeight;
    rectangle = initial;
    textureWord = GetEffectTextureDescriptor_kr(texture);
    for (index = 0; (*(short **)(&object->items))[index * 6]; index++) {
        selected = active && object->selected == index;
        enabled = (*(short **)(&object->items))[index * 6 + 1] != 0;
        if (object->flags & 2) colour = (int)0x80F0F0F0;
        else if (selected) colour = enabled ? (int)0x8020FFFF : (int)0x80006060;
        else colour = enabled ? (int)0x80F0F0F0 : (int)0x80303030;
        if (!(object->flags & 0x10000) && selected && rectangle.fields[5] < rectangle.fields[0])
            object->scroll -= 4;
        /* This text starts with the icon 0x11. */
        ((char *)GetLocalizedString(0x2DC6))[0] = 0x11;
        buffer[0] = 0x10;
        buffer[1] = 0;
        if ((object == &g_select_file_list_a_kr || object == &g_select_file_list_b_kr) && index == 0) {
            strncpy(buffer, (int)GetLocalizedString(TEXT_SELECT_FILE) + g_select_file_text_offset_kr, 0x10);
            text = (int)buffer;
        } else {
            text = (int)GetLocalizedString((*(short **)(&object->items))[index * 6]);
        }
        rectangle.fields[4] = (object->flags & 0xA00) ? 32 : 4;
        if (object->flags & 0x400) {
            rectangle.fields[9] = 1;
            rectangle.fields[4] = object->screen.width >> 1;
        }
        if (selected) gfx_disable_screen_flag();
        FontPrintWindow_kr(rectangle.fields, colour, text, -1, textureWord, font);
        if (selected) gfx_enable_screen_flag();
        if (object->flags & 0x200)
            DrawMenuCheckBox(15, rectangle.fields[5] + 9, g_skill_points[index] != 0);
        if (object->flags & 0x800)
            DrawMenuCheckBox(15, rectangle.fields[5] + 9, g_language == *(int *)(*(short **)(&object->items) + index * 6 + 2));
        rectangle.fields[5] += rectangle.fields[7];
        if ((*(short **)(&object->items))[index * 6 + 4]) {
            text = GetLocalizedString((*(short **)(&object->items))[index * 6 + 4]);
            rectangle.fields[4] = 20;
            FontPrintWindow_kr(rectangle.fields, colour, text, -1, textureWord, font);
            rectangle.fields[5] += spacing;
        }
        if (!(object->flags & 0x80000))
            rectangle.fields[5] += 8;
        if (!(object->flags & 0x10000) && selected) {
            int bottom = rectangle.fields[5] + rectangle.fields[7];
            if (bottom > rectangle.fields[1]) {
                if (object->flags & 0x8000)
                    object->scroll += bottom - rectangle.fields[1];
                else object->scroll += 4;
            }
        }
    }
    DoGifPaging();
    if (object->flags & 0x8000) {
        object->flags ^= 0x8000;
        return 1;
    }
    return 2;
}
