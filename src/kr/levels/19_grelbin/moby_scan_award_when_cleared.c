#include "common.h"
#include "enums/text_id_kr.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "game/audio.h"
#include "enums/skill_point.h"

extern int g_moby_array_cursor_kr __attribute__((sda));
extern int g_moby_spawn_counter_kr __attribute__((sda));
extern Moby *g_moby_pool_start_l19 MACRO_ADDR;
extern Moby *g_moby_array_limit MACRO_ADDR;
extern u8 g_skill_points[] MACRO_ADDR;
extern int g_scene_trigger_flag_l19[] MACRO_ADDR;
extern void msg_box_show_short_text_id_kr(int, int);

/* USA v2.00's own function, no v1.01 twin: walks the moby list 40 entries per call, counting live
   mobies of classes 0x11C7, 0x1266 and 0xF57. A full pass that finds none sets the flag at
   g_skill_points[6] and runs the same award sequence as UpdateHomingCollectible, then returns 1. */
int moby_scan_award_when_cleared_kr(void)
{
    int i;
    Moby *moby;

    if (g_skill_points[SKILL_POINT_BE_A_MOON_CHILD] == 0) {
        for (i = 0; i < 40; i++) {
            moby = g_moby_pool_start_l19 + g_moby_array_cursor_kr;
            if (moby->oclass == MOBY_CLASS_BREAKABLE_PICKUP_SPAWNER || moby->oclass == MOBY_CLASS_HOMING_COLLECTIBLE || moby->oclass == MOBY_CLASS_ARCTIC_LEVIATHAN) {
                if (moby != 0 && moby->state != MOBY_FREE && moby->state != MOBY_DELETED)
                    g_moby_spawn_counter_kr++;
            }
            g_moby_array_cursor_kr++;
            if (g_moby_pool_start_l19 + g_moby_array_cursor_kr >= g_moby_array_limit) {
                if (g_moby_spawn_counter_kr == 0) {
                    if (g_skill_points[SKILL_POINT_BE_A_MOON_CHILD] == 0) {
                        g_skill_points[SKILL_POINT_BE_A_MOON_CHILD] = 1;
                        snd_play_from_global_bank(1, 0, 0);
                        msg_box_show_short_text_id_kr(TEXT_YOU_GOT_A_SKILL_POINT, -1);
                        g_scene_trigger_flag_l19[0] = 1;
                    }
                    return 1;
                }
                g_moby_array_cursor_kr = 0;
                g_moby_spawn_counter_kr = 0;
            }
        }
    }
    return 0;
}
