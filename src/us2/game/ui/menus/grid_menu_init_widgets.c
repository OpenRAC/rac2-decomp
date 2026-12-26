#include "common.h"
#include "structs/ui_us2.h"
#include "structs/weapon_row.h"
#include "enums/item_id.h"

extern void *F449e2f67_FUN_003361A8(char *menu);
extern char *F449e2f67_FUN_00336968(char *menu);
extern void *F449e2f67_FUN_003366D0(char *menu);

/* Sets up the fourteen parts of the grid menu before they are filled in (USA v2.00 copy). */
char *item_screen_construct_us2(UiItemScreen *menu)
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
extern void label_init_us2(void *, void *, void *);
extern int *widget_get_colors(void *);
extern void label_set_alignment(void *, int);
extern void widget_set_scale(void *, float, float, float, float);
extern void sprite_set_image(void *, void *, int);
extern void icon_init(void *, void *, void *);
extern char *GetLocalizedString(int);
extern void label_set_text(void *, int);
extern int item_screen_update_us2();
extern char g_menu_widget_desc_first[], g_menu_widget_desc_second[], g_menu_widget_desc_third[], g_menu_widget_desc_fourth[], g_menu_frame_desc[], g_menu_panel_desc[];
extern char g_info_panel_count_desc_first[], g_info_panel_count_desc_second[], g_info_panel_count_desc_third[], g_menu_hud_desc_body[], g_grid_menu_widget_defaults[];
extern char g_menu_hud_desc_title[], g_menu_hud_label_desc_alt[], g_menu_icon_desc[];
extern UiState *g_ui[] __attribute__((sda));

/* Builds the grid menu: allocates its position, creates and colors the widgets, sets their texts and
   picks the first cell (USA v2.00 copy). */
void item_screen_init_us2(UiItemScreen *self, UiPool *owner)
{
    int *buf;
    float zero;

    self->pool = owner;
    if (owner) {
        buf = ui_use_cell(16, pool_alloc_cell(owner));
        self->position = buf;
        buf[1] = 0;
        buf[2] = 0;
        buf[3] = 0;
        buf[0] = 0;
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
    label_init_us2(self->counters, g_info_panel_count_desc_first, owner);
    label_init_us2(&self->counters[1], g_info_panel_count_desc_second, owner);
    label_init_us2(&self->counters[2], g_info_panel_count_desc_third, owner);
    label_init_us2(&self->hint, g_menu_hud_desc_body, owner);
    label_init_us2(&self->status, g_grid_menu_widget_defaults, owner);
    label_init_us2(&self->title, g_menu_hud_desc_title, owner);
    label_init_us2(&self->name_label, g_menu_hud_label_desc_alt, owner);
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
    icon_init(&self->icon, g_menu_icon_desc, owner);
    *widget_get_colors(&self->icon) = 0x60F0F0B0;
    widget_set_scale(&self->icon, 32.0f, 32.0f, zero, zero);
    *widget_get_colors(&self->title) = 0x80F0F0F0;
    *widget_get_colors(&self->name_label) = 0x80F0F0F0;
    label_set_text(&self->title, GetLocalizedString(0x2BEA));
    label_set_text(&self->name_label, GetLocalizedString(0x2BEF));
    label_set_text(self->counters, self->counter_texts);
    label_set_text(&self->counters[1], self->counter_texts[1]);
    label_set_text(&self->counters[2], self->counter_texts[2]);
    label_set_alignment(self->counters, 0);
    label_set_alignment(&self->counters[1], 0);
    label_set_alignment(&self->counters[2], 0);
    self->selected = 0;
    label_set_text(&self->hint, GetLocalizedString(0x2BE5));
    item_screen_update_us2(self, 0);
}


typedef struct { unsigned char pad[6]; short id; short tail; } SelectionRow;
extern SelectionRow g_grid_menu_selection_rows[];
extern SelectionRow g_grid_menu_cursor_cells[];

/* Moves the first-group cursor from the pad buttons; may hand the cursor over to another group. */
void item_screen_move_first_group_us2(UiItemScreen *state, unsigned int buttons)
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
void item_screen_move_main_grid_us2(UiItemScreen *state, unsigned int buttons)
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
void item_screen_move_small_group_us2(UiItemScreen *state, unsigned int buttons)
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

/* Moves the cursor between the four groups from the pad buttons and stores the chosen value. */
void item_screen_move_single_us2(UiItemScreen *menu, unsigned int buttons)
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


/* func_US2_00345298, the v2.00 copy of func_00344378: the same lookup, where mode 2 has its own
   case: at index 7, with flag 0x31 set and flag 7 clear, it reads entry 0x31. The shared body is
   reached by goto, and the one `return 0` follows that case, because retail keeps both there. */
extern u8 g_item_slot_to_record[];
extern unsigned char g_item_owned_flags[] __attribute__((sda));
extern WeaponRow g_weapon_table[];
typedef struct { int v[4]; } Ids;
extern Ids g_grid_menu_text_ids;

/* Returns the text id of the selected grid menu entry, or 0 when it is not owned. */
int item_screen_get_selected_text_us2(UiItemScreen *state)
{
    Ids table = g_grid_menu_text_ids;
    int value;
    int index;

    switch (state->group) {
    case 0:
        index = state->selected;
common:
        if (g_item_owned_flags[index] != 0) {
            value = (short)g_weapon_table[g_item_slot_to_record[index]].vendor_text;
            break;
        }
        goto none;
    case 1:
        if (g_item_owned_flags[ITEM_COMMANDO_SUIT] != 0) {
            value = (short)g_weapon_table[g_item_slot_to_record[ITEM_COMMANDO_SUIT]].vendor_text;
            break;
        }
        goto none;
    case 2:
        index = state->selected;
        if (index == 7 && g_item_owned_flags[ITEM_QWARK_STATUETTE] != 0 && g_item_owned_flags[ITEM_ARMOR_MAGNETIZER] == 0) {
            value = (short)g_weapon_table[g_item_slot_to_record[ITEM_QWARK_STATUETTE]].vendor_text;
            break;
        }
        goto common;
none:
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
