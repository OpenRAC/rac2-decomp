#include "common.h"
#include "enums/text_id_us2.h"
#include "game/math.h"
#include "game/save.h"
#include "game/gameplay.h"
/* hero_play_voice_line_for_progress_us2, the v2.00 copy of hero_play_voice_line_for_progress: the same C, where the call ids
 * move up four and the last call runs once, behind a byte at +0xAB of g_game_flag_table that it
 * sets (as in PAL's hero_play_voice_line_for_progress_pal, which also has 250 for 300). */
#include "enums/skill_point.h"

extern int g_scene_trigger_flag_l00;
extern int g_voice_line_cooldown __attribute__((sda));
extern u8 g_visited_ship_shack;
extern u8 g_skill_points[] MACRO_ADDR;
extern u8 g_game_flag_table[];
extern void msg_box_show_short_text_id_us2(int, int);

void hero_play_voice_line_for_progress_us2(void)
{
    int count;
    int selector;
    int flag;
    u8 *state;

    if (g_scene_trigger_flag_l00 == 0)
        return;
    if (fast_dec_word_timer((char *)&g_voice_line_cooldown) == 0)
        return;
    count = count_skill_points();
    selector = level_get_challenge_mode_count();
    flag = g_visited_ship_shack;
    if (flag != 0 || selector > 0) {
        if (count == 3 || count == 10 || count == 15 || count == 19 || count == 25 || count == 29)
            msg_box_show_short_text_id_us2(TEXT_NEW_ITEMS_AT_THE_SHIP_VENDOR, -1);
        else if (count == 18 || count == 26)
            msg_box_show_short_text_id_us2(TEXT_NEW_ITEM_AT_THE_SHIP_VENDOR, -1);
    }
    if (count == 7 || count == 20 || count == 30)
        msg_box_show_short_text_id_us2(TEXT_NEW_OUTFIT, -1);
    state = g_game_flag_table;
    if (state[0xAB] == 0) {
        if (g_skill_points[SKILL_POINT_THATS_IMPOSSIBLE] != 0) {
            msg_box_show_short_text_id_us2(TEXT_NEW_OUTFIT, -1);
            state[0xAB] = 1;
        }
    }
    g_scene_trigger_flag_l00 = 0;
    g_voice_line_cooldown = 300;
}
