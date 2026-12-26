#include "common.h"
#include "pvars/flying_vehicle.h"
#include "structs/moby.h"
#include "structs/hero.h"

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
    FlyingVehicleVars *vars = moby->pvars;

    qcopy(moby->position, vars->start_position);
    memset(input, 0, 12);
    scale = 1.0f;
    active = 0;
    if (g_hero.ground_moby == moby && g_hero.grounded_frames) {
        active = 1;
        if (g_hero.grounded_frames == 1) {
            scale = g_hover_motion_scale;
            vars->roll_speed = 0;
            vars->pitch_speed = 0;
            vars->height_speed = 0;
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
        math_step_value_toward_target(((char *)&vars->roll) + i * 4, ((char *)&vars->roll_speed) + i * 4, desired[i], rate[i], base[i], 0.1f);
    }
    base[2] = g_hover_base_z_speed[0] * 0.00027777778f;
    rate[2] = base[2] * scale;
    desired[2] = active ? g_hover_desired_z_speed[0] : 0;
    math_step_value_toward_target(&vars->height, &vars->height_speed, desired[2], rate[2], base[2], 0.1f);
    moby->rot[0] = vars->roll;
    moby->rot[1] = vars->pitch;
    *(float *)((u8 *)moby + 0x18) += vars->height;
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
