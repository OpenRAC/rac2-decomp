#include "common.h"
#include "structs/ui.h"
#include "structs/weapon_row.h"

extern void func_0033AF48_2();

extern int func_002DAF68_1();

extern void func_00336A78_5();

extern void icon_draw();

extern void func_00336320_4();

extern void planet_screen_draw_counters();


extern char *func_L00_0042BAD0_6(u8 *);

extern char *func_L00_0042BFF8_5(u8 *);

extern char *func_L00_0042C290_6(u8 *);

extern unsigned long long func_00347EA0_1(u8 *);


/* a slot of a ring of eight chosen items: 0x1C bytes, the item's label first and the item last */
typedef struct {
    unsigned int label;
    int state;
    char reserved08[16];
    int item;
} RecentSlot;


extern unsigned char g_item_owned_flags[] __attribute__((sda));
extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_table[];
extern RecentSlot **g_radial_menu_pages[] __attribute__((sda));

/* Forwards one object pointer, eight pointer-plus-constant arguments and a null to ten calls in a fixed order. */
/* Tears down the radial menu by calling the cleanup of each of its parts in turn. */
void planet_screen_draw(UiPlanetScreen *p)
{
    func_0033AF48_2(&p->prompts);
    func_002DAF68_1(0);
    func_00336A78_5(&p->back_hint);
    func_00336A78_5(&p->title);
    func_00336A78_5(&p->info);
    icon_draw(&p->icon);
    func_00336320_4(&p->box);
    func_00336A78_5(&p->name_label);
    func_00336A78_5(&p->value);
    planet_screen_draw_counters(p);
}

extern void *sprite_construct(void *);
extern char *label_construct(char *);
extern void *bar_construct(void *);
extern void *icon_construct(void *);
/* Sets up all the parts (sprites, text and bars) of the radial menu and returns the menu. */
char *quick_select_screen_construct(UiQuickSelectScreen *object)
{
    char *cursor;
    int i;
    UiIcon *widget7D0;
    UiLabel *widget828;
    UiLabel *widget870;
    UiLabel *widget8B8;
    UiLabel *widget900;
    UiLabel *widget990;
    UiLabel *widget948;
    sprite_construct(&object->back);
    sprite_construct(&object->inner);
    sprite_construct(&object->backdrop);
    sprite_construct(&object->frame);
    sprite_construct(&object->border);
    sprite_construct(&object->panel);
    sprite_construct(&object->name_panel);
    sprite_construct(&object->cursor);
    bar_construct(&object->bar);
    sprite_construct(&object->ring_back);
    sprite_construct(&object->ring_frame);
    cursor = object->ring_slots;
    for (i = 7; i != -1; i--, cursor += 0x4C) sprite_construct(cursor);
    sprite_construct(&object->ring_cursor);
    cursor = object->ring_icons;
    i = 7;
    widget948 = &object->first_arrow;
    widget7D0 = &object->icon;
    widget828 = &object->title;
    widget990 = &object->second_arrow;
    widget870 = &object->name_label;
    widget8B8 = &object->left_hint;
    widget900 = &object->right_hint;
    for (; i != -1; i--, cursor += 0x3C) icon_construct(cursor);
    icon_construct(widget7D0);
    label_construct(widget828);
    label_construct(widget870);
    label_construct(widget8B8);
    label_construct(widget900);
    label_construct(widget948);
    label_construct(widget990);
    return object;
}

/* func_0033F218 is in 0033F030-radial-g8.c. */



/* Fills func_00337210's 23-word descriptor in the order of func_00344F98, with the child at
   o + 0x17C set up by func_00336390 just before f[10] takes it. */
typedef struct { unsigned int lo; unsigned int hi; } Word2;
extern const Word2 g_radial_info_left_word_pair_a;
extern const Word2 g_radial_info_left_word_pair_b;
extern const Word2 g_radial_info_left_word_pair_c;
extern const Word2 g_radial_info_shared_word_pair;
extern char g_menu_item_table_first[];
extern UiState *g_ui __attribute__((sda));
extern void sprite_set_image(void *, void *, int);
extern void DrawItemGrid(int *);

