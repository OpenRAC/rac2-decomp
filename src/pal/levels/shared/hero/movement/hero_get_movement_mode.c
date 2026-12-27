#include "common.h"
#include "enums/hero_state.h"
#include "structs/hero.h"
extern s32 g_spherical_world_l00 __attribute__((sda));
extern volatile u8 g_has_sheepinator[4] __attribute__((sda));
extern s32 D_L00_001A8FF4_1 __attribute__((sda));
/* resident mode predicate: returns 0, 1 or 2 from the resident state words */
s32 hero_get_movement_mode_pal(void) {
    s32 result = g_hero.magnet_mode;
    if (g_spherical_world_l00 != 0 && D_L00_001A8FF4_1 == 0) result = 2;
    if (D_L00_001A8FF4_1 != 0 || g_hero.state.current == 59 ||
        (g_hero.state.current == HERO_STATE_MAGNET_JUMP && g_hero.on_slip_ground == 0) ||
        g_hero.state.current == HERO_STATE_MAGNET_ATTACK || g_hero.ground_tilt_timer != 0 ||
        (g_hero.on_magnet_ground != 0 && g_has_sheepinator[3] != 0 &&
         g_hero.state.current == HERO_STATE_IDLE && g_hero.air_frames < 3)) result = 1;
    if (result == 1 && g_hero.on_slip_ground != 0) result = 0;
    return result;
}
