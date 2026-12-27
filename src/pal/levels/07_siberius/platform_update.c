#include "common.h"
#include "units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/hero.h"

#include "pvars/simple_platform.h"
#include "structs/moby.h"

extern float g_platform_scale_factor __attribute__((sda));
extern float g_platform_motion_param __attribute__((sda));
extern float g_platform_height_tolerance __attribute__((sda));
extern float g_platform_motion_param_b __attribute__((sda));
extern int g_level_frame_count_l07 __attribute__((sda));
extern int g_platform_wave_param_a __attribute__((sda));
extern int g_platform_wave_param_b;
extern void pushable_moby_update_pal(u8 *, float, u8 *, float, float, int);
extern void lift_keep_height_pal(u8 *);

/* Updates the moving platform: starts it up, moves it along its path and makes it pulse in colour (PAL: 50 Hz timings). */
void platform_update_pal(Moby *moby)
{
    float pos[4], old[4], delta[4];
    SimplePlatformVars *vars = moby->pvars;
    float phase;
    qcopy(pos, moby->position);
    qcopy(old, moby->rot);
    moby->scale = moby->pclass->scale * g_platform_scale_factor;
    switch (moby->state) {
    case 0:
        moby->flags |= MOBY_IS_TARGET;
        vars->push.use_distance = 9.0f;
        vars->ride.flags |= 1;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        pushable_moby_update_pal(moby, g_platform_motion_param, (u8 *)vars + 0x50, g_platform_height_tolerance, g_platform_motion_param_b, vars->extent);
        lift_keep_height_pal(moby);
        break;
    }
    if (moby->in_view) {
        phase = IntToFloat(g_level_frame_count_l07 % 50);
        { float period = IntToFloat(50);
        phase *= (2 * PI);
        phase /= period; }
        moby->glow_color = PulseColor(g_platform_wave_param_a, g_platform_wave_param_b, phase - PI);
    }
    FastVecSub(delta, moby->position, pos);
    moby_ride_from_poses(&vars->ride, delta, old, moby->rot);
}
