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

extern DiscTable g_disc_table;
extern DiscHeldItem g_menu_chunk_table[] MACRO_ADDR;
extern MenuSystem g_menu_system;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad_14[0x24];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 pad_3C[0x14];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
} HelpLogTextEnterMenu;

/* Starts the block load: clears the loader's saved values and marks the chunk slots whose key is below the limit. */
int help_log_text_enter_us2(HelpLogTextEnterMenu *menu)
{
    int length;
    int i;
    unsigned int *key;
    unsigned int *flags;

    menu_stream_chunk_table_init(1);
    menu->unk_54 = 0;
    menu->unk_38 = 0;
    flags = &g_menu_chunk_table[0].model.sector;
    key = &g_menu_chunk_table[0].oclass;
    for (i = 0; i < 5; i++) {
        if (*key != 0 && *key < g_menu_system.picture_buffer)
            *flags |= 2;
        flags += 2;
        key += 2;
    }
    menu->unk_50 = 0;
    menu->unk_10 |= 4;
    return 0;
}
extern int g_subtitle_entries __attribute__((sda));
extern int g_block_load_object_word;

/* Finishes the loader: stops a running read, then stores the loaded block values. */
int help_log_text_leave_us2(HelpLogText *object)
{
    if (g_music_state.read_state != 0 && object->state == 3)
        load_request_disc_read_break();
    menu_stream_chunk_table_init(1);
    {
        int value = object->saved_base;
        if (value != 0) {
            g_block_load_object_word = object->saved_count;
            g_subtitle_entries = value;
        }
    }
    return 0;
}

extern unsigned char g_language MACRO_ADDR;
extern SubtitleState g_subtitle_state;
extern int g_data_header_offset SDATA(D_US2_001ABB38);

/* help_log_text_update_us2, the v2.00 copy of help_log_text_update: the read now takes two steps, first one
   sector holding a table of byte offsets, then the block at the entry g_language selects. */
/* Advances the loader: reads the offset table, then the block for the current language, and unpacks and relocates its entries. */
int help_log_text_update_us2(char *menu)
{
    Loader *loader = (Loader *)menu;

    switch (loader->state) {
    case 4:
    case 5:
        break;
    case 0:
        g_data_header_offset = 0;
        if (g_music_state.read_state == 0) {
            if (load_start_disc_read(g_menu_system.help_text_buffer, g_disc_table.help_log_pictures.sector + g_disc_table.menu_base, 1))
                loader->state = 1;
            else
                loader->state = 5;
        }
        break;
    case 1:
        if (g_music_state.read_state == 0)
            loader->state = 2;
        break;
    case 2:
        if (g_music_state.read_state == 0) {
            int data = g_menu_system.help_text_buffer;
            int offset = ((int *)data)[g_language];

            g_data_header_offset = offset % 0x800;
            if (load_start_disc_read(data, g_disc_table.help_log_pictures.sector + g_disc_table.menu_base + offset / 0x800, 100))
                loader->state = 3;
            else
                loader->state = 5;
        }
        break;
    case 3:
        if (g_music_state.read_state == 0) {
            char *data = g_menu_system.help_text_buffer;
            int *header = (int *)(data + g_data_header_offset);
            int count = *header++;
            int size = *header++;
            char *base;
            int i;

            mem_copy_aligned(data, header, ((size + 3) & ~3) - 8);
            loader->saved_base = g_subtitle_entries;
            loader->saved_count = g_subtitle_state.count;
            g_subtitle_state.count = count;
            base = g_menu_system.help_text_buffer;
            g_subtitle_entries = (int)base;
            for (i = 0; i < g_subtitle_state.count; i++) {
                int reloc = (int)base - 8;

                ((int *)base)[i * 4] += reloc;
            }
            loader->state = 4;
            loader->flags &= ~4;
        }
        break;
    }
    return 0;
}

extern char g_font_glyphs_small[], g_font_glyphs_large[], g_font_glyphs_medium[];
extern unsigned char g_skill_points[] MACRO_ADDR;
extern int g_initial_field_value SDATA(D_US2_001ABB3C);
extern void SetupGifPaging(int);
extern unsigned long GetEffectTextureDescriptor_us2(int);
extern void FontPrintWindow_us2(short *, unsigned long, int, int, unsigned long, char *, float);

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

