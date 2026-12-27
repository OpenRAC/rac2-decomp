#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/usage_stat.h"
#include "structs/cuboid.h"
#include "pal_frames.h"
#include "pvars/trigger_hint.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "enums/skill_point.h"

extern u8 g_str_rising_platform_sound[];
extern u8 g_game_flag_table[];
extern u8 g_str_rising_platform_sound[];

/* Spins the moby around its yaw by 1.2 degrees each frame. */
void moby_spin_yaw_pal(Moby *moby) {
    moby->rot[1] = FastAddRotations(moby->rot[1], 0.020943955f);
}

/* Spins the moby around its yaw by 1.2 degrees each frame (alternate copy). */
void moby_spin_yaw_alt_pal(Moby *moby) {
    moby->rot[1] = FastAddRotations(moby->rot[1], 0.020943955f);
}

/* Spins the moby around its yaw by 2 degrees each frame. */
void moby_spin_yaw_fast_pal(Moby *moby) {
    moby->rot[1] = FastAddRotations(moby->rot[1], 0.03490659f);
}

/* Spins the moby around its yaw by 1.2 degrees each frame (slow copy). */
void moby_spin_yaw_slow_pal(Moby *moby) {
    moby->rot[1] = FastAddRotations(moby->rot[1], 0.020943955f);
}

/* Spins the moby around its yaw by 1.2 degrees each frame (small copy). */
void moby_spin_yaw_small_pal(Moby *moby) {
    moby->rot[1] = FastAddRotations(moby->rot[1], 0.020943955f);
}

extern UsageStat g_progress_statistics[];
extern u32 g_frame_counter[] __attribute__((sda));
extern u8 g_skill_points[] __attribute__((sda));
extern s32 g_scene_trigger_flag_alt[] __attribute__((sda));
extern s32 g_hint_index;
extern void msg_box_show_short_text_id_pal(s32 moby, s32 a1);
extern int subtitle_request_voice_line_pal(s32 moby, s32 a1);

/* trigger_hint_update_pal, the PAL copy of trigger_hint_update: the same C, where the frame counter is scaled to 50 Hz and 0x69780 becomes 0x57E40. */
void trigger_hint_update_pal(Moby *moby)
{
    TriggerHintVars *vars = moby->pvars;
    s16 h;
    u8 *timers;
    u8 *counters;

    if (moby->state == 0) {
        moby->update_dist = 0xFF;
        vars->delay = 0;
        moby->state = 1;
    }
    if (moby->state != 1)
        return;
    h = vars->phase;
    switch (h) {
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
            msg_box_show_short_text_id_pal(TEXT_YOU_GOT_A_SKILL_POINT, -1);
            g_scene_trigger_flag_alt[0] = 1;
        }
        break;
    }
    if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index_00) == 0)
        return;
    timers = g_progress_statistics;
    if (*(u16 *)(timers + 0x1BC) != 0 && !(PAL_FRAMES(g_frame_counter[0]) - *(u32 *)(timers + 0x1C0) > 0x57E40))
        return;
    counters = g_game_flag_table;
    if (counters[0x7E] < 2 && vars->delay == 0) {
        if (g_hint_index >= 0)
            subtitle_request_voice_line_pal(0x9E3, 0x3A);
        counters[0x7E] = counters[0x7E] + 1;
        vars->delay = 1;
    }
}
