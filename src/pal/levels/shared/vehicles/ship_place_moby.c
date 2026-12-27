#include "common.h"
#include "structs/ship_flight.h"
#include "pvars/hero_ship.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/vehicles.h"
#include "game/particles.h"
#include "structs/space_mission.h"

extern CameraDef *g_camera_defs_l05;
extern Moby *g_moby_pool_start_l05;
extern SpaceMissionState g_space_mission_state_l05;
extern char g_ship_rumble_waves_l05[];
extern float g_ship_moby_scale_factor __attribute__((sda));
extern float g_ship_forward_offset __attribute__((sda));
extern float g_ship_lift_offset_scale __attribute__((sda));
extern float g_ship_lean_spring_stiffness __attribute__((sda));
extern float g_ship_lean_spring_damping __attribute__((sda));
extern float g_ship_aim_spring_length __attribute__((sda));
extern float direction[] SDATA(D_L05_001B1C00);
extern float math_step_spring_damper_clamped(float, float, float, float, float, void *);
extern float math_cosine_blend(float, float, float);
extern float math_wrap_angle_to_pi(float);
extern void math_build_axis_angle_quat(void *, void *, float);
extern int fast_dec_word_timer(void *);
extern void ResolveLinkedMobyMovementCollisions_pal(void *, void *);
extern void ship_update_weapons_pal(void *, void *);
extern void ship_update_target_lock_pal(void *);
extern void ship_draw_lock_on_reticle_pal(void);
extern void ship_draw_aim_crosshair(void);

/* Updates the driven moby position and rebuilds its basis, including bank and roll. */
void ship_place_moby_pal(Camera *obj)
{
    float old_pos[4] __attribute__((aligned(16)));
    float forward_offset[4] __attribute__((aligned(16)));
    float lift_offset[4] __attribute__((aligned(16)));
    float side_offset[4] __attribute__((aligned(16)));
    float spring_offset[4] __attribute__((aligned(16)));
    float smoothed_pos[4] __attribute__((aligned(16)));
    float rotation[4] __attribute__((aligned(16)));
    ShipSteering *input = &((ShipCamState *)obj->state_buf)->steering;
    Moby *moby = &g_moby_pool_start_l05[((ShipCameraInfo *)g_camera_defs_l05[obj->def_index].info)->ship_moby];
    HeroShipVars *state = moby->pvars;
    float lean_fraction, angle;
    float forward;

    qcopy(old_pos, moby->position);
    forward = g_ship_forward_offset;
    moby->scale = moby->pclass->scale * g_ship_moby_scale_factor;
    FastVecScale(forward_offset, obj, forward);
    FastVecAdd(moby->position, obj->pos, forward_offset);
    FastVecScale(lift_offset, obj->basis[2], g_ship_lift_offset_scale);
    FastVecAdd(moby->position, moby->position, lift_offset);
    lean_fraction = -input->angles[2] / (input->limits[2] * DEG(1));
    if (lean_fraction > 1.0f) lean_fraction = 1.0f;
    else if (lean_fraction < -1.0f) lean_fraction = -1.0f;
    FastVecScale(side_offset, obj->basis[1], state->side_offset * lean_fraction);
    FastVecAdd(moby->position, moby->position, side_offset);
    lean_fraction = input->angles[1] / (input->limits[1] * DEG(1));
    if (lean_fraction < 0.0f) {
        lean_fraction *= state->lean_down_scale;
        if (lean_fraction < -1.0f) lean_fraction = -1.0f;
    } else if (lean_fraction > 1.0f) {
        lean_fraction = 1.0f;
    }
    state->lean = math_step_spring_damper_clamped(state->lean, lean_fraction, g_ship_lean_spring_stiffness,
                                  g_ship_lean_spring_damping, 0.0f, &state->lean_speed);
    FastVecScale(lift_offset, obj->basis[2], state->up_offset * state->lean);
    FastVecAdd(moby->position, moby->position, lift_offset);
    if (g_space_mission_state_l05.was_hit) {
        if (!fast_dec_word_timer(&g_space_mission_state_l05.rumble_delay)) {
            actuator_play_waves(g_ship_rumble_waves_l05);
        } else {
            g_space_mission_state_l05.was_hit = 0;
            g_space_mission_state_l05.rumble_delay = 6;
        }
    }
    ResolveLinkedMobyMovementCollisions_pal(obj, old_pos);
    ship_update_aim_point(obj, moby);
    FastVecSub(spring_offset, state->aim_point, obj->pos);
    vec_scale_to_length(spring_offset, spring_offset, g_ship_aim_spring_length);
    FastVecAdd(smoothed_pos, obj->pos, spring_offset);
    FastVecSub(moby->rot_rows, smoothed_pos, moby->position);
    vec_scale_to_length(moby->rot_rows, moby->rot_rows, 1.0f);
    FastVecCross(moby->rot_rows[1], moby->rot_rows, obj->basis[2]);
    vec_scale_to_length(moby->rot_rows[1], moby->rot_rows[1], 1.0f);
    FastVecCross(moby->rot_rows[2], moby->rot_rows[1], moby->rot_rows);
    moby->rot_rows[0][3] = 0;
    moby->rot_rows[1][3] = 0;
    moby->rot_rows[2][3] = 0;
    angle = (-input->angles[2] / (input->limits[2] * DEG(1))) *
            DEG(1) * state->bank_scale;
    {
        ShipRoll *roll = &((ShipCamState *)obj->state_buf)->roll;
        if (roll->direction) {
            float wave = IntToFloat(roll->frames);
            wave = math_cosine_blend(1.0f, 0.0f, wave * roll->rate);
            wave = math_wrap_angle_to_pi(wave * 12.566371f);
            if (roll->direction == -1) wave = -wave;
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
    ship_place_pieces(moby);
    ship_update_weapons_pal(moby, obj);
    ship_update_target_lock_pal(moby);
    gfx_add_draw_callback_first(ship_draw_lock_on_reticle_pal, moby);
    gfx_add_draw_callback_third(ship_draw_aim_crosshair, moby);
}
