#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/space_ship.h"
#include "vector_math.h"

extern float g_space_ship_threshold __attribute__((sda));
extern float g_ship_align_turn_threshold __attribute__((sda));

/* Says whether the ship is lined up well enough with its target to carry on. */
s32 space_ship_is_aligned_with_target_pal(Moby *moby) {
    SpaceShipVars *vars = moby->pvars;
    f32 angle_error;
    if (vars->flt < g_space_ship_threshold) return 1;
    angle_error = math_fabs(vars->hero_center_distance - vars->center_distance);
    if (g_hero.air_frames < 0x9) return 0;
    if (vars->range < g_space_ship_threshold) {
        if (angle_error < g_ship_align_turn_threshold) return 1;
    }
    return 0;
}
