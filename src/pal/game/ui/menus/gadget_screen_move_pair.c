#include "common.h"
#include "structs/menu.h"
#include "game/audio.h"
#include "globals/selection_menu_rows.h"

#include "structs/ui_pal.h"
#include "structs/weapon_row.h"
extern SelectionMenuRows g_selection_menu_rows[];
extern u8 g_item_owned_flags[] __attribute__((sda));
extern int g_selected_item_material __attribute__((sda));

/* Handles pad input on the two-entry selection menu: moves the cursor, plays a sound and records the chosen item and its material. (PAL) */
void gadget_screen_move_pair_pal(UiGadgetScreen *menu, int buttons) {
    int index;
    if (buttons & 0x1000) {
        snd_play_from_global_bank(3,0,0); menu->column++; menu->row=1; menu->group=0;
    } else if (buttons & 0x4000) {
        snd_play_from_global_bank(3,0,0); menu->column++; menu->group=1; menu->row=0;
    } else if (buttons & 0x8000) {
        snd_play_from_global_bank(3,0,0); if (--menu->column<0) menu->column=1;
    } else if (buttons & 0x2000) {
        snd_play_from_global_bank(3,0,0); if (++menu->column>=2) menu->column=0;
    } else if (buttons & 0x40) {
        index=g_selection_menu_rows[menu->column].index;
        if (index && g_item_owned_flags[index]) { snd_play_from_global_bank(4,0,0); g_menu_system.equipped[3]=index; menu->selected=index; }
        else snd_play_from_global_bank(5,0,0);
    }
    { int selected=g_selection_menu_rows[menu->column].index;
    menu->selected=selected;
    if (selected && g_item_owned_flags[selected]) g_selected_item_material=g_weapon_table[g_item_slot_to_record[selected]].unk_06; }
}
