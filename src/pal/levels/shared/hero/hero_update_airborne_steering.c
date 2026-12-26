#include "common.h"
#include "pal_units.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "structs/camera.h"

/* hero_update_airborne_steering_pal, the PAL copy of hero_update_airborne_steering: the same C, where speeds become x6/5,
   accelerations x36/25 and frame counts x5/6 for 50 Hz. */

extern int g_hero_height_zone_active MACRO_ADDR;
extern float g_hero_airborne_speed_limit MACRO_ADDR;
extern CameraSystem g_camera_l00_state;
typedef struct {
    unsigned char pad0[0x20];
    Vec4 field20;
    unsigned char pad30[0x68];
    float yaw;
    unsigned char pad9C[0x54];
    Vec4 velocity;
    unsigned char pad100[0x60];
    Vec4 momentum;
    unsigned char pad170[0x4];
    float flat_speed;
    unsigned char pad178[0x18];
    Vec4 move_dir;
    float move_yaw;
    float yaw_rate;
    float yaw_error;
    unsigned char pad1AC[0x4];
    float target_speed;
    float ground_speed;
    int state_timer;
    unsigned char pad1BC[0x164];
    float field320;
    unsigned char pad324[0x24];
    short field348;
    short field34A;
    unsigned char pad34C[0x108];
    float field454;
    unsigned char pad458[0x18];
    Vec4 field470;
    Vec4 field480;
    unsigned char pad490[0x4];
    float field494;
    unsigned char pad498[0x6];
    unsigned char field49E;
    unsigned char pad49F[0xF];
    short field4AE;
    unsigned char pad4B0[0xC];
    float ledge_jump_speed;
    float high_jump_drift_yaw;
    float takeoff_yaw;
    unsigned char pad4C8[0xC];
    int field4D4;
    float air_target_speed;
    float high_jump_drift_speed;
    unsigned char pad4E0[0x10];
    Vec4 field4F0;
    unsigned char pad500[0x20];
    float jump_gravity;
    short field524;
    unsigned char pad526[0x2];
    short field528;
    unsigned char pad52A[0x3];
    unsigned char field52D;
    unsigned char pad52E[0x532];
    Vec4 move_impulse;
    unsigned char padA70[0x14];
    float fieldA84;
    unsigned char padA88[0x1B0];
    float anim_frame;
    unsigned char padC3C[0x804];
    Vec4 field1440;
    unsigned char pad1450[0x4];
    short field1454;
    unsigned char pad1456[0x2];
    float field1458;
    unsigned char pad145C[0x36];
    unsigned char field1492;
    unsigned char pad1493[0xE01];
    int state;
    unsigned char pad2298[0x4];
    int control_mode;
    unsigned char pad22A0[0x23];
    unsigned char field22C3;
    unsigned char pad22C4[0x1F4];
    float stick_magnitude;
} HopPlayer;
typedef struct {
    unsigned char pad0[0x158];
    float yaw;
    unsigned char pad15C[0x370 - 0x15C];
    Vec4 direction;
} HopSavedState;


/* Per-state airborne steering; shares the hop-velocity state cases with
   rac1-decomp's hero_update_hop_velocity. */
