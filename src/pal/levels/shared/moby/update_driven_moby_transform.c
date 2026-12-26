#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/render.h"


extern char *g_path_l05_entry_table, *g_feltzin_target_mobys;
typedef struct {
    char pad[0x7C];
    int timer, flag;
} DriverState;
extern DriverState g_feltzin_challenge_state;
extern char g_ship_l05_rumble_waves[];
extern float g_ship_moby_scale_factor __attribute__((sda));
extern float g_ship_forward_offset __attribute__((sda));
extern float g_ship_lift_offset_scale __attribute__((sda));
extern float g_ship_lean_spring_stiffness __attribute__((sda));
extern float g_ship_lean_spring_damping __attribute__((sda));
extern float g_cam_look_d_spring_length __attribute__((sda));
extern float direction[] SDATA(D_L05_001B1C00);
extern float math_step_spring_damper_clamped(float, float, float, float, float, void *);
extern float math_cosine_blend(float, float, float);
extern float math_wrap_angle_to_pi(float);
extern void math_build_axis_angle_quat(void *, void *, float);
extern int fast_dec_word_timer(void *);
extern void ResolveLinkedMobyMovementCollisions_pal(void *, void *);
extern void ship_update_aim_point(void *, void *);
extern void moby_sync_equipment_parts(void *);
extern void UpdateShipWeapons_pal(void *, void *);
extern void ship_update_target_lock_pal(void *);
extern void ship_draw_lock_on_reticle_pal(void);
extern void ship_draw_aim_crosshair(void);
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define H(p, o) (*(short *)((char *)(p) + (o)))

/* Updates the driven moby position and rebuilds its basis, including bank and roll. */
void UpdateDrivenMobyTransform_pal(char *obj)
{
    char old_pos[16] __attribute__((aligned(16)));
    char fwd_offset[16] __attribute__((aligned(16)));
    char up_offset[16] __attribute__((aligned(16)));
    char side_offset[16] __attribute__((aligned(16)));
    char look_dir[16] __attribute__((aligned(16)));
    char look_point[16] __attribute__((aligned(16)));
    char rotation[16] __attribute__((aligned(16)));
    char *input = P(obj, 0x70) + 0x50;
    Moby *moby = g_feltzin_target_mobys +
        (I(P(g_path_l05_entry_table + H(obj, 0x84) * 32, 0x1C), 0x20) << 8);
    char *state = P(moby, 0x68);
    float t, angle;
    float forward;

    qcopy(old_pos, moby->position);
    forward = g_ship_forward_offset;
    F(moby, 0x2C) = F(P(moby, 0x24), 0x24) * g_ship_moby_scale_factor;
    FastVecScale(fwd_offset, obj, forward);
    FastVecAdd(moby->position, obj + 0x30, fwd_offset);
    FastVecScale(up_offset, obj + 0x20, g_ship_lift_offset_scale);
    FastVecAdd(moby->position, moby->position, up_offset);
    t = -F(input, 0x68) / (F(input, 0x78) * 0.017453294f);
    if (t > 1.0f) t = 1.0f;
    else if (t < -1.0f) t = -1.0f;
    FastVecScale(side_offset, obj + 0x10, F(state, 0x250) * t);
    FastVecAdd(moby->position, moby->position, side_offset);
    t = F(input, 0x64) / (F(input, 0x74) * 0.017453294f);
    if (t < 0.0f) {
        t *= F(state, 0x24C);
        if (t < -1.0f) t = -1.0f;
    } else if (t > 1.0f) {
        t = 1.0f;
    }
    F(state, 0xC) = math_step_spring_damper_clamped(F(state, 0xC), t, g_ship_lean_spring_stiffness,
                                  g_ship_lean_spring_damping, 0.0f, state + 0x10);
    FastVecScale(up_offset, obj + 0x20, F(state, 0x254) * F(state, 0xC));
    FastVecAdd(moby->position, moby->position, up_offset);
    if (g_feltzin_challenge_state.flag) {
        if (!fast_dec_word_timer(&g_feltzin_challenge_state.timer)) {
            actuator_play_waves(g_ship_l05_rumble_waves);
        } else {
            g_feltzin_challenge_state.flag = 0;
            g_feltzin_challenge_state.timer = 6;
        }
    }
    ResolveLinkedMobyMovementCollisions_pal(obj, old_pos);
    ship_update_aim_point(obj, moby);
    FastVecSub(look_dir, state + 0x20, obj + 0x30);
    vec_scale_to_length(look_dir, look_dir, g_cam_look_d_spring_length);
    FastVecAdd(look_point, obj + 0x30, look_dir);
    FastVecSub(moby->rot_rows, look_point, moby->position);
    vec_scale_to_length(moby->rot_rows, moby->rot_rows, 1.0f);
    FastVecCross(moby->rot_rows[1], moby->rot_rows, obj + 0x20);
    vec_scale_to_length(moby->rot_rows[1], moby->rot_rows[1], 1.0f);
    FastVecCross(moby->rot_rows[2], moby->rot_rows[1], moby->rot_rows);
    I(moby, 0xCC) = 0;
    I(moby, 0xDC) = 0;
    I(moby, 0xEC) = 0;
    angle = (-F(input, 0x68) / (F(input, 0x78) * 0.017453294f)) *
            0.017453294f * F(state, 0x258);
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
    UpdateShipWeapons_pal(moby, obj);
    ship_update_target_lock_pal(moby);
    gfx_add_draw_callback_first(ship_draw_lock_on_reticle_pal, moby);
    gfx_add_draw_callback_third(ship_draw_aim_crosshair, moby);
}
