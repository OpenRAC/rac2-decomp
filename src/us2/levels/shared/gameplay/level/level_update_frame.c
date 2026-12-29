#include "common.h"
#include "enums/game_mode.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/collision.h"
#include "game/camera.h"
/* level_update_frame_us2, the USA v2.00 copy of level_update_frame: the same update, with the pad's
   held and pressed words masked while the player's 0x1E0 timer runs and restored on every exit. */

#include "structs/hero.h"
#include "structs/pad.h"

extern int g_current_game_mode_l03 MACRO_ADDR;

extern void hero_update_frame_any(void);
extern void UpdateHeroInputAndHistory_any(void);
extern void hero_process_action_command_any(void);
extern void hero_find_ledge_grab_any(char *a0, char *a1, char *a2);
extern void FindGrindRail_any(void);
extern void hero_decide_state_any(void);
extern void hero_update_lock_on_weapon_fire_us2(void);
extern void hero_play_voice_line_for_progress_us2(void);
extern void hero_update_stat_trackers_us2(void);
extern void hero_update_collection_progress_us2(void);
extern void UpdateHeroBlinkAndItemTint_any(void);

/* Runs the per-frame hero update for the level 3 build, restoring the pad words afterwards (USA v2.00). */
void level_update_frame_us2(void) {
    PadState *pad;
    int held;
    int pressed;
    int timer;
    int masked;
    int masked_pressed;

    pad = &g_pad_state;
    held = pad->held;
    pressed = pad->pressed;
    timer = g_hero.move_lock_timer;
    /* Tested through the value being built, so jump1 keeps both arms and cse1 stops at their join. */
    masked = timer;
    if (masked != 0)
        masked = 0;
    else
        masked = pad->held;
    pad->held = masked;
    masked_pressed = 0;
    if (timer == 0)
        masked_pressed = pad->pressed;
    pad->pressed = masked_pressed;
    g_hero.glow_draw_queued = 0;
    g_hero.draw_queue_count = 0;
    if (g_hero.vehicle_mode != HERO_AS_RATCHET) {
        hero_update_frame_any();
        pad->held = held;
        pad->pressed = pressed;
        return;
    }
    AdvanceHeroAnimation();
    UpdateHeroInputAndHistory_any();
    hero_process_action_command_any();
    hero_find_ledge_grab_any(&g_hero.motion, g_hero.motion.rot, g_hero.ledge_pull_pos);
    FindGrindRail_any();
    hero_decide_state_any();
    if (g_current_game_mode_l03 == GAME_MODE_CUTSCENE || g_current_game_mode_l03 == GAME_MODE_SPACE) {
        if (g_hero.hide_hero != 0)
            hero_hide_mobys();
        else
            hero_clear_objects_flag_bit();
        {
            PadState *q = &g_pad_state;
            q->held = held;
            q->pressed = pressed;
        }
        return;
    }
    RebuildRegionObjectMembership();
    if (g_hero.vehicle_mode != HERO_AS_RATCHET) {
        pad->held = held;
        pad->pressed = pressed;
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
    hero_update_lock_on_weapon_fire_us2();
    hero_play_voice_line_for_progress_us2();
    hero_update_items_frame();
    {
        Hero *q = &g_hero;
        if (q->hide_hero != 0 || hero_is_action_allowed() != 0)
            hero_hide_mobys();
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
             && q->state.current != HERO_STATE_RIDE) || hero_is_in_swing_or_grind_mode() != 0)
            coll_clear_map_bits_around_pos(g_hero.motion.pos);
    }
    {
        Hero *q = &g_hero;
        light_moby_from_zones(q->moby);
    }
    UpdateHeroBlinkAndItemTint_any();
    UpdateHeroMobyProbedHeightBounds();
    {
        PadState *q = &g_pad_state;
        q->held = held;
        q->pressed = pressed;
    }
}
