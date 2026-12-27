#include "common.h"
#include "structs/pad.h"
#include "structs/gs_packet.h"
#include "game/render.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "game/text.h"
/* menu_label_draw (2,076 bytes, boot): the HUD scroll window. A FAKEMATCH unit (owner ruling,
 * 13 November 2026; config/fakematch.tsv): RAC1's win_shift/win_unshift pairs on stand-in globals
 * and reused locals, each site marked below. It builds with the switches of
 * tools/compiler/transformers/cc6b0_rules.py (config/cflags.txt; docs/build/compiler-notes.md). */
#include "structs/font_window.h"
#include "structs/menu.h"
#include "structs/menu_item.h"
#include "structs/weapon_row.h"
extern char g_str_label_text_a[], g_str_label_text_b[], g_str_two_string_fmt[], g_str_label_text_c[];
extern unsigned char g_font_glyphs_small[], g_font_glyphs_large[], g_font_glyphs_medium[], g_item_slot_to_record[];
extern unsigned char g_item_owned_flags[] MACRO_ADDR, g_game_flag_table[] MACRO_ADDR, g_item_enabled_flags[] MACRO_ADDR;
extern int g_selected_map_index NOT_SDA;
extern int g_is_pal_video[] MACRO_ADDR;
extern int g_current_map_index __attribute__((sda));
extern int g_label_default_color __attribute__((sda));
extern int g_label_line_height __attribute__((sda));
extern int g_label_centered_flag __attribute__((sda));
extern int g_label_origin_y __attribute__((sda));
extern int g_label_outline_flag __attribute__((sda));
extern MenuPage g_page_map_missions;
extern int text_find_pair_in_table(short, int, unsigned short *);
extern int sprintf(char *, const char *, ...);
extern void SetupGifPaging(int);
extern void gfx_draw_box_outline(int, int, int, int, int);
#define TEXT(id) GetLocalizedString(id)
#define DRAW(c,t) FontPrintWindow(&win,c,t,-1,tex,glyphs)
/* Returns the far edge of a span that starts at origin and is extent long. */
static inline int translated_edge(int extent, int origin) { return extent + origin; }
/* Sets the text window's vertical anchor. */
static inline void set_anchor(FontWindow *window, unsigned short anchor) { window->y = anchor; }
/* Sets the text window's top edge. */
static inline void set_top(FontWindow *window, unsigned short top) { window->top = top; }
/* Sets the text window's top edge and vertical anchor. */
static inline void set_window_vertical(FontWindow *window, unsigned short top, unsigned short anchor) { window->y = anchor; window->top = top; }
/* Draws one line of help or item text inside a menu label box, and scrolls it when it is too long to fit. */
int menu_label_draw(MenuLabel *label) {
    char buf[0x40];
    int id;
    int helpResult;
    int originY, originX;
    FontWindow win;
    FontWindow tmp;
    char *text = g_str_label_text_a;
    unsigned char *glyphs = g_font_glyphs_small;
    int font;
    int font_flags, content_flags, g, layout_flags, content, variant = 0, center_y, center_x, colour, limit, wflags;
    /* GetEffectTextureDescriptor's TEX0 is 64 bits, and FontPrintWindow reads all of them: on the console the
       register keeps them whatever the C says, on a PC an int keeps only the low half. */
    long tex;
    int y, x, m; /* FAKEMATCH: y/x/m only serve the second scroll block below */
    int k;       /* FAKEMATCH: shift stand-in, then the 0x20000 mask (s0) */

    font = 1;
    font_flags = label->flags;
    if (font_flags & LABEL_LARGE_FONT) {
        font = 3;
        glyphs = g_font_glyphs_large;
    }
    if (font_flags & LABEL_SMALL_FONT) {
        font = 2;
        glyphs = g_font_glyphs_medium;
    }
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX);
    ((void (*)(int, long))VU1_addGSregister)(0x47, 0x2004B);

    content_flags = label->flags;
    if (content_flags & LABEL_OF_THIS_LEVEL) {
        content = g_current_map_index - 1;
        if ((unsigned int)content >= 0x12) {
            content = -1;
        }
    } else if (content_flags & LABEL_OF_SELECTED_LEVEL) {
        content = g_selected_map_index - 1;
    } else if (content_flags & LABEL_TEXT) {
        limit = g_label_default_color;
        if (label->fade_timer < limit) {
            label->fade_timer = g_label_default_color;
        }
        content = 0;
        label->cached_value = 0;
        label->value_variant = 0;
    } else if (content_flags & LABEL_OF_LIST_ENTRY) {
        content = ((MenuList *)g_menu_system.current->focus)->selected;
        if (content_flags & LABEL_BY_VIDEO_MODE) {
            variant = g_is_pal_video[0] != 0;
        }
    } else if (content_flags & LABEL_OF_GRID_CELL) {
        MenuGridCell *cell;
        content = ((MenuGrid *)g_menu_system.current->focus)->selected_cell;
        cell = ((MenuGrid *)g_menu_system.current->focus)->cells + content;
        if (cell->kind == 0) {
            id = g_item_owned_flags[cell->item];
        } else {
            id = g_game_flag_table[cell->item];
        }
        if (id == 0) {
            content = -1;
            limit = 0;
        }
    } else if (content_flags & LABEL_HELP) {
        MenuList *list = ((MenuList *)g_menu_system.current->focus);
        content = list->selected;
        id = list->items[content].text;
        label->text_id = 0xFFFF;
        text_find_pair_in_table(id, 0, (unsigned short *)&label->text_id);
    } else {
        MenuGridCell *cell = (MenuGridCell *)(((MenuGrid *)g_menu_system.current->focus)->selected_cell * sizeof(MenuGridCell) + (int)((MenuGrid *)g_menu_system.current->focus)->cells);
        int item = cell->item;
        variant = 0;
        if (cell->kind == 0)
            variant = g_weapon_table[g_item_slot_to_record[item]].level != 0;
        content = item;
    }

    if (label->fade_timer == -1) {
        label->fade_timer = g_label_default_color;
        label->cached_value = content;
        label->value_variant = variant;
    }
    if (content != label->cached_value) {
        int fade;
        limit = g_label_default_color;
        if (limit < label->fade_timer) {
            label->fade_timer = g_label_default_color;
        }
        fade = label->fade_timer;
        { int was = fade < 1; fade--; if (was) fade = 0; }
        { int was = fade < 1; fade--; if (was) fade = 0; }
        { int was = fade < 1; fade--; if (was) fade = 0; }
        label->fade_timer = fade;
        if (fade != 0) {
            content = label->cached_value;
            variant = label->value_variant;
        } else {
            label->cached_value = content;
            label->value_variant = variant;
            label->flags &= ~LABEL_SCROLLS;
            label->scroll_offset = 0;
        }
    } else {
        label->fade_timer += 3;
    }

    g = label->flags;
    if (g & LABEL_TEXT) {
        if (label->text_id == 0) {
            return 1;
        }
        text = TEXT(label->text_id);
    } else if (g & LABEL_HELP) {
        if (label->text_id == 0xFFFF) {
            return 1;
        }
        if (label->text_id == 0) return 1;
        text = TEXT(label->text_id);
    } else if ((g & LABEL_OF_GRID_CELL) && content == -1) {
        text = g_str_label_text_b;
    } else if (label->text_id != 0) {
        unsigned int at = (unsigned int)(content * label->text_stride) >> 2 << 2;
        char *table = (char *)label->text_id;
        text = TEXT(*(int *)(at + (unsigned int)(table + variant * 4)));
    }
    if ((label->flags & (LABEL_TEXT | LABEL_OF_THIS_LEVEL | LABEL_OF_SELECTED_LEVEL | LABEL_OF_LIST_ENTRY | LABEL_OF_GRID_CELL | LABEL_HELP)) == 0 && ((unsigned char *)&g_item_owned_flags)[content] == 0) {
        text = g_str_label_text_b;
    }
    if (label->flags & LABEL_PLANET) {
        unsigned int at = (unsigned int)(content * label->text_stride) >> 2 << 2;
        char *table = (char *)label->text_id;
        int id = *(int *)(at + (unsigned int)table);
        if (id != 0xB4B && id != 0xB52 && id != 0xB56) {
            sprintf(buf, g_str_two_string_fmt, TEXT(0xB44), text);
            text = buf;
        }
    }
    layout_flags = label->flags;
    center_x = label->screen.x + label->screen.width / 2;
    center_y = label->screen.y + label->screen.height / 2;
    if ((layout_flags & (LABEL_TEXT | LABEL_CENTER_WHEN_DONE)) == (LABEL_TEXT | LABEL_CENTER_WHEN_DONE) && label->text_id == 0x112D) {
        menu_list_active_entries((int *)0x70000000, (unsigned int *)&helpResult, 0, 0);
        if (helpResult < 0) text = TEXT(0x112C);
        center_y += 8;
    }
    if (label->flags & LABEL_SKILL_POINT) if (g_item_enabled_flags[content] == 0) {
        text = TEXT(0x2DC0);
        layout_flags |= LABEL_CENTER_X | LABEL_CENTER_Y;
    }
    if (text == 0) {
        text = g_str_label_text_c;
    }
    wflags = 8;
    if (layout_flags & LABEL_CENTER_X) {
        wflags = 9;
        center_x = label->screen.width / 2;
    }
    if (layout_flags & LABEL_CENTER_Y) {
        wflags |= 2;
        center_y = label->screen.height / 2;
    }

    SetupGifPaging(0);
    tex = GetEffectTextureDescriptor(font);
    if (g_menu_system.current == &g_page_map_missions || g_label_centered_flag != 0) { originY = center_y; originX = center_x + 1; } else { originX = 1; originY = g_label_origin_y; }
    memset(&tmp, 0, 0x18);
    tmp.top = originY;
    tmp.bottom = (u16)label->screen.height + originY;
    tmp.left = originX;
    tmp.right = translated_edge((u16)label->screen.width, originX - 4);
    tmp.x = center_x;
    tmp.y = center_y - (label->scroll_offset >> 4);
    tmp.line_height = g_label_line_height;
    tmp.flags = wflags;
    tmp.y_part = -((u16)label->scroll_offset & 0xF);
    win = tmp;
    if (g_label_outline_flag) gfx_draw_box_outline(win.top, win.bottom, win.left, win.right, 0x40303030);
    if (label->flags & LABEL_FULL_HEIGHT) {
        win.bottom = (u16)label->screen.height - 1;
    }
    colour = 0x80F0F0F0;
    win.flags |= 4;
    DRAW(colour, text);
    win.flags ^= 4;
    if (!(label->flags & LABEL_NEVER_SCROLLS) && !(win.text_height + 4 < win.bottom - win.top)) {
        if (!(label->flags & LABEL_SCROLLS)) {
            label->flags |= LABEL_SCROLLS;

        }
    } else {
        if (label->flags & LABEL_SCROLLS)
            label->flags ^= LABEL_SCROLLS;
        label->scroll_offset = 0;
    }

    id = label->scroll_offset;
    id >>= 4;
    id = center_y - id;
    set_anchor(&win, id);
    /* FAKEMATCH: dead shift/unshift on stand-in globals (RAC1 win_shift/win_unshift without the
       shadow DRAW); combine cancels it and leaves USE(g)/USE(k) at the block head, and g/k are
       set again below (lw 0x30 / lui), so the USEs fill retail's two empty issue slots. */
    g = g_label_origin_y; k = g_label_centered_flag;
    win.y += g; win.y += k; win.y -= g;
    g = label->flags;
    set_top(&win, win.top);
    win.y -= k; /* FAKEMATCH: unshift after the s[0] copy, so the s[5] store comes last */
    k = LABEL_PLAIN; /* FAKEMATCH: mask kept in the reused stand-in (shares s0 with its USE) */
    g &= k;
    /* FAKEMATCH: RAC1's win_shift/win_unshift pair with the shadow DRAW removed, on stand-in
       globals. combine cancels (a + x) - x, deletes the loads and leaves USE insns of k and g at the
       block head (no code, one issue slot each); k and g are set again below, so the USEs
       anti-depend on `lui s0` / `lw v1,0x30` and fill retail's two empty slots. */
    if (g) {
        gfx_disable_screen_flag();
    }
    DRAW(colour, text);
    if (label->flags & LABEL_PLAIN) {
        gfx_enable_screen_flag();
    }
    if (label->flags & LABEL_SCROLLS) {
        /* FAKEMATCH: y holds gap*3 and then the s[0] copy, so the lhu waits for the add that
           reads gap*3 (anti dependence) as in retail. */
        y = g_label_line_height << 1; y += g_label_line_height;
        x = (unsigned short)win.text_height + y;
        y = (unsigned short)win.top;
        win.y = win.y + x;
        win.top = y;
        /* FAKEMATCH: second dead shift/unshift pair (USE slots at the block head) */
        m = g_label_centered_flag; g = g_label_origin_y;
        win.y += m; win.top += g; win.y -= m; win.top -= g;
        DRAW(colour, text);
        if (label->flags & LABEL_SCROLLS) {
            label->scroll_offset += (g_pad_state.held & (PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1)) == 0xF ? 10 : 3;
            label->scroll_offset %= (win.text_height + g_label_line_height * 3) << 4;
        }
    }
    DoGifPaging();
    return 2;
}
