#include "common.h"
#include "structs/hero.h"

/* Ground-material portion of the shared hero input handler. */

extern unsigned char g_hero_input_enabled __attribute__((sda));
extern void FastMemZero16(void *, int);
extern float math_fabs(float);
extern s32 hero_l04_set_move_state(int, int);

/* Checks what kind of ground the hero stands on (ice, water, slippery) and sets the matching flags. */
void UpdateHeroGroundMaterialFlags(void)
{
    short state = g_hero.ground_type;
    unsigned char saved = g_hero.ground_sound_class;
    FastMemZero16(&g_hero.ground_type, 16);
    g_hero.ground_sound_class = saved;
    g_hero.ground_type = state;
    g_hero.wading = 0;
    g_hero.magnet_mode = 0;
    if (g_hero.tilt_disabled) return;
    /* Retained eligibility calculation from the corresponding common input
     * handler, func_L00_002ACA08. Its result is unused in this reduced variant;
     * the compiler retains the groundedFrames read found in retail. */
    {
        int active = 0;
        if (g_hero.grounded_frames ||
            (g_hero.state.current == HERO_STATE_CHARGE_BOOTS && g_hero.ground_distance < 0.4f))
            active = 1;
    }
    if (state == -1) return;
    if (state == 2 && g_hero.grab_lockout == 0 &&
        (g_hero.frames_off_ground == 0 || g_hero.ground_distance < 2.5f)) {
        g_hero.on_magnet_ground = 1;
        if (g_hero.vehicle_mode == HERO_AS_RATCHET && g_hero_input_enabled)
            g_hero.magnet_mode = 1;
    }
    if (state == 14) {
        g_hero.in_water = 1;
        g_hero.water_depth = 0.2f;
        g_hero.water_surface_z = g_hero.ground_z + 0.2f;
    }
    if (state == 0) {
        float remaining = g_hero.water_surface_z - g_hero.ground_z;
        g_hero.water_depth = remaining;
        if (remaining < 0.85f && remaining > 0.25f)
            g_hero.wading = 1;
        g_hero.in_water = 1;
    }
    if (state == 7) g_hero.on_ice_ground = 1;
    if (state == 13) g_hero.on_ice_water = 1;
    if (state == 8) g_hero.on_slip_ground = 1;
    if (state == 12) g_hero.on_slip_ground = 1;
    if (g_hero.on_ice_water && g_hero.state.current != HERO_STATE_FREEZE_IN_WATER &&
        math_fabs(g_hero.water_surface_z - (g_hero.motion.pos[2] + 0.25f)) < 1.0f &&
        g_hero.water_surface_z - g_hero.motion.pos[2] > 0.0f &&
        (g_hero.motion.displacement[2] < 0.0f || g_hero.state.current == HERO_STATE_CHARGE_BOOTS))
        hero_l04_set_move_state(HERO_STATE_FREEZE_IN_WATER, 1);
}

