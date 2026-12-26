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

extern int g_hero_l01_control_mode MACRO_ADDR;

extern void hero_update_subsystems(void);
extern void hero_read_input_command_flags(void);
extern void hero_l01_update_state_transitions(void);
extern void weapon_update_equipped_effect(void);

/* Runs one frame of the main game update: reads input, moves the hero and camera, and updates effects and menus. A shorter path is used when the game is in a special mode. */
void game_update_frame(void) {

    g_hero.glow_draw_queued = 0;
    g_hero.draw_queue_count = 0;
    if (g_hero.vehicle_mode != HERO_AS_RATCHET) {
        hero_update_subsystems();
        return;
    }
    AdvanceHeroAnimation();
    UpdateHeroInputAndHistory();
    hero_read_input_command_flags();
    ProbeLedgeGrab(&g_hero.motion, g_hero.motion.rot, g_hero.ledge_pull_pos);
    hero_l01_update_state_transitions();
    if (g_hero_l01_control_mode == 2 || g_hero_l01_control_mode == 6) {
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
    weapon_update_equipped_effect();
    UpdateHeroMobyProbedHeightBounds();
}
