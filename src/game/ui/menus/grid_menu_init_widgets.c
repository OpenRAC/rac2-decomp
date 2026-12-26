#include "common.h"
#include "structs/ui.h"
#include "structs/weapon_row.h"
#include "enums/item_id.h"

extern void *F449e2f67_FUN_003361A8(char *p);

extern char *F449e2f67_FUN_00336968(char *p);

extern void *F449e2f67_FUN_003366D0(char *p);

/* Update the observed two-axis selection fields and their combined index. */

extern int snd_play_from_global_bank(int, unsigned int, void *);

/* Sets up the fourteen parts of the grid menu before they are filled in. */
char *item_screen_construct(UiItemScreen *menu)
{
    F449e2f67_FUN_003361A8(&menu->back);
    F449e2f67_FUN_003361A8(&menu->inner);
    F449e2f67_FUN_003361A8(&menu->frame);
    F449e2f67_FUN_003361A8(&menu->border);
    F449e2f67_FUN_003361A8(&menu->cursor);
    F449e2f67_FUN_003361A8(&menu->cursor_frame);
    F449e2f67_FUN_00336968(&menu->title);
    F449e2f67_FUN_00336968(&menu->name_label);
    F449e2f67_FUN_003366D0(&menu->icon);
    F449e2f67_FUN_00336968(&menu->hint);
    F449e2f67_FUN_00336968(&menu->status);
    F449e2f67_FUN_00336968(menu->counters);
    F449e2f67_FUN_00336968(&menu->counters[1]);
    F449e2f67_FUN_00336968(&menu->counters[2]);
    return menu;
}

extern void *pool_alloc_cell(void *);
extern int *ui_use_cell(int, int);
extern void sprite_init(void *, void *, void *);
extern void label_init(void *, void *, void *);
extern int *widget_get_colors(void *);
extern void label_set_alignment(void *, int);
extern void widget_set_scale(void *, float, float, float, float);
extern void sprite_set_image(void *, void *, int);
extern void icon_init(void *, void *, void *);
extern char *GetLocalizedString(int);
extern void label_set_text(void *, int);
extern int item_screen_update();
extern char g_menu_widget_desc_first[], g_menu_widget_desc_second[], g_menu_widget_desc_third[], g_menu_widget_desc_fourth[], g_menu_frame_desc[], g_menu_panel_desc[];
extern char g_info_panel_count_desc_first[], g_info_panel_count_desc_second[], g_info_panel_count_desc_third[], g_menu_hud_desc_body[], g_grid_menu_widget_defaults[];
extern char g_menu_hud_desc_title[], g_menu_hud_label_desc_alt[], g_menu_icon_desc[];
extern UiState *g_ui[] __attribute__((sda));

