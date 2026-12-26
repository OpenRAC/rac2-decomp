#include "common.h"
#include "structs/hero.h"

/* The two arms on 0x340 are one in retail: jump2 cross-jumps them, the branch goes and its load
   stays as a dead lw that also ends the extended block, so the hero address is rebuilt. */


extern void FastMemZero16(void *, int);
extern u8 g_hero_mode_flag MACRO_ADDR;

/* Re-initialises the 16-byte block at 0x1490 and then, from the saved mode in it, raises the matching flags. */
void hero_reset_mode_flags(void)
{
    Hero *hero_base = &g_hero;
    s16 saved_mode = hero_base->ground_type;
    u8 saved_flag = hero_base->ground_sound_class;
    FastMemZero16(&hero_base->ground_type, 16);
    hero_base->ground_sound_class = saved_flag;
    hero_base->ground_type = saved_mode;
    hero_base->wading = 0;
    hero_base->magnet_mode = 0;
    if (hero_base->tilt_disabled != 0)
        return;
    if (hero_base->grounded_frames != 0) {
        if (saved_mode == -1)
            return;
    } else {
        if (saved_mode == -1)
            return;
    }
    {
        if (saved_mode == GROUND_MAGNET) {
            Hero *hero = &g_hero;
            if (hero->grab_lockout == 0 && (hero->frames_off_ground == 0 || hero->ground_distance < 2.5f)) {
                hero->on_magnet_ground = 1;
                if (hero->vehicle_mode == HERO_AS_RATCHET && g_hero_mode_flag != 0)
                    hero->magnet_mode = 1;
            }
        }
        if (saved_mode == GROUND_SHALLOW_WATER) {
            Hero *hero = &g_hero;
            hero->in_water = 1;
            hero->water_depth = 0.2f;
            hero->water_surface_z = hero->ground_z + 0.2f;
        }
        if (saved_mode == GROUND_WATER) {
            float combo_time;
            Hero *hero = &g_hero;
            combo_time = hero->water_surface_z - hero->ground_z;
            hero->water_depth = combo_time;
            if (combo_time < 0.85f && combo_time > 0.25f)
                hero->wading = 1;
            hero = &g_hero;
            hero->in_water = 1;
        }
        if (saved_mode == GROUND_ICE) {
            Hero *hero = &g_hero;
            hero->on_ice_ground = 1;
        }
        if (saved_mode == GROUND_SLIPPERY) {
            Hero *hero = &g_hero;
            hero->on_slip_ground = 1;
        }
        if (saved_mode == GROUND_SLIPPERY_NO_LEDGE) {
            Hero *hero = &g_hero;
            hero->on_slip_ground = 1;
        }
    }
}