/* Sets words 20 and 21 of an item grid descriptor to their defaults, 0 and 1. */
static __inline__ void initDescriptor_340498(int *f) { f[20] = 0; f[21] = 1; }

/* Draws the item description panel on the left side of the radial menu. */
void quick_select_screen_draw_weapon_grid(UiQuickSelectScreen *menu)
{
    Word2 q0 = g_radial_info_left_word_pair_a;
    Word2 q1 = g_radial_info_left_word_pair_b;
    Word2 q2 = g_radial_info_left_word_pair_a;
    Word2 q3 = g_radial_info_left_word_pair_c;
    Word2 q4 = g_radial_info_shared_word_pair;
    int descriptor[23];
    UiSprite *title_widget;

    initDescriptor_340498(descriptor);
    descriptor[19] = menu->in_ring;
    descriptor[21] = menu->selected == 0;
    descriptor[3] = menu->column;
    descriptor[4] = menu->row;
    descriptor[16] = (int)menu->name;
    descriptor[9] = (int)&q4;
    descriptor[1] = 4;
    descriptor[2] = 6;
    descriptor[0] = (int)g_menu_item_table_first;
    descriptor[17] = (int)&menu->name_label;
    descriptor[13] = (int)&menu->bar;
    descriptor[14] = 0;
    title_widget = &menu->panel;
    sprite_set_image(title_widget, g_ui->images, 0x23);
    descriptor[10] = (int)title_widget;
    descriptor[12] = (int)&menu->cursor;
    descriptor[11] = (int)&menu->backdrop;
    descriptor[15] = (int)&menu->icon;
    descriptor[18] = (int)menu->position;
    descriptor[8] = (int)&q3;
    descriptor[7] = (int)&q2;
    descriptor[6] = (int)&q1;
    descriptor[5] = (int)&q0;
    descriptor[22] = 0;
    DrawItemGrid(descriptor);
}


extern const Word2 g_radial_info_second_word_pair_a;
extern const Word2 g_radial_info_second_word_pair_b;
extern const Word2 g_radial_info_second_word_pair_c;
extern const Word2 g_info_word_pair_page;
extern char g_menu_item_table_second[];

/* Draws the item description panel shown when the menu is on its second page. */
void quick_select_screen_draw_gadget_grid(UiQuickSelectScreen *menu)
{
    Word2 q0 = g_radial_info_second_word_pair_a;
    Word2 q1 = g_radial_info_second_word_pair_b;
    Word2 q2 = g_radial_info_second_word_pair_a;
    Word2 q3 = g_radial_info_second_word_pair_c;
    Word2 q4 = g_radial_info_shared_word_pair;
    Word2 q5 = g_info_word_pair_page;
    int descriptor[23];
    UiSprite *child;
    initDescriptor_340498(descriptor);
    descriptor[19] = menu->in_ring;
    descriptor[21] = menu->selected == 1;
    descriptor[16] = (int)menu->name;
    descriptor[3] = menu->column;
    descriptor[4] = menu->row;
    child = &menu->panel;
    descriptor[9] = (int)&q4;
    descriptor[14] = 1;
    descriptor[13] = 0;
    descriptor[1] = 3;
    descriptor[2] = 2;
    descriptor[0] = (int)g_menu_item_table_second;
    descriptor[17] = (int)&menu->name_label;
    sprite_set_image(child, g_ui->images, 0x5D);
    descriptor[10] = (int)child;
    descriptor[12] = (int)&menu->cursor;
    descriptor[15] = (int)&menu->icon;
    descriptor[8] = (int)&q3;
    descriptor[7] = (int)&q2;
    descriptor[11] = 0;
    descriptor[18] = (int)menu->position;
    descriptor[6] = (int)&q1;
    descriptor[5] = (int)&q0;
    descriptor[20] = (int)&q5;
    descriptor[22] = 0;
    DrawItemGrid(descriptor);
}

