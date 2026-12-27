#include "common.h"
#include "enums/text_id.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/audio.h"


extern s32 g_level_frame_count_l11;

extern s32 g_enemy_spawn_enabled __attribute__((sda));

extern s32 g_active_rider_count __attribute__((sda));

extern s32 g_creature_burst_count __attribute__((sda));

extern s32 g_scene_trigger_flag_l11;

extern u8 g_skill_point_wrench_ninja_2 NOT_SDA;

extern u8 g_skill_point_bye_bye_birdies NOT_SDA;

/* Watches a few level counters and, once they pass their limits, switches on two one-time
   flags. */
void level_update_progress_flags(u8 *moby) {
    Moby *self = moby;
    int state = self->state;
    int enabled;

    if (state != 1) {
        if (state < 2) {
            if (state == 0) {
                self->update_dist = 0xFF;
                g_creature_burst_count = 0;
                moby_set_state(self, 1, -1);
            }
        }
        return;
    }
    enabled = g_enemy_spawn_enabled;
    if (g_level_frame_count_l11 >= 6 && g_active_rider_count == 0 &&
        enabled != 0 && g_skill_point_wrench_ninja_2 == 0) {
        g_skill_point_wrench_ninja_2 = 1;
        snd_play_from_global_bank(1, 0, 0);
        msg_box_show_short_text_id(TEXT_YOU_GOT_A_SKILL_POINT, -1);
        g_scene_trigger_flag_l11 = 1;
    }
    if (g_creature_burst_count < 12)
        return;
    if (g_skill_point_bye_bye_birdies != 0)
        return;
    g_skill_point_bye_bye_birdies = 1;
    snd_play_from_global_bank(1, 0, 0);
    msg_box_show_short_text_id(TEXT_YOU_GOT_A_SKILL_POINT, -1);
    g_scene_trigger_flag_l11 = 1;
}
