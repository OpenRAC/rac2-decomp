#ifndef STRUCTS_MENU_H
#define STRUCTS_MENU_H

#include "common.h"
#include "structs/vector.h"
#include "names.h"

struct Moby;
struct MenuScreen;
struct MenuGridCell;

/*
 * The pages of the pause menu. A page has up to 14 screens; each screen has its place, four functions and data of its
 * own kind. See docs/game/ui.md. The layouts of the screens are RAC1's; the page and the system moved a little.
 */

/* MenuSystem.state */
enum MenuState {
    MENU_CLOSED = 0,
    MENU_SETS_UP = 1,
    MENU_SETS_UP_2 = 2,
    MENU_CHANGES_PAGE = 3, /* the next update opens MenuSystem.next */
    MENU_IS_OPEN = 4,
    MENU_IS_CLOSING = 5
};

/* MenuSystem.opened_as: which page comes first. */
enum MenuKind {
    MENU_START = 1,
    MENU_MAP = 2,
    MENU_NO_PAGE = 3,
    MENU_PLANETS = 4, /* choose the planet to fly to */
    MENU_SAVE_AT_END = 5, /* after the last movie: save the game */
    MENU_TITLE = 6,
    MENU_LEVEL_SELECT = 8, /* a list of all levels; for the developers (assumed) */
    MENU_EMPTY_PAGE = 10,
    MENU_ASK_SAVE_AT_END = 11 /* as 5, with a question first */
};

/* MenuSystem.close_request: what comes after the menu. */
enum MenuClose {
    MENU_STAYS_OPEN = 0,
    MENU_CLOSE = 1,
    MENU_CLOSE_TRAVEL = 2, /* to the planet that was chosen */
    MENU_CLOSE_MOVIE = 3, /* the number is in action_value, also for the next three */
    MENU_CLOSE_MOVIE_IN_LANGUAGE = 4,
    MENU_CLOSE_SCENE = 5,
    MENU_CLOSE_MOVIE_LANGUAGE_0 = 6
};

#define MENU_PANELS 14

/* MenuScreen.flags */
enum MenuScreenFlags {
    MENU_SCREEN_DRAWS_DIRECTLY = 1, /* on the screen, not through a texture */
    MENU_SCREEN_FIRST = 2, /* drawn before the others */
    MENU_SCREEN_HIDDEN = 4
};

/* What every screen starts with. */
typedef struct MenuScreen {
    s32 (*update)(struct MenuScreen *screen); /* 0x00: 1 closes the menu, -1 too */
    s32 (*draw)(struct MenuScreen *screen); /* 0x04 */
    void (*enter)(struct MenuScreen *screen, s32 is_focus); /* 0x08 */
    void (*leave)(struct MenuScreen *screen, s32 is_focus); /* 0x0C */
    s32 flags; /* 0x10: enum MenuScreenFlags */
    s32 unk_14;
    s32 x; /* 0x18: left edge */
    s32 y; /* 0x1C: top edge */
    s32 width; /* 0x20 */
    s32 height; /* 0x24 */
    s32 unk_28[2];
} MenuScreen;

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

/* MenuList.flags */
enum MenuListFlags {
    LIST_ONLY_BUTTONS = 0x1, /* the arrow buttons move the choice, the stick does not */
    LIST_NO_HIGHLIGHT = 0x2,
    LIST_LARGE_FONT = 0x4,
    LIST_SMALL_FONT = 0x8,
    LIST_FIXED_ROWS = 0x10, /* the rows are as high as the font, not spread over the panel */
    LIST_CHOOSES_PLANET = 0x20, /* the entries are planets; leaving it means to stay on this one */
    LIST_LEFT = 0x40,
    LIST_PLAIN = 0x80, /* no colour codes in the text */
    LIST_L1_R1 = 0x100, /* L1 and R1 move the selection too */
    LIST_SKILL_POINTS = 0x200, /* a mark before each entry: is the skill point done? */
    LIST_CENTER = 0x400,
    LIST_LANGUAGES = 0x800, /* a mark before the language of the game */
    LIST_WRAPS = 0x1000,
    LIST_LEFT_IN_MIDDLE = 0x4000, /* every row starts where the widest one does */
    LIST_SCROLLS_AT_ONCE = 0x8000, /* for one frame: scrolls to the chosen entry without moving there */
    LIST_NEVER_SCROLLS = 0x10000,
    LIST_SMALL_IF_WIDE = 0x20000 /* with LIST_LEFT_IN_MIDDLE: the small font when a row does not fit */
};

