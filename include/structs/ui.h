#ifndef STRUCTS_UI_H
#define STRUCTS_UI_H

#include "common.h"

/*
 * The menus and the HUD. A screen is a record with its widgets inside it:
 * pictures, bars, icons and texts. See docs/game/ui.md.
 *
 * The offsets are those of NTSC v1.01. PAL (UI_PAL) and NTSC v2.00 (UI_US2)
 * have longer labels, so everything after a label comes later there. Their
 * files include structs/ui_pal.h or structs/ui_us2.h.
 */
#if defined(UI_PAL) || defined(UI_US2)
#define UI_LONG_LABELS
#endif

/* A pool of cells of the same size. The menus take 16-byte cells from it (4 floats or 4 colours). */
typedef struct UiPool {
    /* 0x000 */ u32 memory;
    /* 0x004 */ s32 capacity;
    /* 0x008 */ s32 cell_size;
    /* 0x00C */ s32 used;
    /* 0x010 */ s32 count;
    /* 0x014 */ s32 free_list;
} UiPool;

/* What every widget starts with. The arrays are cells of the pool; a shared one belongs to another widget. */
typedef struct UiWidget {
    /* 0x000 */ f32 *position;
    /* 0x004 */ f32 *scale;
    /* 0x008 */ f32 *unk_08;
    /* 0x00C */ u32 *colors;
    /* 0x010 */ f32 *visible;
    /* 0x014 */ s32 position_is_shared;
    /* 0x018 */ s32 scale_is_shared;
    /* 0x01C */ s32 unk_08_is_shared;
    /* 0x020 */ s32 colors_are_shared;
    /* 0x024 */ s32 visible_is_shared;
    /* 0x028 */ s32 id;
    /* 0x02C */ UiPool *pool;
    /* 0x030 */ void *vtable;
} UiWidget;

/* A flat shape of the menu image table. It can have several poses. */
typedef struct UiSprite {
    /* 0x000 */ UiWidget base;
    /* 0x034 */ f32 *unk_34;
    /* 0x038 */ f32 *frame; /* which pose of the shape; between two whole numbers it is in between */
    /* 0x03C */ u8 pad_03C[0x4];
    /* 0x040 */ s32 image;
    /* 0x044 */ s32 unk_34_is_shared;
    /* 0x048 */ s32 frame_is_shared;
} UiSprite;

/* A bar that fills from left to right, such as ammo or experience. */
typedef struct UiBar {
    /* 0x000 */ UiWidget base; /* colors: fill left, fill right, then two more */
    /* 0x034 */ s32 unk_34;
    /* 0x038 */ s32 unk_38;
    /* 0x03C */ s32 width;
    /* 0x040 */ s32 max;
    /* 0x044 */ s32 back_color;
} UiBar;

/* An icon with frames. */
typedef struct UiIcon {
    /* 0x000 */ UiWidget base;
    /* 0x034 */ f32 *icon; /* icon number, then frame */
    /* 0x038 */ s32 icon_is_shared;
} UiIcon;

/* A line of text. */
typedef struct UiLabel {
    /* 0x000 */ UiWidget base;
    /* 0x034 */ void *font;
    /* 0x038 */ u64 style;
    /* 0x040 */ char *text;
    /* 0x044 */ s32 alignment; /* 0 left, 1 centre, 2 right */
#ifdef UI_LONG_LABELS
    /* 0x048 */ s32 fits; /* 1: the text gets smaller until it fits */
    /* 0x04C */ s32 max_width;
    /* 0x050 */ f32 full_scale;
#endif
} UiLabel;

/* Moves the 4 values of a cell through up to 4 keys. */
typedef struct UiKeyframes {
    /* 0x000 */ f32 ease_out[4];
    /* 0x010 */ f32 unk_10[2];
    /* 0x018 */ f32 time; /* 0 to 1 */
    /* 0x01C */ s32 direction; /* 1 or -1 */
    /* 0x020 */ s32 loop; /* 0 stops, 1 starts again, 2 goes back */
    /* 0x024 */ f32 speed;
    /* 0x028 */ s32 running;
    /* 0x02C */ void *target;
    /* 0x030 */ f32 keys[4][4];
    /* 0x070 */ f32 key_times[4];
    /* 0x080 */ void *setter; /* how the value is written: a colour or floats */
    /* 0x084 */ s32 key_count;
} UiKeyframes;

/* Moves a colour and up to two cells from one state to another. */
typedef struct UiMorph {
    /* 0x000 */ f32 start_tangent;
    /* 0x004 */ f32 end_tangent;
    /* 0x008 */ f32 color_start_tangent;
    /* 0x00C */ f32 color_end_tangent;
    /* 0x010 */ f32 time; /* 0 to 1 */
    /* 0x014 */ s32 direction; /* 1 or -1 */
    /* 0x018 */ f32 speed;
    /* 0x01C */ s32 running;
    /* 0x020 */ s32 *color;
    /* 0x024 */ f32 *cells[2];
    /* 0x02C */ f32 from[3][4]; /* row 0 is not used, then one for each cell */
    /* 0x05C */ f32 to[3][4];
    /* 0x08C */ s32 from_color;
    /* 0x090 */ s32 to_color;
} UiMorph;

