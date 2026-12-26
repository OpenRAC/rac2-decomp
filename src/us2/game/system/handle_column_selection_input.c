#include "common.h"
#include "structs/menu.h"
#include "structs/weapon_row.h"
#include "structs/ui_us2.h"
typedef struct { short v[5]; } SelectionEntry;

extern int snd_play_from_global_bank(int, int, int);
extern unsigned char g_item_owned_flags[] __attribute__((section(".sdata")));
extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_table[];
extern int g_selected_item_material __attribute__((sda));
extern SelectionEntry g_item_grid_second_mode_rows[];
extern MenuSystem g_menu_system;


/* Handles the pad for the column selection screen and lets the player pick an item they own. */
void gadget_screen_move_column_us2(UiGadgetScreen *owner, int buttons)
{
    int id, column;

    if (buttons & 0x1000) {
        int next;

        snd_play_from_global_bank(3, 0, 0);
        column = owner->column;
        next = column - 1;
        owner->row = 0;
        owner->group = 3;
        if (next < 0)
            next = 0;
        owner->column = next;
    } else if (buttons & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        owner->row = 0;
        owner->group = 0;
    } else if (buttons & 0x8000) {
        snd_play_from_global_bank(3, 0, 0);
        column = owner->column;
        column--;
        owner->column = column;
        if (column < 0)
            owner->column = 2;
    } else if (buttons & 0x2000) {
        snd_play_from_global_bank(3, 0, 0);
        column = owner->column;
        column++;
        owner->column = column;
        if (column >= 3)
            owner->column = 0;
    } else if (buttons & 0x40) {
        id = g_item_grid_second_mode_rows[owner->column].v[3];
        if (id != 0 && g_item_owned_flags[id] != 0) {
            snd_play_from_global_bank(4, 0, 0);
            g_selected_item_material = g_weapon_table[g_item_slot_to_record[owner->selected]].unk_06;
            if (g_menu_system.equipped[1] == id)
                g_menu_system.equipped[1] = 0;
            else
                g_menu_system.equipped[1] = id;
        } else {
            snd_play_from_global_bank(5, 0, 0);
        }
    }
    {
        int selected = g_item_grid_second_mode_rows[owner->column].v[3];
        owner->selected = selected;
        if (selected != 0 && g_item_owned_flags[selected] != 0)
            g_selected_item_material = g_weapon_table[g_item_slot_to_record[selected]].unk_06;
    }
}