void hero_update_airborne_steering_pal(void) {
    float probe_start[4], probe_end[4], yaw, speed, rate;

    if ((*(HopPlayer *)((int *)&g_hero)).state == 10) {
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy(((float *)&(*(HopPlayer *)((int *)&g_hero)).momentum.i[0]), ((float *)&(*(HopPlayer *)((int *)&g_hero)).move_impulse.i[0]));
        (*(HopPlayer *)((int *)&g_hero)).ground_speed = (*(HopPlayer *)((int *)&g_hero)).flat_speed;
    } else if ((*(HopPlayer *)((int *)&g_hero)).state == 16) {
        if ((*(HopPlayer *)((int *)&g_hero)).state_timer >= 46) {
            ApproachValue(&(*(HopPlayer *)((int *)&g_hero)).jump_gravity, PAL_ACCEL(PER_SEC_SQ(25)), PAL_ACCEL(PER_SEC_SQ(7)));
        }
        if ((*(HopPlayer *)((int *)&g_hero)).state_timer < 46) {
            (*(HopPlayer *)((int *)&g_hero)).target_speed = (*(HopPlayer *)((int *)&g_hero)).field454;
        } else {
            (*(HopPlayer *)((int *)&g_hero)).target_speed = PAL_SPEED(PER_SEC(3.5f));
        }
        hero_approach_speed(0.0176f, PAL_ACCEL(0.0125f));
        cam_set_view_space_vector_length(((float *)&(*(HopPlayer *)((int *)&g_hero)).velocity.i[0]), ((float *)&(*(HopPlayer *)((int *)&g_hero)).velocity.i[0]), 0.0f);
        cam_offset_point_by_side_direction(((float *)&(*(HopPlayer *)((int *)&g_hero)).velocity.i[0]), ((float *)&(*(HopPlayer *)((int *)&g_hero)).velocity.i[0]), (*(HopPlayer *)((int *)&g_hero)).ground_speed);
    } else if ((*(HopPlayer *)((int *)&g_hero)).state == 27) {
        if ((*(HopPlayer *)((int *)&g_hero)).state_timer >= 34) {
            hero_steer_heading(0, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), 0.30019668f);
            ApproachHeroVelocity(PAL_ACCEL(PER_SEC_SQ(20)));
        }
        if ((*(HopPlayer *)((int *)&g_hero)).anim_frame >= 13.0f && (*(HopPlayer *)((int *)&g_hero)).anim_frame <= 30.0f) {
            if ((*(HopPlayer *)((int *)&g_hero)).anim_frame > 27.0f) {
                ApproachValue(&(*(HopPlayer *)((int *)&g_hero)).ledge_jump_speed, 0.0f, PAL_ACCEL(PER_SEC_SQ(8)));
            } else {
                ApproachValue(&(*(HopPlayer *)((int *)&g_hero)).ledge_jump_speed, PAL_SPEED(PER_SEC(2)), PAL_ACCEL(PER_SEC_SQ(8)));
            }
        }
        probe_start[1] = 0.0f;
        probe_start[0] = (*(HopPlayer *)((int *)&g_hero)).ledge_jump_speed;
        probe_start[2] = FastVecDot(((float *)&(*(HopPlayer *)((int *)&g_hero)).velocity.i[0]), ((float *)&(*(HopPlayer *)((int *)&g_hero)).field20.i[0]));
        matrix_mul_vec3(((float *)&(*(HopPlayer *)((int *)&g_hero)).velocity.i[0]), probe_start, &(*(HopPlayer *)((int *)&g_hero)));
    } else if ((*(HopPlayer *)((int *)&g_hero)).state == 72) {
        if ((*(HopPlayer *)((int *)&g_hero)).anim_frame >= 5.0f && (*(HopPlayer *)((int *)&g_hero)).anim_frame <= 18.0f) {
            if ((*(HopPlayer *)((int *)&g_hero)).anim_frame > 15.0f) {
                ApproachValue(&(*(HopPlayer *)((int *)&g_hero)).ledge_jump_speed, 0.0f, PAL_ACCEL(PER_SEC_SQ(8)));
            } else {
                ApproachValue(&(*(HopPlayer *)((int *)&g_hero)).ledge_jump_speed, PAL_SPEED(PER_SEC_SQ(75)), PAL_ACCEL(PER_SEC_SQ(8)));
            }
        }
        probe_start[1] = 0.0f;
        probe_start[0] = (*(HopPlayer *)((int *)&g_hero)).ledge_jump_speed;
        probe_start[2] = FastVecDot(((float *)&(*(HopPlayer *)((int *)&g_hero)).velocity.i[0]), ((float *)&(*(HopPlayer *)((int *)&g_hero)).field20.i[0]));
        matrix_mul_vec3(((float *)&(*(HopPlayer *)((int *)&g_hero)).velocity.i[0]), probe_start, &(*(HopPlayer *)((int *)&g_hero)));
    } else if ((*(HopPlayer *)((int *)&g_hero)).state == 11) {
        (*(HopPlayer *)((int *)&g_hero)).move_yaw = (*(HopPlayer *)((int *)&g_hero)).takeoff_yaw;
        qcopy(((float *)&(*(HopPlayer *)((int *)&g_hero)).move_dir.i[0]), ((float *)&(*(HopPlayer *)((int *)&g_hero)).field480.i[0]));
        hero_steer_heading(0, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), 0.13962635f);
        if ((*(HopPlayer *)((int *)&g_hero)).field4D4 != 3) {
            (*(HopPlayer *)((int *)&g_hero)).ground_speed = (*(HopPlayer *)((int *)&g_hero)).air_target_speed;
        } else {
            (*(HopPlayer *)((int *)&g_hero)).ground_speed = 0.0f;
        }
        if ((*(HopPlayer *)((int *)&g_hero)).field52D) {
            float drift = (*(HopPlayer *)((int *)&g_hero)).stick_magnitude * PAL_SPEED(PER_SEC(5));

            if (drift < PAL_SPEED(PER_SEC(2))) drift = PAL_SPEED(PER_SEC(2));
            ApproachValue(&(*(HopPlayer *)((int *)&g_hero)).high_jump_drift_speed, drift, PAL_ACCEL(PER_SEC_SQ(37)));
            (*(HopPlayer *)((int *)&g_hero)).ground_speed = (*(HopPlayer *)((int *)&g_hero)).flat_speed;
        } else if ((*(HopPlayer *)((int *)&g_hero)).field49E && (*(HopPlayer *)((int *)&g_hero)).field4AE < 10) {
            ApproachValue(&(*(HopPlayer *)((int *)&g_hero)).high_jump_drift_speed, 0.0f, PAL_ACCEL(PER_SEC_SQ(8)));
        } else {
            ApproachValue(&(*(HopPlayer *)((int *)&g_hero)).high_jump_drift_speed, 0.084f, PAL_ACCEL(PER_SEC_SQ(8)));
        }
        if (!(*(HopPlayer *)((int *)&g_hero)).field22C3) {
            (*(HopPlayer *)((int *)&g_hero)).velocity.f[0] = FastCos((*(HopPlayer *)((int *)&g_hero)).high_jump_drift_yaw) * (*(HopPlayer *)((int *)&g_hero)).high_jump_drift_speed;
            (*(HopPlayer *)((int *)&g_hero)).velocity.f[1] = FastSin((*(HopPlayer *)((int *)&g_hero)).high_jump_drift_yaw) * (*(HopPlayer *)((int *)&g_hero)).high_jump_drift_speed;
        } else {
            cam_set_view_space_vector_length(probe_start, ((float *)&(*(HopPlayer *)((int *)&g_hero)).field470.i[0]), (*(HopPlayer *)((int *)&g_hero)).high_jump_drift_speed);
            cam_set_view_space_height(probe_start, probe_start, 0.0f);
            cam_set_view_space_vector_length(((float *)&(*(HopPlayer *)((int *)&g_hero)).velocity.i[0]), ((float *)&(*(HopPlayer *)((int *)&g_hero)).velocity.i[0]), 0.0f);
            FastVecAdd(((float *)&(*(HopPlayer *)((int *)&g_hero)).velocity.i[0]), ((float *)&(*(HopPlayer *)((int *)&g_hero)).velocity.i[0]), probe_start);
        }
        if (!(*(HopPlayer *)((int *)&g_hero)).field22C3 && !(*(HopPlayer *)((int *)&g_hero)).field52D) {
            float drift = (*(HopPlayer *)((int *)&g_hero)).air_target_speed * FastSin(FastDiffRots((*(HopPlayer *)((int *)&g_hero)).takeoff_yaw, (*(HopPlayer *)((int *)&g_hero)).high_jump_drift_yaw));

            (*(HopPlayer *)((int *)&g_hero)).velocity.f[0] += FastCos((*(HopPlayer *)((int *)&g_hero)).takeoff_yaw) * drift;
            (*(HopPlayer *)((int *)&g_hero)).velocity.f[1] += FastSin((*(HopPlayer *)((int *)&g_hero)).takeoff_yaw) * drift;
        }
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy(((float *)&(*(HopPlayer *)((int *)&g_hero)).momentum.i[0]), ((float *)&(*(HopPlayer *)((int *)&g_hero)).move_impulse.i[0]));
    } else if ((*(HopPlayer *)((int *)&g_hero)).state == 17) {
        (*(HopPlayer *)((int *)&g_hero)).move_yaw = (*(HopPlayer *)((int *)&g_hero)).field4F0.f[3];
        qcopy(((float *)&(*(HopPlayer *)((int *)&g_hero)).move_dir.i[0]), ((float *)&(*(HopPlayer *)((int *)&g_hero)).field4F0.i[0]));
        if ((*(HopPlayer *)((int *)&g_hero)).state_timer >= 8) {
            hero_steer_heading(-1, PAL_ACCEL(0.042f), PAL_ACCEL(0.2f), PAL_SPEED(PER_SEC(DEG(680))));
        }
        if ((*(HopPlayer *)((int *)&g_hero)).state_timer >= 7) {
            if (!(*(HopPlayer *)((int *)&g_hero)).field348) {
                (*(HopPlayer *)((int *)&g_hero)).velocity.f[0] = FastCos((*(HopPlayer *)((int *)&g_hero)).move_yaw) * PAL_SPEED(PER_SEC(4.9f));
                (*(HopPlayer *)((int *)&g_hero)).velocity.f[1] = FastSin((*(HopPlayer *)((int *)&g_hero)).move_yaw) * PAL_SPEED(PER_SEC(4.9f));
            } else {
                cam_set_view_space_vector_length(((float *)&(*(HopPlayer *)((int *)&g_hero)).velocity.i[0]), ((float *)&(*(HopPlayer *)((int *)&g_hero)).velocity.i[0]), 0.0f);
                vec_scale_to_length(probe_start, ((float *)&(*(HopPlayer *)((int *)&g_hero)).move_dir.i[0]), PAL_SPEED(PER_SEC(4.9f)));
                FastVecAdd(((float *)&(*(HopPlayer *)((int *)&g_hero)).velocity.i[0]), ((float *)&(*(HopPlayer *)((int *)&g_hero)).velocity.i[0]), probe_start);
            }
        }
        (*(HopPlayer *)((int *)&g_hero)).ground_speed = (*(HopPlayer *)((int *)&g_hero)).flat_speed;
    } else if ((*(HopPlayer *)((int *)&g_hero)).state == 0x81 && !g_hero_height_zone_active) {
        hero_steer_heading(0, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), (*(HopPlayer *)((int *)&g_hero)).field494);
        (*(HopPlayer *)((int *)&g_hero)).ground_speed = 0.0f;
    } else {
        if ((*(HopPlayer *)((int *)&g_hero)).state == 44) {
            yaw = (*(HopPlayer *)((int *)&g_hero)).yaw;
            (*(HopPlayer *)((int *)&g_hero)).yaw_error = math_approach_with_velocity(&yaw, (*(HopPlayer *)((int *)&g_hero)).move_yaw, &(*(HopPlayer *)((int *)&g_hero)).yaw_rate,
                                      PAL_ACCEL(0.018f), PAL_ACCEL(0.2f), 0.14660768f, 0);
            {
                float delta = fast_subtract_rotations(yaw, (*(HopPlayer *)((int *)&g_hero)).yaw);

                hero_start_pose_offset(0.0f, 0.0f, delta);
            }
        } else {
            float saved = (*(HopPlayer *)((int *)&g_hero)).move_yaw;

            qcopy(probe_start, ((float *)&(*(HopPlayer *)((int *)&g_hero)).move_dir.i[0]));
            if ((*(HopPlayer *)((int *)&g_hero)).field1454) {
                (*(HopPlayer *)((int *)&g_hero)).move_yaw = (*(HopSavedState *)(unsigned char *)&g_camera_l00_state).yaw;
                qcopy(((float *)&(*(HopPlayer *)((int *)&g_hero)).move_dir.i[0]), ((float *)&(*(HopSavedState *)(unsigned char *)&g_camera_l00_state).direction.i[0]));
            }
            hero_steer_heading(0, PAL_ACCEL(0.04f), PAL_ACCEL(0.2f), (*(HopPlayer *)((int *)&g_hero)).field494);
            if ((*(HopPlayer *)((int *)&g_hero)).field1454) {
                (*(HopPlayer *)((int *)&g_hero)).field1458 = saved;
                qcopy(((float *)&(*(HopPlayer *)((int *)&g_hero)).field1440.i[0]), probe_start);
                (*(HopPlayer *)((int *)&g_hero)).move_yaw = saved;
                qcopy(((float *)&(*(HopPlayer *)((int *)&g_hero)).move_dir.i[0]), ((float *)&(*(HopPlayer *)((int *)&g_hero)).field1440.i[0]));
            }
        }
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy(((float *)&(*(HopPlayer *)((int *)&g_hero)).momentum.i[0]), ((float *)&(*(HopPlayer *)((int *)&g_hero)).move_impulse.i[0]));
        rate = PAL_ACCEL(PER_SEC_SQ(20));
        if ((*(HopPlayer *)((int *)&g_hero)).target_speed < g_hero_airborne_speed_limit * 0.004f) {
            if ((*(HopPlayer *)((int *)&g_hero)).control_mode == 2) {
                float decel = (*(HopPlayer *)((int *)&g_hero)).fieldA84;

                if ((*(HopPlayer *)((int *)&g_hero)).field1492) decel = 6.8e-05f;
                speed = cam_get_view_space_vector_length(((float *)&(*(HopPlayer *)((int *)&g_hero)).velocity.i[0]));
                ApproachValue(&speed, 0.0f, decel);
                cam_set_view_space_vector_length(((float *)&(*(HopPlayer *)((int *)&g_hero)).velocity.i[0]), ((float *)&(*(HopPlayer *)((int *)&g_hero)).velocity.i[0]), speed);
                return;
            }
            if ((*(HopPlayer *)((int *)&g_hero)).field34A) {
                rate = 0.0044f;
            } else if ((*(HopPlayer *)((int *)&g_hero)).field524) {
                rate = PAL_ACCEL(PER_SEC_SQ(2));
            } else {
                rate = PAL_ACCEL(PER_SEC_SQ(8));
            }
        }
        if ((*(HopPlayer *)((int *)&g_hero)).field528 && (*(HopPlayer *)((int *)&g_hero)).field1492) {
            rate = PAL_ACCEL(PER_SEC_SQ(0.5f));
            if ((*(HopPlayer *)((int *)&g_hero)).stick_magnitude > 0.9f) {
                BuildOffsetVectorPair(probe_start, probe_end, 0, 0.5f, -1.5f);
                probe_start[0] += FastCos((*(HopPlayer *)((int *)&g_hero)).move_yaw) * 0.7f;
                probe_start[1] += FastSin((*(HopPlayer *)((int *)&g_hero)).move_yaw) * 0.7f;
                probe_end[0] += FastCos((*(HopPlayer *)((int *)&g_hero)).move_yaw) * 0.7f;
                probe_end[1] += FastSin((*(HopPlayer *)((int *)&g_hero)).move_yaw) * 0.7f;
                if (CollLine(probe_start, probe_end, 2, 0, 0) && GetCollHitMaterial() != 7) {
                    (*(HopPlayer *)((int *)&g_hero)).target_speed = PAL_SPEED(PER_SEC(5));
                    rate = PAL_ACCEL(PER_SEC_SQ(10));
                }
            }
            if ((*(HopPlayer *)((int *)&g_hero)).state == 15) {
                hero_resolve_stick_direction(0, PAL_SPEED(PER_SEC(2.5f)));
                rate = PAL_ACCEL(PER_SEC_SQ(3));
            }
            if ((*(HopPlayer *)((int *)&g_hero)).field320 > DEG_PER_SEC(900)) {
                (*(HopPlayer *)((int *)&g_hero)).target_speed = 0.0f;
                rate = (*(HopPlayer *)((int *)&g_hero)).field320 * PAL_ACCEL(0.0031830983f);
            }
        }
        ApproachHeroVelocity(rate);
    }
}
