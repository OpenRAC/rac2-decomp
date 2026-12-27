#include "common.h"
#include "enums/text_id_us2.h"
#include "moby_classes.h"
#include "pvars/level_progress_flags.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "game/audio.h"
#include "enums/skill_point.h"

/* level_update_progress_flags_us2, the v2.00 copy of level_update_progress_flags: the same two triggers, but the first
   no longer tests g_active_rider_count and g_enemy_spawn_enabled. The hero's fields 0x2294 and 0x24CC clear or set
   g_level_event_state, and while g_level_cutscene_gate_flag is set each call scans 40 objects from the table for live
   ones of class 0xCF5, 0xCF6 or 0xD07, firing the trigger when a full pass finds none. Built without
   -mno-split-addresses: the hero's address is split, the MACRO_ADDR globals keep their macro loads. */


extern Moby *g_moby_pool_start_l11 MACRO_ADDR;

extern u8 *g_moby_table_limit MACRO_ADDR;

extern s32 g_level_frame_count_l11 MACRO_ADDR;

extern s32 g_active_rider_count __attribute__((sda));

extern s32 g_creature_burst_count __attribute__((sda));

extern s32 g_level_cutscene_gate_flag MACRO_ADDR;

extern s32 g_level_event_state MACRO_ADDR;

extern s32 g_scene_trigger_flag_l11 MACRO_ADDR;

extern u8 g_skill_points[] MACRO_ADDR;

void level_update_progress_flags_us2(u8 *moby) {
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
        g_level_event_state = 0;
        g_active_rider_count = 0;
    }
    if (g_level_frame_count_l11 >= 6 && g_hero.state.current == HERO_STATE_IDLE && g_hero.health.hp <= 0) {
        g_level_event_state = 1;
    }
    if (g_level_cutscene_gate_flag != 0 && g_skill_points[SKILL_POINT_WRENCH_NINJA_II_MASSACRE] == 0) {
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
                    msg_box_show_short_text_id(TEXT_YOU_GOT_A_SKILL_POINT, -1);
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
    msg_box_show_short_text_id(TEXT_YOU_GOT_A_SKILL_POINT, -1);
    g_scene_trigger_flag_l11 = 1;
}
