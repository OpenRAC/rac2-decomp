#include "common.h"
#include "game/math.h"
#include "game/save.h"
/* hero_play_collection_voice_line_us2, the v2.00 copy of hero_play_voice_line_for_progress: the same C, where the call ids
 * move up four and the last call runs once, behind a byte at +0xAB of g_game_flag_table that it
 * sets (as in PAL's hero_play_voice_line_for_progress_pal, which also has 250 for 300). */
#include "enums/item_id.h"

extern int g_collection_progress_flag;
extern int g_voice_line_cooldown __attribute__((sda));
extern u8 g_progress_flag;
extern u8 g_item_enabled_flags[] MACRO_ADDR;
extern u8 g_game_flag_table[];
extern int level_get_resident_byte(void);
extern void value_set_entry_by_index_us2(int, int);

void hero_play_collection_voice_line_us2(void)
{
    int count;
    int selector;
    int flag;
    u8 *state;

    if (g_collection_progress_flag == 0)
        return;
    if (fast_dec_word_timer((char *)&g_voice_line_cooldown) == 0)
        return;
    count = save_count_nonzero_flags();
    selector = level_get_resident_byte();
    flag = g_progress_flag;
    if (flag != 0 || selector > 0) {
        if (count == 3 || count == 10 || count == 15 || count == 19 || count == 25 || count == 29)
            value_set_entry_by_index_us2(0x1b90, -1);
        else if (count == 18 || count == 26)
            value_set_entry_by_index_us2(0x1b91, -1);
    }
    if (count == 7 || count == 20 || count == 30)
        value_set_entry_by_index_us2(0x1b93, -1);
    state = g_game_flag_table;
    if (state[0xAB] == 0) {
        if (g_item_enabled_flags[ITEM_NONE] != 0) {
            value_set_entry_by_index_us2(0x1b93, -1);
            state[0xAB] = 1;
        }
    }
    g_collection_progress_flag = 0;
    g_voice_line_cooldown = 300;
}
