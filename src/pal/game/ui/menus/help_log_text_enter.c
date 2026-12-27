#include "common.h"
#include "structs/music.h"
#include "moby_classes.h"
#include "structs/gs_packet.h"
#include "structs/menu.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/text.h"
#include "game/ui.h"
#include "structs/disc_table.h"
#include "globals/subtitle_state.h"

typedef struct {
    MenuScreen screen;
    u8 pad_30[8];
    s32 saved_count; /* 0x38 */
    u8 pad_3C[0x14];
    s32 state; /* 0x50: 0 = wait for the disc, 1 = reading, 3 = no read */
    s32 saved_base; /* 0x54: 0 = nothing was replaced */
} HelpLogText;

extern MenuSystem g_menu_system;
extern DiscTable g_disc_table;
extern DiscHeldItem g_menu_chunk_table[] MACRO_ADDR;

/* help_log_text_enter_pal, the PAL copy of help_log_text_enter: the same C without the stream halving and the read. */
int help_log_text_enter_pal(char *object)
{
    int length;
    int i;
    unsigned int *key;
    unsigned int *flags;

    menu_stream_chunk_table_init(1);
    *(int *)(object + 0x54) = 0;
    *(int *)(object + 0x38) = 0;
    flags = &g_menu_chunk_table[0].model.sector;
    key = &g_menu_chunk_table[0].oclass;
    for (i = 0; i < 5; i++) {
        if (*key != 0 && *key < g_menu_system.picture_buffer)
            *flags |= 2;
        flags += 2;
        key += 2;
    }
    *(int *)(object + 0x50) = 0;
    *(int *)(object + 0x10) |= 4;
    return 0;
}
extern int g_subtitle_entries __attribute__((sda));
extern int g_block_load_object_word;

/* Finishes the loader (PAL): stops a running read, then stores the loaded block values. */
int help_log_text_leave_pal(HelpLogText *object)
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

extern unsigned char g_language __attribute__((sda));
extern SubtitleState g_subtitle_state;
extern int g_stream_data_offset SDATA(D_PAL_001ABBA0);

/* The loader object of help_log_text_enter_pal: its flags, the entry table it replaced and its state. */
typedef struct {
    char pad00[0x10];
    int flags;
    char pad14[0x38 - 0x14];
    int saved_count;
    char pad3C[0x50 - 0x3C];
    int state;
    int saved_base;
} Loader;

/* help_log_text_update_pal, the PAL copy of help_log_text_update: the read is split in two. State 0 reads a
   length of 1 and state 2 a length of 100, at the 2048-byte block that the D_001A7BB4th word of
   the first read names, keeping the remainder as the offset state 3 unpacks from. A failed read
   ends in state 5, a finished load in state 4. */
int help_log_text_update_pal(HelpLogText *loader)
{
    switch (loader->state) {
    case 0:
        g_stream_data_offset = 0;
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
            int *table = (int *)g_menu_system.help_text_buffer;
            int position = table[g_language];

            g_stream_data_offset = position % 2048;
            if (load_start_disc_read((int)table, g_disc_table.help_log_pictures.sector + g_disc_table.menu_base + position / 2048, 100))
                loader->state = 3;
            else
                loader->state = 5;
        }
        break;
    case 3:
        if (g_music_state.read_state == 0) {
            char *data = (char *)g_menu_system.help_text_buffer;
            int *header = (int *)(data + g_stream_data_offset);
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
            loader->screen.flags &= ~4;
        }
        break;
    case 4:
    case 5:
        break;
    }
    return 0;
}

/* Menu list draw: one text row per entry with selection colours, check boxes and an
   optional second line. */