/* Builds the grid menu: allocates its position, creates all labels and icons, and sets their colours and texts. */
void item_screen_init(UiItemScreen *self, UiPool *owner)
{
    int *allocation;
    float zero;

    self->pool = owner;
    if (owner) {
        allocation = ui_use_cell(16, pool_alloc_cell(owner));
        self->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    zero = 0.0f;
    self->enabled = 1;
    (self->position)[0] = 250.0f;
    (self->position)[1] = 207.0f;
    sprite_init(&self->back, g_menu_widget_desc_first, owner);
    sprite_init(&self->inner, g_menu_widget_desc_second, owner);
    sprite_init(&self->frame, g_menu_widget_desc_third, owner);
    sprite_init(&self->border, g_menu_widget_desc_fourth, owner);
    sprite_init(&self->cursor, g_menu_frame_desc, owner);
    sprite_init(&self->cursor_frame, g_menu_panel_desc, owner);
    label_init(self->counters, g_info_panel_count_desc_first, owner);
    label_init(&self->counters[1], g_info_panel_count_desc_second, owner);
    label_init(&self->counters[2], g_info_panel_count_desc_third, owner);
    label_init(&self->hint, g_menu_hud_desc_body, owner);
    label_init(&self->status, g_grid_menu_widget_defaults, owner);
    label_init(&self->title, g_menu_hud_desc_title, owner);
    label_init(&self->name_label, g_menu_hud_label_desc_alt, owner);
    *widget_get_colors(&self->back) = 0x60442D00;
    *widget_get_colors(&self->inner) = 0x60241700;
    *widget_get_colors(&self->frame) = 0x55F0C070;
    *widget_get_colors(&self->border) = 0x55F0C070;
    *widget_get_colors(&self->cursor_frame) = 0x70FFFEED;
    *widget_get_colors(&self->cursor) = 0x55F0C070;
    *widget_get_colors(&self->hint) = 0x80F0F0F0;
    *widget_get_colors(&self->status) = 0x80F0F0F0;
    *widget_get_colors(&self->title) = 0x80F0F0F0;
    *widget_get_colors(&self->name_label) = 0x80F0F0F0;
    *widget_get_colors(self->counters) = 0x80F0F0F0;
    *widget_get_colors(&self->counters[1]) = 0x80F0F0F0;
    *widget_get_colors(&self->counters[2]) = 0x80F0F0F0;
    label_set_alignment(&self->hint, 1);
    label_set_alignment(&self->status, 1);
    widget_set_scale(&self->status, 0.9f, 0.9f, zero, zero);
    sprite_set_image(&self->back, g_ui[0]->images, 0x9E);
    sprite_set_image(&self->inner, g_ui[0]->images, 0x9F);
    sprite_set_image(&self->frame, g_ui[0]->images, 0xA0);
    sprite_set_image(&self->border, g_ui[0]->images, 0xA1);
    sprite_set_image(&self->cursor, g_ui[0]->images, 0x5D);
    sprite_set_image(&self->cursor_frame, g_ui[0]->images, 0x5E);
    self->column = 0;
    self->row = 0;
    self->group = 3;
    icon_init(&self->icon, g_menu_icon_desc, owner);
    *widget_get_colors(&self->icon) = 0x60F0F0B0;
    widget_set_scale(&self->icon, 32.0f, 32.0f, zero, zero);
    *widget_get_colors(&self->title) = 0x80F0F0F0;
    *widget_get_colors(&self->name_label) = 0x80F0F0F0;
    label_set_text(&self->title, GetLocalizedString(0x2D54));
    label_set_text(&self->name_label, GetLocalizedString(0x2D59));
    label_set_text(self->counters, self->counter_texts);
    label_set_text(&self->counters[1], self->counter_texts[1]);
    label_set_text(&self->counters[2], self->counter_texts[2]);
    label_set_alignment(self->counters, 0);
    label_set_alignment(&self->counters[1], 0);
    label_set_alignment(&self->counters[2], 0);
    self->selected = 0;
    label_set_text(&self->hint, GetLocalizedString(0x2D4F));
    item_screen_update(self, 0);
}

typedef struct { unsigned char pad[6]; short id; short tail; } SelectionRow;
extern SelectionRow g_grid_menu_selection_rows[];

/* Handles the direction buttons while the cursor is in the first group of the grid menu. */
void item_screen_move_first_group(UiItemScreen *state, unsigned int buttons)
{
    if (buttons & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        state->row = 1;
        state->group = 2;
    } else if (buttons & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        state->row = 0;
        state->group = 2;
    } else if (buttons & 0x8000) {
        --state->column;
        snd_play_from_global_bank(3, 0, 0);
        if (state->column < 0) {
            state->column = 0;
            state->group = 1;
        }
    } else if (buttons & 0x2000) {
        snd_play_from_global_bank(3, 0, 0);
        ++state->column;
        if (state->column >= 2) {
            state->column = 0;
            state->group = 1;
            state->row = 0;
        }
    }
    state->selected = g_grid_menu_selection_rows[state->column].id;
}

/* The cursor's cell table: the same ten-byte record shape as the selection rows above, but the
   table's address is the level's own, so it is a ref_ name. */
extern SelectionRow g_grid_menu_cursor_cells[];

/* The cursor's up/down/left/right move: the button mask picks the direction, the state keeps
   the column (0x43C), the row (0x440), the chosen index (0x444) and the mode (0x448). */
/* Handles the direction buttons while the cursor is in the main grid of the menu. */
void item_screen_move_main_grid(UiItemScreen *state, unsigned int buttons)
{
    if (buttons & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        if (--state->row < 0) {
            if (state->column < 2) {
                state->row = 0;
                state->group = 0;
            } else if (state->column == 2) {
                state->row = 1;
            } else {
                state->row = 0;
                state->group = 1;
                state->column = 0;
            }
        }
    } else if (buttons & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        if (++state->row >= 2) {
            if (state->column < 2) {
                state->row = 0;
                state->group = 0;
            } else if (state->column == 2) {
                state->row = 0;
            } else {
                state->row = 0;
                state->group = 3;
                state->column = 0;
            }
        }
    } else if (buttons & 0x8000) {
        snd_play_from_global_bank(3, 0, 0);
        if (--state->column < 0) {
            state->column = 3;
        }
    } else if (buttons & 0x2000) {
        snd_play_from_global_bank(3, 0, 0);
        if (++state->column >= 4) {
            state->column = 0;
            state->group = 3;
            state->row = 0;
        }
    }
    state->selected = g_grid_menu_cursor_cells[state->column + state->row * 4].id;
}

/* prioritized masks1000/4000/8000/2000 update signedcolumns43C/rows440 and mode448 with originalevent3 flags0/entitynull; index444=column+2row */
/* Handles the direction buttons while the cursor is in the small two-by-two group of the grid menu. */
void item_screen_move_small_group(UiItemScreen *state, unsigned int buttons)
{
    if (buttons & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        --state->row;
        if (state->row < 0) {
            if (state->column == 0) {
                state->group = 2;
                state->row = 1;
                state->column = 3;
            } else if (state->column == 1) {
                state->row = state->column;
            }
        }
    } else if (buttons & 0x4000) {
        int row;
        snd_play_from_global_bank(3, 0, 0);
        row = state->row + 1;
        state->row = row > 1 ? 0 : row;
    } else if (buttons & 0x8000) {
        snd_play_from_global_bank(3, 0, 0);
        --state->column;
        if (state->column < 0) {
            state->column = 3;
            state->row = 1;
            state->group = 2;
        }
    } else if (buttons & 0x2000) {
        snd_play_from_global_bank(3, 0, 0);
        ++state->column;
        if (state->column >= 2)
            state->column = 0;
    }
    state->selected = state->column + state->row * 2;
}

extern short g_grid_menu_choice_value;
/* Handles the direction buttons for the single-choice group, jumping the cursor to a fixed place. */
void item_screen_move_single(UiItemScreen *menu, unsigned int buttons)
{
    if (buttons & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        menu->group = 2;
        menu->row = 1;
        menu->column = 3;
    } else if (buttons & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        menu->group = 2;
        menu->column = 3;
        menu->row = 0;
    } else if (buttons & 0x8000) {
        snd_play_from_global_bank(3, 0, 0);
        menu->group = 0;
        menu->column = 1;
        menu->row = 0;
    } else if (buttons & 0x2000) {
        snd_play_from_global_bank(3, 0, 0);
        menu->row = 0;
        menu->group = 3;
        menu->column = 0;
    }
    menu->selected = g_grid_menu_choice_value;
}

/* Per-mode lookup of the selected entry's id (the short at +0x42 of a 0xE0-byte record).
   Retail reads the mode 1 flag byte through a bare small-data symbol, so it is declared sda
   under its own name (D_001A7AFE, the byte at +6 of the D_001A7AF8 flags) in this -G0 file. */
extern u8 g_item_slot_to_record[];
extern unsigned char g_item_owned_flags[];
extern unsigned char g_starting_items_granted __attribute__((sda));
extern WeaponRow g_weapon_table[];
/* The four text ids, copied from their retail data: the build keeps no compiler .rodata. */
typedef struct { int v[4]; } Ids;
extern Ids g_grid_menu_text_ids;

/* Returns the text id of the entry the cursor is on, or 0 if it cannot be picked. */
int item_screen_get_selected_text(UiItemScreen *state)
{
    Ids table = g_grid_menu_text_ids;
    int value;

    switch (state->group) {
    case 0:
    case 2: {
        int index = state->selected;
        if (g_item_owned_flags[index] != 0) {
            value = (short)g_weapon_table[g_item_slot_to_record[index]].vendor_text;
            break;
        }
        return 0;
    }
    case 1:
        if (g_starting_items_granted != 0) {
            value = (short)g_weapon_table[g_item_slot_to_record[ITEM_COMMANDO_SUIT]].vendor_text;
            break;
        }
        return 0;
    case 3:
        value = table.v[state->selected];
        break;
    default:
        value = 0;
        break;
    }
    return value;
}

