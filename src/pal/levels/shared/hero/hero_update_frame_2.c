#include "include_asm.h"

#include "common.h"
#include "structs/hero.h"
extern int g_game_l00_mode MACRO_ADDR;
extern void hero_l00_update_frame_pal(void);
extern void AdvanceHeroAnimation_pal(void);
extern void UpdateHeroInputAndHistory_pal(void);
extern void hero_process_action_command(void);
extern int hero_find_ledge_grab_pal(void *, void *, void *);
extern void FindGrindRail(void);
extern void hero_find_ledge_candidate(void);
extern void hero_l00_decide_state_pal(void);
extern void hero_set_objects_flag_bit(void);
extern void hero_clear_objects_flag_bit(void);
extern void RebuildRegionObjectMembership(void);
extern void UpdateDelayedSounds_pal(void);
extern void UpdateHeroEasingTargetsAndPointEffects_pal(void);
extern void cam_update_blend_angles_pal(void);
extern void UpdateHeroPitchAndYawEasingTargets_pal(void);
extern void UpdateHeroAutoAimAngles_pal(void);
extern void UpdateHeroIdleRandomRotationTargets_pal(void);
extern void ClampHeroControlAndUpdateEffects_pal(void);
extern void UpdateHeroGlowAndExtraManipulators_pal(void);
extern void UpdateHeroTiltPoseTargets_pal(void);
extern void attachment_update_all(void);
extern void update_hero_moby(void);
extern void part_spawn_effect_from_record(int);
extern void hero_update_items_and_flags_pal(void);
extern void hero_update_lock_on_weapon_fire_pal(void);
extern void hero_play_voice_line_for_progress_pal(void);
extern void hero_update_items_frame(void);
extern int hero_is_action_allowed(void);
extern void gfx_fade_screen_effect(void);
extern void ApplyHeroAxisScales(void);
extern void hero_update_stat_trackers_pal(void);
extern void hero_update_collection_progress_pal(void);
extern void hero_check_targeting_triggers_pal(void);
extern void UpdateHeroAimAndTransitions_pal(void);
extern int hero_is_in_swing_or_grind_mode(void);
extern void coll_clear_map_bits_around_pos(void *);
extern void func_002A677C(void *);
extern void UpdateHeroBlinkAndItemTint_pal(void);
extern void UpdateHeroMobyProbedHeightBounds(void);

/* Run the frame's ordered resident-player updates while its control mode is active. */
void hero_l00_update_frame_2_pal(void) {
    Hero *player = &g_hero;
    Hero *hero;
    player->glow_draw_queued = 0;
    player->draw_queue_count = 0;
    if (player->vehicle_mode) { hero_l00_update_frame_pal(); return; }
    AdvanceHeroAnimation_pal();
    UpdateHeroInputAndHistory_pal();
    hero_process_action_command();
    hero_find_ledge_grab_pal(&player->motion, player->motion.rot, player->ledge_pull_pos);
    FindGrindRail();
    hero_find_ledge_candidate();
    hero_l00_decide_state_pal();
    if (g_game_l00_mode == 2 || g_game_l00_mode == 6) {
        if (player->hide_hero) hero_set_objects_flag_bit();
        else hero_clear_objects_flag_bit();
        return;
    }
    RebuildRegionObjectMembership();
    if (player->vehicle_mode) return;
    UpdateDelayedSounds_pal();
    UpdateHeroEasingTargetsAndPointEffects_pal();
    cam_update_blend_angles_pal();
    UpdateHeroPitchAndYawEasingTargets_pal();
    UpdateHeroAutoAimAngles_pal();
    UpdateHeroIdleRandomRotationTargets_pal();
    ClampHeroControlAndUpdateEffects_pal();
    UpdateHeroGlowAndExtraManipulators_pal();
    UpdateHeroTiltPoseTargets_pal();
    attachment_update_all();
    update_hero_moby();
    part_spawn_effect_from_record(0);
    hero_update_items_and_flags_pal();
    hero_update_lock_on_weapon_fire_pal();
    hero_play_voice_line_for_progress_pal();
    hero_update_items_frame();
    if (player->hide_hero || hero_is_action_allowed()) hero_set_objects_flag_bit();
    else hero_clear_objects_flag_bit();
    gfx_fade_screen_effect();
    ApplyHeroAxisScales();
    hero_update_stat_trackers_pal();
    hero_update_collection_progress_pal();
    hero_check_targeting_triggers_pal();
    UpdateHeroAimAndTransitions_pal();
    hero = &g_hero;
    if ((hero->state.control_mode != 0x16 && hero->state.control_mode != 0x1F && hero->state.current != HERO_STATE_RIDE) || hero_is_in_swing_or_grind_mode())
        coll_clear_map_bits_around_pos(&g_hero.motion);
    { Hero *base = &g_hero; func_002A677C(base->moby); }
    UpdateHeroBlinkAndItemTint_pal();
    UpdateHeroMobyProbedHeightBounds();
}

