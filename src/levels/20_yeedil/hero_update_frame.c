#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"

/* This unit is built with -G8: every body here reaches a global through $gp.
   The small-data symbols are declared with the sda attribute, which makes the
   compiler emit the bare GPREL16 form; the type needs a size at most the -G8
   threshold, and the typedefs have to come before the externs. */


/* 0x1AEFF0 + 0xF10 : the level word func_L20_002B93E0 reads through $gp. */
extern s32 g_hero_hazard_flag __attribute__((sda));

/* 0x1AEFF0 - 0x7C60 : the word the retail reads both absolutely and through
   $gp, so it needs two names: the sda one is the $gp form, the plain one the
   absolute form.  A plain extern is the absolute form here: marking it nosda
   makes cc1 keep the address in a register of its own and the load does not
   match the retail any more (see nonmatching/levels/func_L20_002B93E0.c). */
extern s32 g_frame_counter __attribute__((sda));
extern s32 g_frame_counter_absolute;

/* 0x1AEFF0 - 0x72F8 : the float the retail copies through $gp. */
extern float g_hero_float_param __attribute__((sda));

/* 0x1AEFF0 - 0x7660 : the word the retail reads absolutely (plain extern, see
   the note on D_001A7390_1 above). */
extern s32 g_current_map_index;

/* 0x140000 - 0x69A2 : the byte the retail reads absolutely. */
extern u8 g_hero_frame_flag __attribute__((nosda));

extern char g_subtitle_history[];
extern float g_hero_frame_time __attribute__((nosda));

/* The calls func_L20_002B93E0 makes. */
extern void AdvanceHeroAnimation(void);
extern void hero_update_frame_input(void);
extern void hero_process_action_command(void);
extern int hero_find_ledge_grab(char *, char *, char *);
extern void UpdateHeroMotionResponseParameters(void);
extern s32 FastDecTimer(s32);
extern s32 hero_l20_set_move_state(s32, s32);
extern s32 subtitle_request_voice_line(s32, s32);
extern void hero_l20_decide_state_transition(void);
extern void RebuildRegionObjectMembership(void);
extern void UpdateDelayedSounds(void);
extern void attachment_update_all(void);
extern void hero_update_moby_from_hero(void);
extern void gfx_fade_screen_effect(void);
extern void ApplyHeroAxisScales(void);
extern void UpdateHeroGlowAndExtraManipulators(void);
extern void UpdateHeroJointEffect(void);
extern void hero_update_held_object(void);
extern int PlayMobySound(void *, void *, void *);
extern void coll_clear_map_bits_around_pos(void *);
extern s32 receiver_bot_start_sequence(s32);
extern void UpdateHeroMobyProbedHeightBounds(void);
extern void func_002A677C(s32);

/* The hero's per-frame update: the state-1 fixups, then in state 4 (outside cutscenes, not
   in mode 0x6F) the arming check and the resident timestamp catch-up; then the sub-updates,
   gated twice more by the state byte, and the hand-off of the hero's record. Same game code as
   func_L18_002C41F0. */
/* Runs the hero once per frame: checks for damage, updates timers and hands the hero over to the game. */
void hero_l20_update_frame(void)
{
    Hero *base;
    char *blk;
    Hero *hero;
    unsigned int now;
    unsigned int then;

    AdvanceHeroAnimation();
    hero_update_frame_input();
    hero_process_action_command();

    base = &g_hero;
    if (base->vehicle_mode == HERO_AS_CLANK) {
        hero_find_ledge_grab(&base->motion, base->motion.rot, base->ledge_pull_pos);
        UpdateHeroMotionResponseParameters();
    }
    if (base->vehicle_mode == 4) {
        if (g_hero_hazard_flag == 0) {
            if (base->move_lock_timer == 0) {
                if (base->state.current != HERO_STATE_STAND_STILL) {
                    if (FastDecTimer(*(int *)((int)base->moby + 0x68) + 0x3BC) != 0) {
                        base->health.hp = 0;
                        hero_l20_set_move_state(HERO_STATE_DEATH_145, 1);
                    }
                    if (g_current_map_index == 0x14) {
                        if (g_hero_frame_flag == 0) {
                            blk = g_subtitle_history;
                            if (g_frame_counter_absolute - *(unsigned int *)(blk + 0x7900) >= 0xB5) {
                                if (subtitle_request_voice_line(0xA15, 0x6C) != 0) {
                                    now = g_frame_counter;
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

    base = &g_hero;
    hero_l20_decide_state_transition();
    RebuildRegionObjectMembership();

    if (base->vehicle_mode == HERO_AS_RATCHET)
        return;
    UpdateDelayedSounds();
    attachment_update_all();
    if (base->vehicle_mode == HERO_AS_RATCHET)
        return;
    hero_update_moby_from_hero();
    gfx_fade_screen_effect();
    ApplyHeroAxisScales();
    if (base->vehicle_mode == HERO_AS_CLANK) {
        g_hero_frame_time = g_hero_float_param;
        UpdateHeroGlowAndExtraManipulators();
        UpdateHeroJointEffect();
        hero_update_held_object();
        if (base->antenna_flash_request != 0) {
            PlayMobySound((void *)(base->antenna_flash_request + 0x10), 0,
                          (void *)((u32)base->moby));
            base->antenna_flash_timer = 0x39;
            base->antenna_flash_kind = *(u16 *)&base->antenna_flash_request;
        }
        base->antenna_flash_request = 0;
    }
    {
        char *pos = &g_hero.motion;
        char *g;

        coll_clear_map_bits_around_pos(pos);
        g = pos - 0x80;
        if (*(u8 *)(g + 0x22B4) == 4 && g_hero_hazard_flag == 0 && *(s16 *)(g + 0x1E0) == 0 &&
            *(int *)(g + 0x2294) != 0x6F)
            receiver_bot_start_sequence(*(int *)(g + 0x2290));
    }
    UpdateHeroMobyProbedHeightBounds();
    hero = &g_hero;
    func_002A677C((int)hero->moby);
}
