#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct HoveringObjectVars {
    /* 0x00 */ u8 pad_00[0x1A8];
    /* 0x1A8 */ f32 angle_1A8;
    /* 0x1AC */ f32 angle_1AC;
    /* 0x1B0 */ f32 unk_1B0[4];
    /* 0x1C0 */ f32 angle_1C0;
    /* 0x1C4 */ f32 unk_1C4;
    /* 0x1C8 */ f32 unk_1C8;
    /* 0x1CC */ f32 unk_1CC;
    /* 0x1D0 */ s32 unk_1D0;
    /* 0x1D4 */ s32 unk_1D4;
    /* 0x1D8 */ s32 unk_1D8;
} HoveringObjectVars;

typedef union {
    char b[0x400];
    int i[0x100];
    char *ptr[0x100];
} Player;

extern void *memset(void *, int, int);
extern float math_fabs(float);
extern void FastVecSub(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern float FastSin(float);
extern void matrix_from_basis_rows(void *, void *);
extern float FastAddRotations(float, float);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern float g_hover_phase_rate_a __attribute__((sda));
extern float g_hover_phase_rate_b[] __attribute__((sda));
extern float g_hover_phase_rate_c[] __attribute__((sda));
extern float g_hover_sway_amp_x __attribute__((sda));
extern float g_hover_sway_amp_y[] __attribute__((sda));
extern float g_hover_bob_amp_z[] __attribute__((sda));
extern float g_hover_input_speed_scale[2] __attribute__((sda));
extern float g_hover_desired_z_speed[] __attribute__((sda));
extern float g_hover_base_speed_scale[2] __attribute__((sda));
extern float g_hover_base_z_speed[] __attribute__((sda));
extern float g_hover_motion_scale __attribute__((sda));

/* Moves a hovering object. When the player is using it, it steers by the player's input, and it always adds a gentle bobbing and swaying. */
void hovering_object_update_motion(Moby *moby)
{
    float rate[4], base[4], desired[4], input[4], matrix[16], delta[4];
    float scale, angle;
    int active, i;
    HoveringObjectVars *vars = moby->pvars;

    qcopy(moby->position, vars->unk_1B0);
    memset(input, 0, 12);
    scale = 1.0f;
    active = 0;
    if (g_hero.ground_moby == moby && g_hero.grounded_frames) {
        active = 1;
        if (g_hero.grounded_frames == 1) {
            scale = g_hover_motion_scale;
            vars->unk_1D0 = 0;
            vars->unk_1D4 = 0;
            vars->unk_1D8 = 0;
        }
        matrix_from_basis_rows(matrix, moby->rot_rows);
        FastVecSub(delta, ((Player *)&g_hero)->b + 0x80, moby->position);
        matrix_mul_vec3(delta, delta, matrix);
        input[0] += -delta[1] * 0.333f;
        input[1] += delta[0] * 1.5f;
    }
    for (i = 0; i < 2; i++) {
        base[i] = g_hover_base_speed_scale[i] * ((math_fabs(input[i]) + 1.0f) * 0.00027777778f);
        rate[i] = base[i] * scale;
        desired[i] = active ? g_hover_input_speed_scale[i] * input[i] : 0;
        math_step_value_toward_target((char *)vars + 0x1c4 + i * 4, (char *)vars + 0x1d0 + i * 4, desired[i], rate[i], base[i], 0.1f);
    }
    base[2] = g_hover_base_z_speed[0] * 0.00027777778f;
    rate[2] = base[2] * scale;
    desired[2] = active ? g_hover_desired_z_speed[0] : 0;
    math_step_value_toward_target(&vars->unk_1CC, &vars->unk_1D8, desired[2], rate[2], base[2], 0.1f);
    moby->rot[0] = vars->unk_1C4;
    moby->rot[1] = vars->unk_1C8;
    *(float *)((u8 *)moby + 0x18) += vars->unk_1CC;
    angle = FastAddRotations(vars->angle_1A8, g_hover_phase_rate_a * 0.0002908882452175021f);
    vars->angle_1A8 = angle;
    moby->rot[0] += g_hover_sway_amp_x * (FastSin(angle) * 0.017453294f);
    angle = FastAddRotations(vars->angle_1AC, g_hover_phase_rate_b[0] * 0.0002908882452175021f);
    vars->angle_1AC = angle;
    moby->rot[1] += g_hover_sway_amp_y[0] * (FastSin(angle) * 0.017453294f);
    angle = FastAddRotations(vars->angle_1C0, g_hover_phase_rate_c[0] * 0.0002908882452175021f);
    vars->angle_1C0 = angle;
    moby->position[2] += g_hover_bob_amp_z[0] * FastSin(angle);
}
