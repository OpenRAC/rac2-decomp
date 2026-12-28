#include "common.h"
#include "enums/bot_command.h"
#include "structs/usage_stat.h"
#include "pal_frames.h"
#include "enums/level.h"
#include "structs/hero.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/enemies.h"

/* hero_update_frame_l20_pal, the PAL copy of hero_update_frame_l20: the same C, where the resident
   counter is scaled to 50 Hz at each use, every read of it goes through $gp, the 0xB5
   threshold becomes 0x97 and the 0x39 hand-off id becomes 0x2F. */

extern s32 g_target_lock_disabled_l20 __attribute__((sda));
extern s32 g_frame_counter __attribute__((sda));
extern float g_hero_float_param __attribute__((sda));
extern s32 g_current_map_index;
extern u8 g_hero_frame_flag __attribute__((nosda));

extern UsageStat g_subtitle_history[];
extern float g_hero_frame_time __attribute__((nosda));

extern void AdvanceHeroAnimation_pal(void);
extern void hero_update_frame_input_pal(void);
extern int hero_find_ledge_grab_pal(char *, char *, char *);
extern void UpdateHeroMotionResponseParameters_pal(void);
extern s32 hero_set_move_state_l20_pal(s32, s32);
extern s32 subtitle_request_voice_line_pal(s32, s32);
extern void hero_decide_state_transition_l20(void);
extern void UpdateDelayedSounds_pal(void);
extern void UpdateHeroGlowAndExtraManipulators_pal(void);
extern void UpdateHeroJointEffect_pal(void);
extern void hero_update_held_object_pal(void);

/* The hero's per-frame update: the state-1 fixups, then in state 4 (outside cutscenes, not
   in mode 0x6F) the arming check and the resident timestamp catch-up; then the sub-updates,
   gated twice more by the state byte, and the hand-off of the hero's record. Same game code as
   hero_update_frame_l18. */
void hero_update_frame_l20_pal(void)
{
    char *blk;
    unsigned int now;
    unsigned int then;

    AdvanceHeroAnimation_pal();
    hero_update_frame_input_pal();
    hero_process_action_command();

    if (g_hero.vehicle_mode == HERO_AS_CLANK) {
        hero_find_ledge_grab_pal(&g_hero.motion, g_hero.motion.rot, g_hero.ledge_pull_pos);
        UpdateHeroMotionResponseParameters_pal();
    }
    if (g_hero.vehicle_mode == HERO_AS_RECEIVER_BOT) {
        if (g_target_lock_disabled_l20 == 0) {
            if (g_hero.move_lock_timer == 0) {
                if (g_hero.state.current != HERO_STATE_STAND_STILL) {
                    if (FastDecTimer(*(int *)((int)g_hero.moby + 0x68) + 0x3BC) != 0) {
                        g_hero.health.hp = 0;
                        hero_set_move_state_l20_pal(HERO_STATE_RECEIVER_BOT_DYING, 1);
                    }
                    if (g_current_map_index == LEVEL_YEEDIL) {
                        if (g_hero_frame_flag == 0) {
                            blk = g_subtitle_history;
                            if (PAL_FRAMES(g_frame_counter) - *(unsigned int *)(blk + 0x7900) >= 0x97) {
                                if (subtitle_request_voice_line_pal(0xA15, 0x6C) != 0) {
                                    if (*(unsigned int *)(blk + 0x7900) < PAL_FRAMES(g_frame_counter)) {
                                        *(unsigned int *)(blk + 0x7900) = ((s32)g_frame_counter * 5 + 2) / 6;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    hero_decide_state_transition_l20();
    RebuildRegionObjectMembership();

    if (g_hero.vehicle_mode == HERO_AS_RATCHET)
        return;
    UpdateDelayedSounds_pal();
    attachment_update_all();
    if (g_hero.vehicle_mode == HERO_AS_RATCHET)
        return;
    hero_update_moby_from_hero();
    gfx_fade_screen_effect();
    ApplyHeroAxisScales();
    if (g_hero.vehicle_mode == HERO_AS_CLANK) {
        g_hero_frame_time = g_hero_float_param;
        UpdateHeroGlowAndExtraManipulators_pal();
        UpdateHeroJointEffect_pal();
        hero_update_held_object_pal();
        if (g_hero.bot_command != BOT_COMMAND_NONE) {
            PlayMobySound((void *)(g_hero.bot_command + 0x10), 0,
                          (void *)((u32)g_hero.moby));
            g_hero.antenna_flash_timer = 0x2f;
            g_hero.antenna_flash_kind = g_hero.bot_command;
        }
        g_hero.bot_command = BOT_COMMAND_NONE;
    }
    {
        char *pos = &g_hero.motion;
        Hero *g;

        coll_clear_map_bits_around_pos(pos);
        g = pos - 0x80;
        if (g->vehicle_mode == 4 && g_target_lock_disabled_l20 == 0 && g->move_lock_timer == 0 &&
            g->state.current != 0x6F)
            receiver_bot_start_sequence(*(int *)&g->moby);
    }
    UpdateHeroMobyProbedHeightBounds();
    light_moby_from_zones(g_hero.moby);
}
