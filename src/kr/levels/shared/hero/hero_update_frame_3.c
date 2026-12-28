#include "common.h"
#include "structs/usage_stat.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/hero.h"
#include "game/text.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/enemies.h"

extern int hero_set_move_state_l18_kr(int action, int animate);
extern int subtitle_request_voice_line_kr(int key, int selection);

/* The hero state block, and the second block the frame counter lives in. Both are
   resident (below 0x1A7C80), so every level sees them at the same address. */
extern UsageStat g_subtitle_history[];

/* A byte global read as an absolute (its low half has bit 15 set, so it needs the
   %hi/%lo pair), and the two counters read the same way. */
extern unsigned char g_hero_frame_flag __attribute__((nosda));
extern int g_current_map_index;
extern int g_frame_counter;

/* The counter the level publishes in its literal pool: read absolutely in the
   first block and through $gp in the second, so it needs two names. */
extern int g_target_lock_disabled_l18;
extern int D_L18_001AFBB0_sda __attribute__((sda));

/* The resident counter, likewise read absolutely once and through $gp once. */
extern int D_001A7390_sda __attribute__((sda));

extern void hero_reset_mode_flags_any(void);
extern void hero_update_state_decider_any(void);

/* Runs one frame of the player update for this level. */
void hero_update_frame_l18_kr(void)
{
    char *blk;
    unsigned int now;
    unsigned int then;

    AdvanceHeroAnimation();
    hero_update_frame_input();
    hero_reset_mode_flags_any();

    if (g_hero.vehicle_mode == HERO_AS_RECEIVER_BOT) {
        if (g_target_lock_disabled_l18 == 0) {
            if (g_hero.move_lock_timer == 0) {
                if (g_hero.state.current != HERO_STATE_STAND_STILL) {
                    if (FastDecTimer(((int)g_hero.moby->pvars) + 0x3BC) != 0) {
                        g_hero.health.hp = 0;
                        hero_set_move_state_l18_kr(0x91, 1);
                    }
                    if (g_current_map_index == LEVEL_YEEDIL) {
                        if (g_hero_frame_flag == 0) {
                            blk = g_subtitle_history;
                            if (g_frame_counter - *(unsigned int *)(blk + 0x7900) >= 0xB5) {
                                if (subtitle_request_voice_line_kr(0xA15, 0x6C) != 0) {
                                    now = D_001A7390_sda;
                                    then = *(unsigned int *)(blk + 0x7900);
                                    if (then < now) {
                                        *(unsigned int *)(blk + 0x7900) = now;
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
    UpdateDelayedSounds();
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