/* MenuPicture.flags: which picture the screen shows, and how it is read. */
enum MenuStreamFlags {
    STREAM_FIXED = 0x1, /* fixed_entry */
    STREAM_OF_PLANET = 0x2, /* the selected planet */
    STREAM_OF_CELL = 0x4, /* the selected cell of the grid with the focus */
    STREAM_OF_CELL_ENTRY = 0x8, /* its stream_entry */
    STREAM_FLAG_10 = 0x10, /* no difference in what it does */
    STREAM_PACKED = 0x20, /* read to the end of the buffer, then unpacked to its start */
    STREAM_OF_SAVE = 0x100, /* the level of the selected save */
    STREAM_BIG_BUFFER = 0x200,
    STREAM_CYCLES = 0x400, /* another one every 5 seconds */
    STREAM_OF_LANGUAGE = 0x1000,
    STREAM_OF_SKILL_POINT = 0x2000, /* picture 30 until the skill point is done */
    STREAM_OF_CHEAT = 0x4000 /* picture 9 for an entry that refuses */
};

/* MenuPicture.state: which of the two buffers is read, and which is shown. */
enum MenuStreamState {
    STREAM_FAILED = -1,
    STREAM_START = 0,
    STREAM_FIRST_READS = 1,
    STREAM_FIRST_READY = 2,
    STREAM_SECOND_READS = 3,
    STREAM_SECOND_READY = 4,
    STREAM_FIRST_READS_AGAIN = 5,
    STREAM_FIRST_READY_AGAIN = 6
};

typedef struct MenuStreamEntry {
    s32 sector; /* 0x0: sector on the disc */
    s32 sector_count; /* 0x4: 0 = nothing to load */
} MenuStreamEntry;

/* MenuLabel.flags: where a label takes its text from, and how it is drawn. */
enum MenuLabelFlags {
    LABEL_CENTER_X = 0x1,
    LABEL_CENTER_Y = 0x2,
    LABEL_TEXT = 0x4, /* always the text text_id */
    LABEL_LARGE_FONT = 0x8,
    LABEL_SMALL_FONT = 0x10,
    /* text_id is a table; its row is: */
    LABEL_OF_THIS_LEVEL = 0x20,
    LABEL_OF_SELECTED_LEVEL = 0x40,
    LABEL_OF_LIST_ENTRY = 0x80, /* the selected entry of the list with the focus */
    LABEL_OF_GRID_CELL = 0x100, /* the selected cell of the grid with the focus; without it, the item in that cell */
    LABEL_PLANET = 0x200, /* puts the word "planet" before the name */
    LABEL_SCROLLS = 0x400, /* set while the text is too high for its panel */
    LABEL_SKILL_POINT = 0x800, /* shows "???" until the skill point is done */
    LABEL_HELP = 0x1000, /* the help text of the selected entry */
    LABEL_NEVER_SCROLLS = 0x2000,
    LABEL_CENTER_WHEN_DONE = 0x4000, /* with LABEL_TEXT: "mission completed" is put in the middle */
    LABEL_BY_VIDEO_MODE = 0x8000, /* the table has a second column for 50 Hz */
    LABEL_FULL_HEIGHT = 0x10000,
    LABEL_PLAIN = 0x20000 /* no colour codes in the text */
};

/* MenuGrid.flags */
enum MenuGridFlags {
    GRID_ONLY_SHOWS = 0x1, /* Cross does nothing */
    GRID_FIXED_ROWS = 0x2,
    GRID_NEEDS_CLANK = 0x4, /* what Clank carries: a lock is drawn on it while MenuSystem.clank_is_away is set */
    GRID_OF_HEAD = 0x8, /* what goes on his head: the same with MenuSystem.head_is_locked */
    GRID_NO_FRAME = 0x20, /* no frame round the items in use */
    GRID_NO_WRAP = 0x8000
};

struct MenuOption {
    s32 text; /* 0x0: 0 ends the list */
    u8 *flag; /* 0x4: Cross turns it on and off */
    s32 on_text; /* 0x8 */
    s32 off_text;
    s32 flags; /* 0x10: MENU_OPTION_VIDEO_MODE */
};
typedef struct MenuOption MenuOption;

struct MenuChoice {
    s32 text; /* 0x0: 0 ends the list */
    u8 *value; /* 0x4: chosen option; confirm advances it */
    s32 option[4]; /* 0x8: the text of each value; 0 ends them early */
};
typedef struct MenuChoice MenuChoice;