/* One row of an option list. */
typedef struct UiOptionRow {
    /* 0x000 */ f32 scale; /* 0 ends the table */
    /* 0x004 */ s32 text;
    /* 0x008 */ s32 action; /* enum MenuListAction of structs/menu.h */
    /* 0x00C */ s32 value; /* a page, movie or level */
    /* 0x010 */ s32 unk_10;
} UiOptionRow;

/* A list of texts with one row selected. */
typedef struct UiOptionList {
    /* 0x000 */ UiLabel label;
    /* 0x048 */ UiPool *pool;
    /* 0x04C */ f32 *position;
    /* 0x050 */ s32 selected;
    /* 0x054 */ u8 pad_054[0x4];
    /* 0x058 */ UiOptionRow *rows;
    /* 0x05C */ s32 enabled[16];
    /* 0x09C */ s32 selected_color;
    /* 0x0A0 */ s32 normal_color;
    /* 0x0A4 */ s32 disabled_color;
    /* 0x0A8 */ s32 first_y;
    /* 0x0AC */ s32 row_height;
    /* 0x0B0 */ s32 count;
    /* 0x0B4 */ s32 text_is_pointer;
    /* 0x0B8 */ s32 marks_selected;
    /* 0x0BC */ s32 marked_row;
    /* 0x0C0 */ u8 pad_0C0[0x8];
} UiOptionList;

/* A list of item icons that scrolls. */
typedef struct UiItemList {
    /* 0x000 */ f32 *position;
    /* 0x004 */ f32 icon_size;
    /* 0x008 */ f32 unk_08;
    /* 0x00C */ f32 row_height;
    /* 0x010 */ s32 count;
    /* 0x014 */ s32 selected;
    /* 0x018 */ s32 first_visible;
    /* 0x01C */ s32 last_visible;
    /* 0x020 */ s32 state;
    /* 0x024 */ s32 scroll_offset;
    /* 0x028 */ s32 ids[25];
    /* 0x08C */ UiPool *pool;
    /* 0x090 */ s32 frames;
    /* 0x094 */ s32 backward;
} UiItemList;

/* The row of button pictures and texts at the bottom of a screen. */
typedef struct UiPromptBar {
    /* 0x000 */ f32 *position;
    /* 0x004 */ s32 unk_004;
    /* 0x008 */ UiPool *pool;
    /* 0x00C */ UiSprite buttons[5];
    /* 0x188 */ s16 button_images[5];
    /* 0x198 */ UiLabel first_text;
    /* 0x1E0 */ UiLabel second_text;
    /* 0x228 */ UiLabel third_text;
    /* 0x270 */ u8 pad_270[0x4];
    /* 0x274 */ f32 spacing;
    /* 0x278 */ f32 first_text_offset[2];
    /* 0x280 */ f32 third_text_offset[2];
    /* 0x288 */ f32 second_text_offset[2];
    /* 0x290 */ s32 texts_enabled;
    /* 0x294 */ s32 extras_enabled;
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ s32 unk_29C;
} UiPromptBar;

/* A framed text box, such as a help message. */
typedef struct UiTextBox {
    /* 0x000 */ f32 *position;
    /* 0x004 */ f32 *fade;
    /* 0x008 */ s32 *box_color;
    /* 0x00C */ s32 *text_color;
    /* 0x010 */ UiSprite corner;
    /* 0x05C */ UiSprite edge;
    /* 0x0A8 */ char text[0x100];
    /* 0x1A8 */ s32 half_width;
    /* 0x1AC */ s32 half_height;
    /* 0x1B0 */ s32 line_count;
    /* 0x1B4 */ u8 pad_1B4[0x4];
    /* 0x1B8 */ s32 timer;
    /* 0x1BC */ s32 text_x;
    /* 0x1C0 */ s32 text_y;
    /* 0x1C4 */ s32 kind;
    /* 0x1C8 */ s32 mode;
    /* 0x1CC */ s32 unk_1CC;
    /* 0x1D0 */ f32 height;
    /* 0x1D4 */ s32 max_width;
    /* 0x1D8 */ char *lines[30];
} UiTextBox;

/* The health display: one tile for each point of health, and the experience bar. */
typedef struct UiMeter {
    /* 0x000 */ s32 health;
    /* 0x004 */ s32 max_health;
    /* 0x008 */ f32 *position;
    /* 0x00C */ s32 shown;
    /* 0x010 */ UiSprite tile;
    /* 0x05C */ UiSprite panel;
    /* 0x0A8 */ UiSprite frame;
    /* 0x0F4 */ UiBar experience;
    /* 0x13C */ UiPool *pool;
    /* 0x140 */ UiKeyframes tile_color;
    /* 0x1C8 */ f32 *tile_colors;
    /* 0x1CC */ void *color_setter;
    /* 0x1D0 */ void *float_setter;
    /* 0x1D4 */ UiKeyframes panel_fade;
    /* 0x25C */ UiKeyframes panel_scale;
    /* 0x2E4 */ UiKeyframes frame_fade;
    /* 0x36C */ UiKeyframes frame_scale;
    /* 0x3F4 */ s32 show_timer;
    /* 0x3F8 */ s32 flash_timer;
    /* 0x3FC */ s32 old_max_health;
    /* 0x400 */ s32 direction;
} UiMeter;

