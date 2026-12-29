#include "common.h"
#include "game/hero.h"
#include "game/particles.h"
#include "game/collision.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "game/render.h"

#include "structs/hero.h"
#include "structs/pad.h"

extern void hero_update_subsystems_kr(void);
extern void weapon_update_equipped_effect(void);
extern void UpdateHeroInputAndHistory(void);

extern int g_current_game_mode_l01 MACRO_ADDR;

extern void hero_read_input_command_flags(void);
extern void hero_update_state_transitions_l01_kr(void);
extern void hero_update_lock_on_weapon_fire_kr(void);
extern void hero_play_voice_line_for_progress_kr(void);
extern void hero_update_stat_trackers_kr(void);
extern void hero_update_collection_progress_kr(void);

/* Per-frame game update for the hero and level. */
void game_update_frame_kr(void) {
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
        hero_update_subsystems_kr();
        pad->held = held;
        pad->pressed = pressed;
        return;
    }
    AdvanceHeroAnimation();
    UpdateHeroInputAndHistory();
    hero_read_input_command_flags();
    ProbeLedgeGrab(&g_hero.motion, g_hero.motion.rot, g_hero.ledge_pull_pos);
    hero_update_state_transitions_l01_kr();
    if (g_current_game_mode_l01 == 2 || g_current_game_mode_l01 == 6) {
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
    hero_update_lock_on_weapon_fire_kr();
    hero_play_voice_line_for_progress_kr();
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
    hero_update_stat_trackers_kr();
    hero_update_collection_progress_kr();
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
    weapon_update_equipped_effect();
    UpdateHeroMobyProbedHeightBounds();
    {
        PadState *q = &g_pad_state;
        q->held = held;
        q->pressed = pressed;
    }
}
