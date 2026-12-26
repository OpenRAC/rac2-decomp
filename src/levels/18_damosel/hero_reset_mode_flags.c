#include "common.h"
#include "structs/hero.h"
#include "game/math.h"

/* The two arms on 0x340 are one in retail: jump2 cross-jumps them, the branch goes and its load
   stays as a dead lw that also ends the extended block, so the hero address is rebuilt. */


extern u8 g_hero_mode_flag MACRO_ADDR;

/* Re-initialises the 16-byte block at 0x1490 and then, from the saved mode in it, raises the matching flags. */
void hero_reset_mode_flags(void)
{
    s16 saved_mode = g_hero.ground_type;
    u8 saved_flag = g_hero.ground_sound_class;
    FastMemZero16(&g_hero.ground_type, 16);
    g_hero.ground_sound_class = saved_flag;
    g_hero.ground_type = saved_mode;
    g_hero.wading = 0;
    g_hero.magnet_mode = 0;
    if (g_hero.tilt_disabled != 0)
        return;
    if (g_hero.grounded_frames != 0) {
        if (saved_mode == -1)
            return;
    } else {
        if (saved_mode == -1)
            return;
    }
    if (saved_mode == GROUND_MAGNET) {
        if (g_hero.grab_lockout == 0 && (g_hero.frames_off_ground == 0 || g_hero.ground_distance < 2.5f)) {
            g_hero.on_magnet_ground = 1;
            if (g_hero.vehicle_mode == HERO_AS_RATCHET && g_hero_mode_flag != 0)
                g_hero.magnet_mode = 1;
        }
    }
    if (saved_mode == GROUND_SHALLOW_WATER) {
        g_hero.in_water = 1;
        g_hero.water_depth = 0.2f;
        g_hero.water_surface_z = g_hero.ground_z + 0.2f;
    }
    if (saved_mode == GROUND_WATER) {
        float combo_time;
        combo_time = g_hero.water_surface_z - g_hero.ground_z;
        g_hero.water_depth = combo_time;
        if (combo_time < 0.85f && combo_time > 0.25f)
            g_hero.wading = 1;
        g_hero.in_water = 1;
    }
    if (saved_mode == GROUND_ICE) {
        g_hero.on_ice_ground = 1;
    }
    if (saved_mode == GROUND_SLIPPERY) {
        g_hero.on_slip_ground = 1;
    }
    if (saved_mode == GROUND_SLIPPERY_NO_LEDGE) {
        g_hero.on_slip_ground = 1;
    }
}