/* Everything drawn over the game: ammo at the left, bolts at the right, the quick select ring and the health. */
typedef struct UiHud {
    /* 0x0000 */ UiSprite ammo_panel;
    /* 0x004C */ UiSprite ammo_frame;
    /* 0x0098 */ UiSprite ammo_bar;
    /* 0x00E4 */ char ammo_text[0x1C];
    /* 0x0100 */ UiLabel ammo_label;
    /* 0x0148 */ UiIcon weapon_icon;
    /* 0x0184 */ UiSprite bolt_panel;
    /* 0x01D0 */ UiSprite bolt_frame;
    /* 0x021C */ char bolt_text[0x1C];
    /* 0x0238 */ UiLabel bolt_label;
    /* 0x0280 */ UiIcon bolt_icon;
    /* 0x02BC */ s32 *bolt_count;
    /* 0x02C0 */ UiSprite ring_back;
    /* 0x030C */ UiSprite ring_frame;
    /* 0x0358 */ UiSprite ring_slots[8];
    /* 0x05B8 */ UiSprite ring_cursor;
    /* 0x0604 */ UiIcon ring_icons[8];
    /* 0x07E4 */ f32 *ring_visible;
    /* 0x07E8 */ UiMeter meter;
    /* 0x0BEC */ UiKeyframes ring_slot_fade;
    /* 0x0C74 */ UiKeyframes ring_slot_scale;
    /* 0x0CFC */ UiKeyframes ring_frame_fade;
    /* 0x0D84 */ UiKeyframes ring_frame_scale;
    /* 0x0E0C */ UiKeyframes ring_icon_fade;
    /* 0x0E94 */ UiKeyframes ring_show;
    /* 0x0F1C */ UiMorph ammo_panel_morph;
    /* 0x0FB0 */ UiMorph ammo_frame_morph;
    /* 0x1044 */ UiMorph ammo_label_morph;
    /* 0x10D8 */ UiKeyframes ammo_bar_fade;
    /* 0x1160 */ UiMorph weapon_icon_morph;
    /* 0x11F4 */ UiMorph bolt_panel_morph;
    /* 0x1288 */ UiMorph bolt_frame_morph;
    /* 0x131C */ UiMorph bolt_label_morph;
    /* 0x13B0 */ UiMorph bolt_icon_morph;
    /* 0x1444 */ void *float_setter;
    /* 0x1448 */ void *color_setter;
    /* 0x144C */ UiKeyframes low_ammo_color;
    /* 0x14D4 */ UiKeyframes low_ammo_scale;
    /* 0x155C */ s32 ammo;
    /* 0x1560 */ s32 max_ammo;
    /* 0x1564 */ s32 ammo_timer;
    /* 0x1568 */ s32 ammo_hidden;
    /* 0x156C */ s32 bolt_timer;
    /* 0x1570 */ s32 bolts_hidden;
    /* 0x1574 */ s32 ring_timer;
    /* 0x1578 */ s32 ring_hidden;
    /* 0x157C */ s32 has_fixed_weapon;
    /* 0x1580 */ s32 fixed_weapon;
    /* 0x1584 */ s32 counts_other_items;
    /* 0x1588 */ s32 other_item_count;
} UiHud;

/* The HUD with the bars and text boxes that go with it. */
typedef struct UiHudParts {
    /* 0x0000 */ UiBar bars[26]; /* the first 8 are the ammo bars of the quick select ring */
    /* 0x0750 */ UiBar extra_bar;
    /* 0x0798 */ UiPool *pool;
    /* 0x07A0 */ UiHud hud;
    /* 0x1D30 */ UiIcon icon;
    /* 0x1D6C */ UiTextBox help_box;
    /* 0x1FBC */ UiTextBox message_box;
    /* 0x220C */ s32 corner_image;
    /* 0x2210 */ s32 edge_image;
} UiHudParts;

/* The start menu and the other lists of up to 7 choices. */
typedef struct UiChoiceList {
    /* 0x000 */ UiSprite back;
    /* 0x04C */ UiSprite frame;
    /* 0x098 */ UiSprite lines;
    /* 0x0E4 */ UiSprite highlight;
    /* 0x130 */ UiSprite border;
    /* 0x17C */ UiSprite row_back;
    /* 0x1C8 */ UiSprite row_frame;
    /* 0x218 */ UiLabel labels[7];
    /* 0x410 */ s32 unk_410;
    /* 0x414 */ f32 (*row_places)[3]; /* x, y and scale of each row */
    /* 0x418 */ s32 enabled[7];
    /* 0x434 */ f32 *position;
    /* 0x438 */ UiPool *pool;
    /* 0x43C */ s32 selected;
    /* 0x440 */ s32 is_enabled;
    /* 0x444 */ s32 count;
    /* 0x448 */ s32 shows_second_frame;
    /* 0x44C */ s32 mode;
} UiChoiceList;

