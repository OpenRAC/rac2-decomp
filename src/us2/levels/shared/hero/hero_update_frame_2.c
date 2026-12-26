#include "names.h"
/* func_US2_L00_002A6DD0, the USA v2.00 copy of func_L00_002A6DD0: the same update, with the pad's
   held and pressed words masked while the player's 0x1E0 timer runs and restored on every exit. */

#include "common.h"
#include "structs/hero.h"
#include "structs/pad.h"

extern PadState g_pad_state;
extern int g_game_l00_mode MACRO_ADDR;

extern void hero_l00_update_frame(void);
extern void AdvanceHeroAnimation(void);
extern void UpdateHeroInputAndHistory(void);
extern void hero_process_action_command(void);
extern int hero_find_ledge_grab(void *a0, void *a1, void *a2);
extern void FindGrindRail(void);
extern void hero_find_ledge_candidate(void);
extern void hero_l00_update_move_decider_us2(void);
extern void hero_set_objects_flag_bit(void);
extern void hero_clear_objects_flag_bit(void);
extern void RebuildRegionObjectMembership(void);
extern void UpdateDelayedSounds(void);
extern void UpdateHeroEasingTargetsAndPointEffects(void);
extern void cam_update_blend_angles(void);
extern void UpdateHeroPitchAndYawEasingTargets(void);
extern void UpdateHeroAutoAimAngles(void);
extern void UpdateHeroIdleRandomRotationTargets(void);
extern void ClampHeroControlAndUpdateEffects(void);
extern void UpdateHeroGlowAndExtraManipulators(void);
extern void UpdateHeroTiltPoseTargets(void);
extern void attachment_update_all(void);
extern void update_hero_moby(void);
extern void part_spawn_effect_from_record(int a0);
extern void hero_update_items_and_flags(void);
extern void hero_update_zapper_us2(void);
extern void hero_play_collection_voice_line_us2(void);
extern void hero_update_items_frame(void);
extern int hero_is_action_allowed(void);
extern void gfx_fade_screen_effect(void);
extern void ApplyHeroAxisScales(void);
extern void hero_update_stat_trackers_us2(void);
extern void hero_update_collection_progress_us2(void);
extern void hero_check_targeting_triggers(void);
extern void UpdateHeroAimAndTransitions(void);
extern int hero_is_in_swing_or_grind_mode(void);
extern void coll_clear_map_bits_around_pos(void *a0);
extern void func_002A677C(void *a0);
extern void UpdateHeroBlinkAndItemTint(void);
extern void UpdateHeroMobyProbedHeightBounds(void);

/* Per-frame hero update: advances the animation and input, runs the hero logic and every hero helper in order, and restores the pad state afterwards. */
void hero_l00_update_frame_2_us2(void) {
    char *pad;
    Hero *player;
    Hero *p;
    int held;
    int pressed;
    int timer;
    int masked;
    int masked_pressed;

    pad = (char *)&g_pad_state;
    player = &g_hero;
    held = *(int *)(pad + 0x1A0);
    pressed = *(int *)(pad + 0x1A4);
    timer = player->move_lock_timer;
    /* Tested through the value being built, so jump1 keeps both arms and cse1 stops at their join. */
    masked = timer;
    if (masked != 0)
        masked = 0;
    else
        masked = *(int *)(pad + 0x1A0);
    *(int *)(pad + 0x1A0) = masked;
    masked_pressed = 0;
    if (timer == 0)
        masked_pressed = *(int *)(pad + 0x1A4);
    *(int *)(pad + 0x1A4) = masked_pressed;
    p = &g_hero;
    p->glow_draw_queued = 0;
    p->draw_queue_count = 0;
    if (p->vehicle_mode != HERO_AS_RATCHET) {
        hero_l00_update_frame();
        *(int *)(pad + 0x1A0) = held;
        *(int *)(pad + 0x1A4) = pressed;
        return;
    }
    AdvanceHeroAnimation();
    UpdateHeroInputAndHistory();
    hero_process_action_command();
    hero_find_ledge_grab(&p->motion, p->motion.rot, p->ledge_pull_pos);
    FindGrindRail();
    hero_find_ledge_candidate();
    hero_l00_update_move_decider_us2();
    if (g_game_l00_mode == 2 || g_game_l00_mode == 6) {
        if (p->hide_hero != 0)
            hero_set_objects_flag_bit();
        else
            hero_clear_objects_flag_bit();
        {
            char *q = (char *)&g_pad_state;
            *(int *)(q + 0x1A0) = held;
            *(int *)(q + 0x1A4) = pressed;
        }
        return;
    }
    RebuildRegionObjectMembership();
    if (p->vehicle_mode != HERO_AS_RATCHET) {
        *(int *)(pad + 0x1A0) = held;
        *(int *)(pad + 0x1A4) = pressed;
        return;
    }
    UpdateDelayedSounds();
    UpdateHeroEasingTargetsAndPointEffects();
    cam_update_blend_angles();
    UpdateHeroPitchAndYawEasingTargets();
    UpdateHeroAutoAimAngles();
    UpdateHeroIdleRandomRotationTargets();
    ClampHeroControlAndUpdateEffects();
    UpdateHeroGlowAndExtraManipulators();
    UpdateHeroTiltPoseTargets();
    attachment_update_all();
    update_hero_moby();
    part_spawn_effect_from_record(0);
    hero_update_items_and_flags();
    hero_update_zapper_us2();
    hero_play_collection_voice_line_us2();
    hero_update_items_frame();
    {
        Hero *q = &g_hero;
        if (q->hide_hero != 0 || hero_is_action_allowed() != 0)
            hero_set_objects_flag_bit();
        else
            hero_clear_objects_flag_bit();
    }
    gfx_fade_screen_effect();
    ApplyHeroAxisScales();
    hero_update_stat_trackers_us2();
    hero_update_collection_progress_us2();
    hero_check_targeting_triggers();
    UpdateHeroAimAndTransitions();
    {
        Hero *q = &g_hero;
        if ((q->state.control_mode != 0x16 && q->state.control_mode != 0x1F
             && q->state.current != 0x31) || hero_is_in_swing_or_grind_mode() != 0)
            coll_clear_map_bits_around_pos(&g_hero.motion);
    }
    {
        Hero *q = &g_hero;
        func_002A677C((void *)q->moby);
    }
    UpdateHeroBlinkAndItemTint();
    UpdateHeroMobyProbedHeightBounds();
    {
        char *q = (char *)&g_pad_state;
        *(int *)(q + 0x1A0) = held;
        *(int *)(q + 0x1A4) = pressed;
    }
}
