#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SiberiusPlatformVars {
    /* 0x00 */ u8 pad_00[0x88];
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ u8 pad_8C[0x50];
    /* 0xDC */ s32 unk_DC;
    /* 0xE0 */ s32 unk_E0;
} SiberiusPlatformVars;

extern void moby_set_state(u8 *, int, int);
extern float g_platform_scale_factor __attribute__((sda));
extern float g_platform_motion_param __attribute__((sda));
extern float g_platform_height_tolerance __attribute__((sda));
extern float g_platform_motion_param_b __attribute__((sda));
extern int g_frame_l07_counter __attribute__((sda));
extern int g_platform_wave_param_a __attribute__((sda));
extern int g_platform_wave_param_b;
extern void pushable_moby_update_pal(u8 *, float, u8 *, float, float, int);
extern void lift_keep_height_pal(u8 *);
extern float IntToFloat(int);
extern int PulseColor(int, int, float);
extern void FastVecSub(void *, void *, void *);
extern void mat_combine_and_store(void *, void *, void *, void *);

/* Updates the moving platform: starts it up, moves it along its path and makes it pulse in colour (PAL: 50 Hz timings). */
void platform_update_pal(Moby *moby)
{
    float old_position[4], old_rotation[4], delta[4];
    SiberiusPlatformVars *vars = moby->pvars;
    float phase;
    qcopy(old_position, moby->position);
    qcopy(old_rotation, moby->rot);
    moby->scale = moby->pclass->scale * g_platform_scale_factor;
    switch (moby->state) {
    case 0:
        moby->flags |= MOBY_IS_TARGET;
        vars->unk_88 = 9.0f;
        vars->unk_DC |= 1;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        pushable_moby_update_pal(moby, g_platform_motion_param, (u8 *)vars + 0x50, g_platform_height_tolerance, g_platform_motion_param_b, vars->unk_E0);
        lift_keep_height_pal(moby);
        break;
    }
    if (moby->in_view) {
        phase = IntToFloat(g_frame_l07_counter % 50);
        { float period = IntToFloat(50);
        phase *= 6.2831855f;
        phase /= period; }
        moby->glow_color = PulseColor(g_platform_wave_param_a, g_platform_wave_param_b, phase - 3.1415927f);
    }
    FastVecSub(delta, moby->position, old_position);
    mat_combine_and_store((u8 *)vars + 0xA0, delta, old_rotation, moby->rot);
}
