#include "common.h"
#include "enums/text_id_kr.h"
#include "structs/ui_kr.h"
#include "structs/weapon_row.h"
#include "enums/item_id.h"
#include "game/audio.h"
#include "game/particles.h"
#include "game/text.h"
#include "globals/grid_menu_cursor_cells.h"

extern GridMenuCursorCells g_grid_menu_selection_rows[];
extern GridMenuCursorCells g_grid_menu_cursor_cells[];

/* Moves the first-group cursor from the pad buttons; may hand the cursor over to another group. */
void item_screen_move_first_group_jp(UiItemScreen *state, unsigned int buttons)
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
    state->selected = g_grid_menu_selection_rows[state->column].item;
}

/* The cursor's up/down/left/right move: the button mask picks the direction, the state keeps
   the column (0x43C), the row (0x440), the chosen index (0x444) and the mode (0x448). */
void item_screen_move_main_grid_jp(UiItemScreen *state, unsigned int buttons)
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
    state->selected = g_grid_menu_cursor_cells[state->column + state->row * 4].item;
}

/* prioritized masks1000/4000/8000/2000 update signedcolumns43C/rows440 and mode448 with originalevent3 flags0/entitynull; index444=column+2row */
void item_screen_move_small_group_jp(UiItemScreen *state, unsigned int buttons)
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

/* Moves the cursor between the four groups from the pad buttons and stores the chosen value. */
void item_screen_move_single_jp(UiItemScreen *menu, unsigned int buttons)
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
