#include "common.h"
#include "enums/hero_state.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "structs/camera.h"

extern f32 ApproachValue(void *value, float target, float step);
extern float FastDiffRots(float, float);
extern float fast_subtract_rotations(float, float);

typedef union { int quad __attribute__((mode(TI))); struct { float x, y, z, w; } f; } HopVector;
typedef struct {
    HopVector field_0;
    unsigned char pad_10[0x10];
    HopVector field_20;
    unsigned char pad_30[0x68];
    float rot_z;
    unsigned char pad_9C[0x54];
    float vel_x;
    float vel_y;
    unsigned char pad_F8[0x68];
    HopVector field_160;
    unsigned char pad_170[0x4];
    float field_174;
    unsigned char pad_178[0x18];
    HopVector field_190;
    float facing_angle;
    float field_1A4;
    float field_1A8;
    unsigned char pad_1AC[0x4];
    float field_1B0;
    float field_1B4;
    int state_time;
    unsigned char pad_1BC[0x18c];
    short field_348;
    short field_34A;
    unsigned char pad_34C[0x108];
    float field_454;
    unsigned char pad_458[0x18];
    HopVector field_470;
    HopVector field_480;
    unsigned char pad_490[0x4];
    float field_494;
    unsigned char pad_498[0x6];
    unsigned char field_49E;
    unsigned char pad_49F[0xf];
    short field_4AE;
    unsigned char pad_4B0[0xc];
    float field_4BC;
    float field_4C0;
    float field_4C4;
    unsigned char pad_4C8[0xc];
    int field_4D4;
    float field_4D8;
    float field_4DC;
    unsigned char pad_4E0[0x10];
    HopVector field_4F0;
    unsigned char pad_500[0x20];
    float field_520;
    short field_524;
    unsigned char pad_526[0x7];
    unsigned char field_52D;
    unsigned char pad_52E[0x532];
    HopVector field_A60;
    unsigned char pad_A70[0x14];
    float field_A84;
    unsigned char pad_A88[0x1b0];
    float anim_time;
    unsigned char pad_C3C[0x804];
    HopVector field_1440;
    unsigned char pad_1450[0x4];
    short field_1454;
    unsigned char pad_1456[0x2];
    float field_1458;
    unsigned char pad_145C[0xe38];
    int state;
    unsigned char pad_2298[0x4];
    int field_229C;
    unsigned char pad_22A0[0x23];
    unsigned char field_22C3;
    unsigned char pad_22C4[0x1f4];
    float field_24B8;
} HopPlayer;
extern int g_spherical_world_l03[] __attribute__((sda));
extern float g_hero_camera_speed_params[] __attribute__((sda));
typedef struct {
    unsigned char pad_0[0x158];
    float angle;
    unsigned char pad_15C[0x214];
    HopVector basis;
} HopSavedState;
extern CameraSystem g_camera_l03;
#define HOP_SAVED (*(HopSavedState *)&D_L03_001B9840)
extern void hero_build_move_impulse(float, float);
extern void hero_approach_speed(float, float);
extern void cam_set_view_space_vector_length(float, void *, void *);
extern void cam_offset_point_by_side_direction(void *, void *, float);
extern void hero_steer_heading(float, float, float, int);
extern void hero_approach_velocity_pal(float);
extern void cam_set_view_space_height(float, void *, void *);
extern float math_approach_with_velocity(float *, float *, int, float, float, float, float);
extern void hero_start_pose_offset(float, float, float);
extern float cam_get_view_space_vector_length(void *);