/* The grid of 24 weapons with their ammo and level. */
typedef struct UiWeaponScreen {
    /* 0x000 */ UiSprite back;
    /* 0x04C */ UiSprite inner;
    /* 0x098 */ UiSprite frame;
    /* 0x0E4 */ UiSprite cursor;
    /* 0x130 */ UiSprite border;
    /* 0x17C */ UiSprite panel;
    /* 0x1C8 */ UiBar experience;
    /* 0x210 */ UiLabel name_label;
#if defined(UI_PAL)
    /* 0x268 */ UiLabel ammo_label;
    /* 0x2C0 */ UiLabel hint_label;
    /* 0x318 */ UiLabel first_mark;
    /* 0x370 */ UiLabel second_mark;
    /* 0x3C8 */ UiIcon icon;
    /* 0x404 */ UiSprite extra_sprites[3];
    /* 0x4E8 */ f32 *position;
    /* 0x4EC */ UiPool *pool;
    /* 0x4F0 */ char ammo_text[0x40];
    /* 0x530 */ char name[0x40];
    /* 0x570 */ s32 enabled;
    /* 0x574 */ s32 column;
    /* 0x578 */ s32 row;
#elif defined(UI_US2)
    /* 0x268 */ UiLabel ammo_label;
    /* 0x2C0 */ UiLabel description_label;
    /* 0x318 */ UiIcon icon;
    /* 0x354 */ UiSprite extra_sprites[3];
    /* 0x438 */ f32 *position;
    /* 0x43C */ UiPool *pool;
    /* 0x440 */ char ammo_text[0x40];
    /* 0x480 */ char description[0x40];
    /* 0x4C0 */ s32 enabled;
    /* 0x4C4 */ s32 column;
    /* 0x4C8 */ s32 row;
#else
    /* 0x258 */ UiLabel ammo_label;
    /* 0x2A0 */ UiLabel hint_label;
    /* 0x2E8 */ UiLabel first_mark;
    /* 0x330 */ UiLabel second_mark;
    /* 0x378 */ UiIcon icon;
    /* 0x3B4 */ UiSprite extra_sprites[3];
    /* 0x498 */ f32 *position;
    /* 0x49C */ UiPool *pool;
    /* 0x4A0 */ char ammo_text[0x18];
    /* 0x4B8 */ char name[0x40];
    /* 0x4F8 */ s32 enabled;
    /* 0x4FC */ s32 column;
    /* 0x500 */ s32 row;
#endif
} UiWeaponScreen;

/* The grid of gadgets. */
typedef struct UiGadgetScreen {
    /* 0x000 */ UiSprite back;
    /* 0x04C */ UiSprite inner;
    /* 0x098 */ UiSprite frame;
    /* 0x0E4 */ UiSprite border;
    /* 0x130 */ UiSprite panel;
    /* 0x17C */ UiSprite cursor;
    /* 0x1C8 */ UiLabel title;
    /* 0x210 */ UiLabel name_label;
    /* 0x258 */ UiIcon icon;
    /* 0x298 */ UiLabel hint;
    /* 0x2E0 */ UiLabel group_titles[4];
    /* 0x400 */ f32 *position;
    /* 0x404 */ UiPool *pool;
    /* 0x408 */ u8 unk_408[0x40];
    /* 0x448 */ char name[0x40];
    /* 0x488 */ s32 enabled;
    /* 0x48C */ s32 column;
    /* 0x490 */ s32 row;
    /* 0x494 */ s32 selected;
    /* 0x498 */ s32 group;
} UiGadgetScreen;

/* The grid of items, armour and collected things. */
typedef struct UiItemScreen {
    /* 0x000 */ UiSprite back;
    /* 0x04C */ UiSprite inner;
    /* 0x098 */ UiSprite frame;
    /* 0x0E4 */ UiSprite border;
    /* 0x130 */ UiSprite cursor;
    /* 0x17C */ UiSprite cursor_frame;
    /* 0x1C8 */ UiLabel title;
    /* 0x210 */ UiLabel name_label;
    /* 0x258 */ UiIcon icon;
    /* 0x298 */ UiLabel hint;
    /* 0x2E0 */ UiLabel status;
    /* 0x328 */ UiLabel counters[3];
    /* 0x400 */ char counter_texts[3][0x10];
    /* 0x430 */ f32 *position;
    /* 0x434 */ UiPool *pool;
    /* 0x438 */ s32 enabled;
    /* 0x43C */ s32 column;
    /* 0x440 */ s32 row;
    /* 0x444 */ s32 selected;
    /* 0x448 */ s32 group;
} UiItemScreen;

