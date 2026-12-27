#include "common.h"
#include "game/hero.h"
#include "game/particles.h"
#include "game/collision.h"
#include "game/render.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/camera.h"
/* Per-frame level update: the resident block through a pointer, the tail through fresh
   pointers (retail re-derives them from the kept %hi), the mode word as a macro load. */

#include "structs/hero.h"

extern int g_current_game_mode_l01 MACRO_ADDR;

extern void hero_update_subsystems_pal(void);
extern void hero_read_input_command_flags(void);
extern void hero_l01_update_state_transitions_pal(void);
extern void weapon_update_equipped_effect(void);

/* Runs one frame of the main game update: reads input, moves the hero and camera, and updates effects and menus. A shorter path is used when the game is in a special mode. */
void game_update_frame_pal(void) {

    g_hero.glow_draw_queued = 0;
    g_hero.draw_queue_count = 0;
    if (g_hero.vehicle_mode != HERO_AS_RATCHET) {
        hero_update_subsystems_pal();
        return;
    }
    AdvanceHeroAnimation_pal();
    UpdateHeroInputAndHistory_pal();
    hero_read_input_command_flags();
    ProbeLedgeGrab_pal(&g_hero.motion, g_hero.motion.rot, g_hero.ledge_pull_pos);
    hero_l01_update_state_transitions_pal();
    if (g_current_game_mode_l01 == 2 || g_current_game_mode_l01 == 6) {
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
    weapon_update_equipped_effect();
    UpdateHeroMobyProbedHeightBounds();
}