/* Per-state airborne steering of the player: velocity, facing and speed targets. */
void hero_update_hop_velocity_pal(void) {
    HopVector move_vec;
    float step, scale;

    if (g_hero.state.current == HERO_STATE_PACK_JUMP) {
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy((HopVector *)g_hero.motion.momentum, (HopVector *)g_hero.move_impulse);
        g_hero.ground_speed = g_hero.motion.flat_speed;
        return;
    }

    if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP) {
        if (g_hero.state_timer > 0x2D)
            ApproachValue(&g_hero.jump_gravity, 0.010000001f, 0.0028000001f);
        if (g_hero.state_timer <= 0x2D)
            g_hero.target_speed = g_hero.long_jump_speed;
        else
            g_hero.target_speed = 0.07000001f;
        hero_approach_speed(0.0176f, 0.018000001f);
        cam_set_view_space_vector_length(0.0f, g_hero.motion.velocity, g_hero.motion.velocity);
        cam_offset_point_by_side_direction(g_hero.motion.velocity, g_hero.motion.velocity, g_hero.ground_speed);
        return;
    }

    if (g_hero.state.current == HERO_STATE_LEDGE_JUMP) {
        if (g_hero.state_timer > 0x21) {
            hero_steer_heading(0.057600003f, 0.28800002f, 0.30019668f, 0);
            hero_approach_velocity_pal(0.008f);
        }
        if (g_hero.anim_frame >= 13.0f && g_hero.anim_frame <= 30.0f) {
            if (g_hero.anim_frame > 27.0f)
                ApproachValue(&g_hero.ledge_jump_speed, 0.0f, 0.0032000002f);
            else
                ApproachValue(&g_hero.ledge_jump_speed, 0.040000003f, 0.0032000002f);
        }
        move_vec.f.x = g_hero.ledge_jump_speed;
        move_vec.f.y = 0.0f;
        move_vec.f.z = FastVecDot(g_hero.motion.velocity, (HopVector *)&g_hero.rot_matrix[8]);
        matrix_mul_vec3(g_hero.motion.velocity, &move_vec, (HopPlayer *)&g_hero);
        return;
    }

    if (g_hero.state.current == HERO_STATE_CLANK_LEDGE_JUMP) {
        if (g_hero.anim_frame >= 5.0f && g_hero.anim_frame <= 18.0f) {
            if (g_hero.anim_frame > 15.0f)
                ApproachValue(&g_hero.ledge_jump_speed, 0.0f, 0.0032000002f);
            else
                ApproachValue(&g_hero.ledge_jump_speed, 0.025000002f, 0.0032000002f);
        }
        move_vec.f.x = g_hero.ledge_jump_speed;
        move_vec.f.y = 0.0f;
        move_vec.f.z = FastVecDot(g_hero.motion.velocity, (HopVector *)&g_hero.rot_matrix[8]);
        matrix_mul_vec3(g_hero.motion.velocity, &move_vec, (HopPlayer *)&g_hero);
        return;
    }

    if (g_hero.state.current == HERO_STATE_HIGH_JUMP) {
        g_hero.motion.move_yaw = g_hero.takeoff_yaw;
        qcopy((HopVector *)g_hero.motion.move_dir, (HopVector *)g_hero.takeoff_forward);
        hero_steer_heading(0.057600003f, 0.28800002f, 0.13962635f, 0);
        if (g_hero.high_jump_dir != 3)
            g_hero.ground_speed = g_hero.air_target_speed;
        else
            g_hero.ground_speed = 0.0f;
        if (g_hero.high_jump_strafes) {
            step = g_hero.stick_magnitude * 0.10000001f;
            if (step < 0.040000003f)
                step = 0.040000003f;
            ApproachValue(&g_hero.high_jump_drift_speed, step, 0.014800001f);
            g_hero.ground_speed = g_hero.motion.flat_speed;
        } else {
            if (g_hero.past_jump_apex && g_hero.past_apex_frames <= 9)
                ApproachValue(&g_hero.high_jump_drift_speed, 0.0f, 0.0032000002f);
            else
                ApproachValue(&g_hero.high_jump_drift_speed, 0.084f, 0.0032000002f);
        }
        if (!g_hero.gravity_mode) {
            g_hero.motion.velocity[0] = FastCos(g_hero.high_jump_drift_yaw);
            g_hero.motion.velocity[0] *= g_hero.high_jump_drift_speed;
            g_hero.motion.velocity[1] = FastSin(g_hero.high_jump_drift_yaw);
            g_hero.motion.velocity[1] *= g_hero.high_jump_drift_speed;
        } else {
            cam_set_view_space_vector_length(g_hero.high_jump_drift_speed, &move_vec, (HopVector *)g_hero.high_jump_dir_vec);
            cam_set_view_space_height(0.0f, &move_vec, &move_vec);
            cam_set_view_space_vector_length(0.0f, g_hero.motion.velocity, g_hero.motion.velocity);
            FastVecAdd(g_hero.motion.velocity, g_hero.motion.velocity, &move_vec);
        }
        if (!g_hero.gravity_mode && !g_hero.high_jump_strafes) {
            scale = g_hero.air_target_speed * FastSin(FastDiffRots(g_hero.takeoff_yaw, g_hero.high_jump_drift_yaw));
            g_hero.motion.velocity[0] += FastCos(g_hero.takeoff_yaw) * scale;
            g_hero.motion.velocity[1] += FastSin(g_hero.takeoff_yaw) * scale;
        }
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy((HopVector *)g_hero.motion.momentum, (HopVector *)g_hero.move_impulse);
        return;
    }

    if (g_hero.state.current == HERO_STATE_WALL_JUMP) {
        g_hero.motion.move_yaw = g_hero.wall_jump_plane[3];
        qcopy((HopVector *)g_hero.motion.move_dir, (HopVector *)g_hero.wall_jump_plane);
        if (g_hero.state_timer > 7)
            hero_steer_heading(0.060480002f, 0.28800002f, 0.23736483f, -1);
        if (g_hero.state_timer > 6) {
            if (!g_hero.magnet_mode) {
                g_hero.motion.velocity[0] = FastCos(g_hero.motion.move_yaw) * 0.09800001f;
                g_hero.motion.velocity[1] = FastSin(g_hero.motion.move_yaw) * 0.09800001f;
            } else {
                cam_set_view_space_vector_length(0.0f, g_hero.motion.velocity, g_hero.motion.velocity);
                vec_scale_to_length(&move_vec, (HopVector *)g_hero.motion.move_dir, 0.09800001f);
                FastVecAdd(g_hero.motion.velocity, g_hero.motion.velocity, &move_vec);
            }
        }
        g_hero.ground_speed = g_hero.motion.flat_speed;
        return;
    }

    if (g_hero.state.current == HERO_STATE_BOUNCE_JUMP && !g_spherical_world_l03[0]) {
        hero_steer_heading(0.057600003f, 0.28800002f, g_hero.air_turn_rate, 0);
        g_hero.ground_speed = 0.0f;
        return;
    }

    if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) {
        float angle = g_hero.motion.rot[2];
        float delta;

        g_hero.motion.yaw_error = math_approach_with_velocity(&angle, &g_hero.motion.yaw_rate, 0, g_hero.motion.move_yaw,
                                             0.02592f, 0.28800002f, 0.14660768f);
        delta = fast_subtract_rotations(angle, g_hero.motion.rot[2]);
        hero_start_pose_offset(0.0f, 0.0f, delta);
    } else {
        float old_angle = g_hero.motion.move_yaw;

        qcopy(&move_vec, (HopVector *)g_hero.motion.move_dir);
        if (g_hero.locked_on) {
            g_hero.motion.move_yaw = HOP_SAVED.angle;
            qcopy((HopVector *)g_hero.motion.move_dir, &HOP_SAVED.basis);
        }
        hero_steer_heading(0.057600003f, 0.28800002f, g_hero.air_turn_rate, 0);
        if (g_hero.locked_on) {
            g_hero.lock_yaw = old_angle;
            qcopy((HopVector *)g_hero.lock_dir, &move_vec);
            g_hero.motion.move_yaw = old_angle;
            qcopy((HopVector *)g_hero.motion.move_dir, (HopVector *)g_hero.lock_dir);
        }
    }

    hero_build_move_impulse(0.7f, 0.0f);
    qcopy((HopVector *)g_hero.motion.momentum, (HopVector *)g_hero.move_impulse);

    step = 0.008f;
    if (g_hero.target_speed < g_hero_camera_speed_params[0] * 0.004f) {
        if (g_hero.state.control_mode == 2) {
            float brake = g_hero.stickless_decel;
            float angle = cam_get_view_space_vector_length(g_hero.motion.velocity);

            ApproachValue(&angle, 0.0f, brake);
            cam_set_view_space_vector_length(angle, g_hero.motion.velocity, g_hero.motion.velocity);
            return;
        }
        if (g_hero.on_no_walk_moby)
            step = 0.0044f;
        else
            step = g_hero.jump_blocked_ahead ? 0.00080000004f : 0.0032000002f;
    }

    hero_approach_velocity_pal(step);
}