/* The screen that puts weapons in the quick select ring. */
typedef struct UiQuickSelectScreen {
    /* 0x000 */ UiSprite back;
    /* 0x04C */ UiSprite inner;
    /* 0x098 */ UiSprite backdrop;
    /* 0x0E4 */ UiSprite frame;
    /* 0x130 */ UiSprite border;
    /* 0x17C */ UiSprite panel;
    /* 0x1C8 */ UiSprite name_panel;
    /* 0x214 */ UiSprite cursor;
    /* 0x260 */ UiBar bar;
    /* 0x2A8 */ UiSprite ring_back;
    /* 0x2F4 */ UiSprite ring_frame;
    /* 0x340 */ UiSprite ring_slots[8];
    /* 0x5A0 */ UiSprite ring_cursor;
    /* 0x5EC */ UiIcon ring_icons[8];
    /* 0x7CC */ s32 next_slot;
    /* 0x7D0 */ UiIcon icon;
    /* 0x80C */ f32 *position;
    /* 0x810 */ UiPool *pool;
    /* 0x814 */ s32 column;
    /* 0x818 */ s32 row;
    /* 0x81C */ s32 selected;
    /* 0x820 */ s32 in_ring;
    /* 0x828 */ UiLabel title;
    /* 0x870 */ UiLabel name_label;
    /* 0x8B8 */ UiLabel left_hint;
    /* 0x900 */ UiLabel right_hint;
    /* 0x948 */ UiLabel first_arrow;
    /* 0x990 */ UiLabel second_arrow;
    /* 0x9D8 */ u8 unk_9D8[0x40];
    /* 0xA18 */ char name[0x40];
    /* 0xA58 */ s32 enabled;
} UiQuickSelectScreen;

/* A screen with nine lines of text. */
typedef struct UiListScreen {
    /* 0x000 */ UiPool *pool;
    /* 0x004 */ f32 *position;
    /* 0x008 */ UiSprite sprites[4];
    /* 0x138 */ UiLabel labels[9];
    /* 0x3C0 */ char text[0x40];
    /* 0x400 */ s32 enabled;
} UiListScreen;

/* The mission text screen. */
typedef struct UiMissionScreen {
    /* 0x000 */ UiPool *pool;
    /* 0x004 */ f32 *position;
    /* 0x008 */ UiSprite sprites[4];
    /* 0x138 */ UiLabel labels[4];
    /* 0x258 */ char name[0x40];
    /* 0x298 */ s32 enabled;
} UiMissionScreen;

/* The map screen. */
typedef struct UiMapScreen {
    /* 0x000 */ UiSprite back;
    /* 0x04C */ UiSprite inner;
    /* 0x098 */ UiSprite frame;
    /* 0x0E4 */ UiSprite marks[3];
    /* 0x1C8 */ f32 *position;
    /* 0x1CC */ UiPool *pool;
    /* 0x1D0 */ s32 unk_1D0;
    /* 0x1D8 */ UiLabel title;
    /* 0x220 */ UiLabel left_hint;
    /* 0x268 */ UiLabel right_hint;
    /* 0x2B0 */ UiIcon map;
    /* 0x2EC */ UiIcon arrow;
    /* 0x328 */ s32 enabled;
} UiMapScreen;

/* The screen with the name, the counters and the text of a place. */
typedef struct UiPlanetScreen {
    /* 0x000 */ UiPool *pool;
    /* 0x008 */ UiPromptBar prompts;
    /* 0x2A8 */ f32 *position;
    /* 0x2AC */ UiIcon icon;
    /* 0x2E8 */ UiLabel back_hint;
    /* 0x330 */ UiLabel title;
    /* 0x378 */ UiLabel info;
    /* 0x3C0 */ UiSprite box;
    /* 0x410 */ UiLabel counters[3];
    /* 0x4E8 */ UiLabel hint;
    /* 0x530 */ UiLabel value;
    /* 0x578 */ UiLabel name_label;
    /* 0x5C0 */ char name[0x40];
    /* 0x600 */ char counter_texts[3][0x18];
} UiPlanetScreen;

/* Three lists with tabs: Help, Options and Special. */
typedef struct UiTabScreen {
    /* 0x000 */ UiSprite back;
    /* 0x04C */ UiSprite frame;
    /* 0x098 */ UiSprite inner;
    /* 0x0E4 */ UiSprite border;
    /* 0x130 */ UiSprite cursor;
    /* 0x17C */ UiIcon icon;
    /* 0x1B8 */ s32 selected[3];
    /* 0x1C4 */ s32 tab_icon;
    /* 0x1C8 */ s32 *tab_icons;
    /* 0x1CC */ s32 icon_count;
    /* 0x1D0 */ UiLabel title;
    /* 0x218 */ f32 *position;
    /* 0x21C */ UiPool *pool;
    /* 0x220 */ s32 enabled;
    /* 0x228 */ UiOptionList list;
    /* 0x2F0 */ UiOptionRow *tab_rows[3];
    /* 0x2FC */ s32 tab;
} UiTabScreen;

