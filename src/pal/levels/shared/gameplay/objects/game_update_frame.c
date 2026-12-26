#include "common.h"
#include "game/particles.h"
#include "game/hero.h"
#include "game/collision.h"
#include "game/render.h"
#include "game/moby.h"
#include "game/gameplay.h"
/* game_update_frame_pal, the PAL copy of game_update_frame: the same C, where hero_update_subsystems
   becomes hero_update_subsystems_pal; UpdateHeroInputAndHistory becomes UpdateHeroInputAndHistory_pal;
   ProbeLedgeGrab becomes ProbeLedgeGrab_pal; hero_l01_update_state_transitions becomes
   hero_l01_update_state_transitions_pal; UpdateHeroEasingTargetsAndPointEffects becomes UpdateHeroEasingTargetsAndPointEffects_pal; cam_update_blend_angles
   becomes cam_update_blend_angles_pal; UpdateHeroPitchAndYawEasingTargets becomes UpdateHeroPitchAndYawEasingTargets_pal;
   UpdateHeroAutoAimAngles becomes UpdateHeroAutoAimAngles_pal; UpdateHeroIdleRandomRotationTargets becomes
   UpdateHeroIdleRandomRotationTargets_pal; ClampHeroControlAndUpdateEffects becomes ClampHeroControlAndUpdateEffects_pal; UpdateHeroGlowAndExtraManipulators
   becomes UpdateHeroGlowAndExtraManipulators_pal; UpdateHeroTiltPoseTargets becomes UpdateHeroTiltPoseTargets_pal;
   hero_update_items_and_flags becomes hero_update_items_and_flags_pal; hero_update_lock_on_weapon_fire becomes
   hero_update_lock_on_weapon_fire_pal; hero_play_voice_line_for_progress becomes hero_play_voice_line_for_progress_pal; hero_update_stat_trackers
   becomes hero_update_stat_trackers_pal; hero_update_collection_progress becomes hero_update_collection_progress_pal;
   hero_check_targeting_triggers becomes hero_check_targeting_triggers_pal; UpdateHeroAimAndTransitions becomes
   UpdateHeroAimAndTransitions_pal. */

#include "structs/hero.h"

extern int g_hero_l01_control_mode MACRO_ADDR;

extern void hero_update_subsystems_pal(void);
extern void AdvanceHeroAnimation_pal(void);
extern void UpdateHeroInputAndHistory_pal(void);
extern void hero_read_input_command_flags(void);
extern int ProbeLedgeGrab_pal(char *a0, char *a1, char *a2);
extern void hero_l01_update_state_transitions_pal(void);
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
extern void weapon_update_equipped_effect(void);

/* Runs one frame of hero and game updates: input, ledge probe, easing targets, items, collision and weapon effects (PAL). */
void game_update_frame_pal(void) {
    Hero *hero;

    hero = &g_hero;
    hero->glow_draw_queued = 0;
    hero->draw_queue_count = 0;
    if (hero->vehicle_mode != HERO_AS_RATCHET) {
        hero_update_subsystems_pal();
        return;
    }
    AdvanceHeroAnimation_pal();
    UpdateHeroInputAndHistory_pal();
    hero_read_input_command_flags();
    ProbeLedgeGrab_pal(&hero->motion, hero->motion.rot, hero->ledge_pull_pos);
    hero_l01_update_state_transitions_pal();
    if (g_hero_l01_control_mode == 2 || g_hero_l01_control_mode == 6) {
        if (hero->hide_hero != 0)
            hero_set_objects_flag_bit();
        else
            hero_clear_objects_flag_bit();
        return;
    }
    RebuildRegionObjectMembership();
    if (hero->vehicle_mode != HERO_AS_RATCHET)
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
    if (hero->hide_hero != 0 || hero_is_action_allowed() != 0)
        hero_set_objects_flag_bit();
    else
        hero_clear_objects_flag_bit();
    gfx_fade_screen_effect();
    ApplyHeroAxisScales();
    hero_update_stat_trackers_pal();
    hero_update_collection_progress_pal();
    hero_check_targeting_triggers_pal();
    UpdateHeroAimAndTransitions_pal();
    {
        Hero *hero_ref = &g_hero;
        if ((hero_ref->state.control_mode != 0x16 && hero_ref->state.control_mode != 0x1F
             && hero_ref->state.current != HERO_STATE_RIDE) || hero_is_in_swing_or_grind_mode() != 0)
            coll_clear_map_bits_around_pos(g_hero.motion.pos);
    }
    {
        Hero *hero_ref = &g_hero;
        light_moby_from_zones((int)hero_ref->moby);
    }
    weapon_update_equipped_effect();
    UpdateHeroMobyProbedHeightBounds();
}