/* A list of texts: menu_list_update, menu_list_draw. */
typedef struct MenuList {
    MenuScreen screen;
    s32 flags; /* 0x30: enum MenuListFlags */
    MenuTextItem *items; /* 0x34: ended by a zero text */
    MenuScreen *up; /* 0x38: focus above the first entry */
    MenuScreen *down; /* 0x3C: focus below the last entry */
    s32 selected; /* 0x40: highlighted entry */
    s32 scroll; /* 0x44: text offset, keeps the selection visible */
} MenuList;

/* A picture from the disc, read while the menu is open: UpdateMenuResourceStream, menu_picture_draw. */
typedef struct MenuPicture {
    MenuScreen screen;
    MenuStreamEntry *entries; /* 0x30 */
    s32 flags; /* 0x34: enum MenuStreamFlags */
    s32 texture_width; /* 0x38: draw size of the streamed image */
    s32 texture_height; /* 0x3C */
    s32 *language_base; /* 0x40: base entry for flags 0x1000 */
    s32 state; /* 0x44: enum MenuStreamState */
    s32 buffer[2]; /* 0x48: stream buffers */
    s32 loaded_entry[2]; /* 0x50: entry held by each buffer, -1 none */
    s32 fixed_entry; /* 0x58: entry for flags 1, -1 none */
    s32 elapsed_frames; /* 0x5C: updates since enter */
    s32 read_offset; /* 0x60: data offset of a flags 0x20 read */
} MenuPicture;

/* A text: menu_label_update, menu_label_draw. */
typedef struct MenuLabel {
    MenuScreen screen;
    s32 flags; /* 0x30: enum MenuLabelFlags */
    s32 text_id; /* 0x34: help text id, or table of text ids per value */
    u32 text_stride; /* 0x38: byte stride of the text_id table */
    s32 scroll_offset; /* 0x3C: text scroll, 1/16 px */
    u8 pad_40[4];
    s32 fade_timer; /* 0x44: reset to the length of a fade */
    s32 cached_value; /* 0x48: value shown while fading */
    s32 value_variant; /* 0x4C */
} MenuLabel;

/* Items in rows and columns. */
typedef struct MenuGrid {
    MenuScreen screen;
    s32 flags; /* 0x30: enum MenuGridFlags */
    f32 margin_x; /* 0x34: left margin */
    f32 margin_y; /* 0x38: top margin */
    s32 selected_cell; /* 0x3C: highlighted cell */
    s32 rows; /* 0x40 */
    s32 cols; /* 0x44 */
    struct MenuGridCell *cells; /* 0x48: rows * cols */
    MenuScreen *up; /* 0x4C */
    MenuScreen *down; /* 0x50 */
    MenuScreen *left; /* 0x54 */
    MenuScreen *right; /* 0x58 */
} MenuGrid;

/* Things that are on or off: DrawCheatsMenu. */
typedef struct MenuOptionList {
    MenuScreen screen;
    s32 flags; /* 0x30: 1 = the list of the cheats, with a text when there are none */
    MenuOption *list; /* 0x34 */
    s32 selection; /* 0x38 */
    s32 fade_timer; /* 0x3C: counts down while the screen goes black */
} MenuOptionList;

/* Settings with up to four values: menu_choice_list_update. */
typedef struct MenuChoiceList {
    MenuScreen screen;
    u8 pad_30[4];
    MenuChoice *list; /* 0x34 */
    s32 selection; /* 0x38 */
} MenuChoiceList;

/* The place of a panel on the screen. */
typedef struct MenuPanelPlace {
    s32 x; /* 0x0: the middle */
    s32 y;
    s32 width; /* 0x8 */
    s32 height;
} MenuPanelPlace;

typedef struct MenuPage {
    MenuPanelPlace places[MENU_PANELS]; /* 0x000 */
    struct MenuPage *back; /* 0x0E0: the page for Triangle, 0: none */
    s32 state; /* 0x0E4: a number of its own */
    MenuScreen *focus; /* 0x0E8: the screen that gets the input */
    MenuScreen *screens[MENU_PANELS]; /* 0x0EC */
    s32 unk_124;
    MenuScreen *pending_focus; /* 0x128: becomes focus at the end of the update */
    s32 confirmed; /* 0x12C: the answer on a page with a question, 1 = yes */
} MenuPage;

