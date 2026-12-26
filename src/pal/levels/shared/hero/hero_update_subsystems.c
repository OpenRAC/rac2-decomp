#include "common.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/collision.h"

extern char g_hero_l01_state_block[];
extern void func_002ADDC8(void);
extern void func_002C37C8(void);
extern char g_hero_l01_state_block[];

/* Updates the hero subsystems for one frame, running the extra steps only while the hero state byte is set (PAL). */
void hero_update_subsystems_pal(void) {
    char *hero;

    AdvanceHeroAnimation_pal();
    UpdateHeroInputAndHistory_pal();
    func_002ADDC8();
    func_002C37C8();
    RebuildRegionObjectMembership();
    hero = g_hero_l01_state_block;
    if (*(unsigned char *)(hero + 0x22B4) != 0) {
        UpdateDelayedSounds_pal();
        attachment_update_all();
        if (*(unsigned char *)(hero + 0x22B4) != 0) {
            hero_update_moby_from_hero();
            gfx_fade_screen_effect();
            ApplyHeroAxisScales();
            coll_clear_map_bits_around_pos(hero + 0x80);
            UpdateHeroMobyProbedHeightBounds();
            light_moby_from_zones(*(int *)(hero + 0x2290));
        }
    }
}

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
