#include "common.h"
#include "enums/text_id_pal.h"
#include "game/moby.h"
#include "game/audio.h"

#include "structs/moby.h"
extern void msg_box_show_short_text_id_pal(int a0, int a1);
extern s32 g_level_frame_count_l11;
extern s32 g_enemy_spawn_enabled __attribute__((sda));
extern s32 g_active_rider_count __attribute__((sda));
extern s32 g_creature_burst_count __attribute__((sda));
extern s32 g_scene_trigger_flag_l11;
extern u8 g_skill_point_wrench_ninja_2 NOT_SDA;
extern u8 g_skill_point_bye_bye_birdies NOT_SDA;

/* Controller that watches the arena and the creature bursts. When the arena reaches level 6 with
   no riders left, and again after 12 bursts, it plays a sound and sets the level progress flag
   once each. */
void level_update_progress_flags_pal(u8 *moby) {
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
        msg_box_show_short_text_id_pal(TEXT_YOU_GOT_A_SKILL_POINT, -1);
        g_scene_trigger_flag_l11 = 1;
    }
    if (g_creature_burst_count < 12)
        return;
    if (g_skill_point_bye_bye_birdies != 0)
        return;
    g_skill_point_bye_bye_birdies = 1;
    snd_play_from_global_bank(1, 0, 0);
    msg_box_show_short_text_id_pal(TEXT_YOU_GOT_A_SKILL_POINT, -1);
    g_scene_trigger_flag_l11 = 1;
}
