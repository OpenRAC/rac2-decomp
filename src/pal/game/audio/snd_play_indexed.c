#include "common.h"
#include "game/gameplay.h"
#include "globals/snd_indexed_table.h"

extern const SndIndexedTable g_snd_indexed_table;
extern void msg_box_show_short_text_id_pal(int, int);

/* Plays the entry of the 21-entry table the clamped index picks; entry 3 goes through the
   other player. */
void snd_play_indexed_pal(int index)
{
    SndIndexedTable sounds = g_snd_indexed_table;

    if (index < 0)
        index = 0;
    if (index > 20)
        index = 20;
    if (index == 3)
        msg_box_show_short_text_id_pal(sounds.items[3], 0xC8);
    else
        ForceClaimNotice(8, sounds.items[index], 0x96);
}
