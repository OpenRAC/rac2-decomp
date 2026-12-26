#include "include_asm.h"

#include "common.h"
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
void selection_menu_handle_two_entry_input_pal(char *o, int buttons) {
    int index;
    if (buttons & 0x1000) {
        snd_play_from_global_bank(3,0,0); (*(int *)(o + 0x4FC))++; *(int *)(o + 0x500)=1; *(int *)(o + 0x508)=0;
    } else if (buttons & 0x4000) {
        snd_play_from_global_bank(3,0,0); (*(int *)(o + 0x4FC))++; *(int *)(o + 0x508)=1; *(int *)(o + 0x500)=0;
    } else if (buttons & 0x8000) {
        snd_play_from_global_bank(3,0,0); if (--*(int *)(o + 0x4FC)<0) *(int *)(o + 0x4FC)=1;
    } else if (buttons & 0x2000) {
        snd_play_from_global_bank(3,0,0); if (++*(int *)(o + 0x4FC)>=2) *(int *)(o + 0x4FC)=0;
    } else if (buttons & 0x40) {
        index=g_selection_menu_rows[*(int *)(o + 0x4FC)].index;
        if (index && g_item_owned_flags[index]) { snd_play_from_global_bank(4,0,0); g_selection_menu_index[0]=index; *(int *)(o + 0x504)=index; }
        else snd_play_from_global_bank(5,0,0);
    }
    { int selected=g_selection_menu_rows[*(int *)(o + 0x4FC)].index;
    *(int *)(o + 0x504)=selected;
    if (selected && g_item_owned_flags[selected]) g_selected_item_material=g_weapon_table[g_item_slot_to_record[selected]].unk_06; }
}
