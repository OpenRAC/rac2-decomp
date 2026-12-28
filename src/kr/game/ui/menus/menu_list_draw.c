#include "common.h"
#include "structs/music.h"
#include "moby_classes.h"
#include "structs/gs_packet.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/text.h"
#include "game/ui.h"
#include "structs/menu.h"
#include "structs/disc_table.h"
#include "globals/subtitle_state.h"
#include "structs/ui/help_log_text_enter.h"
#include "structs/text/korean_font.h"

extern MenuSystem g_menu_system;

extern unsigned char g_language MACRO_ADDR;
extern KoreanGlyph g_font_glyphs_medium_kr[];
extern unsigned char g_skill_points[] MACRO_ADDR;
extern int g_initial_field_value SDATA(D_US2_001ABB3C);
extern void SetupGifPaging(int);
extern unsigned long GetEffectTextureDescriptor_kr(int);
extern void FontPrintWindow_kr(short *, unsigned long, int, int, unsigned long, KoreanGlyph *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 pad_28[0x8];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s16 *unk_34;
    /* 0x38 */ u8 pad_38[0x8];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
} MenuListDrawMenu;

/* Draws a scrolling list of menu rows with checkboxes, highlighting the selected row.
   The lower scroll limit is a whole number of row steps, and one scroll step is at most four. */
int menu_list_draw_kr(MenuListDrawMenu *menu)
{
    MenuTextRectangle rectangle, initial;
    short *row;
    int height = 16, lineHeight, top;
    int texture = 1;
    int count, index, selected, enabled, text;
    int active = g_menu_system.current->focus == menu;
    KoreanGlyph *font = g_font_glyphs_medium_kr;
    int spacing;
    unsigned long texture_word;
    int colour;
    int step, span, limit;

    if (menu->unk_30 & 4) {
        height = 16;
        font = g_font_glyphs_medium_kr;
    }
    if (menu->unk_30 & 8) {
        height = 16;
        font = g_font_glyphs_medium_kr;
    }
    do {
        VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX);
    } while (0);
    lineHeight = height + 2;
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(4) | GS_DEPTH_OFF);
    SetupGifPaging(0);
    row = menu->unk_34;
    count = 0;
    while (row[0]) {
        row += 6;
        count++;
    }
    if (menu->unk_30 & 16) spacing = height + 3;
    else spacing = menu->unk_24 / (count + 1);
    top = height / 2 - 1;
    if (menu->unk_30 & 0x20) top = height / 2;
    memset(&initial, 0, 24);
    initial.fields[0] = 4;
    initial.fields[1] = menu->unk_24 - 4;
    initial.fields[2] = g_initial_field_value;
    initial.fields[3] = menu->unk_20 - 2;
    initial.fields[5] = top - menu->unk_44;
    initial.fields[8] = height + 2;
    rectangle = initial;
    step = rectangle.fields[8] * 2;
    if (menu->unk_30 & 0x20) step += 6 + spacing;
    span = rectangle.fields[1] - (rectangle.fields[0] + top) + 2;
    limit = step * ((span + rectangle.fields[8]) / step) + top;
    texture_word = GetEffectTextureDescriptor_kr(texture);
    for (index = 0; menu->unk_34[index * 6]; index++) {
        selected = active && menu->unk_40 == index;
        enabled = menu->unk_34[index * 6 + 1] != 0;
        if (menu->unk_30 & 2) colour = (int)0x80F0F0F0;
        else if (selected) colour = enabled ? (int)0x8020FFFF : (int)0x80006060;
        else colour = enabled ? (int)0x80F0F0F0 : (int)0x80303030;
        if (!(menu->unk_30 & 0x10000) && selected && rectangle.fields[5] < top) {
            int delta = top - rectangle.fields[5];
            if (delta > 4) delta = 4;
            menu->unk_44 -= delta;
        }
        text = GetLocalizedString(menu->unk_34[index * 6]);
        rectangle.fields[4] = (menu->unk_30 & 0xA00) ? 32 : 4;
        if (menu->unk_30 & 0x400) {
            rectangle.fields[9] = 1;
            rectangle.fields[4] = menu->unk_20 >> 1;
        }
        if (selected) gfx_disable_screen_flag();
        FontPrintWindow_kr(rectangle.fields, colour, text, -1, texture_word, font);
        if (selected) gfx_enable_screen_flag();
        if (menu->unk_30 & 0x200)
            DrawMenuCheckBox(15, rectangle.fields[5] + 9, g_skill_points[index] != 0);
        if (menu->unk_30 & 0x800)
            DrawMenuCheckBox(15, rectangle.fields[5] + 9, g_language == *(int *)(menu->unk_34 + index * 6 + 2));
        rectangle.fields[5] += rectangle.fields[7];
        if (menu->unk_34[index * 6 + 4]) {
            text = GetLocalizedString(menu->unk_34[index * 6 + 4]);
            rectangle.fields[4] = 20;
            if (menu->unk_30 & 0x20) {
                rectangle.fields[4] = menu->unk_20 >> 1;
                rectangle.fields[5] += 6;
            }
            FontPrintWindow_kr(rectangle.fields, colour, text, -1, texture_word, font);
            rectangle.fields[5] += spacing;
        }
        rectangle.fields[5] += rectangle.fields[7];
        if (!(menu->unk_30 & 0x10000) && selected) {
            if (rectangle.fields[5] > limit) {
                if (menu->unk_30 & 0x8000)
                    menu->unk_44 += rectangle.fields[5] - limit;
                else {
                    int delta = rectangle.fields[5] - limit;
                    if (delta > 4) delta = 4;
                    menu->unk_44 += delta;
                }
            }
        }
    }
    DoGifPaging();
    if (menu->unk_30 & 0x8000) {
        menu->unk_30 ^= 0x8000;
        return 1;
    }
    return 2;
}
