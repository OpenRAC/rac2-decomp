#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern unsigned char g_hero_input_enabled __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern int g_hero_special_flag __attribute__((sda));
extern void FastMemZero16(void *, int);
extern int hero_l03_set_move_state(int, int);

/* Reads the hero's button action this frame and switches the hero to the matching state (jump, glide, swing and so on). */
void hero_handle_action_input(void)
{
    Hero *player = &g_hero;
    short action = player->ground_type;
    unsigned char saved = player->ground_sound_class;
    int active;
    FastMemZero16((short *)&player->ground_type, 16);
    player->ground_sound_class = saved;
    player->ground_type = action;
    player->wading = 0;
    player->magnet_mode = 0;
    if (player->tilt_disabled) return;
    active = 0;
    if (player->grounded_frames ||
        (player->state.current == HERO_STATE_CHARGE_BOOTS && player->ground_distance < 0.4f))
        active = 1;
    if (action == -1) return;
    if (action == GROUND_MAGNET && g_hero.grab_lockout == 0 &&
        (g_hero.frames_off_ground == 0 || g_hero.ground_distance < 2.5f)) {
        g_hero.on_magnet_ground = 1;
        if (!g_hero.vehicle_mode && g_hero_input_enabled)
            g_hero.magnet_mode = 1;
    }
    if (action == GROUND_BURNING) g_hero.on_burning_ground = 1;
    if (action == GROUND_SLIPPERY) g_hero.on_slip_ground = 1;
    if (action == GROUND_SLIPPERY_NO_LEDGE) g_hero.on_slip_ground = 1;
    if (g_hero.on_burning_ground) {
        if (active && g_hero.vehicle_mode == HERO_AS_CLANK && g_hero.state.current != HERO_STATE_CLANK_BURN_DEATH) {
            hero_l03_set_move_state(HERO_STATE_CLANK_BURN_DEATH, 1);
        } else if (g_hero.on_burning_ground && active) {
            if (g_hero.state.current == HERO_STATE_BURN_JUMP && !g_hero.past_jump_apex) return;
            if (g_hero.health.hp) hero_l03_set_move_state(HERO_STATE_BURN_JUMP, 1);
            else if (g_current_map_index == 2 && g_hero_special_flag) hero_l03_set_move_state(HERO_STATE_ELECTRIC_DEATH, 1);
            else if (*(int *)(((char *)g_hero.moby->pclass) + 0x1f0))
                hero_l03_set_move_state(HERO_STATE_BURN_DEATH, 1);
            else hero_l03_set_move_state(HERO_STATE_DYING, 1);
        }
    }
}
