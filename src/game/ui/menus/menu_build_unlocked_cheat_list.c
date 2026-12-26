/* menu_cheat_list_enter: the two byte tables are incomplete sda arrays, which -G0 addresses
 * with the assembler's la macro (lui/addiu in one register), as retail does. */

#include "common.h"
#include "globals/cheat_id_table.h"
#include "globals/cheat_string_table.h"
#include "globals/cheat_entry.h"

extern CheatIdTable g_cheat_id_table;
extern CheatStringTable g_cheat_string_table;
extern char g_cheats[] __attribute__((sda));
extern unsigned char g_cheat_unlocked_flags[] __attribute__((sda));
extern CheatEntry g_cheat_list[];

/* Builds the list of cheats the player has unlocked from two small lookup tables, and ends the list with a blank entry. */
int menu_cheat_list_enter(void)
{
    CheatIdTable ids = g_cheat_id_table;
    CheatStringTable strings = g_cheat_string_table;
    int count = 0;
    int i;

    for (i = 0; i < 12; i++) {
        if (ids.unk_000[i] == -1)
            break;
        if (g_cheat_unlocked_flags[ids.unk_000[i]] != 0) {
            g_cheat_list[count].unk_000 = strings.unk_000[i];
            g_cheat_list[count].unk_004 = (int)(g_cheats + ids.unk_000[i]);
            g_cheat_list[count].unk_008 = 0x2DC6;
            g_cheat_list[count].unk_00C = 0x2DC7;
            g_cheat_list[count].unk_010 = 0;
            count++;
        }
    }
    g_cheat_list[count].unk_000 = 0;
    return 0;
}
