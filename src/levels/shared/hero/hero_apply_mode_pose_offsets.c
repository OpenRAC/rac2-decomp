#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/camera.h"
#include "game/gameplay.h"

typedef union { u8 b[0x2600]; s8 c[0x2600]; s16 h[0x1300]; u16 uh[0x1300]; s32 i[0x980]; u32 u[0x980]; f32 f[0x980]; void *ptr[0x980]; s64 d[0x4C0]; VecQuad q[0x260]; } HeroView;
extern HeroEase g_hero_joint_eases[];

extern float hero_get_direction_angle_delta(void *, int);

typedef struct { float f[4]; } __attribute__((aligned(16))) V_c;
typedef struct { V_c r[4]; } M_c;
typedef struct { VecQuad q[4]; } QM_c;

/* HeroView pose tweaks by movement mode: per-mode joint offsets written to the level pose table, clamped (modes 2, 8, 0x82, and the 2/4 substates). */
void hero_apply_mode_pose_offsets(void)
{
    float lean, negative_lean, speed_blend, swing_angle, stick_heading_offset, stick_lean, yaw, turn_mode_8, turn_mode_82, turn_substate;
    int mode;
    int left, right;

    if (g_hero.locked_on != 0 && g_hero.stick_magnitude > 0.15f && g_hero.state.current != HERO_STATE_HIGH_JUMP
        && g_hero.lock_no_strafe == 0) {
        g_hero_joint_eases[HERO_JOINT_BASE].max_speed = 0.27f;
        g_hero_joint_eases[HERO_JOINT_BASE].accel = 0.037f;
        g_hero_joint_eases[HERO_JOINT_NECK].accel = 0.025f;
        g_hero_joint_eases[HERO_JOINT_NECK].max_speed = 0.27f;
        if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
            yaw = hero_get_direction_angle_delta(((HeroView *)&g_hero)->b + 0x1440, 0);
        } else {
            yaw = fast_subtract_rotations(g_hero.lock_yaw, g_hero.motion.rot[2]);
        }
        g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[2] = yaw;
        g_hero_joint_eases[HERO_JOINT_NECK].rot_target.f[2] = -yaw;
        return;
    }
    mode = g_hero.state.current;
    if (mode == HERO_STATE_RUN) {
        cam_set_limits_first(0.04f, 0.2f);
        cam_set_limits_second(0.04f, 0.2f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        if (g_hero.state.step == 1) {
            lean = g_hero.motion.yaw_rate * 17.0f;
            if (lean > 1.4f) lean = 1.4f;
            else if (lean < -1.4f) lean = -1.4f;
            if (math_fabs(g_hero.motion.yaw_error) * 3.0f < lean) lean = math_fabs(g_hero.motion.yaw_error) * 3.0f;
            else if (lean < -math_fabs(g_hero.motion.yaw_error) * 3.0f) lean = -math_fabs(g_hero.motion.yaw_error) * 3.0f;
            if (g_hero.run_quick_turn != 0) {
                if (lean > 1.1f) lean = 1.1f;
                else if (lean < -1.1f) lean = -1.1f;
                cam_set_limits_second(0.055f, 0.3f);
                cam_set_limits_fourth(0.07f, 0.3f);
                if (math_fabs(g_hero.motion.yaw_error) < lean) lean = math_fabs(g_hero.motion.yaw_error);
                else if (lean < -math_fabs(g_hero.motion.yaw_error)) lean = -math_fabs(g_hero.motion.yaw_error);
            }
            negative_lean = -lean;
            g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] = negative_lean * 0.11f;
            if (g_hero.run_quick_turn != 0) g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] = g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] * 0.25f;
            speed_blend = g_hero.motion.flat_speed * 10.526316f;
            if (speed_blend > 1.0f) speed_blend = 1.0f;
            if (speed_blend < 0.0f) speed_blend = 0.0f;
            g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] = g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] * speed_blend;
            g_hero_joint_eases[HERO_JOINT_NECK].rot_target.f[2] = lean * 0.31f;
            if (g_hero.run_quick_turn != 0) g_hero_joint_eases[HERO_JOINT_NECK].rot_target.f[2] = 0.0f;
            g_hero_joint_eases[HERO_JOINT_HEAD_BASE].rot_target.f[0] = lean * -0.15f;
            g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] = lean * 0.7f;
            g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] = math_fabs(lean) * -0.15f;
            g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[0] = math_fabs(lean) * 0.16f;
            g_hero_joint_eases[HERO_JOINT_TAIL_1].rot_target.f[2] = negative_lean * 0.35f;
            g_hero_joint_eases[HERO_JOINT_TAIL_4].rot_target.f[2] = g_hero_joint_eases[HERO_JOINT_TAIL_3].rot_target.f[2] = g_hero_joint_eases[HERO_JOINT_TAIL_2].rot_target.f[2] = negative_lean * 0.3f;
            g_hero_joint_eases[HERO_JOINT_TAIL_1].rot_target.f[1] = math_fabs(lean) * 0.35f;
            g_hero_joint_eases[HERO_JOINT_TAIL_2].rot_target.f[1] = math_fabs(lean) * 0.2f;
        } else {
            float turn_rate = g_hero.motion.yaw_error;
            float twist, negative_twist, twist_size, e;
            if (g_hero.stick_magnitude < 0.8f && g_hero.state_timer < 40) {
                ApproachValue(&turn_rate, 0.0f, (float)(40 - g_hero.state_timer) * 0.087266475f);
            }
            twist = turn_rate * 0.5f;
            if (twist > 0.8f) twist = 0.8f;
            else if (twist < -0.8f) twist = -0.8f;
            twist = twist * math_fabs(twist) * 1.25f;
            g_hero_joint_eases[HERO_JOINT_NECK].rot_target.f[2] = twist;
            g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] = twist;
            twist_size = math_fabs(twist);
            negative_twist = -twist;
            g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] = twist_size * 0.25f;
            g_hero_joint_eases[HERO_JOINT_TAIL_1].rot_target.f[2] = negative_twist * 0.35f;
            g_hero_joint_eases[HERO_JOINT_TAIL_4].rot_target.f[2] = g_hero_joint_eases[HERO_JOINT_TAIL_3].rot_target.f[2] = g_hero_joint_eases[HERO_JOINT_TAIL_2].rot_target.f[2] = negative_twist * 0.3f;
        }
    } else if (mode == HERO_STATE_PACK_GLIDE) {
        cam_set_limits_first(0.008f, 0.08f);
        cam_set_limits_second(0.015f, 0.08f);
        cam_set_limits_third(0.015f, 0.08f);
        cam_set_limits_fourth(0.008f, 0.1f);
        turn_mode_8 = g_hero.motion.yaw_error * 1.6f;
        if (turn_mode_8 > 1.25f) turn_mode_8 = 1.25f;
        else if (turn_mode_8 < -1.25f) turn_mode_8 = -1.25f;
        g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] = -turn_mode_8 * 0.52f;
        if (g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] > 0.28f) g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] = 0.28f;
        else if (g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] < -0.28f) g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] = -0.28f;
        g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] = turn_mode_8 * 1.2f;
        g_hero_joint_eases[HERO_JOINT_NECK].rot_target.f[2] = turn_mode_8 * 0.58f;
        g_hero_joint_eases[HERO_JOINT_HEAD_BASE].rot_target.f[0] = turn_mode_8 * -0.28f;
        if (g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] > 0.6f) g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] = 0.6f;
        else if (g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] < -0.6f) g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] = -0.6f;
        g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] = math_fabs(turn_mode_8) * 0.2f;
        if (g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] > 0.2f) g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] = 0.2f;
        else if (g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] < -0.2f) g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] = -0.2f;
        g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[0] = math_fabs(turn_mode_8) * 0.16f;
        g_hero_joint_eases[HERO_JOINT_TAIL_1].rot_target.f[2] = -turn_mode_8 * 0.35f;
        g_hero_joint_eases[HERO_JOINT_TAIL_4].rot_target.f[2] = g_hero_joint_eases[HERO_JOINT_TAIL_3].rot_target.f[2] = g_hero_joint_eases[HERO_JOINT_TAIL_2].rot_target.f[2] = -turn_mode_8 * 0.3f;
    } else if (mode == HERO_STATE_LEVITATOR) {
        cam_set_limits_first(0.017f, 0.33f);
        cam_set_limits_second(0.015f, 0.25f);
        cam_set_limits_third(0.015f, 0.25f);
        cam_set_limits_fourth(0.008f, 0.25f);
        turn_mode_82 = g_hero.motion.yaw_error * 0.7f;
        if (turn_mode_82 > 1.2f) turn_mode_82 = 1.2f;
        else if (turn_mode_82 < -1.2f) turn_mode_82 = -1.2f;
        g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] = -turn_mode_82 * 0.52f;
        if (g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] > 0.28f) g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] = 0.28f;
        else if (g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] < -0.28f) g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] = -0.28f;
        g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] = turn_mode_82 * 1.2f;
        g_hero_joint_eases[HERO_JOINT_NECK].rot_target.f[2] = turn_mode_82 * 0.58f;
        g_hero_joint_eases[HERO_JOINT_HEAD_BASE].rot_target.f[0] = turn_mode_82 * -0.28f;
        if (g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] > 0.6f) g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] = 0.6f;
        else if (g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] < -0.6f) g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] = -0.6f;
        g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[0] = math_fabs(turn_mode_82) * 0.16f;
        g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[1] = FastAddRotations(g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[1], -0.122173056f);
        if (g_hero.stick_magnitude > 0.1f) {
            stick_heading_offset = fast_subtract_rotations(g_hero.motion.move_yaw, g_hero.motion.rot[2]);
            stick_lean = g_hero.stick_magnitude * 0.6108653f;
            g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] = -FastSin(stick_heading_offset) * stick_lean;
            g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[1] = FastAddRotations(g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[1], FastCos(stick_heading_offset) * stick_lean);
            if (g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] > 0.47123894f) g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] = 0.47123894f;
            else if (g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] < -0.47123894f) g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[0] = -0.47123894f;
            if (g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[1] > 0.47123894f) g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[1] = 0.47123894f;
            else if (g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[1] < -0.47123894f) g_hero_joint_eases[HERO_JOINT_BASE].rot_target.f[1] = -0.47123894f;
        }
        g_hero_joint_eases[HERO_JOINT_ARM_2].accel = g_hero_joint_eases[HERO_JOINT_ARM_1].accel = 0.025f;
        g_hero_joint_eases[HERO_JOINT_ARM_2].max_speed = g_hero_joint_eases[HERO_JOINT_ARM_1].max_speed = 0.37f;
        left = 1;
        right = 1;
        if (g_hero.item_hands == 1) {
            right = 0;
        } else if (g_hero.item_hands == 2) {
            left = 0;
            right = 0;
        }
        swing_angle = FastAddRotations(g_hero.motion.displacement[2] * 5.0f, 0.296706f);
        if (left) {
            g_hero_joint_eases[HERO_JOINT_ARM_1].rot_target.f[2] = -0.3490659f;
            g_hero_joint_eases[HERO_JOINT_ARM_1].rot_target.f[0] = -swing_angle;
            if (g_hero_joint_eases[HERO_JOINT_ARM_1].rot_target.f[0] > 0.6108653f) g_hero_joint_eases[HERO_JOINT_ARM_1].rot_target.f[0] = 0.6108653f;
            else if (g_hero_joint_eases[HERO_JOINT_ARM_1].rot_target.f[0] < -0.6108653f) g_hero_joint_eases[HERO_JOINT_ARM_1].rot_target.f[0] = -0.6108653f;
        }
        if (right) {
            g_hero_joint_eases[HERO_JOINT_ARM_2].rot_target.f[0] = swing_angle;
            g_hero_joint_eases[HERO_JOINT_ARM_2].rot_target.f[2] = 0.3490659f;
            if (g_hero_joint_eases[HERO_JOINT_ARM_2].rot_target.f[0] > 0.6108653f) g_hero_joint_eases[HERO_JOINT_ARM_2].rot_target.f[0] = 0.6108653f;
            else if (g_hero_joint_eases[HERO_JOINT_ARM_2].rot_target.f[0] < -0.6108653f) g_hero_joint_eases[HERO_JOINT_ARM_2].rot_target.f[0] = -0.6108653f;
        }
        g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] = -g_hero.motion.displacement[2] * 7.7f;
        if (g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] > 0.64577186f) g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] = 0.64577186f;
        else if (g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] < -0.64577186f) g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] = -0.64577186f;
        g_hero_joint_eases[HERO_JOINT_TAIL_1].rot_target.f[2] = -turn_mode_82 * 0.35f;
        g_hero_joint_eases[HERO_JOINT_TAIL_4].rot_target.f[2] = g_hero_joint_eases[HERO_JOINT_TAIL_3].rot_target.f[2] = g_hero_joint_eases[HERO_JOINT_TAIL_2].rot_target.f[2] = -turn_mode_82 * 0.3f;
    } else if (g_hero.state.control_mode == HERO_MODE_FALL || g_hero.state.control_mode == HERO_MODE_JUMP) {
        cam_set_limits_first(0.04f, 0.2f);
        cam_set_limits_second(0.04f, 0.2f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        turn_substate = g_hero.motion.yaw_error;
        if (turn_substate > 1.4f) turn_substate = 1.4f;
        else if (turn_substate < -1.4f) turn_substate = -1.4f;
        g_hero_joint_eases[HERO_JOINT_NECK].rot_target.f[2] = turn_substate * 0.29f;
        g_hero_joint_eases[HERO_JOINT_HEAD_BASE].rot_target.f[0] = turn_substate * -0.27f;
        g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] = turn_substate * 0.87f;
        g_hero_joint_eases[HERO_JOINT_TAIL_1].rot_target.f[2] = -turn_substate * 0.35f;
        g_hero_joint_eases[HERO_JOINT_TAIL_4].rot_target.f[2] = g_hero_joint_eases[HERO_JOINT_TAIL_3].rot_target.f[2] = g_hero_joint_eases[HERO_JOINT_TAIL_2].rot_target.f[2] = -turn_substate * 0.3f;
    }
}