/* The help about weapons and gadgets: a list of icons at the side. */
typedef struct UiItemListScreen {
    /* 0x000 */ UiSprite back;
    /* 0x04C */ UiSprite inner;
    /* 0x098 */ UiSprite frame;
    /* 0x0E4 */ UiIcon icon;
    /* 0x120 */ char title[0x40];
    /* 0x160 */ char text[0x40];
    /* 0x1A0 */ s32 unk_1A0;
    /* 0x1A4 */ u8 pad_1A4[0xC];
    /* 0x1B0 */ UiLabel title_label;
    /* 0x1F8 */ UiLabel text_label;
    /* 0x240 */ UiLabel hint;
    /* 0x288 */ f32 *position;
    /* 0x28C */ UiPool *pool;
    /* 0x290 */ s32 enabled;
    /* 0x294 */ s32 title_mode;
    /* 0x298 */ UiItemList list;
    /* 0x330 */ s32 extra_value;
} UiItemListScreen;

/* The help log: one text and the buttons. */
typedef struct UiHelpLogScreen {
    /* 0x000 */ UiPool *pool;
    /* 0x008 */ UiPromptBar prompts;
    /* 0x2A8 */ f32 *position;
    /* 0x2B0 */ UiLabel label;
} UiHelpLogScreen;

/* A grid of 4 by 6 icons. */
typedef struct UiSmallGrid {
    /* 0x000 */ UiSprite frame;
    /* 0x04C */ UiSprite cursor;
    /* 0x098 */ UiLabel name_label;
    /* 0x0E0 */ UiSprite back;
    /* 0x12C */ UiBar bar;
    /* 0x174 */ UiIcon icon;
    /* 0x1B0 */ f32 *position;
    /* 0x1B4 */ UiPool *pool;
    /* 0x1B8 */ f32 unk_1B8[2];
    /* 0x1C0 */ char name[0x40];
    /* 0x200 */ s32 enabled;
    /* 0x204 */ s32 column;
    /* 0x208 */ s32 row;
    /* 0x20C */ s32 column_count;
    /* 0x210 */ s32 row_count;
    /* 0x214 */ s32 selected;
} UiSmallGrid;

/* Sixteen entries chosen with the stick. */
typedef struct UiDirectionList {
    /* 0x000 */ s32 unk_000;
    /* 0x004 */ u8 unk_004[0x40];
    /* 0x044 */ s32 entries[16][4];
    /* 0x144 */ s32 unk_144;
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ s32 selected;
    /* 0x150 */ s32 is_chosen;
    /* 0x154 */ s32 wait;
} UiDirectionList;

/* A yes or no question. */
typedef struct UiPopup {
    /* 0x000 */ UiPool *pool;
    /* 0x008 */ UiPromptBar prompts;
    /* 0x2A8 */ UiSprite highlight;
    /* 0x2F4 */ f32 *position;
    /* 0x2F8 */ s32 row;
    /* 0x2FC */ s32 unk_2FC;
    /* 0x300 */ s32 flag;
} UiPopup;

/* An option screen with a few choices: controls, camera, help desk, subtitles, vibration, video. */
typedef struct UiToggleScreen {
    /* 0x000 */ UiPool *pool;
    /* 0x008 */ UiPromptBar prompts;
    /* 0x2A8 */ s32 selected;
    /* 0x2AC */ f32 *position;
} UiToggleScreen;

/* The sound options: two volume bars. */
typedef struct UiSoundScreen {
    /* 0x000 */ UiPool *pool;
    /* 0x008 */ UiPromptBar prompts;
    /* 0x2A8 */ s32 selected;
    /* 0x2AC */ UiBar first_bar;
    /* 0x2F4 */ UiBar second_bar;
    /* 0x33C */ f32 *position;
} UiSoundScreen;

/* The options of the title screen: a list in a frame, with a picture for each row. */
typedef struct UiListMenu {
    /* 0x000 */ UiSprite back;
    /* 0x04C */ UiSprite frame;
    /* 0x098 */ UiSprite unk_098;
    /* 0x0E4 */ UiSprite cursor;
    /* 0x130 */ UiIcon icon;
    /* 0x16C */ s32 selected;
    /* 0x170 */ s32 enabled;
    /* 0x174 */ s32 icon_id;
    /* 0x178 */ s32 *icon_frames;
    /* 0x17C */ s32 icon_count;
    /* 0x180 */ f32 *position;
    /* 0x184 */ UiPool *pool;
    /* 0x188 */ UiOptionList list;
    /* 0x250 */ UiOptionRow *rows;
} UiListMenu;

/* The title screen: New Game, Load, Options. */
typedef struct UiSmallListMenu {
    /* 0x000 */ f32 *position;
    /* 0x004 */ UiPool *pool;
    /* 0x008 */ s32 enabled;
    /* 0x010 */ UiOptionList list;
    /* 0x0D8 */ UiOptionRow *rows;
    /* 0x0DC */ UiSprite back;
    /* 0x128 */ UiSprite frame;
} UiSmallListMenu;

