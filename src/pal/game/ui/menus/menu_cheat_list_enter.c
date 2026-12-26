#include "common.h"
#include "globals/cheat_id_table.h"
#include "globals/cheat_string_table.h"
#include "globals/cheat_entry.h"

extern CheatIdTable g_cheat_id_table;
extern CheatStringTable g_cheat_string_table;
extern char g_cheats[] __attribute__((sda));
extern unsigned char g_cheat_unlocked_flags[] __attribute__((sda));
extern CheatEntry g_cheat_list[];

/* Fills the cheat list with the entries whose unlock flag is set and ends it with a zero entry (PAL). */
int menu_cheat_list_enter_pal(void)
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
            g_cheat_list[count].unk_008 = 0xBD7;
            g_cheat_list[count].unk_00C = 0xBD8;
            g_cheat_list[count].unk_010 = 0;
            count++;
        }
    }
    g_cheat_list[count].unk_000 = 0;
    return 0;
}
