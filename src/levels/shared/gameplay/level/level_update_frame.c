#include "common.h"
#include "enums/game_mode.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/collision.h"
#include "game/camera.h"
/* Per-frame level update (the L01 body's layout): the resident block through a pointer, the
   tail through fresh pointers, the mode word as a macro load; program-specific calls by ref_. */

#include "structs/hero.h"

extern int g_current_game_mode_l03 MACRO_ADDR;

extern void hero_update_frame_any(void);
extern void UpdateHeroInputAndHistory_any(void);
extern void hero_process_action_command_any(void);
extern void FindGrindRail_any(void);
extern void hero_decide_state_any(void);
extern void UpdateHeroBlinkAndItemTint_any(void);

/* Runs one frame of the level: updates the hero, camera, effects and every game system, then the sound and the HUD. */
void level_update_frame(void) {

    g_hero.glow_draw_queued = 0;
    g_hero.draw_queue_count = 0;
    if (g_hero.vehicle_mode != HERO_AS_RATCHET) {
        hero_update_frame_any();
        return;
    }
    AdvanceHeroAnimation();
    UpdateHeroInputAndHistory_any();
    hero_process_action_command_any();
    hero_find_ledge_grab(&g_hero.motion, g_hero.motion.rot, g_hero.ledge_pull_pos);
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
    hero_update_lock_on_weapon_fire();
    hero_play_voice_line_for_progress();
    hero_update_items_frame();
    if (g_hero.hide_hero != 0 || hero_is_action_allowed() != 0)
        hero_set_objects_flag_bit();
    else
        hero_clear_objects_flag_bit();
    gfx_fade_screen_effect();
    ApplyHeroAxisScales();
    hero_update_stat_trackers();
    hero_update_collection_progress();
    hero_check_targeting_triggers();
    UpdateHeroAimAndTransitions();
    if ((g_hero.state.control_mode != 0x16 && g_hero.state.control_mode != 0x1F
         && g_hero.state.current != HERO_STATE_RIDE) || hero_is_in_swing_or_grind_mode() != 0)
        coll_clear_map_bits_around_pos(g_hero.motion.pos);
    light_moby_from_zones((int)g_hero.moby);
    UpdateHeroBlinkAndItemTint_any();
    UpdateHeroMobyProbedHeightBounds();
}