/* menu_list_draw_us2, the v2.00 copy of menu_list_draw: the lower scroll limit is rounded to whole
   row steps, a scroll step is capped at four, and text goes through the scaled print function. */
/* Draws a scrolling list of menu rows with checkboxes, highlighting the selected row. */
int menu_list_draw_us2(MenuListDrawMenu *menu)
{
    MenuTextRectangle rectangle, initial;
    short *row;
    int height = 12, texture = 1, lineHeight, top;
    int count, index, selected, enabled, text;
    int active = g_menu_system.current->focus == menu;
    char *font = g_font_glyphs_small;
    int spacing;
    unsigned long texture_word;
    int colour;
    int step, span, limit;
    if (menu->unk_30 & 4) { height = 14; font = g_font_glyphs_large; texture = 3; }
    if (menu->unk_30 & 8) { height = 11; font = g_font_glyphs_medium; texture = 2; }
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX);
    lineHeight = height + 2;
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(4) | GS_DEPTH_OFF);
    SetupGifPaging(0);
    row = menu->unk_34;
    count = 0;
    while (row[0]) { row += 6; count++; }
    if (menu->unk_30 & 16) spacing = height + 3;
    else spacing = menu->unk_24 / (count + 1);
    top = height / 2 - 1;
    memset(&initial, 0, 24);
    initial.fields[0] = 4;
    initial.fields[1] = menu->unk_24 - 4;
    initial.fields[2] = g_initial_field_value;
    initial.fields[3] = menu->unk_20 - 2;
    initial.fields[5] = top - menu->unk_44;
    initial.fields[8] = lineHeight;
    rectangle = initial;
    step = rectangle.fields[8] * 2;
    if (menu->unk_30 & 0x20) step += 6 + spacing;
    span = rectangle.fields[1] - (rectangle.fields[0] + top) + 2;
    limit = step * ((span + rectangle.fields[8]) / step) + top;
    texture_word = GetEffectTextureDescriptor_us2(texture);
    for (index = 0; (menu->unk_34)[index * 6]; index++) {
        selected = active && menu->unk_40 == index;
        enabled = (menu->unk_34)[index * 6 + 1] != 0;
        if (menu->unk_30 & 2) colour = (int)0x80F0F0F0;
        else if (selected) colour = enabled ? (int)0x8020FFFF : (int)0x80006060;
        else colour = enabled ? (int)0x80F0F0F0 : (int)0x80303030;
        if (!(menu->unk_30 & 0x10000) && selected && rectangle.fields[5] < top) {
            int delta = top - rectangle.fields[5];
            if (delta > 4) delta = 4;
            menu->unk_44 -= delta;
        }
        text = GetLocalizedString((menu->unk_34)[index * 6]);
        rectangle.fields[4] = (menu->unk_30 & 0xA00) ? 32 : 4;
        if (menu->unk_30 & 0x400) {
            rectangle.fields[9] = 1;
            rectangle.fields[4] = menu->unk_20 >> 1;
        }
        if (selected) gfx_disable_screen_flag();
        FontPrintWindow_us2(rectangle.fields, colour, text, -1, texture_word, font, 1.0f);
        if (selected) gfx_enable_screen_flag();
        if (menu->unk_30 & 0x200)
            DrawMenuCheckBox(15, rectangle.fields[5] + 9, g_skill_points[index] != 0);
        if (menu->unk_30 & 0x800)
            DrawMenuCheckBox(15, rectangle.fields[5] + 9, g_language == *(int *)(menu->unk_34 + index * 6 + 2));
        rectangle.fields[5] += rectangle.fields[7];
        if ((menu->unk_34)[index * 6 + 4]) {
            text = GetLocalizedString((menu->unk_34)[index * 6 + 4]);
            rectangle.fields[4] = 20;
            if (menu->unk_30 & 0x20) {
                int x, y;
                rectangle.fields[4] = menu->unk_20 >> 1;
                x = rectangle.fields[2] + rectangle.fields[4];
                y = rectangle.fields[0] + rectangle.fields[5] + 2;
                gfx_draw_screen_line(x - 8, y, x + 8, y, (colour & 0xFFFFFF) | 0x50000000, 0);
                rectangle.fields[5] += 6;
            }
            FontPrintWindow_us2(rectangle.fields, colour, text, -1, texture_word, font, 1.0f);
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
