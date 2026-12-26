#include "common.h"
#include "pvars/simple_platform.h"
#include "structs/moby.h"

extern void func_3109C8(u8 *, int, int);

extern float g_platform_scale_factor __attribute__((sda));
extern float g_platform_motion_param __attribute__((sda));
extern float g_platform_height_tolerance __attribute__((sda));
extern float g_platform_motion_param_b __attribute__((sda));
extern int g_frame_l07_counter __attribute__((sda));
extern int g_platform_wave_param_a __attribute__((sda));
extern int g_platform_wave_param_b;
extern void func_31B828(u8 *, float, u8 *, float, float, int);
extern void lift_keep_height(u8 *);
extern float func_2E5460(int);
extern int func_31C970(int, int, float);
extern void func_2E4340(void *, void *, void *);
extern void func_317618(void *, void *, void *, void *);

/* Updates the moving platform: starts it up, moves it along its path and makes it pulse in colour. */
void platform_update(Moby *moby)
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
        vars->unk_088 = 9.0f;
        vars->unk_0DC |= 1;
        func_3109C8(moby, 1, -1);
        break;
    case 1:
        func_31B828(moby, g_platform_motion_param, (u8 *)vars + 0x50, g_platform_height_tolerance, g_platform_motion_param_b, vars->extent);
        lift_keep_height(moby);
        break;
    }
    if (moby->in_view) {
        phase = func_2E5460(g_frame_l07_counter % 60);
        { float period = func_2E5460(60);
        phase *= 6.2831855f;
        phase /= period; }
        moby->glow_color = func_31C970(g_platform_wave_param_a, g_platform_wave_param_b, phase - 3.1415927f);
    }
    func_2E4340(delta, moby->position, pos);
    func_317618((u8 *)vars + 0xA0, delta, old, moby->rot);
}
