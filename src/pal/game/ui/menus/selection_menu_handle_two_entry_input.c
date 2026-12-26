#include "include_asm.h"

#include "common.h"
#include "structs/ui_pal.h"
#include "structs/weapon_row.h"
typedef struct { u8 pad[6]; s16 index; u8 tail[2]; } InputEntry;
extern InputEntry g_selection_menu_rows[];
extern u8 g_item_owned_flags[] __attribute__((sda));
extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_table[];
extern int g_selection_menu_index[];
extern int g_selected_item_material __attribute__((sda));
extern int snd_play_from_global_bank(int, int, int);

/* Handles pad input on the two-entry selection menu: moves the cursor, plays a sound and records the chosen item and its material. (PAL) */
void gadget_screen_move_pair_pal(UiGadgetScreen *o, int buttons) {
    int index;
    if (buttons & 0x1000) {
        snd_play_from_global_bank(3,0,0); (o->column)++; o->row=1; o->group=0;
    } else if (buttons & 0x4000) {
        snd_play_from_global_bank(3,0,0); (o->column)++; o->group=1; o->row=0;
    } else if (buttons & 0x8000) {
        snd_play_from_global_bank(3,0,0); if (--o->column<0) o->column=1;
    } else if (buttons & 0x2000) {
        snd_play_from_global_bank(3,0,0); if (++o->column>=2) o->column=0;
    } else if (buttons & 0x40) {
        index=g_selection_menu_rows[o->column].index;
        if (index && g_item_owned_flags[index]) { snd_play_from_global_bank(4,0,0); g_selection_menu_index[0]=index; o->selected=index; }
        else snd_play_from_global_bank(5,0,0);
    }
    { int selected=g_selection_menu_rows[o->column].index;
    o->selected=selected;
    if (selected && g_item_owned_flags[selected]) g_selected_item_material=g_weapon_table[g_item_slot_to_record[selected]].unk_06; }
}
