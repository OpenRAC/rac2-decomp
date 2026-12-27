#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"
#include "structs/gs_packet.h"
#include "game/render.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "game/text.h"
/* menu_label_draw_us2 (2,108 bytes, USA v2.00), G8: the v2.00 copy of menu_label_draw
 * (src/game/render/menu_label_draw.c), adapted: text ids 0x31B9/0x31B8/0x2C56, gap constant 16
 * (s[8] = 16, scroll pitch 48), a new $gp word g_last_window_value (the last w+0x34 seen: a change of
 * it restarts the scroll at -(height * 8)).
 * Rules: -frac2-keep-user-copies(-strict) and -frac2-combine-keep-dead-sets keep the dead user
 * copies sa/sb/ta/tb of the clip block; -frac2-sched-keep-live-length gives text the global-alloc
 * priority that puts it in $fp and tex in $s7 (no -frac2-sched-const-first: it hoists the 16).
 * FAKEMATCH: the clip block and the scroll DRAW are ordered by instruction lists before reload
 * (#pragma rac2_sched1_order) and after reload (#pragma rac2_sched2_order); further sites are the
 * volatile store keeping the sum's store before the modulo, y reuse in the scroll copy, and the
 * dead win_shift/unshift of menu_label_draw in the clip block. */
#include "structs/weapon_row.h"
typedef struct { short s[12]; } Win;
typedef struct { char pad[0x3C]; int so; } LabelSO;
extern char g_str_label_text_a[], g_str_label_text_b[], g_str_two_string_fmt[], g_str_label_text_c[];
extern unsigned char g_font_glyphs_small[], g_font_glyphs_large[], g_font_glyphs_medium[], g_item_slot_to_record[];
extern unsigned char g_item_owned_flags[] MACRO_ADDR, g_game_flag_table[] MACRO_ADDR, g_item_enabled_flags[] MACRO_ADDR;
extern int g_selected_map_index NOT_SDA;
extern int g_is_pal_video[] MACRO_ADDR;
extern int g_current_map_index __attribute__((sda));
extern int g_label_default_color __attribute__((sda));
extern int g_label_centered_flag __attribute__((sda));
extern int g_label_origin_y __attribute__((sda));
extern int g_label_outline_flag __attribute__((sda));
extern int g_last_window_value __attribute__((sda));
extern char g_page_map_missions[];
extern int sprintf(char *, const char *, ...);
extern void SetupGifPaging(int);
#define TEXT(id) GetLocalizedString(id)
#define DRAW(c,t) FontPrintWindow(&win,c,t,-1,tex,glyphs)
static inline int translated_edge(int extent, int origin) { return extent + origin; }
static inline void set_anchor(Win *p, unsigned short anchor) { p->s[5] = anchor; }
static inline void set_top(Win *p, unsigned short top) { p->s[0] = top; }
static inline void set_window_vertical(Win *p, unsigned short top, unsigned short anchor) { p->s[5] = anchor; p->s[0] = top; }
/* FAKEMATCH: the #pragma rac2_sched1_order list below fixes the pre-reload order of the clip
   block (after the w+0x34 test), which gives its registers the retail allocation */
#pragma rac2_sched1_order 1250 1308 1270 1272 1253 1256 1333 1305 1313 1275 1319 1277 1310 1330 1336 1339
/* FAKEMATCH: the #pragma rac2_sched2_order lists below fix the post-reload order of the clip
   block (w+0x34 loaded before w+0x30, lui s0 after the lhu, sh 0x40 before the and) and of the
   scroll DRAW (lw t1 before the add, addiu a3 before sh 0x4A) */