/* func_003407F8 follows the menu types below. */


/* a menu's table entry: ten bytes, the value a signed short at offset six */
typedef struct {
    char reserved00[6];
    short value;
    char reserved08[2];
} MenuEntry;

/* a menu's state: the selected entry's column and page, a flag and the entry's value */

/* the table, in the memory a program replaces from 0x1A7C80 on: every program has
   its own copy of it at that address */
extern MenuEntry D_001FCE0[];
extern int snd_play_from_global_bank(int, unsigned int, void *);
extern void quick_select_screen_add_item(UiQuickSelectScreen *, MenuEntry *, int);
extern void *memset(void *, int, unsigned int);
extern void widget_set_position(void *, float, float, float, float);

/* Puts the selected entry's item in the next slot of a ring of eight, first clearing a slot
   that already holds it, and calls func_002E5E58 with 4. An item that is 0, has no flag in
   D_001A7AF8 or whose definition's label is 0xEA7E only calls it with 5. Either way the ring
   index at 0x7CC moves on, wrapping after 7. The global's first read falls in a branch slot,
   where the assembler makes it $gp-relative; its other reads are absolute macro loads. */
void quick_select_screen_add_item(UiQuickSelectScreen *self, MenuEntry *table, int columns)
{
    int item = table[self->column + self->row * columns].value;

    if (item && g_item_owned_flags[item] && g_weapon_table[g_item_slot_to_record[item]].icon != 0xEA7E) {
        int next = *(int *)((char *)self + 0x7CC) == 7 ? 0 : *(int *)((char *)self + 0x7CC) + 1;
        int i;
        for (i = 0; i < 8; i++) if ((*g_radial_menu_pages[0])[i].item == item) break;
        if (i < 8) {
            RecentSlot **list = g_radial_menu_pages[0];
            (*list)[i].item = 0;
            (*list)[i].label = g_weapon_table[g_item_slot_to_record[(*list)[i].item]].icon;
        }
        {
            RecentSlot **list = g_radial_menu_pages[0];
            (*list)[next].label = g_weapon_table[g_item_slot_to_record[item]].icon;
            (*list)[next].item = item;
            (*list)[next].state = 0;
        }
        snd_play_from_global_bank(4, 0, 0);
    } else snd_play_from_global_bank(5, 0, 0);
    {
        int n = *(int *)((char *)self + 0x7CC) + 1;
        int limit = 7;
        *(int *)((char *)self + 0x7CC) = n > limit ? 0 : n;
    }
}

/* Moves the selection of a menu's table: the buttons 0x1000 and 0x4000 move the page,
   0x8000 and 0x2000 the column and 0x40 asks for the entry's value, which is then kept
   in the state. The page moves compare against a variable, so that the compiler keeps
   the -1 in a register, as the retail code does. */
/* Handles the d-pad and the confirm button on the item page of the menu. */
void quick_select_screen_move_gadget(UiQuickSelectScreen *state, unsigned int buttons)
{
    if (buttons & 0x1000) {
        int v = state->row - 1;
        int lower = -1;
        v = (v > lower) ? v : 1;
        state->row = state->column ? v : 0;
        snd_play_from_global_bank(3, 0, 0);
    } else if (buttons & 0x4000) {
        int v = state->row + 1;
        v = (v > 1) ? 0 : v;
        state->row = state->column ? v : 0;
        snd_play_from_global_bank(3, 0, 0);
    } else if (buttons & 0x8000) {
        state->column = state->column - 1;
        snd_play_from_global_bank(3, 0, 0);
        if (state->column < 0 || (state->column == 0 && state->row == 1)) {
            state->column = 3;
            state->row += 4;
            state->selected = 0;
        }
    } else if (buttons & 0x2000) {
        state->column = state->column + 1;
        snd_play_from_global_bank(3, 0, 0);
        if (state->column >= 3) {
            state->column = 0;
            state->row += 4;
            state->selected = 0;
        }
    } else if (buttons & 0x40) {
        quick_select_screen_add_item(state, D_001FCE0, 3);
    }
    state->in_ring = D_001FCE0[state->column + 3 * state->row].value;
}

