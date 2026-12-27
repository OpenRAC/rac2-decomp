#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"
#include "structs/gs_packet.h"
#include "game/render.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "game/text.h"
/* menu_label_draw_pal (2,420 bytes, PAL): the PAL copy of menu_label_draw (src/game/render/menu_label_draw.c).
 * A FAKEMATCH unit (owner rulings of 14 November 2026 for src/pal/ and for this function's order
 * hints; config/fakematch.tsv). Each site is marked below.
 * Adapted from v1.01: 50 Hz frame counts ((n * 5 + 2) / d with d = 6 through an inline, so the div
 * keeps its trap), text id 0xBD1, and each DRAW becomes DRAW_SCALED: FontPrintWindow_pal at scale
 * 0.85f when the screen pointer at g_hud_screen_data + 0x14 is g_hud_screen_default, else text_window_print_unit_scale.
 * The callee-saved order (a23 s3, wflags s4, a21 s5, &win s6, text s7, tex fp) comes from a plain
 * if/else macro (one &win pseudo) plus do { } while (0) groups, which double the weight of the
 * references inside (flow counts loop depth). The v1.01 clip/scroll fakematches (dead shift/unshift
 * pairs, y reuse) are ported; the scroll pair as s5+, s0+, s0-, s5- gives retail's store order.
 * The clip mask in t0 and the scroll address in t2: retail's allocation of these two blocks is
 * reproduced only with dead values that occupy registers until reload (combine keeps the sets it
 * would delete, -frac2-combine-keep-dead-sets; flow2 deletes them after reload) and with the
 * order of the first scheduling pass given as a list (#pragma rac2_sched1_order); the order of
 * the second pass in the same two blocks is given as a list too (#pragma rac2_sched2_order).
 * The lists name insn UIDs, so they hold for this source and these flags only: any change to the
 * function needs new lists. */
#include "structs/weapon_row.h"
#include "structs/font_window.h"
#include "structs/menu_item.h"
typedef struct { char pad[0x14]; char *screen; } Screen;
extern char g_str_label_text_a[], g_str_label_text_b[], g_str_two_string_fmt[], g_str_label_text_c[];
extern unsigned char g_font_glyphs_small[], g_font_glyphs_large[], g_font_glyphs_medium[], g_item_slot_to_record[];
extern unsigned char g_item_owned_flags[] MACRO_ADDR, g_game_flag_table[] MACRO_ADDR, g_skill_points[] MACRO_ADDR;
extern int g_selected_map_index NOT_SDA;
extern int g_is_pal_video[] MACRO_ADDR;
extern int g_current_map_index __attribute__((sda));
extern int g_label_default_color __attribute__((sda));
extern int g_label_line_height __attribute__((sda));
extern int g_label_centered_flag __attribute__((sda));
extern int g_label_origin_y __attribute__((sda));
extern int g_label_outline_flag __attribute__((sda));
extern char g_page_map_missions[];
extern int sprintf(char *, const char *, ...);
extern void SetupGifPaging(int);
extern void text_window_print_unit_scale(void *, long, char *, long, long, unsigned char *);
extern void FontPrintWindow_pal(void *, long, char *, long, long, unsigned char *, float);
extern char g_hud_screen_data[];
extern char g_hud_screen_default[];
#define TEXT(id) GetLocalizedString(id)
#define DRAW(c,t) text_window_print_unit_scale(&win,c,t,-1,tex,glyphs)
#define SCREEN (((Screen *)g_hud_screen_data)->screen)
/* Both arms name &win, so GCSE keeps one pseudo for it at all six draws (an inline function
   left the later copies rematerialised). */
#define DRAW_SCALED(c,t) if (SCREEN == g_hud_screen_default) FontPrintWindow_pal(&win, c, t, -1, tex, glyphs, 0.85f); else text_window_print_unit_scale(&win, c, t, -1, tex, glyphs)
/* 60 Hz frame count to 50 Hz, rounded. */
static inline int pal_frames(int n, int d) { return (n * 5 + 2) / d; }
static inline int translated_edge(int extent, int origin) { return extent + origin; }
static inline void set_anchor(FontWindow *window, unsigned short anchor) { window->y = anchor; }
static inline void set_top(FontWindow *window, unsigned short top) { window->top = top; }
static inline void set_window_vertical(FontWindow *window, unsigned short top, unsigned short anchor) { window->y = anchor; window->top = top; }
/* FAKEMATCH: the #pragma rac2_sched1_order list fixes the pre-reload order of the clip and scroll
   blocks, which decides local-alloc's and global-alloc's registers there (mask t0, address t2) */