typedef struct { short fields[12]; } MenuTextRectangle;
extern char g_font_glyphs_small[], g_font_glyphs_large[], g_font_glyphs_medium[];
extern unsigned char g_item_enabled_flags[] MACRO_ADDR;
extern void SetupGifPaging(int);
extern void FontPrintWindow_pal(short *, unsigned long, int, int, float, unsigned long, char *);
extern int g_object_initial_field SDATA(D_PAL_001ABBA4);
extern int g_object_flag_value SDATA(D_PAL_001ABBA8);
extern int g_rectangle_x_offset SDATA(D_PAL_001ABBAC);

/* menu_list_draw_pal, the PAL copy of menu_list_draw: flag 0x20 gets an X offset and 0.9 text scale
   (FontPrintWindow_pal takes the scale between its integer arguments; each register bank keeps its
   order), and scrolling keeps the selected row inside a limit snapped to whole row steps, moving
   at most 4 at a time. */
int menu_list_draw_pal(MenuList *menu)
{
    MenuTextRectangle rectangle, initial;
    short *row;
    int height = 12, texture = 1, lineHeight, top, bottom_limit, step, span;
    int count, index, selected, enabled, text;
    int active = g_menu_system.current->focus == menu;
    char *font = g_font_glyphs_small;
    int spacing;
    unsigned long textureWord;
    int colour;
    float scale;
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
    g_object_initial_field = (menu->flags & 0x20) ? g_object_flag_value : 0;
    top = height / 2 - 1;
    memset(&initial, 0, 24);
    initial.fields[0] = 4;
    initial.fields[1] = menu->screen.height - 4;
    initial.fields[2] = g_object_initial_field;
    initial.fields[3] = menu->screen.width - 2;
    initial.fields[5] = top - menu->scroll;
    initial.fields[8] = lineHeight;
    rectangle = initial;
    step = rectangle.fields[8] * 2;
    if (menu->flags & 0x20) step += 6 + spacing;
    span = rectangle.fields[1] - (rectangle.fields[0] + top) + 2;
    bottom_limit = step * ((span + rectangle.fields[8]) / step) + top;
    textureWord = GetEffectTextureDescriptor(texture);
    for (index = 0; (*(short **)(&menu->items))[index * 6]; index++) {
        selected = active && menu->selected == index;
        enabled = (*(short **)(&menu->items))[index * 6 + 1] != 0;
        if (menu->flags & 2) colour = (int)0x80F0F0F0;
        else if (selected) colour = enabled ? (int)0x8020FFFF : (int)0x80006060;
        else colour = enabled ? (int)0x80F0F0F0 : (int)0x80303030;
        if (!(menu->flags & 0x10000) && selected && rectangle.fields[5] < top) {
            int distance = top - rectangle.fields[5];
            if (distance > 4) distance = 4;
            menu->scroll -= distance;
        }
        text = GetLocalizedString((*(short **)(&menu->items))[index * 6]);
        rectangle.fields[4] = (menu->flags & 0xA00) ? 32 : 4;
        if (menu->flags & 0x400) {
            rectangle.fields[9] = 1;
            rectangle.fields[4] = (menu->screen.width + g_rectangle_x_offset) >> 1;
        }
        if (selected) gfx_disable_screen_flag();
        scale = 1.0f;
        if (menu->flags & 0x20) scale = 0.9f;
        FontPrintWindow_pal(rectangle.fields, colour, text, -1, scale, textureWord, font);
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
            scale = 1.0f;
            if (menu->flags & 0x20) scale = 0.9f;
            FontPrintWindow_pal(rectangle.fields, colour, text, -1, scale, textureWord, font);
            rectangle.fields[5] += spacing;
        }
        rectangle.fields[5] += rectangle.fields[7];
        if (!(menu->flags & 0x10000) && selected) {
            int bottom = rectangle.fields[5];
            if (bottom > bottom_limit) {
                if (menu->flags & 0x8000)
                    menu->scroll += bottom - bottom_limit;
                else {
                    int distance = bottom - bottom_limit;
                    if (distance > 4) distance = 4;
                    menu->scroll += distance;
                }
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