extern void *sprite_construct(void *);
extern char *label_construct(char *);
extern void *bar_construct(void *);
extern void *icon_construct(void *);
/* Sets up the six parts of a small menu and returns it. */
u8 *small_grid_construct(UiSmallGrid *self)
{
    sprite_construct(&self->frame);
    sprite_construct(&self->cursor);
    label_construct(&self->name_label);
    sprite_construct(&self->back);
    bar_construct(&self->bar);
    icon_construct(&self->icon);
    return self;
}

/* func_00340D68 is in 0033F030-grid-g8.c. */

/* Moves the selection of a menu grid and keeps the selected entry's value at
   0x214: the buttons 0x1000 and 0x4000 step the row (0x208, wrapping at the row
   count at 0x210), 0x8000 and 0x2000 the column (0x204, wrapping at 0x20C). A
   step down is stored, read back and stored again after the wrap test. */
/* Lets the player move around a grid menu and remembers which entry is selected. */
int small_grid_update(UiSmallGrid *self, unsigned int buttons, MenuEntry *table)
{
    float offset[2];
    memset(offset, 0, 8);
    if (table) {
        float *position;
        self->selected = 0;
        position = self->position;
        widget_set_position(&self->frame, offset[0] + position[0], offset[1] + position[1], 0.0f, 0.0f);
        if (buttons & 0x1000) {
            int n;
            snd_play_from_global_bank(3, 0, 0);
            self->row -= 1;
            n = self->row;
            if (n < 0) n = self->row_count - 1;
            self->row = n;
        } else if (buttons & 0x4000) {
            int n;
            snd_play_from_global_bank(3, 0, 0);
            n = self->row + 1;
            self->row = n < self->row_count ? n : 0;
        } else if (buttons & 0x8000) {
            int n;
            snd_play_from_global_bank(3, 0, 0);
            self->column -= 1;
            n = self->column;
            if (n < 0) n = self->column_count - 1;
            self->column = n;
        } else if (buttons & 0x2000) {
            int n;
            snd_play_from_global_bank(3, 0, 0);
            n = self->column + 1;
            self->column = n < self->column_count ? n : 0;
        }
        self->selected = table[self->column + self->row * self->column_count].value;
    }
    return 0;
}

/* initialises eight in-place sub-records of one object by four routines, then returns the object pointer */
/* Sets up the eight parts of a tabbed menu and returns it. */
u8 *tab_screen_construct(UiTabScreen *self) {
    func_L00_0042BAD0_6(self);
    func_L00_0042BAD0_6(&self->frame);
    func_L00_0042BAD0_6(&self->inner);
    func_L00_0042BAD0_6(&self->border);
    func_L00_0042BAD0_6(&self->cursor);
    func_L00_0042BFF8_5(&self->icon);
    func_L00_0042C290_6(&self->title);
    func_00347EA0_1(&self->list);
    return self;
}


/* stores three consecutive words; byte-identical across all 27 levels. */
/* Stores the three entry tables used by the tabs of the menu. */
void tab_screen_set_tables(UiTabScreen *self, s32 first, s32 second, s32 third) { *(s32 *)self->tab_rows = first; *(s32 *)&self->tab_rows[1] = second; *(s32 *)&self->tab_rows[2] = third; }

/* Measured target: byte-identical across all 27 levels. */
/* Turns the menu on or off by storing a flag. */
void tab_screen_set_enabled(UiTabScreen *self, s32 value) { self->enabled = value; }



/* func_00341610 is in 0033F030-g8.c (it reaches small data through $gp). */



/* Does nothing. */
void ui_nop_e(void)
{
}