#pragma rac2_sched1_order 1451 1628 1697 1630 1633 1580 1632 1636 1566 1569 1643 1560 1591 1671 1562 1701
#pragma rac2_sched1_order 1589 1699 1614
/* FAKEMATCH: the #pragma rac2_sched2_order list fixes the post-reload order of the same blocks */
#pragma rac2_sched2_order 1398 1401 1404 1697 1571 1693 1665
int menu_label_draw_pal(MenuLabel *text_label) {
    char buf[0x40];
    int id;
    int helpResult;
    int originY, originX;
    FontWindow win;
    FontWindow tmp;
    char *text = g_str_label_text_a;
    unsigned char *glyphs = g_font_glyphs_small;
    int font;
    int font_flags, content_flags, g, draw_flags, content, variant = 0, center_y, center_x, colour, limit, wflags;
    /* GetEffectTextureDescriptor's TEX0 is 64 bits, and FontPrintWindow reads all of them: on the console the
       register keeps them whatever the C says, on a PC an int keeps only the low half. */
    long tex;
    int y, x, m; /* FAKEMATCH: y/x/m only serve the second scroll block below */
    int k;       /* FAKEMATCH: shift stand-in, then the 0x20000 mask (s0) */

    font = 1;
    font_flags = *(int *)((u8 *)text_label + 0x30);
    if (font_flags & 8) {
        font = 3;
        glyphs = g_font_glyphs_large;
    }
    if (font_flags & LABEL_SMALL_FONT) {
        font = 2;
        glyphs = g_font_glyphs_medium;
    }
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX);
    ((void (*)(int, long))VU1_addGSregister)(0x47, 0x2004B);

    content_flags = *(int *)((u8 *)text_label + 0x30);
    if (content_flags & 0x20) {
        content = g_current_map_index - 1;
        if ((unsigned int)content >= 0x12) {
            content = -1;
        }
    } else if (content_flags & LABEL_OF_SELECTED_LEVEL) {
        content = g_selected_map_index - 1;
    } else if (content_flags & 4) {
        if (*(int *)((u8 *)text_label + 0x44) < pal_frames(g_label_default_color, 6)) {
            *(int *)((u8 *)text_label + 0x44) = pal_frames(g_label_default_color, 6);
        }
        content = 0;
        *(int *)((u8 *)text_label + 0x48) = 0;
        *(int *)((u8 *)text_label + 0x4C) = 0;
    } else if (content_flags & 0x80) {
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
        *(int *)((u8 *)text_label + 0x34) = 0xFFFF;
        text_find_pair_in_table(id, 0, (unsigned short *)((u8 *)text_label + 0x34));
    } else {
        MenuGridCell *cell;
        int item;
        cell = (MenuGridCell *)(((MenuGrid *)g_menu_system.current->focus)->selected_cell * sizeof(MenuGridCell) + (int)((MenuGrid *)g_menu_system.current->focus)->cells);
        item = cell->item;
        variant = 0;
        if (cell->kind == 0)
            variant = g_weapon_table[g_item_slot_to_record[item]].level != 0;
        content = item;
    }

    if (*(int *)((u8 *)text_label + 0x44) == -1) {
        *(int *)((u8 *)text_label + 0x44) = pal_frames(g_label_default_color, 6);
        *(int *)((u8 *)text_label + 0x48) = content;
        *(int *)((u8 *)text_label + 0x4C) = variant;
    }
    if (content != *(int *)((u8 *)text_label + 0x48)) {
        int fade;
        limit = pal_frames(g_label_default_color, 6);
        if (limit < *(int *)((u8 *)text_label + 0x44)) {
            *(int *)((u8 *)text_label + 0x44) = pal_frames(g_label_default_color, 6);
        }
        fade = *(int *)((u8 *)text_label + 0x44);
        { int was = fade < 1; fade--; if (was) fade = 0; }
        { int was = fade < 1; fade--; if (was) fade = 0; }
        { int was = fade < 1; fade--; if (was) fade = 0; }
        *(int *)((u8 *)text_label + 0x44) = fade;
        if (fade != 0) {
            content = *(int *)((u8 *)text_label + 0x48);
            variant = *(int *)((u8 *)text_label + 0x4C);
        } else {
            *(int *)((u8 *)text_label + 0x48) = content;
            *(int *)((u8 *)text_label + 0x4C) = variant;
            *(int *)((u8 *)text_label + 0x30) &= ~0x400;
            *(int *)((u8 *)text_label + 0x3C) = 0;
        }
    } else {
        *(int *)((u8 *)text_label + 0x44) += 3;
    }

    g = *(int *)((u8 *)text_label + 0x30);
    if (g & 4) {
        if (*(int *)((u8 *)text_label + 0x34) == 0) {
            return 1;
        }
        text = TEXT(*(int *)((u8 *)text_label + 0x34));
    } else if (g & 0x1000) {
        if (*(int *)((u8 *)text_label + 0x34) == 0xFFFF) {
            return 1;
        }
        if (*(int *)((u8 *)text_label + 0x34) == 0) return 1;
        text = TEXT(*(int *)((u8 *)text_label + 0x34));
    } else if ((g & 0x100) && content == -1) {
        text = g_str_label_text_b;
    } else if (*(int *)((u8 *)text_label + 0x34) != 0) {
        unsigned int at = (unsigned int)(content * *(int *)((u8 *)text_label + 0x38)) >> 2 << 2;
        char *table = *(char **)((u8 *)text_label + 0x34);
        text = TEXT(*(int *)(at + (unsigned int)(table + variant * 4)));
    }
    if ((*(int *)((u8 *)text_label + 0x30) & 0x11E4) == 0 && ((unsigned char *)&g_item_owned_flags)[content] == 0) {
        text = g_str_label_text_b;
    }
    if (*(int *)((u8 *)text_label + 0x30) & 0x200) {
        unsigned int at = (unsigned int)(content * *(int *)((u8 *)text_label + 0x38)) >> 2 << 2;
        char *table = *(char **)((u8 *)text_label + 0x34);
        int id = *(int *)(at + (unsigned int)table);
        if (id != 0xB4B && id != 0xB52 && id != 0xB56) {
            do { /* FAKEMATCH: loop group weights the text references (allocation priority) */
            sprintf(buf, g_str_two_string_fmt, TEXT(0xB44), text);
            text = buf;
            } while (0);
        }
    }
    draw_flags = *(int *)((u8 *)text_label + 0x30);
    center_x = *(int *)((u8 *)text_label + 0x18) + *(int *)((u8 *)text_label + 0x20) / 2;
    center_y = *(int *)((u8 *)text_label + 0x1C) + *(int *)((u8 *)text_label + 0x24) / 2;
    if ((draw_flags & 0x4004) == 0x4004 && *(int *)((u8 *)text_label + 0x34) == 0x112D) {
        menu_list_active_entries((int *)0x70000000, &helpResult, 0, 0);
        if (helpResult < 0) text = TEXT(0x112C);
        center_y += 8;
    }
    if (*(int *)((u8 *)text_label + 0x30) & 0x800) if (g_skill_points[content] == 0) {
        text = TEXT(0xBD1);
        draw_flags |= 3;
    }
    if (text == 0) {
        text = g_str_label_text_c;
    }
    do { /* FAKEMATCH: nested loop groups weight the wflags/center_x references (allocation priority) */
    wflags = 8;
    do {
    if (draw_flags & 1) {
        wflags = 9;
        center_x = *(int *)((u8 *)text_label + 0x20) / 2;
    }
    } while (0);
    } while (0);
    if (draw_flags & 2) {
        wflags |= 2;
        center_y = *(int *)((u8 *)text_label + 0x24) / 2;
    }

    SetupGifPaging(0);
    tex = GetEffectTextureDescriptor(font);
    if (SCREEN == g_page_map_missions || g_label_centered_flag != 0) { do { originY = center_y; do originX = center_x + 1; while (0); } while (0); /* FAKEMATCH: loop groups weight center_y/center_x */ } else { originX = 1; originY = g_label_origin_y; }
    memset(&tmp, 0, 0x18);
    tmp.top = originY;
    tmp.bottom = (u16)text_label->screen.height + originY;
    tmp.left = originX;
    tmp.right = translated_edge((u16)text_label->screen.width, originX - 4);
    tmp.x = center_x;
    tmp.y = center_y - (*(int *)((u8 *)text_label + 0x3C) >> 4);
    tmp.line_height = g_label_line_height;
    tmp.flags = wflags;
    tmp.y_part = -(*(unsigned short *)((u8 *)text_label + 0x3C) & 0xF);
    win = tmp;
    if (g_label_outline_flag) gfx_draw_box_outline(win.top, win.bottom, win.left, win.right, 0x40303030);
    if (*(int *)((u8 *)text_label + 0x30) & 0x10000) {
        win.bottom = (u16)text_label->screen.height - 1;
    }
    colour = 0x80F0F0F0;
    win.flags |= 4;
    DRAW_SCALED(colour, text);
    win.flags ^= 4;
    if (!(*(int *)((u8 *)text_label + 0x30) & 0x2000) && !(win.text_height + 4 < win.bottom - win.top)) {
        if (!(*(int *)((u8 *)text_label + 0x30) & 0x400)) {
            *(int *)((u8 *)text_label + 0x30) |= 0x400;

        }
    } else {
        if (*(int *)((u8 *)text_label + 0x30) & 0x400)
            *(int *)((u8 *)text_label + 0x30) ^= 0x400;
        *(int *)((u8 *)text_label + 0x3C) = 0;
    }

    id = *(int *)((u8 *)text_label + 0x3C);
    id >>= 4;
    id = center_y - id;
    set_anchor(&win, id);
    /* FAKEMATCH: dead shift/unshift on stand-in globals (v1.01 menu_label_draw's win_shift/win_unshift) */
    m = g_label_origin_y; k = g_label_centered_flag;
    win.y += m; win.y += k; win.y -= m;
    m = *(int *)((u8 *)text_label + 0x30);
    set_top(&win, win.top);
    win.y -= k; /* FAKEMATCH: unshift after the s[0] copy */
    k = 0x20000; /* FAKEMATCH: mask kept in the reused stand-in */
    m &= k;
    if (m) {
        gfx_disable_screen_flag();
    }
    DRAW_SCALED(colour, text);
    if (*(int *)((u8 *)text_label + 0x30) & 0x20000) {
        gfx_enable_screen_flag();
    }
    if (*(int *)((u8 *)text_label + 0x30) & 0x400) {
        /* FAKEMATCH: y holds gap*3 and then the s[0] copy */
        y = g_label_line_height << 1; y += g_label_line_height;
        x = (unsigned short)win.text_height + y;
        y = (unsigned short)win.top;
        win.top = y;
        win.y = win.y + x;
        /* FAKEMATCH: second dead shift/unshift pair */
        m = g_label_centered_flag; k = g_label_origin_y;
        win.y += m; win.top += k; win.top -= k; win.y -= m;
        /* FAKEMATCH: dead stand-in values: combine cancels the pairs, the four loads stay until
           reload and hold a2..t1 while the scroll address is live, then flow2 deletes them */
        { int sa = g_label_outline_flag, sb = g_label_default_color, sc = g_current_map_index, sd = g_selected_map_index;
        win.y += sa + sb; win.y -= sa + sb; win.top += sc + sd; win.top -= sc + sd; }
        DRAW_SCALED(colour, text);
        if (*(int *)((u8 *)text_label + 0x30) & 0x400) {
            text_label->scroll_offset += (g_pad_state.held & (PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1)) == 0xF ? 10 : 3;
            text_label->scroll_offset %= (win.text_height + g_label_line_height * 3) << 4;
        }
    }
    DoGifPaging();
    return 2;
}
