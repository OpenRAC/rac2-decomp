#include "common.h"
#include "structs/weapon_row.h"
#include "enums/item_id.h"
#include "game/text.h"
#include "game/moby.h"
#include "globals/help_message_id_tables.h"

extern HelpMessageIdTables g_help_message_id_tables;
extern unsigned short g_help_message_flag;

/* Pick the action of the mapped class of PARAM, then hand it to the game. */
void help_show_message_for_id_us2(int param)
{
    HelpMessageIdTables table;
    int code;
    int i;

    if (param == 10) {
        subtitle_request_voice_line(0x9F8, 0x4F);
    } else if (param == 27) {
        subtitle_request_voice_line(0x9F7, 0x4E);
    } else if (g_help_message_flag == 0) {
        subtitle_request_voice_line(0x9AA, 1);
    }

    code = -1;
    table = g_help_message_id_tables;
    {
        WeaponRow *entry = (WeaponRow *)&g_weapon_l00_table[g_item_slot_to_record[param]].is_weapon;
        int *p = 0;
        if (entry->level < 6) {
            p = (int *)table.unk_000[((u8 *)entry)[4]];
        }
        if (p) {
            for (i = 0; p[i] != -1; i += 2) {
                if (p[i] == param) { code = p[i + 1]; break; }
            }
        }
    }
    if (param == 10) {
        u8 *entry2 = (unsigned char *)&g_weapon_l00_table[g_item_slot_to_record[ITEM_WRENCH]].is_weapon;
        int kind2 = entry2[4];
        if (kind2 >= 2) code = 0x1296;
        if (kind2 >= 3) code = 0x1297;
        if (kind2 >= 4) code = 0x1296;
        if (kind2 >= 5) code = 0x1297;
    }
    if (code >= 0)
        msg_box_show_short_text_id(code, -1);
    else
        msg_box_show_short_text_id(0, -1);
}
