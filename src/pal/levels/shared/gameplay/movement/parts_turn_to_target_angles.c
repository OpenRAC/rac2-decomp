#include "common.h"
#include "game/moby.h"

#include "pvars/returning_waypoint_mover.h"
#include "structs/moby.h"
extern f32 g_part_pitch_speed __attribute__((sda));
extern f32 g_part_pitch_limit __attribute__((sda));
extern f32 g_part_yaw_speed __attribute__((sda));
extern f32 g_part_yaw_limit_min __attribute__((sda));
extern f32 g_part_yaw_limit_max __attribute__((sda));

/* Drives the two angle pairs of the state, in degrees converted to radians. */
void parts_turn_to_target_angles_pal(Moby *moby)
{
    ReturningWaypointMoverVars *vars = moby->pvars;

    moby_bob(moby, (f32 *)(&vars->wobble_phase), (f32 *)(&vars->wobble_turn), g_part_pitch_speed,
                g_part_pitch_limit * 0.0003490659f, -1.0f);
    moby_wobble(moby, (f32 *)(&vars->bob_phase), (f32 *)(&vars->bob_offset), g_part_yaw_speed,
                g_part_yaw_limit_min * 0.0003490659f, g_part_yaw_limit_max * 0.0003490659f);
}
