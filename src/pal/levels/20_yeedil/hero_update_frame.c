#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"

/* func_PAL_L20_002B9270, the PAL copy of func_L20_002B93E0: the same C, where the resident
   counter is scaled to 50 Hz at each use, every read of it goes through $gp, the 0xB5
   threshold becomes 0x97 and the 0x39 hand-off id becomes 0x2F. */


extern s32 g_hero_hazard_flag __attribute__((sda));
extern s32 g_frame_counter __attribute__((sda));
extern float g_hero_float_param __attribute__((sda));
extern s32 g_current_map_index;
extern u8 g_hero_frame_flag __attribute__((nosda));

extern char g_subtitle_history[];
extern float g_hero_frame_time __attribute__((nosda));

extern void AdvanceHeroAnimation_pal(void);
extern void hero_update_frame_input_pal(void);
extern void hero_process_action_command(void);
extern int hero_find_ledge_grab_pal(char *, char *, char *);
extern void UpdateHeroMotionResponseParameters_pal(void);
extern s32 FastDecTimer(s32);
extern s32 hero_l20_set_move_state_pal(s32, s32);
extern s32 subtitle_request_voice_line_pal(s32, s32);
extern void hero_l20_decide_state_transition(void);
extern void RebuildRegionObjectMembership(void);
extern void UpdateDelayedSounds_pal(void);
extern void attachment_update_all(void);
extern void hero_update_moby_from_hero(void);
extern void gfx_fade_screen_effect(void);
extern void ApplyHeroAxisScales(void);
extern void UpdateHeroGlowAndExtraManipulators_pal(void);
extern void UpdateHeroJointEffect_pal(void);
extern void hero_update_held_object_pal(void);
extern int PlayMobySound(void *, void *, void *);
extern void coll_clear_map_bits_around_pos(void *);
extern s32 receiver_bot_start_sequence(s32);
extern void UpdateHeroMobyProbedHeightBounds(void);
extern void func_002A677C(s32);

/* The hero's per-frame update: the state-1 fixups, then in state 4 (outside cutscenes, not
   in mode 0x6F) the arming check and the resident timestamp catch-up; then the sub-updates,
   gated twice more by the state byte, and the hand-off of the hero's record. Same game code as
   func_L18_002C41F0. */
void hero_l20_update_frame_pal(void)
{
    Hero *base;
    char *history_block;
    Hero *hero;

    AdvanceHeroAnimation_pal();
    hero_update_frame_input_pal();
    hero_process_action_command();

    base = &g_hero;
    if (base->vehicle_mode == HERO_AS_CLANK) {
        hero_find_ledge_grab_pal(&base->motion, base->motion.rot, base->ledge_pull_pos);
        UpdateHeroMotionResponseParameters_pal();
    }
    if (base->vehicle_mode == 4) {
        if (g_hero_hazard_flag == 0) {
            if (base->move_lock_timer == 0) {
                if (base->state.current != HERO_STATE_STAND_STILL) {
                    if (FastDecTimer(*(int *)((int)base->moby + 0x68) + 0x3BC) != 0) {
                        base->health.hp = 0;
                        hero_l20_set_move_state_pal(HERO_STATE_DEATH_145, 1);
                    }
                    if (g_current_map_index == 0x14) {
                        if (g_hero_frame_flag == 0) {
                            history_block = g_subtitle_history;
                            if (((s32)g_frame_counter * 5 + 2) / 6 - *(unsigned int *)(history_block + 0x7900) >= 0x97) {
                                if (subtitle_request_voice_line_pal(0xA15, 0x6C) != 0) {
                                    if (*(unsigned int *)(history_block + 0x7900) < ((s32)g_frame_counter * 5 + 2) / 6) {
                                        *(unsigned int *)(history_block + 0x7900) = ((s32)g_frame_counter * 5 + 2) / 6;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    base = &g_hero;
    hero_l20_decide_state_transition();
    RebuildRegionObjectMembership();

    if (base->vehicle_mode == HERO_AS_RATCHET)
        return;
    UpdateDelayedSounds_pal();
    attachment_update_all();
    if (base->vehicle_mode == HERO_AS_RATCHET)
        return;
    hero_update_moby_from_hero();
    gfx_fade_screen_effect();
    ApplyHeroAxisScales();
    if (base->vehicle_mode == HERO_AS_CLANK) {
        g_hero_frame_time = g_hero_float_param;
        UpdateHeroGlowAndExtraManipulators_pal();
        UpdateHeroJointEffect_pal();
        hero_update_held_object_pal();
        if (base->antenna_flash_request != 0) {
            PlayMobySound((void *)(base->antenna_flash_request + 0x10), 0,
                          (void *)((u32)base->moby));
            base->antenna_flash_timer = 0x2f;
            base->antenna_flash_kind = *(u16 *)&base->antenna_flash_request;
        }
        base->antenna_flash_request = 0;
    }
    {
        char *pos = &g_hero.motion;
        char *hero_base;

        coll_clear_map_bits_around_pos(pos);
        hero_base = pos - 0x80;
        if (*(u8 *)(hero_base + 0x22B4) == 4 && g_hero_hazard_flag == 0 && *(s16 *)(hero_base + 0x1E0) == 0 &&
            *(int *)(hero_base + 0x2294) != 0x6F)
            receiver_bot_start_sequence(*(int *)(hero_base + 0x2290));
    }
    UpdateHeroMobyProbedHeightBounds();
    hero = &g_hero;
    func_002A677C((int)hero->moby);
}
