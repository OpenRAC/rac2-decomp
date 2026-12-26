#include "common.h"
#include "structs/weapon_row.h"
typedef struct { short v[5]; } SelectionEntry;
typedef struct { char pad[0x4fc]; int column, row, selected, state; } SelectionOwner;
typedef struct { char pad[0x44]; int selected; } EquipmentState;

extern int snd_play_from_global_bank(int, int, int);
extern unsigned char g_item_owned_flags[] __attribute__((section(".sdata")));
extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_table[];
extern int g_selected_item_material __attribute__((sda));
extern SelectionEntry g_item_grid_second_mode_rows[];
extern EquipmentState g_pause_menu_state;


/* Handles the pad in the column selection menu: moves the cursor between columns and picks an item (USA v2.00 copy). */
void HandleColumnSelectionInput_us2(SelectionOwner *owner, int buttons)
{
    int id, column;

    if (buttons & 0x1000) {
        int next;

        snd_play_from_global_bank(3, 0, 0);
        column = owner->column;
        next = column - 1;
        owner->row = 0;
        owner->state = 3;
        if (next < 0)
            next = 0;
        owner->column = next;
    } else if (buttons & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        owner->row = 0;
        owner->state = 0;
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
            if (g_pause_menu_state.selected == id)
                g_pause_menu_state.selected = 0;
            else
                g_pause_menu_state.selected = id;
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