typedef struct MenuSystem {
    s32 state; /* 0x000: enum MenuState */
    s32 page_frames; /* 0x004: 0 until the screens of the page got enter */
    s32 opened_as; /* 0x008: enum MenuKind */
    s32 unk_00C[2];
    MenuPage *current; /* 0x014 */
    MenuPage *next; /* 0x018: the page asked for */
    s32 close_request; /* 0x01C: enum MenuClose */
    s32 background; /* 0x020: copy of the screen, drawn behind the menu */
    s32 timer; /* 0x024: counts down while the menu closes */
    s32 saved_texture_start; /* 0x028: put back on close */
    s32 unk_02C;
    s32 equipped_before[4]; /* 0x030: equipped, when the menu opened */
    s32 equipped[4]; /* 0x040: the item in the hand, and on the feet, the head and the back */
    Vec4 saved_camera_pos; /* 0x050: the camera of the game, put back on close */
    Vec4 saved_camera_rot; /* 0x060 */
    u8 unk_070[0x60];
    s32 restored_from; /* 0x0D0: set by menu_restore_saved_screen_image: 1 or 2 */
    u8 unk_0D4[7];
    u8 map_is_read; /* 0x0DB: a map is read from the disc */
    s32 unk_0DC;
    MenuPage *previous; /* 0x0E0: the page left by the last switch */
    s32 question; /* 0x0E4: what the question about the save says */
    s32 has_goodies; /* 0x0E8: Special is open */
    s32 unk_0EC;
    void *unk_0F0;
    s32 action_value; /* 0x0F4: movie, scene or level of close_request */
    f32 saved_fov; /* 0x0F8 */
    struct Moby *scene_moby; /* 0x0FC: hidden while the scene of close_request plays */
    MenuPage *return_page; /* 0x100: open here the next time, after a movie from the menu; 0 none */
    u32 return_kind; /* 0x104: its enum MenuKind */
    s32 goodies_always; /* 0x108 */
    s32 free_memory; /* 0x10C */
    s32 free_memory_2; /* 0x110 */
    s32 memory; /* 0x114 */
    s32 help_text_buffer; /* 0x118 */
    s32 picture_buffer; /* 0x11C */
    s32 update_count; /* 0x120 */
    s32 unk_124[4];
    s32 close_locked; /* 0x134: not 0: the buttons do not close the menu */
    s32 card_op_pending; /* 0x138: a save or load runs */
    s32 card_op_text; /* 0x13C: the text shown while it runs */
    s32 saved_decode_mode; /* 0x140 */
    s32 head_is_locked; /* 0x144: locks the grids with GRID_OF_HEAD */
    s32 clank_is_away; /* 0x148: locks the grids with GRID_NEEDS_CLANK */
    s32 card_icon_hidden; /* 0x14C (assumed, from RAC1) */
    s32 loaded_class; /* 0x150 */
    s32 unk_154;
    s32 select_cooldown; /* 0x158: counts down to 0 */
    s32 unk_15C[2];
    s32 card_idle_frames; /* 0x164: updates since the memory card went idle */
    s32 redraws; /* 0x168: menu_draw_pause_panels draws the panels a second time (assumed) */
    s32 unk_16C;
    s32 slots[20]; /* 0x170: -1: empty */
    f32 fade; /* 0x1C0: how black the screen is, 0 to 1 */
    f32 fade_step; /* 0x1C4 */
    f32 fade_target; /* 0x1C8 */
    char *preview_parts; /* 0x1CC: the ship on its page: mobys of 0x100 bytes */
    s32 preview_part_count; /* 0x1D0 */
    s32 preview_timer; /* 0x1D4 */
    s32 unk_1D8[2];
    f32 preview_position[4]; /* 0x1E0 */
    s32 saved_value; /* 0x1F0: menu_get_saved_value gives this one */
    s32 unk_1F4[3];
    u8 unk_200[0x30];
} MenuSystem;

typedef char MenuPageSizeCheck[(sizeof(MenuPage) == 0x130) ? 1 : -1];
typedef char MenuSystemSizeCheck[(sizeof(MenuSystem) == 0x230) ? 1 : -1];

extern MenuSystem g_menu_system;

/* What Triangle does on a page: back to the page before, or out of the menu (-1) when there is none. */
static inline s32 menu_go_back(void)
{
    MenuSystem *menu = &g_menu_system;

    if (menu->current->back != 0) {
        menu->next = menu->current->back;
    } else if (menu->close_locked == 0) {
        return -1;
    }
    return 0;
}

#endif /* STRUCTS_MENU_H */
