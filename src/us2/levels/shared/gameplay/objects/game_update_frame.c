#include "common.h"
#include "game/hero.h"
#include "game/particles.h"
#include "game/collision.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "game/render.h"
/* game_update_frame_us2, the USA v2.00 copy of game_update_frame: the same update, with the pad's
   held and pressed words masked while the player's 0x1E0 timer runs and restored on every exit. */

#include "structs/hero.h"
#include "structs/pad.h"

extern int g_hero_l01_control_mode MACRO_ADDR;

extern void hero_update_subsystems(void);
extern void hero_read_input_command_flags(void);
extern void hero_l01_update_state_transitions_us2(void);
extern void hero_update_zapper_us2(void);
extern void hero_play_collection_voice_line_us2(void);
extern void hero_update_stat_trackers_us2(void);
extern void hero_update_collection_progress_us2(void);
extern void weapon_update_equipped_effect(void);

/* Per-frame game update for the hero and level (v2.00: pad input is masked while the hero timer runs). */
void game_update_frame_us2(void) {
    char *pad;
    Hero *player;
    Hero *hero;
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
    hero = &g_hero;
    hero->glow_draw_queued = 0;
    hero->draw_queue_count = 0;
    if (hero->vehicle_mode != HERO_AS_RATCHET) {
        hero_update_subsystems();
        *(int *)(pad + 0x1A0) = held;
        *(int *)(pad + 0x1A4) = pressed;
        return;
    }
    AdvanceHeroAnimation();
    UpdateHeroInputAndHistory();
    hero_read_input_command_flags();
    ProbeLedgeGrab(&hero->motion, hero->motion.rot, hero->ledge_pull_pos);
    hero_l01_update_state_transitions_us2();
    if (g_hero_l01_control_mode == 2 || g_hero_l01_control_mode == 6) {
        if (hero->hide_hero != 0)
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
    if (hero->vehicle_mode != HERO_AS_RATCHET) {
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
             && q->state.current != HERO_STATE_RIDE) || hero_is_in_swing_or_grind_mode() != 0)
            coll_clear_map_bits_around_pos(g_hero.motion.pos);
    }
    {
        Hero *q = &g_hero;
        light_moby_from_zones((int)q->moby);
    }
    weapon_update_equipped_effect();
    UpdateHeroMobyProbedHeightBounds();
    {
        char *q = (char *)&g_pad_state;
        *(int *)(q + 0x1A0) = held;
        *(int *)(q + 0x1A4) = pressed;
    }
}