/* Starting from the hero's rotation matrix, tilts its up axis toward target_up: by the whole
   angle between them when out_angles is given, otherwise by an eased angle. The result goes into
   the matrix argument and, as angles, into out_angles or the hero's own rotation. */
void hero_apply_reference_tilt_rotation(V_c *target_up, M_c *matrix, void *out_angles, float ease_a, float ease_b, float ease_c) {
    M_c elevation_matrix;
    M_c step_matrix;
    V_c angles;
    V_c axis;
    float eased_tilt;
    float d, tilt_angle, axis_elevation, axis_heading;
    eased_tilt = 0.0f;
    {
        QM_c *d = (QM_c *)matrix;
        Hero *s = &g_hero;
        d->q[0] = *(VecQuad *)s->rot_matrix;
        d->q[1] = *(VecQuad *)&s->rot_matrix[4];
        d->q[2] = *(VecQuad *)&s->rot_matrix[8];
        d->q[3] = *(VecQuad *)&s->rot_matrix[12];
    }
    d = FastVecDot(target_up, &matrix->r[2]);
    tilt_angle = fast_arc_tan(d, square_root(1.0f - d * d));
    FastVecCross(&axis, target_up, &matrix->r[2]);
    if (axis.f[2] < 0.99f) {
        axis_heading = fast_arc_tan(axis.f[0], axis.f[1]);
        angles.f[0] = 0.0f;
        angles.f[1] = 0.0f;
        angles.f[2] = -axis_heading;
        euler_to_matrix_ee(&step_matrix, &angles);
        multiply_matrix(matrix, &step_matrix, matrix);
        transform_vector(&axis, &axis, &step_matrix);
        axis_elevation = fast_arc_tan(axis.f[2], axis.f[0]);
        angles.f[0] = 0.0f;
        angles.f[2] = 0.0f;
        angles.f[1] = -axis_elevation;
        euler_to_matrix_ee(&elevation_matrix, &angles);
        multiply_matrix(matrix, &elevation_matrix, matrix);
        transform_vector(&axis, &axis, &elevation_matrix);
    } else {
        axis_heading = 0.0f;
        axis_elevation = axis_heading;
    }
    if (out_angles) {
        angles.f[2] = tilt_angle;
        angles.f[0] = 0.0f;
    } else {
        math_approach_with_velocity(&eased_tilt, tilt_angle, &g_hero.motion.rot_spring_vel[1], ease_a, ease_b, ease_c, 0);
        angles.f[0] = 0.0f;
        angles.f[2] = eased_tilt;
    }
    angles.f[1] = 0.0f;
    euler_to_matrix_ee(&step_matrix, &angles);
    multiply_matrix(matrix, &step_matrix, matrix);
    angles.f[1] = axis_elevation;
    angles.f[2] = 0.0f;
    euler_to_matrix_ee(&elevation_matrix, &angles);
    multiply_matrix(matrix, &elevation_matrix, matrix);
    angles.f[2] = axis_heading;
    angles.f[1] = 0.0f;
    euler_to_matrix_ee(&step_matrix, &angles);
    multiply_matrix(matrix, &step_matrix, matrix);
    if (out_angles) mat_get_euler_angles(matrix, out_angles);
    else mat_get_euler_angles(matrix, g_hero.motion.rot);
}
