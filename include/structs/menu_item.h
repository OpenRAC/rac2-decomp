#ifndef STRUCTS_MENU_ITEM_H
#define STRUCTS_MENU_ITEM_H
#include "common.h"

/* MenuTextItem.action: what Cross does on the entry. Also UiOptionRow.action. */
enum MenuListAction {
    LIST_DOES_NOTHING = 0,
    LIST_REFUSES = 2, /* only a sound; its text is drawn as "???" */
    LIST_OPENS_PAGE = 3,
    LIST_SAVES = 4, /* opens a page of saves, for saving */
    LIST_LOADS = 5,
    LIST_PLAYS_SCENE = 6,
    LIST_PLAYS_MOVIE = 7,
    LIST_PLAYS_MOVIE_IN_LANGUAGE = 8,
    LIST_SETS_LANGUAGE = 9,
    LIST_PLAYS_MOVIE_LANGUAGE_0 = 10,
    LIST_QUITS_GAME = 12
};

/* An entry of a list; a text of 0 ends the list. */
typedef struct MenuTextItem {
    s16 text; /* 0x0 */
    s16 action; /* 0x2: enum MenuListAction */
    s32 value; /* 0x4: a page, movie, level or language */
    s16 subtext; /* 0x8: second line, 0 = none */
    s16 fade_timer; /* 0xA: up while selected, down otherwise */
} MenuTextItem;

/* The texts of a level in the list of levels: menu_build_level_rows copies them into a MenuPageItem. */
typedef struct LevelMenuText {
    u16 name; /* 0x0 */
    u16 unk_02;
    u16 subtext; /* 0x4 */
    u8 unk_06[6];
} LevelMenuText;

/* A MenuTextItem that opens a page. */
typedef struct MenuPageItem {
    u16 text; /* 0x0 */
    u16 action; /* 0x2: LIST_OPENS_PAGE */
    void *page; /* 0x4 */
    u16 subtext; /* 0x8 */
    u16 fade_timer; /* 0xA */
} MenuPageItem;

/* A cell of a grid of items. rac1-decomp's record (GPL-3.0). */
typedef struct MenuGridCell {
    u16 icon; /* 0x0 */
    s16 frame; /* 0x2: the first frame of the icon */
    s16 kind; /* 0x4: 0: an item, else a flag of the game (2: always there) */
    s16 item; /* 0x6 */
    s16 stream_entry; /* 0x8: the picture that shows it */
} MenuGridCell;

#endif