#pragma rac2_sched2_order 1308 1305 1313 1333 1256 1310 1319
#pragma rac2_sched2_order 1411 1394 1421 1391 1415 1396 1419 1399 1413 1417 1405 1402
/* Draws one line of help or item text inside a menu label box, and scrolls it when it is too long to fit (USA v2.00). */
int menu_label_draw_us2(LabelSO *label) {
    char buf[0x40];
    int id;
    int helpResult;
    int origin_y, origin_x;
    Win win;
    Win tmp;
    char *text = g_str_label_text_a;
    unsigned char *glyphs = g_font_glyphs_small;
    int font;
    int font_flags, content_flags, text_flags, layout_flags, content, variant = 0, center_y, center_x, colour, limit, wflags;
    /* GetEffectTextureDescriptor's TEX0 is 64 bits, and FontPrintWindow reads all of them: on the console the
       register keeps them whatever the C says, on a PC an int keeps only the low half. */
    long tex;
    int clip_flags, anchor, k, sa, sb, ta, tb;
    int y, x; /* FAKEMATCH: y/x only serve the second scroll block below */

    font = 1;
    font_flags = *(int *)((u8 *)label + 0x30);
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

    content_flags = *(int *)((u8 *)label + 0x30);
    if (content_flags & LABEL_OF_THIS_LEVEL) {
        content = g_current_map_index - 1;
        if ((unsigned int)content >= 0x12) {
            content = -1;
        }
    } else if (content_flags & LABEL_OF_SELECTED_LEVEL) {
        content = g_selected_map_index - 1;
    } else if (content_flags & LABEL_TEXT) {
        limit = g_label_default_color;
        if (*(int *)((u8 *)label + 0x44) < limit) {
            *(int *)((u8 *)label + 0x44) = g_label_default_color;
        }
        content = 0;
        *(int *)((u8 *)label + 0x48) = 0;
        *(int *)((u8 *)label + 0x4C) = 0;
    } else if (content_flags & LABEL_OF_LIST_ENTRY) {
        content = *(int *)((*(char **)((char *)g_menu_system.current + 0xE8)) + 0x40);
        if (content_flags & LABEL_BY_VIDEO_MODE) {
            variant = g_is_pal_video[0] != 0;
        }
    } else if (content_flags & LABEL_OF_GRID_CELL) {
        char *cell;
        content = *(int *)((*(char **)((char *)g_menu_system.current + 0xE8)) + 0x3C);
        cell = *(char **)((*(char **)((char *)g_menu_system.current + 0xE8)) + 0x48) + content * 10;
        if (*(short *)(cell + 4) == 0) {
            id = g_item_owned_flags[*(short *)(cell + 6)];
        } else {
            id = g_game_flag_table[*(short *)(cell + 6)];
        }
        if (id == 0) {
            content = -1;
            limit = 0;
        }
    } else if (content_flags & LABEL_HELP) {
        char *st = (g_menu_system.current->focus);
        content = *(int *)(st + 0x40);
        id = *(short *)(*(char **)(st + 0x34) + content * 12);
        *(int *)((u8 *)label + 0x34) = 0xFFFF;
        text_find_pair_in_table(id, 0, (unsigned short *)((u8 *)label + 0x34));
    } else {
        char *cell;
        int k;
        cell = (char *)(*(int *)((*(char **)((char *)g_menu_system.current + 0xE8)) + 0x3C) * 10 + *(int *)((*(char **)((char *)g_menu_system.current + 0xE8)) + 0x48));
        k = *(short *)(cell + 6);
        variant = 0;
        if (*(short *)(cell + 4) == 0)
            variant = g_weapon_table[g_item_slot_to_record[k]].level != 0;
        content = k;
    }

    if (*(int *)((u8 *)label + 0x44) == -1) {
        *(int *)((u8 *)label + 0x44) = g_label_default_color;
        *(int *)((u8 *)label + 0x48) = content;
        *(int *)((u8 *)label + 0x4C) = variant;
    }
    if (content != *(int *)((u8 *)label + 0x48)) {
        int fade;
        limit = g_label_default_color;
        if (limit < *(int *)((u8 *)label + 0x44)) {
            *(int *)((u8 *)label + 0x44) = g_label_default_color;
        }
        fade = *(int *)((u8 *)label + 0x44);
        { int was = fade < 1; fade--; if (was) fade = 0; }
        { int was = fade < 1; fade--; if (was) fade = 0; }
        { int was = fade < 1; fade--; if (was) fade = 0; }
        *(int *)((u8 *)label + 0x44) = fade;
        if (fade != 0) {
            content = *(int *)((u8 *)label + 0x48);
            variant = *(int *)((u8 *)label + 0x4C);
        } else {
            *(int *)((u8 *)label + 0x48) = content;
            *(int *)((u8 *)label + 0x4C) = variant;
            *(int *)((u8 *)label + 0x30) &= ~LABEL_SCROLLS;
            *(int *)((u8 *)label + 0x3C) = 0;
        }
    } else {
        *(int *)((u8 *)label + 0x44) += 3;
    }

    text_flags = *(int *)((u8 *)label + 0x30);
    if (text_flags & LABEL_TEXT) {
        if (*(int *)((u8 *)label + 0x34) == 0) {
            return 1;
        }
        text = TEXT(*(int *)((u8 *)label + 0x34));
    } else if (text_flags & LABEL_HELP) {
        if (*(int *)((u8 *)label + 0x34) == 0xFFFF) {
            return 1;
        }
        if (*(int *)((u8 *)label + 0x34) == 0) return 1;
        text = TEXT(*(int *)((u8 *)label + 0x34));
    } else if ((text_flags & LABEL_OF_GRID_CELL) && content == -1) {
        text = g_str_label_text_b;
    } else if (*(int *)((u8 *)label + 0x34) != 0) {
        unsigned int at = (unsigned int)(content * *(int *)((u8 *)label + 0x38)) >> 2 << 2;
        char *table = *(char **)((u8 *)label + 0x34);
        text = TEXT(*(int *)(at + (unsigned int)(table + variant * 4)));
    }
    if ((*(int *)((u8 *)label + 0x30) & 0x11E4) == 0 && ((unsigned char *)&g_item_owned_flags)[content] == 0) {
        text = g_str_label_text_b;
    }
    if (*(int *)((u8 *)label + 0x30) & LABEL_PLANET) {
        unsigned int at = (unsigned int)(content * *(int *)((u8 *)label + 0x38)) >> 2 << 2;
        char *table = *(char **)((u8 *)label + 0x34);
        int id = *(int *)(at + (unsigned int)table);
        if (id != 0xB4B && id != 0xB52 && id != 0xB56) {
            sprintf(buf, g_str_two_string_fmt, TEXT(0xB44), text);
            text = buf;
        }
    }
    layout_flags = *(int *)((u8 *)label + 0x30);
    center_x = *(int *)((u8 *)label + 0x18) + *(int *)((u8 *)label + 0x20) / 2;
    center_y = *(int *)((u8 *)label + 0x1C) + *(int *)((u8 *)label + 0x24) / 2;
    if ((layout_flags & 0x4004) == 0x4004 && *(int *)((u8 *)label + 0x34) == 0x31B9) {
        menu_list_active_entries((int *)0x70000000, &helpResult, 0, 0);
        if (helpResult < 0) text = TEXT(0x31B8);
        center_y += 8;
    }
    if (*(int *)((u8 *)label + 0x30) & LABEL_SKILL_POINT) if (g_item_enabled_flags[content] == 0) {
        text = TEXT(0x2C56);
        layout_flags |= 3;
    }
    if (text == 0) {
        text = g_str_label_text_c;
    }
    wflags = 8;
    if (layout_flags & LABEL_CENTER_X) {
        wflags = 9;
        center_x = *(int *)((u8 *)label + 0x20) / 2;
    }
    if (layout_flags & LABEL_CENTER_Y) {
        wflags |= 2;
        center_y = *(int *)((u8 *)label + 0x24) / 2;
    }

    SetupGifPaging(0);
    tex = GetEffectTextureDescriptor(font);
    if ((char *)g_menu_system.current == g_page_map_missions || g_label_centered_flag != 0) { origin_y = center_y; origin_x = center_x + 1; } else { origin_x = 1; origin_y = g_label_origin_y; }
    memset(&tmp, 0, 0x18);
    tmp.s[0] = origin_y;
    tmp.s[1] = *(unsigned short *)((u8 *)label + 0x24) + origin_y;
    tmp.s[2] = origin_x;
    tmp.s[3] = translated_edge(*(unsigned short *)((u8 *)label + 0x20), origin_x - 4);
    tmp.s[4] = center_x;
    tmp.s[5] = center_y - (*(int *)((u8 *)label + 0x3C) >> 4);
    tmp.s[8] = 16;
    tmp.s[9] = wflags;
    tmp.s[11] = -(*(unsigned short *)((u8 *)label + 0x3C) & 0xF);
    win = tmp;
    if (g_label_outline_flag) gfx_draw_box_outline(win.s[0], win.s[1], win.s[2], win.s[3], 0x40303030);
    if (*(int *)((u8 *)label + 0x30) & LABEL_FULL_HEIGHT) {
        win.s[1] = *(unsigned short *)((u8 *)label + 0x24) - 1;
    }
    colour = 0x80F0F0F0;
    win.s[9] |= 4;
    DRAW(colour, text);
    win.s[9] ^= 4;
    if (!(*(int *)((u8 *)label + 0x30) & LABEL_NEVER_SCROLLS) && !(win.s[7] + 4 < win.s[1] - win.s[0])) {
        if (!(*(int *)((u8 *)label + 0x30) & LABEL_SCROLLS)) {
            *(int *)((u8 *)label + 0x30) |= LABEL_SCROLLS;
        }
    } else {
        if (*(int *)((u8 *)label + 0x30) & 0x400)
            *(int *)((u8 *)label + 0x30) ^= LABEL_SCROLLS;
        *(int *)((u8 *)label + 0x3C) = 0;
    }
    if (g_last_window_value != *(int *)((u8 *)label + 0x34) && (*(int *)((u8 *)label + 0x30) & 0x400)) {
        *(int *)((u8 *)label + 0x3C) = -(*(int *)((u8 *)label + 0x24) * 8);
    }
    anchor = *(int *)((u8 *)label + 0x3C);
    anchor >>= 4;
    anchor = center_y - anchor;
    set_anchor(&win, anchor);
    /* FAKEMATCH: dead shift/unshift on stand-in globals (RAC1 win_shift/win_unshift without the
       shadow DRAW), as in func_002CC6B0: combine cancels it and leaves USE insns at the block head. */
    sa = g_label_origin_y; sb = g_label_centered_flag;
    ta = sa; tb = sb;
    win.s[5] += ta; win.s[5] += tb; win.s[5] -= ta;
    clip_flags = *(int *)((u8 *)label + 0x30);
    g_last_window_value = *(int *)((u8 *)label + 0x34);
    set_top(&win, win.s[0]);
    win.s[5] -= tb; /* FAKEMATCH: unshift after the s[0] copy */
    k = LABEL_PLAIN; /* FAKEMATCH: mask kept in the reused stand-in */
    clip_flags &= k;
    if (clip_flags) {
        gfx_disable_screen_flag();
    }
    DRAW(colour, text);
    if (*(int *)((u8 *)label + 0x30) & LABEL_PLAIN) {
        gfx_enable_screen_flag();
    }
    if (*(int *)((u8 *)label + 0x30) & LABEL_SCROLLS) {
        /* FAKEMATCH: y holds s[5] + 48 and then the s[0] copy, so the lhu waits for the add
           that reads it (anti dependence) as in retail. */
        y = (unsigned short)win.s[5] + 48;
        x = (unsigned short)win.s[7] + y;
        y = (unsigned short)win.s[0];
        win.s[0] = y;
        win.s[5] = x;
        DRAW(colour, text);
        if (*(int *)((u8 *)label + 0x30) & LABEL_SCROLLS) {
            /* FAKEMATCH: volatile store keeps the sum's store, which the constant gap no longer
               protects from flow's dead-store deletion */
            int so = label->so + ((g_pad_state.held & (PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1)) == 0xF ? 10 : 3);
            ((volatile LabelSO *)label)->so = so;
            label->so = so % ((win.s[7] + 48) << 4);
        }
    }
    DoGifPaging();
    return 2;
}
