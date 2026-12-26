/* weapon_grid_menu_update in its own unit, the grid menu handler, a sibling of menu_toggle_list_update: compiled at
   -G32 as its siblings (config/cflags.txt). The unlock table's address is built by one lui/addiu
   pair in one register, the assembler's la macro, so it is declared MACRO_ADDR. */
#include "common.h"
#include "structs/menu.h"
#include "structs/weapon_row.h"
#include "game/audio.h"
#include "structs/pad.h"

typedef struct { char p00[0x14]; char *owner; int value; char p1c[0x24]; int slots[4]; char p50[0xE4]; int fallback; char p138[0xC]; int wrap; int edge; char p14c[0xC]; int busy; } MenuRoot;
typedef struct { char p00[6]; short item; char p08[2]; } GridEntry;

extern MenuSystem g_menu_system;
extern PadState g_pad_state;
extern unsigned char g_item_owned_flags[] MACRO_ADDR;

/* Handles input for a grid of weapon slots: moves the cursor, jumps to neighbouring grids, and assigns the chosen weapon to a slot. */
int weapon_grid_menu_update(MenuGrid *menu)
{
    int flags;
    int cols;
    int old;
    int row;
    int rows;
    int col;
    int x;

    if (g_menu_system.current->focus != menu)
        return 0;
    if ((g_pad_state.pressed_unmasked & (PAD_SELECT | PAD_START)) && g_menu_system.close_locked == 0)
        return 1;
    flags = g_pad_state.pressed_unmasked;
    if (flags & 0x10) {
        return menu_go_back();
    }
    cols = menu->cols;
    old = menu->selected_cell;
    rows = menu->rows;
    col = old % cols;
    row = old / cols;
    x = col;
    if (flags & 0x1000) {
        if (row != 0)
            menu->selected_cell = old - cols;
        else if (menu->up != 0) {
            MenuGrid *link = menu;
            int skip;
            int lcols;
            int lrows;
            do {
                link = link->up;
                skip = 0;
                lrows = link->rows;
                lcols = link->cols;
                if (g_menu_system.head_is_locked) {
                    if (link->flags & 8)
                        skip = 1;
                    else
                        skip = 0;
                }
                if (g_menu_system.clank_is_away && (link->flags & 4))
                    skip = 1;
            } while (skip);
            g_menu_system.current->pending_focus = link;
            if (lcols == 5)
            {
                x = col + 1;
                if (menu->cols != 3)
                    x = col;
            }
            if (lcols == 3 && menu->cols == 5) {
                x = x - 1;
                if (x > 2)
                    x = 2;
                else if (x < 0)
                    x = 0;
            }
            link->selected_cell = (lrows - 1) * lcols + (x < lcols - 1 ? x : lcols - 1);
        } else if (!(menu->flags & 0x8000))
            menu->selected_cell = cols * (rows - 1) + old;
    }
    if (g_pad_state.pressed_unmasked & PAD_DOWN) {
        if (row + 1 < rows)
            menu->selected_cell = menu->selected_cell + cols;
        else if (menu->down != 0) {
            MenuGrid *link = menu;
            int skip;
            int lcols;
            do {
                link = link->down;
                skip = 0;
                lcols = link->cols;
                if (g_menu_system.head_is_locked) {
                    if (link->flags & 8)
                        skip = 1;
                    else
                        skip = 0;
                }
                if (g_menu_system.clank_is_away && (link->flags & 4))
                    skip = 1;
            } while (skip);
            g_menu_system.current->pending_focus = link;
            if (lcols == 5 && menu->cols == 3)
                x = x + 1;
            if (lcols == 3 && menu->cols == 5) {
                x = x - 1;
                if (x > 2)
                    x = 2;
                else if (x < 0)
                    x = 0;
            }
            link->selected_cell = x < lcols - 1 ? x : lcols - 1;
        } else if (!(menu->flags & 0x8000))
            menu->selected_cell = menu->selected_cell - menu->cols * (menu->rows - 1);
    }
    if (g_pad_state.pressed_unmasked & PAD_LEFT) {
        if (x != 0)
            menu->selected_cell = menu->selected_cell - 1;
        else if (menu->left != 0)
            g_menu_system.current->pending_focus = menu->left;
        else if (!(menu->flags & 0x8000))
        {
            int index = menu->selected_cell - 1;
            menu->selected_cell = index + menu->cols;
        }
    }
    if (g_pad_state.pressed_unmasked & PAD_RIGHT) {
        if (x + 1 < cols)
            menu->selected_cell = menu->selected_cell + 1;
        else if (menu->right != 0)
            g_menu_system.current->pending_focus = menu->right;
        else if (!(menu->flags & 0x8000))
        {
            int index = menu->selected_cell + 1;
            menu->selected_cell = index - menu->cols;
        }
    }
    if (menu->selected_cell != old || g_menu_system.current->pending_focus != 0)
        snd_play_menu_sound_if_enabled(1, 0x11);
    if (g_pad_state.pressed_unmasked & PAD_CROSS) {
        GridEntry *entry;
        int slot;
        if (!((menu->flags ^ 1) & 1))
            return 0;
        if (g_menu_system.select_cooldown != 0)
            return 0;
        entry = (GridEntry *)menu->cells + menu->selected_cell;
        if (entry->item != 0 && g_item_owned_flags[entry->item] != 0) {
            WeaponRow *info = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[entry->item]].is_weapon;
            slot = info->slot;
            snd_play_menu_sound_if_enabled(0, 0x11);
            g_menu_system.select_cooldown = 10;
            if (g_menu_system.equipped[slot] == entry->item && slot != 0 && slot != 3)
                g_menu_system.equipped[slot] = 0;
            else
                g_menu_system.equipped[slot] = entry->item;
        } else
            snd_play_menu_sound_if_enabled(2, 0x11);
    }
    return 0;
}
