#include "common.h"
#include "enums/text_id.h"
#include "game/math.h"
#include "game/save.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "enums/skill_point.h"

extern int g_scene_trigger_flag_l00;
extern int g_voice_line_cooldown __attribute__((sda));
extern u8 g_visited_ship_shack;
extern u8 g_skill_points[] __attribute__((sda));

/* Once the wait timer ends, picks a voice line to play from the current progress step, then restarts the timer. */
void hero_play_voice_line_for_progress(void)
{
    int count;
    int selector;
    int flag;

    if (g_scene_trigger_flag_l00 == 0)
        return;
    if (fast_dec_word_timer((char *)&g_voice_line_cooldown) == 0)
        return;
    count = count_skill_points();
    selector = level_get_challenge_mode_count();
    flag = g_visited_ship_shack;
    if (flag != 0 || selector > 0) {
        if (count == 3 || count == 10 || count == 15 || count == 19 || count == 25 || count == 29)
            msg_box_show_short_text_id(TEXT_NEW_ITEMS_AT_THE_SHIP_VENDOR, -1);
        else if (count == 18 || count == 26)
            msg_box_show_short_text_id(TEXT_NEW_ITEM_AT_THE_SHIP_VENDOR, -1);
    }
    if (count == 7 || count == 20 || count == 30)
        msg_box_show_short_text_id(TEXT_NEW_OUTFIT, -1);
    if (g_skill_points[SKILL_POINT_THATS_IMPOSSIBLE] != 0)
        msg_box_show_short_text_id(TEXT_NEW_OUTFIT, -1);
    g_scene_trigger_flag_l00 = 0;
    g_voice_line_cooldown = 300;
}
