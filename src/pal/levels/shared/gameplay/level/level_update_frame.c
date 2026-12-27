#include "common.h"
#include "enums/game_mode.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/collision.h"

#include "structs/hero.h"
extern int g_current_game_mode_l03 MACRO_ADDR;
extern void hero_update_frame_any(void);
extern void AdvanceHeroAnimation_pal(void);
extern void UpdateHeroInputAndHistory_any(void);
extern void hero_process_action_command_any(void);
extern int hero_find_ledge_grab_pal(char *a0, char *a1, char *a2);
extern void FindGrindRail_any(void);
extern void hero_decide_state_any(void);
extern void UpdateDelayedSounds_pal(void);
extern void UpdateHeroEasingTargetsAndPointEffects_pal(void);
extern void cam_update_blend_angles_pal(void);
extern void UpdateHeroPitchAndYawEasingTargets_pal(void);
extern void UpdateHeroAutoAimAngles_pal(void);
extern void UpdateHeroIdleRandomRotationTargets_pal(void);
extern void ClampHeroControlAndUpdateEffects_pal(void);
extern void UpdateHeroGlowAndExtraManipulators_pal(void);
extern void UpdateHeroTiltPoseTargets_pal(void);
extern void hero_update_items_and_flags_pal(void);
extern void hero_update_lock_on_weapon_fire_pal(void);
extern void hero_play_voice_line_for_progress_pal(void);
extern void hero_update_stat_trackers_pal(void);
extern void hero_update_collection_progress_pal(void);
extern void hero_check_targeting_triggers_pal(void);
extern void UpdateHeroAimAndTransitions_pal(void);
extern void UpdateHeroBlinkAndItemTint_any(void);

/* Runs one frame of the level: updates the hero, camera, effects and every game system, then the sound and the HUD. (PAL: 50 Hz timings) */
void level_update_frame_pal(void) {

    g_hero.glow_draw_queued = 0;
    g_hero.draw_queue_count = 0;
    if (g_hero.vehicle_mode != HERO_AS_RATCHET) {
        hero_update_frame_any();
        return;
    }
    AdvanceHeroAnimation_pal();
    UpdateHeroInputAndHistory_any();
    hero_process_action_command_any();
    hero_find_ledge_grab_pal(&g_hero.motion, g_hero.motion.rot, g_hero.ledge_pull_pos);
    FindGrindRail_any();
    hero_decide_state_any();
    if (g_current_game_mode_l03 == GAME_MODE_CUTSCENE || g_current_game_mode_l03 == GAME_MODE_SPACE) {
        if (g_hero.hide_hero != 0)
            hero_set_objects_flag_bit();
        else
            hero_clear_objects_flag_bit();
        return;
    }
    RebuildRegionObjectMembership();
    if (g_hero.vehicle_mode != HERO_AS_RATCHET)
        return;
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
    if (g_hero.hide_hero != 0 || hero_is_action_allowed() != 0)
        hero_set_objects_flag_bit();
    else
        hero_clear_objects_flag_bit();
    gfx_fade_screen_effect();
    ApplyHeroAxisScales();
    hero_update_stat_trackers_pal();
    hero_update_collection_progress_pal();
    hero_check_targeting_triggers_pal();
    UpdateHeroAimAndTransitions_pal();
    if ((g_hero.state.control_mode != 0x16 && g_hero.state.control_mode != 0x1F
         && g_hero.state.current != HERO_STATE_RIDE) || hero_is_in_swing_or_grind_mode() != 0)
        coll_clear_map_bits_around_pos(g_hero.motion.pos);
    light_moby_from_zones((int)g_hero.moby);
    UpdateHeroBlinkAndItemTint_any();
    UpdateHeroMobyProbedHeightBounds();
}