/* An option list with the buttons. Only a page that nothing opens uses it. */
typedef struct UiListPage {
    /* 0x000 */ UiPool *pool;
    /* 0x008 */ UiPromptBar prompts;
    /* 0x2A8 */ s32 selected;
    /* 0x2B0 */ UiOptionList list;
    /* 0x378 */ UiOptionRow *rows;
    /* 0x37C */ f32 *position;
} UiListPage;

/* The title menu: entries on a circle. */
typedef struct UiCircleMenu {
    /* 0x000 */ void *entries;
    /* 0x004 */ UiSprite sprites[4];
    /* 0x134 */ UiIcon icon;
    /* 0x170 */ UiLabel label;
    /* 0x1B8 */ s32 modes[16];
    /* 0x1F8 */ s32 count;
    /* 0x1FC */ f32 *position;
    /* 0x200 */ UiPool *pool;
    /* 0x204 */ f32 radius;
    /* 0x208 */ s32 selected;
    /* 0x20C */ s32 enabled;
} UiCircleMenu;

/* A pair of functions a level adds to the menus. */
typedef struct UiHook {
    /* 0x000 */ void *update;
    /* 0x004 */ void *draw;
} UiHook;

/* All menus and the HUD, one after the other. ui_init builds it at the start of a level. */
typedef struct UiState {
    /* 0x00000 */ s32 end;
    /* 0x00004 */ u8 cells[0x8700]; /* memory of the pool */
    /* 0x08704 */ u8 pad_08704[0xC];
    /* 0x08710 */ u8 images[0x2E800]; /* the image table, read from the disc */
    /* 0x36F10 */ UiPool pool;
    /* 0x36F28 */ UiHudParts hud;
    /* 0x39140 */ UiChoiceList choice_list;
    /* 0x39590 */ UiWeaponScreen weapon_screen;
    /* 0x39A98 */ UiGadgetScreen gadget_screen;
    /* 0x39F38 */ UiItemScreen item_screen;
    /* 0x3A388 */ UiQuickSelectScreen quick_select_screen;
    /* 0x3ADE8 */ UiListScreen list_screen;
    /* 0x3B1F0 */ UiMissionScreen mission_screen;
    /* 0x3B490 */ UiMapScreen map_screen;
    /* 0x3B7C0 */ UiPlanetScreen planet_screen;
    /* 0x3BE08 */ UiTabScreen tab_screen;
    /* 0x3C108 */ UiItemListScreen item_list_screen;
    /* 0x3C440 */ UiHelpLogScreen help_log_screen;
    /* 0x3C738 */ UiSmallGrid small_grid;
    /* 0x3C950 */ UiDirectionList direction_list;
    /* 0x3CAA8 */ UiPopup popup;
    /* 0x3CDB0 */ UiToggleScreen controls_screen;
    /* 0x3D060 */ UiToggleScreen camera_screen;
    /* 0x3D310 */ UiToggleScreen helpdesk_screen;
    /* 0x3D5C0 */ UiSoundScreen sound_screen;
    /* 0x3D900 */ UiToggleScreen subtitles_screen;
    /* 0x3DBB0 */ UiToggleScreen progressive_scan_screen;
    /* 0x3DE60 */ UiToggleScreen widescreen_screen;
    /* 0x3E110 */ UiOptionList option_list;
    /* 0x3E1D8 */ UiListMenu list_menu;
    /* 0x3E430 */ UiSmallListMenu small_list_menu;
    /* 0x3E5A8 */ UiToggleScreen vibration_screen;
    /* 0x3E858 */ UiToggleScreen toggle_screen_d;
    /* 0x3EB08 */ UiToggleScreen toggle_screen_e;
    /* 0x3EDB8 */ UiListPage list_page;
    /* 0x3F138 */ UiCircleMenu circle_menu;
    /* 0x3F348 */ s32 size;
    /* 0x3F34C */ void *draw; /* draws the game under the menus */
    /* 0x3F350 */ void *update;
    /* 0x3F354 */ s32 wheel_alpha;
    /* 0x3F358 */ s32 unk_3F358;
    /* 0x3F35C */ u8 pad_3F35C[0x8];
    /* 0x3F364 */ void *preview; /* the object shown turning in a menu */
    /* 0x3F368 */ void *update_hook; /* runs before the game, which stops when it returns 1 */
    /* 0x3F36C */ void *draw_hook;
    /* 0x3F370 */ UiHook hooks[4];
    /* 0x3F390 */ UiHook late_hooks[32]; /* 2 are used */
#ifdef UI_LONG_LABELS
    /* 0x3F490 */ u8 pad_3F490[8];
#endif
} UiState;

