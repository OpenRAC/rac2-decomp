#include "common.h"
#include "enums/text_id_jp.h"
#include "structs/usage_stat.h"
#include "pvars/trigger_hint.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/text.h"
#include "enums/skill_point.h"

extern void msg_box_show_short_text_id_jp(int first, int second);
extern int subtitle_request_voice_line_jp(int key, int selection);

extern UsageStat g_progress_statistics[];
extern u8 g_game_flag_table[];
extern u32 g_frame_counter[] __attribute__((sda));
extern u8 g_skill_points[] __attribute__((sda));
extern s32 g_scene_trigger_flag_alt[] __attribute__((sda));
extern s32 g_hint_index;

typedef struct {
    /* 0x000 */ u8 pad_000[0x1BC];
    /* 0x1BC */ u16 unk_1BC;
    /* 0x1BE */ u8 pad_1BE[0x2];
    /* 0x1C0 */ u32 unk_1C0;
} TriggerHintUpdateTimers;

/* Watches the player entering two trigger boxes and, on the second, unlocks a story event with a sound. Also plays a one-time hint when the player enters the main box. */
void trigger_hint_update_jp(Moby *moby)
{
    TriggerHintVars *vars = moby->pvars;
    s16 phase;
    TriggerHintUpdateTimers *timers;
    u8 *counters;

    if (moby->state == 0) {
        moby->update_dist = 0xFF;
        vars->delay = 0;
        moby->state = 1;
    }
    if (moby->state != 1)
        return;
    phase = vars->phase;
    switch (phase) {
    case 0:
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index_04) != 0 && g_hero.state.control_mode == HERO_MODE_GRIND)
            vars->phase = 1;
        break;
    case 1:
        if (g_hero.state.current == HERO_STATE_GRIND_HURT) {
            vars->phase = 0;
        } else if (IsPointInCuboid(&g_hero.motion, vars->cuboid_index_08) != 0 && g_skill_points[SKILL_POINT_NO_SHOCKING_DEVELOPMENTS] == 0) {
            g_skill_points[SKILL_POINT_NO_SHOCKING_DEVELOPMENTS] = 1;
            snd_play_from_global_bank(1, 0, 0);
            msg_box_show_short_text_id_jp(TEXT_YOU_GOT_A_SKILL_POINT, -1);
            g_scene_trigger_flag_alt[0] = 1;
        }
        break;
    }
    if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index_00) == 0)
        return;
    timers = g_progress_statistics;
    if (timers->unk_1BC != 0 && !(g_frame_counter[0] - timers->unk_1C0 > 0x69780))
        return;
    counters = g_game_flag_table;
    if (counters[0x7E] < 2 && vars->delay == 0) {
        if (g_hint_index >= 0)
            subtitle_request_voice_line_jp(0x9E3, 0x3A);
        counters[0x7E] = counters[0x7E] + 1;
        vars->delay = 1;
    }
}
