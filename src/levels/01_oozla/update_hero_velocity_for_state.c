#include "common.h"
#include "structs/hero.h"

typedef int DriveVector __attribute__((mode(TI)));
typedef struct PlayerDriveView {
    unsigned char pad0[0x20]; float basis[16];
    unsigned char pad60[0xF0 - 0x60]; DriveVector velocity;
    unsigned char pad100[0x160 - 0x100]; DriveVector pendingResult;
    float distance, planarDistance;
    unsigned char pad178[0x190 - 0x178]; DriveVector direction; float heading;
    unsigned char pad1A4[0x1B0 - 0x1A4]; float speed, targetSpeed; int frame;
    unsigned char pad1BC[0x348 - 0x1BC]; short request, contact;
    unsigned char pad34C[0x454 - 0x34C]; float recoverySpeed;
    unsigned char pad458[0x470 - 0x458]; DriveVector localDirection, targetDirection;
    float pad490, acceleration;
    unsigned char pad498[6]; unsigned char allowAction;
    unsigned char pad49F[0x4AE - 0x49F]; short actionFrame;
    unsigned char pad4B0[12]; float lateralSpeed, inputHeading, targetHeading;
    unsigned char pad4C8[12]; int transition; float inputSpeed, strafeSpeed;
    unsigned char pad4E0[16]; DriveVector jumpDirection;
    unsigned char pad500[0x20]; float recoveryRate; short special;
    unsigned char pad526[7]; unsigned char useCurrentSpeed;
    unsigned char pad52E[0xA60 - 0x52E]; DriveVector pending;
    unsigned char padA70[0x14]; float pendingDamping;
    unsigned char padA88[0xC38 - 0xA88]; float plane;
    unsigned char padC3C[0x1440 - 0xC3C]; DriveVector savedDirection;
    unsigned char pad1450[4]; short overrideDirection;
    unsigned char pad1456[2]; float savedHeading;
    unsigned char pad145C[0x2294 - 0x145C]; int state;
    unsigned char pad2298[4]; int mode;
    unsigned char pad22A0[0x22C3 - 0x22A0]; unsigned char axisMode;
    unsigned char pad22C4[0x24B8 - 0x22C4]; float animationSpeed;
} PlayerDriveView;
extern int g_hero_input_lock MACRO_ADDR;
extern float g_hero_l01_speed_threshold MACRO_ADDR;
/* The settings prefix ends at the observed direction vector. */
typedef struct DriveSettings {
    unsigned char pad0[0x158]; float heading;
    unsigned char pad15C[0x370 - 0x15C]; DriveVector direction;
} DriveSettings;
extern DriveSettings g_camera_l01_state;
extern void hero_build_move_impulse(float, float);
extern void hero_approach_speed(float, float);
extern void hero_steer_heading(int, float, float, float);
extern void hero_approach_velocity(float);
extern void cam_offset_point_by_side_direction(DriveVector *, DriveVector *, float);
extern void cam_set_view_space_height(DriveVector *, DriveVector *, float);
extern void cam_set_view_space_vector_length(void *, const void *, float);
extern float cam_get_view_space_vector_length(char *);
extern float ApproachValue(float *, float, float);
extern float FastVecDot(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern float FastCos(float);
extern float FastSin(float);
extern float FastDiffRots(float, float);
extern void FastVecAdd(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);

/* Update directional movement for the active player locomotion state. */
void UpdateHeroVelocityForState(void)
{
    union { DriveVector q; float f[4]; } local;
    float smoothed;
    float oldHeading;
    int state = g_hero.state.current;

    if (state == 10) {
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy((DriveVector *)g_hero.motion.momentum, (DriveVector *)g_hero.move_impulse);
        g_hero.ground_speed = g_hero.motion.flat_speed;
    } else if (state == 16) {
        float speed;
        Hero *hero = &g_hero;
        if (g_hero.state_timer > 54) {
            ApproachValue((float *)(&g_hero.jump_gravity), 0.0069444445f, 0.0019444445f);
        }
        if (g_hero.state_timer <= 54) speed = g_hero.long_jump_speed;
        else speed = 0.058333337f;
        hero->target_speed = speed;
        hero_approach_speed(0.012222223f, 0.0125f);
        cam_set_view_space_vector_length((DriveVector *)g_hero.motion.velocity, (DriveVector *)g_hero.motion.velocity, 0.0f);
        cam_offset_point_by_side_direction((DriveVector *)((DriveVector *)g_hero.motion.velocity), (DriveVector *)((DriveVector *)g_hero.motion.velocity), g_hero.ground_speed);
    } else if (state == 27) {
        if (g_hero.state_timer > 40) {
            hero_steer_heading(0, 0.04f, 0.2f, 0.250163913f);
            hero_approach_velocity(0.0055555557f);
        }
        if (13.0f <= g_hero.anim_frame && g_hero.anim_frame <= 30.0f) {
            if (27.0f < g_hero.anim_frame)
                ApproachValue((float *)(&g_hero.ledge_jump_speed), 0.0f, 0.0022222223f);
            else ApproachValue((float *)(&g_hero.ledge_jump_speed), 0.033333335f, 0.0022222223f);
        }
        local.f[0] = g_hero.ledge_jump_speed;
        local.f[1] = 0.0f;
        local.f[2] = FastVecDot((DriveVector *)g_hero.motion.velocity, &g_hero.rot_matrix[8]);
        matrix_mul_vec3((DriveVector *)g_hero.motion.velocity, &local, ((PlayerDriveView *)&g_hero));
    } else if (state == 11) {
        g_hero.motion.move_yaw = g_hero.takeoff_yaw;
        qcopy((DriveVector *)g_hero.motion.move_dir, (DriveVector *)g_hero.takeoff_forward);
        hero_steer_heading(0, 0.04f, 0.2f, 0.11635530f);
        if (g_hero.high_jump_dir != 3) g_hero.ground_speed = g_hero.air_target_speed;
        else g_hero.ground_speed = 0.0f;
        if (g_hero.high_jump_strafes != 0) {
            float rate = g_hero.stick_magnitude * 0.083333336f;
            if (rate < 0.033333335f) rate = 0.033333335f;
            ApproachValue((float *)(&g_hero.high_jump_drift_speed), rate, 0.010277778f);
            g_hero.ground_speed = g_hero.motion.flat_speed;
        } else {
            if (g_hero.past_jump_apex != 0 && g_hero.past_apex_frames <= 11)
                ApproachValue((float *)(&g_hero.high_jump_drift_speed), 0.0f, 0.0022222223f);
            else ApproachValue((float *)(&g_hero.high_jump_drift_speed), 0.07f, 0.0022222223f);
        }
        if (g_hero.gravity_mode == HERO_GRAVITY_WORLD_DOWN) {
            ((float *)(DriveVector *)g_hero.motion.velocity)[0] = FastCos(g_hero.high_jump_drift_yaw);
            ((float *)(DriveVector *)g_hero.motion.velocity)[0] *= g_hero.high_jump_drift_speed;
            ((float *)(DriveVector *)g_hero.motion.velocity)[1] = FastSin(g_hero.high_jump_drift_yaw);
            ((float *)(DriveVector *)g_hero.motion.velocity)[1] *= g_hero.high_jump_drift_speed;
        } else {
            cam_set_view_space_vector_length(&local, (DriveVector *)g_hero.high_jump_dir_vec, g_hero.high_jump_drift_speed);
            cam_set_view_space_height(&local.q, &local.q, 0.0f);
            cam_set_view_space_vector_length((DriveVector *)g_hero.motion.velocity, (DriveVector *)g_hero.motion.velocity, 0.0f);
            FastVecAdd((DriveVector *)g_hero.motion.velocity, (DriveVector *)g_hero.motion.velocity, &local);
        }
        if (g_hero.gravity_mode == HERO_GRAVITY_WORLD_DOWN && g_hero.high_jump_strafes == 0) {
            float angle = FastDiffRots(g_hero.takeoff_yaw, g_hero.high_jump_drift_yaw);
            float cosine = FastSin(angle);
            float amount = g_hero.air_target_speed * cosine;
            float component = FastCos(g_hero.takeoff_yaw);
            ((float *)(DriveVector *)g_hero.motion.velocity)[0] += component * amount;
            component = FastSin(g_hero.takeoff_yaw);
            ((float *)(DriveVector *)g_hero.motion.velocity)[1] += component * amount;
        }
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy((DriveVector *)g_hero.motion.momentum, (DriveVector *)g_hero.move_impulse);
    } else if (state == 17) {
        g_hero.motion.move_yaw = ((float *)(DriveVector *)g_hero.wall_jump_plane)[3];
        qcopy((DriveVector *)g_hero.motion.move_dir, (DriveVector *)g_hero.wall_jump_plane);
        if (g_hero.state_timer > 9) hero_steer_heading(-1, 0.042f, 0.2f, 0.19780402f);
        if (g_hero.state_timer > 8) {
            if (g_hero.magnet_mode == 0) {
                ((float *)(DriveVector *)g_hero.motion.velocity)[0] = FastCos(g_hero.motion.move_yaw);
                ((float *)(DriveVector *)g_hero.motion.velocity)[0] *= 0.08166667f;
                ((float *)(DriveVector *)g_hero.motion.velocity)[1] = FastSin(g_hero.motion.move_yaw);
                ((float *)(DriveVector *)g_hero.motion.velocity)[1] *= 0.08166667f;
            } else {
                cam_set_view_space_vector_length((DriveVector *)g_hero.motion.velocity, (DriveVector *)g_hero.motion.velocity, 0.0f);
                vec_scale_to_length(&local, (DriveVector *)g_hero.motion.move_dir, 0.08166667f);
                FastVecAdd((DriveVector *)g_hero.motion.velocity, (DriveVector *)g_hero.motion.velocity, &local);
            }
        }
        g_hero.ground_speed = g_hero.motion.flat_speed;
    } else if (state == 129 && g_hero_input_lock == 0) {
        hero_steer_heading(0, 0.04f, 0.2f, g_hero.air_turn_rate);
        g_hero.ground_speed = 0.0f;
    } else {
        oldHeading = g_hero.motion.move_yaw;
        qcopy(&local, (DriveVector *)g_hero.motion.move_dir);
        if (g_hero.locked_on != 0) {
            g_hero.motion.move_yaw = g_camera_l01_state.heading;
            qcopy((DriveVector *)g_hero.motion.move_dir, &g_camera_l01_state.direction);
        }
        hero_steer_heading(0, 0.04f, 0.2f, g_hero.air_turn_rate);
        if (g_hero.locked_on != 0) {
            g_hero.lock_yaw = oldHeading;
            qcopy((DriveVector *)g_hero.items[6].lock_dir, &local);
            g_hero.motion.move_yaw = oldHeading;
            qcopy((DriveVector *)g_hero.motion.move_dir, (DriveVector *)g_hero.items[6].lock_dir);
        }
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy((DriveVector *)g_hero.motion.momentum, (DriveVector *)g_hero.move_impulse);
        {
            float damping = 0.0055555557f;
            if (g_hero.target_speed < g_hero_l01_speed_threshold * 0.00333333365f) {
                if (g_hero.state.control_mode == HERO_MODE_FALL) {
                    float rate = g_hero.stickless_decel;
                    smoothed = cam_get_view_space_vector_length((char *)(DriveVector *)g_hero.motion.velocity);
                    ApproachValue(&smoothed, 0.0f, rate);
                    cam_set_view_space_vector_length((DriveVector *)g_hero.motion.velocity, (DriveVector *)g_hero.motion.velocity, smoothed);
                    return;
                }
                if (g_hero.on_no_walk_moby != 0) damping = 0.00305555575f;
                else if (g_hero.jump_blocked_ahead != 0) damping = 0.00055555557f;
                else damping = 0.0022222223f;
            }
            hero_approach_velocity(damping);
        }
    }
}
