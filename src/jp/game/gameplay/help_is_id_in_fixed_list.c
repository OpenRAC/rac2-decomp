#include "common.h"
#include "structs/weapon_row.h"
#include "enums/item_id.h"
#include "game/moby.h"
#include "game/text.h"
#include "globals/help_message_id_tables.h"

extern int subtitle_request_voice_line_jp(int key, int selection);
extern void msg_box_show_short_text_id_jp(int first, int second);

extern int g_quick_select_items[] __attribute__((section(".sdata")));

extern HelpMessageIdTables g_help_message_id_tables;

extern unsigned short g_help_message_flag;

/* Pick the action of the mapped class of PARAM, then hand it to the game. */
void item_show_message_jp(int item)
{
    HelpMessageIdTables table;
    int messageId;
    int i;

    if (item == ITEM_WRENCH) {
        subtitle_request_voice_line_jp(0x9F8, 0x4F);
    } else if (item == ITEM_MINIROCKET_TUBE) {
        subtitle_request_voice_line_jp(0x9F7, 0x4E);
    } else if (g_help_message_flag == 0) {
        subtitle_request_voice_line_jp(0x9AA, 1);
    }

    messageId = -1;
    table = g_help_message_id_tables;
    {
        WeaponRow *entry = (WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[item]].is_weapon;
        int *actionList = 0;
        if (entry->level < 6) {
            actionList = (int *)table.lists[((u8 *)entry)[4]];
        }
        if (actionList) {
            for (i = 0; actionList[i] != -1; i += 2) {
                if (actionList[i] == item) { messageId = actionList[i + 1]; break; }
            }
        }
    }
    if (item == ITEM_WRENCH) {
        u8 *levelEntry = (unsigned char *)&g_weapon_table_l00[g_item_slot_to_record[ITEM_WRENCH]].is_weapon;
        int level = levelEntry[4];
        if (level >= 2) messageId = 0x1296;
        if (level >= 3) messageId = 0x1297;
        if (level >= 4) messageId = 0x1296;
        if (level >= 5) messageId = 0x1297;
    }
    if (messageId >= 0)
        msg_box_show_short_text_id_jp(messageId, -1);
    else
        msg_box_show_short_text_id_jp(0, -1);
}
