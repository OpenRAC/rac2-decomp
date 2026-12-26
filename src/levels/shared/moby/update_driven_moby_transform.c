#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "globals/feltzin_challenge_state.h"

extern char *g_path_l05_entry_table, *g_feltzin_target_mobys;
extern FeltzinChallengeState g_feltzin_challenge_state;
extern char g_ship_l05_rumble_waves[];
extern float g_ship_moby_scale_factor __attribute__((sda));
extern float g_ship_forward_offset __attribute__((sda));
extern float g_ship_lift_offset_scale __attribute__((sda));
extern float g_ship_lean_spring_stiffness __attribute__((sda));
extern float g_ship_lean_spring_damping __attribute__((sda));
extern float g_cam_look_d_spring_length __attribute__((sda));
/* The direction has an unknown complete extent; only its GP address is needed. */
extern float direction[] SDATA(D_L05_001B1C00);

extern float math_step_spring_damper_clamped(void *, float, float, float, float, float);
extern float math_cosine_blend(float, float, float);
extern float math_wrap_angle_to_pi(float);
extern void math_build_axis_angle_quat(void *, void *, float);
extern int fast_dec_word_timer(void *);
extern void ResolveLinkedMobyMovementCollisions(void *, void *);
extern void ship_update_aim_point(void *, void *);
extern void moby_sync_equipment_parts(void *);
extern void UpdateShipWeapons(void *, void *);
extern void ship_update_target_lock(void *);
extern void ship_draw_lock_on_reticle(void);
extern void ship_draw_aim_crosshair(void);

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define H(p, o) (*(short *)((char *)(p) + (o)))

/* Updates the driven moby position and rebuilds its basis, including bank and roll. */
void UpdateDrivenMobyTransform(char *obj)
{
    char old_pos[16] __attribute__((aligned(16)));
    char forward_offset[16] __attribute__((aligned(16)));
    char lift_offset[16] __attribute__((aligned(16)));
    char side_offset[16] __attribute__((aligned(16)));
    char spring_offset[16] __attribute__((aligned(16)));
    char smoothed_pos[16] __attribute__((aligned(16)));
    char rotation[16] __attribute__((aligned(16)));
    char *input = P(obj, 0x70) + 0x50;
    Moby *moby = g_feltzin_target_mobys +
        (I(P(g_path_l05_entry_table + H(obj, 0x84) * 32, 0x1C), 0x20) << 8);
    char *state = moby->pvars;
    float lean_fraction, angle;
    float forward;

    qcopy(old_pos, moby->position);
    forward = g_ship_forward_offset;
    moby->scale = F(moby->pclass, 0x24) * g_ship_moby_scale_factor;
    FastVecScale(forward_offset, obj, forward);
    FastVecAdd(moby->position, obj + 0x30, forward_offset);
    FastVecScale(lift_offset, obj + 0x20, g_ship_lift_offset_scale);
    FastVecAdd(moby->position, moby->position, lift_offset);
    lean_fraction = -F(input, 0x68) / (F(input, 0x78) * DEG(1));
    if (lean_fraction > 1.0f) lean_fraction = 1.0f;
    else if (lean_fraction < -1.0f) lean_fraction = -1.0f;
    FastVecScale(side_offset, obj + 0x10, F(state, 0x250) * lean_fraction);
    FastVecAdd(moby->position, moby->position, side_offset);
    lean_fraction = F(input, 0x64) / (F(input, 0x74) * DEG(1));
    if (lean_fraction < 0.0f) {
        lean_fraction *= F(state, 0x24C);
        if (lean_fraction < -1.0f) lean_fraction = -1.0f;
    } else if (lean_fraction > 1.0f) {
        lean_fraction = 1.0f;
    }
    F(state, 0xC) = math_step_spring_damper_clamped(state + 0x10, F(state, 0xC), lean_fraction, g_ship_lean_spring_stiffness, g_ship_lean_spring_damping, 0.0f);
    FastVecScale(lift_offset, obj + 0x20, F(state, 0x254) * F(state, 0xC));
    FastVecAdd(moby->position, moby->position, lift_offset);
    if (g_feltzin_challenge_state.flag) {
        if (!fast_dec_word_timer(&g_feltzin_challenge_state.timer)) {
            actuator_play_waves(g_ship_l05_rumble_waves);
        } else {
            g_feltzin_challenge_state.flag = 0;
            g_feltzin_challenge_state.timer = 7;
        }
    }
    ResolveLinkedMobyMovementCollisions(obj, old_pos);
    ship_update_aim_point(obj, moby);
    FastVecSub(spring_offset, state + 0x20, obj + 0x30);
    vec_scale_to_length(spring_offset, spring_offset, g_cam_look_d_spring_length);
    FastVecAdd(smoothed_pos, obj + 0x30, spring_offset);
    FastVecSub(moby->rot_rows, smoothed_pos, moby->position);
    vec_scale_to_length(moby->rot_rows, moby->rot_rows, 1.0f);
    FastVecCross(moby->rot_rows[1], moby->rot_rows, obj + 0x20);
    vec_scale_to_length(moby->rot_rows[1], moby->rot_rows[1], 1.0f);
    FastVecCross(moby->rot_rows[2], moby->rot_rows[1], moby->rot_rows);
    moby->rot_rows[0][3] = 0;
    moby->rot_rows[1][3] = 0;
    moby->rot_rows[2][3] = 0;
    angle = (-F(input, 0x68) / (F(input, 0x78) * DEG(1))) *
            DEG(1) * F(state, 0x258);
    {
        char *turn = P(obj, 0x70) + 0xD4;
        if (H(turn, 4)) {
            float wave = IntToFloat(H(turn, 6));
            wave = math_cosine_blend(1.0f, 0.0f, wave * F(turn, 8));
            wave = math_wrap_angle_to_pi(wave * 12.566371f);
            if (H(turn, 4) == -1) wave = -wave;
            angle = FastAddRotations(angle, wave);
        }
    }
    if (math_fabs(angle) > 0.00001f) {
        math_build_axis_angle_quat(rotation, moby->rot_rows, angle);
        vec_rotate_by_quaternion(moby->rot_rows[1], moby->rot_rows[1], rotation);
        vec_rotate_by_quaternion(moby->rot_rows[2], moby->rot_rows[2], rotation);
    }
    FastVecScale(rotation, direction, 0.05f);
    matrix_mul_vec3(rotation, rotation, moby->rot_rows);
    FastVecAdd(moby->position, moby->position, rotation);
    moby_sync_equipment_parts(moby);
    UpdateShipWeapons(moby, obj);
    ship_update_target_lock(moby);
    gfx_add_draw_callback_first(ship_draw_lock_on_reticle, moby);
    gfx_add_draw_callback_third(ship_draw_aim_crosshair, moby);
}
