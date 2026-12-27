#include "common.h"
#include "structs/usage_stat.h"
#include "pal_frames.h"
#include "enums/level.h"
#include "structs/hero.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/enemies.h"

/* hero_update_frame_l18_pal, the PAL copy of hero_update_frame_l18: the same C, where the resident
   counter is scaled to 50 Hz at each use, every read of it goes through $gp, and the 0xB5
   threshold becomes 0x97. */

extern UsageStat g_subtitle_history[];
extern unsigned char g_hero_frame_flag __attribute__((nosda));
extern int g_current_map_index;
extern int g_target_lock_disabled_l18;
extern int D_L18_001AFBB0_sda __attribute__((sda));
extern int D_001A7390_sda __attribute__((sda));

extern void AdvanceHeroAnimation_pal(void);
extern void hero_update_frame_input_pal(void);
extern void hero_reset_mode_flags_any(void);
extern int hero_set_move_state_l00_pal(int a0, int a1);
extern int subtitle_request_voice_line_pal(int a0, int a1);
extern void hero_update_state_decider_any(void);
extern void UpdateDelayedSounds_pal(void);

/* Runs once per frame for the hero: handles the frame input, the held-object timer, sounds, attachments and the collision cleanup (PAL: 50 Hz timings). */
void hero_update_frame_l18_pal(void)
{
    char *blk;
    unsigned int now;
    unsigned int then;

    AdvanceHeroAnimation_pal();
    hero_update_frame_input_pal();
    hero_reset_mode_flags_any();

    if (g_hero.vehicle_mode == HERO_AS_RECEIVER_BOT) {
        if (g_target_lock_disabled_l18 == 0) {
            if (g_hero.move_lock_timer == 0) {
                if (g_hero.state.current != HERO_STATE_STAND_STILL) {
                    if (FastDecTimer(((int)g_hero.moby->pvars) + 0x3BC) != 0) {
                        g_hero.health.hp = 0;
                        hero_set_move_state_l00_pal(0x91, 1);
                    }
                    if (g_current_map_index == LEVEL_YEEDIL) {
                        if (g_hero_frame_flag == 0) {
                            blk = g_subtitle_history;
                            if (PAL_FRAMES(D_001A7390_sda) - *(unsigned int *)(blk + 0x7900) >= 0x97) {
                                if (subtitle_request_voice_line_pal(0xA15, 0x6C) != 0) {
                                    if (*(unsigned int *)(blk + 0x7900) < PAL_FRAMES(D_001A7390_sda)) {
                                        *(unsigned int *)(blk + 0x7900) = ((s32)D_001A7390_sda * 5 + 2) / 6;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    hero_update_state_decider_any();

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
    coll_clear_map_bits_around_pos(&g_hero.motion);
    if (g_hero.vehicle_mode == HERO_AS_RECEIVER_BOT && D_L18_001AFBB0_sda == 0 && g_hero.move_lock_timer == 0 &&
        g_hero.state.current != HERO_STATE_STAND_STILL) {
        receiver_bot_start_sequence(g_hero.moby);
    }
    UpdateHeroMobyProbedHeightBounds();
    light_moby_from_zones(g_hero.moby);
}
