#include "common.h"
#include "game/text.h"

/* Advances the 0-6 cursor and counts down the pending count once the check call accepts the current pair. */


extern s16 g_hint_message_keys_l00[] MACRO_ADDR;
extern s16 g_hint_message_values_l00[];
extern u8 g_hint_message_count_l00 __attribute__((section(".sdata")));
extern u8 g_hint_message_head_l00 __attribute__((section(".sdata")));

/* Plays the next queued voice line, if any: when the subtitle system accepts the line at the
   cursor, the cursor moves on around the ring of seven and the number of pending lines drops by
   one. */
void level_advance_checked_cursor(void)
{
    if (g_hint_message_count_l00 == 0)
        return;
    if (subtitle_request_voice_line(g_hint_message_keys_l00[g_hint_message_head_l00],
                    g_hint_message_values_l00[g_hint_message_head_l00]) == 0)
        return;
    g_hint_message_head_l00 = (g_hint_message_head_l00 + 1) % 7;
    g_hint_message_count_l00 = g_hint_message_count_l00 - 1;
}
