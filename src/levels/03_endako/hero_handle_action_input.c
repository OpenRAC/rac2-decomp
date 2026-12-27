#include "common.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/math.h"
#include "game/hero.h"
#include "enums/hero_anim.h"

extern unsigned char g_has_gravity_boots __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern int g_arena_active_l03 __attribute__((sda));

/* Reads the hero's button action this frame and switches the hero to the matching state (jump, glide, swing and so on). */
void hero_handle_action_input(void)
{
    short action = g_hero.ground_type;
    unsigned char saved = g_hero.ground_sound_class;
    int active;
    FastMemZero16((short *)&g_hero.ground_type, 16);
    g_hero.ground_sound_class = saved;
    g_hero.ground_type = action;
    g_hero.wading = 0;
    g_hero.magnet_mode = 0;
    if (g_hero.tilt_disabled) return;
    active = 0;
    if (g_hero.grounded_frames ||
        (g_hero.state.current == HERO_STATE_CHARGE_BOOTS && g_hero.ground_distance < 0.4f))
        active = 1;
    if (action == -1) return;
    if (action == GROUND_MAGNET && g_hero.grab_lockout == 0 &&
        (g_hero.frames_off_ground == 0 || g_hero.ground_distance < 2.5f)) {
        g_hero.on_magnet_ground = 1;
        if (!g_hero.vehicle_mode && g_has_gravity_boots)
            g_hero.magnet_mode = 1;
    }
    if (action == GROUND_BURNING) g_hero.on_burning_ground = 1;
    if (action == GROUND_SLIPPERY) g_hero.on_slip_ground = 1;
    if (action == GROUND_SLIPPERY_NO_LEDGE) g_hero.on_slip_ground = 1;
    if (g_hero.on_burning_ground) {
        if (active && g_hero.vehicle_mode == HERO_AS_CLANK && g_hero.state.current != HERO_STATE_CLANK_BURN_DEATH) {
            hero_set_move_state_l03(HERO_STATE_CLANK_BURN_DEATH, 1);
        } else if (g_hero.on_burning_ground && active) {
            if (g_hero.state.current == HERO_STATE_BURN_JUMP && !g_hero.past_jump_apex) return;
            if (g_hero.health.hp) hero_set_move_state_l03(HERO_STATE_BURN_JUMP, 1);
            else if (g_current_map_index == LEVEL_MAKTAR_NEBULA && g_arena_active_l03) hero_set_move_state_l03(HERO_STATE_ELECTRIC_DEATH, 1);
            else if ((int)g_hero.moby->pclass->seqs[HERO_ANIM_QUICKSAND])
                hero_set_move_state_l03(HERO_STATE_BURN_DEATH, 1);
            else hero_set_move_state_l03(HERO_STATE_DYING, 1);
        }
    }
}
