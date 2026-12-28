#include "common.h"
#include "enums/text_id_kr.h"
#include "moby_classes.h"
#include "pvars/level_progress_flags.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "game/audio.h"
#include "enums/skill_point.h"

extern void msg_box_show_short_text_id_kr(int first, int second);

extern Moby *g_moby_pool_start_l11 MACRO_ADDR;

extern u8 *g_moby_table_limit MACRO_ADDR;

extern s32 g_level_frame_count_l11 MACRO_ADDR;

extern s32 g_active_rider_count __attribute__((sda));

extern s32 g_creature_burst_count __attribute__((sda));

extern s32 g_level_cutscene_gate_flag_kr MACRO_ADDR;

extern s32 g_level_event_state_kr MACRO_ADDR;

extern s32 g_scene_trigger_flag_l11 MACRO_ADDR;

extern u8 g_skill_points[] MACRO_ADDR;

void level_update_progress_flags_kr(u8 *moby) {
    Moby *self = moby;
    int state = self->state;
    LevelProgressFlagsVars *vars = self->pvars;
    int i;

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
    if (g_hero.state.current == HERO_STATE_FATAL_FALL || g_hero.health.hp <= 0) {
        g_level_event_state_kr = 0;
        g_active_rider_count = 0;
    }
    if (g_level_frame_count_l11 >= 6 && g_hero.state.current == HERO_STATE_IDLE && g_hero.health.hp <= 0) {
        g_level_event_state_kr = 1;
    }
    if (g_level_cutscene_gate_flag_kr != 0 && g_skill_points[SKILL_POINT_WRENCH_NINJA_II_MASSACRE] == 0) {
        int kind = MOBY_CLASS_JOBIAN_SAUR_BEAST;

        for (i = 0; i < 40; i++) {
            Moby *entry = &g_moby_pool_start_l11[vars->unk_04];
            u16 class_id = entry->oclass;
            u8 *item_flags = g_skill_points;

            if (class_id == MOBY_CLASS_JOBA_TRIBESMAN || class_id == MOBY_CLASS_TRIBE_FIGHTER || (s16)class_id == kind) {
                if (((s8 *)entry)[0x20] >= 0) {
                    vars->unk_00++;
                }
            }
            vars->unk_04++;
            if (&g_moby_pool_start_l11[vars->unk_04] >= g_moby_table_limit) {
                if (vars->unk_00 == 0 && item_flags[0x12] == 0) {
                    item_flags[0x12] = 1;
                    snd_play_from_global_bank(1, 0, 0);
                    msg_box_show_short_text_id_kr(TEXT_YOU_GOT_A_SKILL_POINT, -1);
                    g_scene_trigger_flag_l11 = 1;
                }
                vars->unk_04 = 0;
                vars->unk_00 = 0;
            }
        }
    }
    if (g_creature_burst_count < 12)
        return;
    if (g_skill_points[SKILL_POINT_BYE_BYE_BIRDIES] != 0)
        return;
    g_skill_points[SKILL_POINT_BYE_BYE_BIRDIES] = 1;
    snd_play_from_global_bank(1, 0, 0);
    msg_box_show_short_text_id_kr(TEXT_YOU_GOT_A_SKILL_POINT, -1);
    g_scene_trigger_flag_l11 = 1;
}