#ifndef UI_LONG_LABELS
typedef char UiPoolSizeCheck[(sizeof(UiPool) == 0x18) ? 1 : -1];
typedef char UiWidgetSizeCheck[(sizeof(UiWidget) == 0x34) ? 1 : -1];
typedef char UiSpriteSizeCheck[(sizeof(UiSprite) == 0x4C) ? 1 : -1];
typedef char UiBarSizeCheck[(sizeof(UiBar) == 0x48) ? 1 : -1];
typedef char UiIconSizeCheck[(sizeof(UiIcon) == 0x3C) ? 1 : -1];
typedef char UiLabelSizeCheck[(sizeof(UiLabel) == 0x48) ? 1 : -1];
typedef char UiKeyframesSizeCheck[(sizeof(UiKeyframes) == 0x88) ? 1 : -1];
typedef char UiMorphSizeCheck[(sizeof(UiMorph) == 0x94) ? 1 : -1];
typedef char UiOptionRowSizeCheck[(sizeof(UiOptionRow) == 0x14) ? 1 : -1];
typedef char UiOptionListSizeCheck[(sizeof(UiOptionList) == 0xC8) ? 1 : -1];
typedef char UiItemListSizeCheck[(sizeof(UiItemList) == 0x98) ? 1 : -1];
typedef char UiPromptBarSizeCheck[(sizeof(UiPromptBar) == 0x2A0) ? 1 : -1];
typedef char UiTextBoxSizeCheck[(sizeof(UiTextBox) == 0x250) ? 1 : -1];
typedef char UiMeterSizeCheck[(sizeof(UiMeter) == 0x404) ? 1 : -1];
typedef char UiHudSizeCheck[(sizeof(UiHud) == 0x1590) ? 1 : -1];
typedef char UiHudPartsSizeCheck[(sizeof(UiHudParts) == 0x2218) ? 1 : -1];
typedef char UiChoiceListSizeCheck[(sizeof(UiChoiceList) == 0x450) ? 1 : -1];
typedef char UiWeaponScreenSizeCheck[(sizeof(UiWeaponScreen) == 0x508) ? 1 : -1];
typedef char UiGadgetScreenSizeCheck[(sizeof(UiGadgetScreen) == 0x4A0) ? 1 : -1];
typedef char UiItemScreenSizeCheck[(sizeof(UiItemScreen) == 0x450) ? 1 : -1];
typedef char UiQuickSelectScreenSizeCheck[(sizeof(UiQuickSelectScreen) == 0xA60) ? 1 : -1];
typedef char UiListScreenSizeCheck[(sizeof(UiListScreen) == 0x408) ? 1 : -1];
typedef char UiMissionScreenSizeCheck[(sizeof(UiMissionScreen) == 0x2A0) ? 1 : -1];
typedef char UiMapScreenSizeCheck[(sizeof(UiMapScreen) == 0x330) ? 1 : -1];
typedef char UiPlanetScreenSizeCheck[(sizeof(UiPlanetScreen) == 0x648) ? 1 : -1];
typedef char UiTabScreenSizeCheck[(sizeof(UiTabScreen) == 0x300) ? 1 : -1];
typedef char UiItemListScreenSizeCheck[(sizeof(UiItemListScreen) == 0x338) ? 1 : -1];
typedef char UiHelpLogScreenSizeCheck[(sizeof(UiHelpLogScreen) == 0x2F8) ? 1 : -1];
typedef char UiSmallGridSizeCheck[(sizeof(UiSmallGrid) == 0x218) ? 1 : -1];
typedef char UiDirectionListSizeCheck[(sizeof(UiDirectionList) == 0x158) ? 1 : -1];
typedef char UiPopupSizeCheck[(sizeof(UiPopup) == 0x308) ? 1 : -1];
typedef char UiToggleScreenSizeCheck[(sizeof(UiToggleScreen) == 0x2B0) ? 1 : -1];
typedef char UiSoundScreenSizeCheck[(sizeof(UiSoundScreen) == 0x340) ? 1 : -1];
typedef char UiListMenuSizeCheck[(sizeof(UiListMenu) == 0x258) ? 1 : -1];
typedef char UiSmallListMenuSizeCheck[(sizeof(UiSmallListMenu) == 0x178) ? 1 : -1];
typedef char UiListPageSizeCheck[(sizeof(UiListPage) == 0x380) ? 1 : -1];
typedef char UiCircleMenuSizeCheck[(sizeof(UiCircleMenu) == 0x210) ? 1 : -1];
typedef char UiHookSizeCheck[(sizeof(UiHook) == 0x8) ? 1 : -1];
typedef char UiStateSizeCheck[(sizeof(UiState) == 0x3F490) ? 1 : -1];
#elif defined(UI_PAL)
typedef char UiWeaponScreenSizeCheck[(sizeof(UiWeaponScreen) == 0x580) ? 1 : -1];
typedef char UiStateSizeCheck[(sizeof(UiState) == 0x3FBD0) ? 1 : -1];
#else
typedef char UiWeaponScreenSizeCheck[(sizeof(UiWeaponScreen) == 0x4D0) ? 1 : -1];
typedef char UiStateSizeCheck[(sizeof(UiState) == 0x3FB20) ? 1 : -1];
#endif

#endif /* STRUCTS_UI_H */
