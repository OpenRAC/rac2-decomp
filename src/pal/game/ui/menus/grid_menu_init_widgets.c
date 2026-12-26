#include "common.h"
#include "structs/ui_pal.h"
#include "structs/weapon_row.h"
#include "enums/item_id.h"

extern void *F449e2f67_FUN_003361A8(char *p);
extern char *F449e2f67_FUN_00336968(char *p);
extern void *F449e2f67_FUN_003366D0(char *p);

/* Constructs the fourteen in-place sub-records of the grid menu and returns the menu. */
char *item_screen_construct_pal(UiItemScreen *menu)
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
extern void label_init_pal(void *, void *, void *);
extern int *widget_get_colors(void *);
extern void label_set_alignment(void *, int);
extern void widget_set_scale(void *, float, float, float, float);
extern void sprite_set_image(void *, void *, int);
extern void icon_init(void *, void *, void *);
extern char *GetLocalizedString(int);
extern void label_set_text(void *, int);
extern int item_screen_update_pal();
extern char g_menu_widget_desc_first[], g_menu_widget_desc_second[], g_menu_widget_desc_third[], g_menu_widget_desc_fourth[], g_menu_frame_desc[], g_menu_panel_desc[];
extern char g_info_panel_count_desc_first[], g_info_panel_count_desc_second[], g_info_panel_count_desc_third[], g_menu_hud_desc_body[], g_grid_menu_widget_defaults[];
extern char g_menu_hud_desc_title[], g_menu_hud_label_desc_alt[], g_menu_icon_desc[];
extern UiState *g_ui[] __attribute__((sda));

/* func_PAL_00345A88, the PAL copy of func_00343A30: the same C, where the fields past 0x210 move, the
   text ids change, func_00336A30(self + 0x2B8) takes 0, and three func_00335F88 calls at 0.7 are added. */
void item_screen_init_pal(UiItemScreen *self, UiPool *arg)
{
    int *buf;
    float zero;
    float scale;

    self->pool = arg;
    if (arg) {
        buf = ui_use_cell(16, pool_alloc_cell(arg));
        self->position = buf;
        buf[1] = 0;
        buf[2] = 0;
        buf[3] = 0;
        buf[0] = 0;
    }
    zero = 0.0f;
    scale = 0.7f;
    self->enabled = 1;
    (self->position)[0] = 250.0f;
    (self->position)[1] = 207.0f;
    sprite_init(&self->back, g_menu_widget_desc_first, arg);
    sprite_init(&self->inner, g_menu_widget_desc_second, arg);
    sprite_init(&self->frame, g_menu_widget_desc_third, arg);
    sprite_init(&self->border, g_menu_widget_desc_fourth, arg);
    sprite_init(&self->cursor, g_menu_frame_desc, arg);
    sprite_init(&self->cursor_frame, g_menu_panel_desc, arg);
    label_init_pal(self->counters, g_info_panel_count_desc_first, arg);
    label_init_pal(&self->counters[1], g_info_panel_count_desc_second, arg);
    label_init_pal(&self->counters[2], g_info_panel_count_desc_third, arg);
    label_init_pal(&self->hint, g_menu_hud_desc_body, arg);
    label_init_pal(&self->status, g_grid_menu_widget_defaults, arg);
    label_init_pal(&self->title, g_menu_hud_desc_title, arg);
    label_init_pal(&self->name_label, g_menu_hud_label_desc_alt, arg);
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
    label_set_alignment(&self->hint, 0);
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
    icon_init(&self->icon, g_menu_icon_desc, arg);
    *widget_get_colors(&self->icon) = 0x60F0F0B0;
    widget_set_scale(&self->icon, 32.0f, 32.0f, zero, zero);
    *widget_get_colors(&self->title) = 0x80F0F0F0;
    *widget_get_colors(&self->name_label) = 0x80F0F0F0;
    label_set_text(&self->title, GetLocalizedString(0xb65));
    label_set_text(&self->name_label, GetLocalizedString(0xb6a));
    label_set_text(self->counters, self->counter_texts);
    label_set_text(&self->counters[1], self->counter_texts[1]);
    label_set_text(&self->counters[2], self->counter_texts[2]);
    label_set_alignment(self->counters, 0);
    label_set_alignment(&self->counters[1], 0);
    label_set_alignment(&self->counters[2], 0);
    widget_set_scale(self->counters, scale, scale, zero, zero);
    widget_set_scale(&self->counters[1], scale, scale, zero, zero);
    widget_set_scale(&self->counters[2], scale, scale, zero, zero);
    self->selected = 0;
    label_set_text(&self->hint, GetLocalizedString(0xb60));
    item_screen_update_pal(self, 0);
}

typedef struct { unsigned char pad[6]; short id; short tail; } SelectionRow;
extern SelectionRow g_grid_menu_selection_rows[];
extern SelectionRow g_grid_menu_cursor_cells[];

/* Cursor move for the first button group: sets the row, column and mode from the pressed direction. */
void item_screen_move_first_group_pal(UiItemScreen *state, unsigned int buttons)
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


/* The cursor's up/down/left/right move: the button mask picks the direction, the state keeps
   the column (0x43C), the row (0x440), the chosen index (0x444) and the mode (0x448). */
void item_screen_move_main_grid_pal(UiItemScreen *state, unsigned int buttons)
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
void item_screen_move_small_group_pal(UiItemScreen *state, unsigned int buttons)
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


extern int snd_play_from_global_bank(int, unsigned int, void *);
extern short g_grid_menu_choice_value;

/* Cursor move for the single choice: the pressed direction sets column, row and mode, then stores the choice value. */
void item_screen_move_single_pal(UiItemScreen *menu, unsigned int buttons)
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


extern u8 g_item_slot_to_record[];
extern unsigned char g_item_owned_flags[];
extern unsigned char g_starting_items_granted __attribute__((sda));
extern WeaponRow g_weapon_table[];
typedef struct { int v[4]; } Ids;
extern Ids g_grid_menu_text_ids;

/* Returns the text id of the selected grid entry: from the weapon table for owned items, from a fixed table for the small group, else 0. */
int item_screen_get_selected_text_pal(UiItemScreen *state)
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

