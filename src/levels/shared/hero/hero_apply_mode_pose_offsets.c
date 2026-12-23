#include "include_asm.h"
#include "common.h"

typedef int TI128 __attribute__((mode(TI)));
typedef union { u8 b[0x2600]; s8 c[0x2600]; s16 h[0x1300]; u16 uh[0x1300]; s32 i[0x980]; u32 u[0x980]; f32 f[0x980]; void *ptr[0x980]; s64 d[0x4C0]; TI128 q[0x260]; } Hero;
typedef struct { f32 f[0x300]; } Pose;

extern char g_hero_state[];
extern char g_hero_item_attach_records[];

extern void cam_set_limits_first(float, float);
extern void cam_set_limits_second(float, float);
extern void cam_set_limits_third(float, float);
extern void cam_set_limits_fourth(float, float);
extern float hero_get_direction_angle_delta(void *, int);
extern float math_fabs(float);
extern float FastAddRotations(float, float);
extern float fast_subtract_rotations(float, float);
extern float ApproachValue(float *, float, float);
extern float math_fast_sin_or_cos_b(float);
extern float math_fast_sin_or_cos_a(float);

typedef struct { float f[4]; } __attribute__((aligned(16))) V_c;
typedef struct { V_c r[4]; } M_c;
typedef struct { TI128 q[4]; } QM_c;
extern float FastVecDot(void *, void *);
extern float square_root(float);
extern float mat_fast_helper_a(float, float);
extern void FastVecCross(void *, void *, void *);
extern void mat_fast_helper_b(void *, void *);
extern void multiply_matrix(void *, void *, void *);
extern void transform_vector(void *, void *, void *);
extern void mat_get_euler_angles(void *, void *);
extern float math_approach_with_velocity(float *, float, float *, float, float, float, int);

/* Hero pose tweaks by movement mode: per-mode joint offsets written to the level pose table, clamped (modes 2, 8, 0x82, and the 2/4 substates). */
void hero_apply_mode_pose_offsets(void)
{
    float lean, negative_lean, speed_blend, swing_angle, stick_heading_offset, stick_lean, yaw, turn_mode_8, turn_mode_82, turn_substate;
    int mode;
    int left, right;

    if (((Hero *)g_hero_state)->h[0x1454 / 2] != 0 && ((Hero *)g_hero_state)->f[0x24B8 / 4] > 0.15f && ((Hero *)g_hero_state)->i[0x2294 / 4] != 11
        && ((Hero *)g_hero_state)->b[0x1456] == 0) {
        ((Pose *)g_hero_item_attach_records)->f[0xA8 / 4] = 0.27f;
        ((Pose *)g_hero_item_attach_records)->f[0xA4 / 4] = 0.037f;
        ((Pose *)g_hero_item_attach_records)->f[0x154 / 4] = 0.025f;
        ((Pose *)g_hero_item_attach_records)->f[0x158 / 4] = 0.27f;
        if (((Hero *)g_hero_state)->b[0x22C3] != 0) {
            yaw = hero_get_direction_angle_delta(((Hero *)g_hero_state)->b + 0x1440, 0);
        } else {
            yaw = fast_subtract_rotations(((Hero *)g_hero_state)->f[0x1458 / 4], ((Hero *)g_hero_state)->f[0x98 / 4]);
        }
        ((Pose *)g_hero_item_attach_records)->f[0x68 / 4] = yaw;
        ((Pose *)g_hero_item_attach_records)->f[0x118 / 4] = -yaw;
        return;
    }
    mode = ((Hero *)g_hero_state)->i[0x2294 / 4];
    if (mode == 2) {
        cam_set_limits_first(0.04f, 0.2f);
        cam_set_limits_second(0.04f, 0.2f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        if (((Hero *)g_hero_state)->i[0x2298 / 4] == 1) {
            lean = ((Hero *)g_hero_state)->f[0x1A4 / 4] * 17.0f;
            if (lean > 1.4f) lean = 1.4f;
            else if (lean < -1.4f) lean = -1.4f;
            if (math_fabs(((Hero *)g_hero_state)->f[0x1A8 / 4]) * 3.0f < lean) lean = math_fabs(((Hero *)g_hero_state)->f[0x1A8 / 4]) * 3.0f;
            else if (lean < -math_fabs(((Hero *)g_hero_state)->f[0x1A8 / 4]) * 3.0f) lean = -math_fabs(((Hero *)g_hero_state)->f[0x1A8 / 4]) * 3.0f;
            if (((Hero *)g_hero_state)->b[0x40F] != 0) {
                if (lean > 1.1f) lean = 1.1f;
                else if (lean < -1.1f) lean = -1.1f;
                cam_set_limits_second(0.055f, 0.3f);
                cam_set_limits_fourth(0.07f, 0.3f);
                if (math_fabs(((Hero *)g_hero_state)->f[0x1A8 / 4]) < lean) lean = math_fabs(((Hero *)g_hero_state)->f[0x1A8 / 4]);
                else if (lean < -math_fabs(((Hero *)g_hero_state)->f[0x1A8 / 4])) lean = -math_fabs(((Hero *)g_hero_state)->f[0x1A8 / 4]);
            }
            negative_lean = -lean;
            ((Pose *)g_hero_item_attach_records)->f[0x60 / 4] = negative_lean * 0.11f;
            if (((Hero *)g_hero_state)->b[0x40F] != 0) ((Pose *)g_hero_item_attach_records)->f[0x60 / 4] = ((Pose *)g_hero_item_attach_records)->f[0x60 / 4] * 0.25f;
            speed_blend = ((Hero *)g_hero_state)->f[0x174 / 4] * 10.526316f;
            if (speed_blend > 1.0f) speed_blend = 1.0f;
            if (speed_blend < 0.0f) speed_blend = 0.0f;
            ((Pose *)g_hero_item_attach_records)->f[0x60 / 4] = ((Pose *)g_hero_item_attach_records)->f[0x60 / 4] * speed_blend;
            ((Pose *)g_hero_item_attach_records)->f[0x118 / 4] = lean * 0.31f;
            if (((Hero *)g_hero_state)->b[0x40F] != 0) ((Pose *)g_hero_item_attach_records)->f[0x118 / 4] = 0.0f;
            ((Pose *)g_hero_item_attach_records)->f[0x1C0 / 4] = lean * -0.15f;
            ((Pose *)g_hero_item_attach_records)->f[0x278 / 4] = lean * 0.7f;
            ((Pose *)g_hero_item_attach_records)->f[0x274 / 4] = math_fabs(lean) * -0.15f;
            ((Pose *)g_hero_item_attach_records)->f[0x270 / 4] = math_fabs(lean) * 0.16f;
            ((Pose *)g_hero_item_attach_records)->f[0x958 / 4] = negative_lean * 0.35f;
            ((Pose *)g_hero_item_attach_records)->f[0xB68 / 4] = ((Pose *)g_hero_item_attach_records)->f[0xAB8 / 4] = ((Pose *)g_hero_item_attach_records)->f[0xA08 / 4] = negative_lean * 0.3f;
            ((Pose *)g_hero_item_attach_records)->f[0x954 / 4] = math_fabs(lean) * 0.35f;
            ((Pose *)g_hero_item_attach_records)->f[0xA04 / 4] = math_fabs(lean) * 0.2f;
        } else {
            float turn_rate = ((Hero *)g_hero_state)->f[0x1A8 / 4];
            float twist, negative_twist, twist_size, e;
            if (((Hero *)g_hero_state)->f[0x24B8 / 4] < 0.8f && ((Hero *)g_hero_state)->i[0x1B8 / 4] < 40) {
                ApproachValue(&turn_rate, 0.0f, (float)(40 - ((Hero *)g_hero_state)->i[0x1B8 / 4]) * 0.087266475f);
            }
            twist = turn_rate * 0.5f;
            if (twist > 0.8f) twist = 0.8f;
            else if (twist < -0.8f) twist = -0.8f;
            twist = twist * math_fabs(twist) * 1.25f;
            ((Pose *)g_hero_item_attach_records)->f[0x118 / 4] = twist;
            ((Pose *)g_hero_item_attach_records)->f[0x278 / 4] = twist;
            twist_size = math_fabs(twist);
            negative_twist = -twist;
            ((Pose *)g_hero_item_attach_records)->f[0x274 / 4] = twist_size * 0.25f;
            ((Pose *)g_hero_item_attach_records)->f[0x958 / 4] = negative_twist * 0.35f;
            ((Pose *)g_hero_item_attach_records)->f[0xB68 / 4] = ((Pose *)g_hero_item_attach_records)->f[0xAB8 / 4] = ((Pose *)g_hero_item_attach_records)->f[0xA08 / 4] = negative_twist * 0.3f;
        }
    } else if (mode == 8) {
        cam_set_limits_first(0.008f, 0.08f);
        cam_set_limits_second(0.015f, 0.08f);
        cam_set_limits_third(0.015f, 0.08f);
        cam_set_limits_fourth(0.008f, 0.1f);
        turn_mode_8 = ((Hero *)g_hero_state)->f[0x1A8 / 4] * 1.6f;
        if (turn_mode_8 > 1.25f) turn_mode_8 = 1.25f;
        else if (turn_mode_8 < -1.25f) turn_mode_8 = -1.25f;
        ((Pose *)g_hero_item_attach_records)->f[0x60 / 4] = -turn_mode_8 * 0.52f;
        if (((Pose *)g_hero_item_attach_records)->f[0x60 / 4] > 0.28f) ((Pose *)g_hero_item_attach_records)->f[0x60 / 4] = 0.28f;
        else if (((Pose *)g_hero_item_attach_records)->f[0x60 / 4] < -0.28f) ((Pose *)g_hero_item_attach_records)->f[0x60 / 4] = -0.28f;
        ((Pose *)g_hero_item_attach_records)->f[0x278 / 4] = turn_mode_8 * 1.2f;
        ((Pose *)g_hero_item_attach_records)->f[0x118 / 4] = turn_mode_8 * 0.58f;
        ((Pose *)g_hero_item_attach_records)->f[0x1C0 / 4] = turn_mode_8 * -0.28f;
        if (((Pose *)g_hero_item_attach_records)->f[0x278 / 4] > 0.6f) ((Pose *)g_hero_item_attach_records)->f[0x278 / 4] = 0.6f;
        else if (((Pose *)g_hero_item_attach_records)->f[0x278 / 4] < -0.6f) ((Pose *)g_hero_item_attach_records)->f[0x278 / 4] = -0.6f;
        ((Pose *)g_hero_item_attach_records)->f[0x274 / 4] = math_fabs(turn_mode_8) * 0.2f;
        if (((Pose *)g_hero_item_attach_records)->f[0x274 / 4] > 0.2f) ((Pose *)g_hero_item_attach_records)->f[0x274 / 4] = 0.2f;
        else if (((Pose *)g_hero_item_attach_records)->f[0x274 / 4] < -0.2f) ((Pose *)g_hero_item_attach_records)->f[0x274 / 4] = -0.2f;
        ((Pose *)g_hero_item_attach_records)->f[0x270 / 4] = math_fabs(turn_mode_8) * 0.16f;
        ((Pose *)g_hero_item_attach_records)->f[0x958 / 4] = -turn_mode_8 * 0.35f;
        ((Pose *)g_hero_item_attach_records)->f[0xB68 / 4] = ((Pose *)g_hero_item_attach_records)->f[0xAB8 / 4] = ((Pose *)g_hero_item_attach_records)->f[0xA08 / 4] = -turn_mode_8 * 0.3f;
    } else if (mode == 0x82) {
        cam_set_limits_first(0.017f, 0.33f);
        cam_set_limits_second(0.015f, 0.25f);
        cam_set_limits_third(0.015f, 0.25f);
        cam_set_limits_fourth(0.008f, 0.25f);
        turn_mode_82 = ((Hero *)g_hero_state)->f[0x1A8 / 4] * 0.7f;
        if (turn_mode_82 > 1.2f) turn_mode_82 = 1.2f;
        else if (turn_mode_82 < -1.2f) turn_mode_82 = -1.2f;
        ((Pose *)g_hero_item_attach_records)->f[0x60 / 4] = -turn_mode_82 * 0.52f;
        if (((Pose *)g_hero_item_attach_records)->f[0x60 / 4] > 0.28f) ((Pose *)g_hero_item_attach_records)->f[0x60 / 4] = 0.28f;
        else if (((Pose *)g_hero_item_attach_records)->f[0x60 / 4] < -0.28f) ((Pose *)g_hero_item_attach_records)->f[0x60 / 4] = -0.28f;
        ((Pose *)g_hero_item_attach_records)->f[0x278 / 4] = turn_mode_82 * 1.2f;
        ((Pose *)g_hero_item_attach_records)->f[0x118 / 4] = turn_mode_82 * 0.58f;
        ((Pose *)g_hero_item_attach_records)->f[0x1C0 / 4] = turn_mode_82 * -0.28f;
        if (((Pose *)g_hero_item_attach_records)->f[0x278 / 4] > 0.6f) ((Pose *)g_hero_item_attach_records)->f[0x278 / 4] = 0.6f;
        else if (((Pose *)g_hero_item_attach_records)->f[0x278 / 4] < -0.6f) ((Pose *)g_hero_item_attach_records)->f[0x278 / 4] = -0.6f;
        ((Pose *)g_hero_item_attach_records)->f[0x270 / 4] = math_fabs(turn_mode_82) * 0.16f;
        ((Pose *)g_hero_item_attach_records)->f[0x64 / 4] = FastAddRotations(((Pose *)g_hero_item_attach_records)->f[0x64 / 4], -0.122173056f);
        if (((Hero *)g_hero_state)->f[0x24B8 / 4] > 0.1f) {
            stick_heading_offset = fast_subtract_rotations(((Hero *)g_hero_state)->f[0x1A0 / 4], ((Hero *)g_hero_state)->f[0x98 / 4]);
            stick_lean = ((Hero *)g_hero_state)->f[0x24B8 / 4] * 0.6108653f;
            ((Pose *)g_hero_item_attach_records)->f[0x60 / 4] = -math_fast_sin_or_cos_b(stick_heading_offset) * stick_lean;
            ((Pose *)g_hero_item_attach_records)->f[0x64 / 4] = FastAddRotations(((Pose *)g_hero_item_attach_records)->f[0x64 / 4], math_fast_sin_or_cos_a(stick_heading_offset) * stick_lean);
            if (((Pose *)g_hero_item_attach_records)->f[0x60 / 4] > 0.47123894f) ((Pose *)g_hero_item_attach_records)->f[0x60 / 4] = 0.47123894f;
            else if (((Pose *)g_hero_item_attach_records)->f[0x60 / 4] < -0.47123894f) ((Pose *)g_hero_item_attach_records)->f[0x60 / 4] = -0.47123894f;
            if (((Pose *)g_hero_item_attach_records)->f[0x64 / 4] > 0.47123894f) ((Pose *)g_hero_item_attach_records)->f[0x64 / 4] = 0.47123894f;
            else if (((Pose *)g_hero_item_attach_records)->f[0x64 / 4] < -0.47123894f) ((Pose *)g_hero_item_attach_records)->f[0x64 / 4] = -0.47123894f;
        }
        ((Pose *)g_hero_item_attach_records)->f[0x6D4 / 4] = ((Pose *)g_hero_item_attach_records)->f[0x624 / 4] = 0.025f;
        ((Pose *)g_hero_item_attach_records)->f[0x6D8 / 4] = ((Pose *)g_hero_item_attach_records)->f[0x628 / 4] = 0.37f;
        left = 1;
        right = 1;
        if (((Hero *)g_hero_state)->b[0x22BB] == 1) {
            right = 0;
        } else if (((Hero *)g_hero_state)->b[0x22BB] == 2) {
            left = 0;
            right = 0;
        }
        swing_angle = FastAddRotations(((Hero *)g_hero_state)->f[0x118 / 4] * 5.0f, 0.296706f);
        if (left) {
            ((Pose *)g_hero_item_attach_records)->f[0x5E8 / 4] = -0.3490659f;
            ((Pose *)g_hero_item_attach_records)->f[0x5E0 / 4] = -swing_angle;
            if (((Pose *)g_hero_item_attach_records)->f[0x5E0 / 4] > 0.6108653f) ((Pose *)g_hero_item_attach_records)->f[0x5E0 / 4] = 0.6108653f;
            else if (((Pose *)g_hero_item_attach_records)->f[0x5E0 / 4] < -0.6108653f) ((Pose *)g_hero_item_attach_records)->f[0x5E0 / 4] = -0.6108653f;
        }
        if (right) {
            ((Pose *)g_hero_item_attach_records)->f[0x690 / 4] = swing_angle;
            ((Pose *)g_hero_item_attach_records)->f[0x698 / 4] = 0.3490659f;
            if (((Pose *)g_hero_item_attach_records)->f[0x690 / 4] > 0.6108653f) ((Pose *)g_hero_item_attach_records)->f[0x690 / 4] = 0.6108653f;
            else if (((Pose *)g_hero_item_attach_records)->f[0x690 / 4] < -0.6108653f) ((Pose *)g_hero_item_attach_records)->f[0x690 / 4] = -0.6108653f;
        }
        ((Pose *)g_hero_item_attach_records)->f[0x274 / 4] = -((Hero *)g_hero_state)->f[0x118 / 4] * 7.7f;
        if (((Pose *)g_hero_item_attach_records)->f[0x274 / 4] > 0.64577186f) ((Pose *)g_hero_item_attach_records)->f[0x274 / 4] = 0.64577186f;
        else if (((Pose *)g_hero_item_attach_records)->f[0x274 / 4] < -0.64577186f) ((Pose *)g_hero_item_attach_records)->f[0x274 / 4] = -0.64577186f;
        ((Pose *)g_hero_item_attach_records)->f[0x958 / 4] = -turn_mode_82 * 0.35f;
        ((Pose *)g_hero_item_attach_records)->f[0xB68 / 4] = ((Pose *)g_hero_item_attach_records)->f[0xAB8 / 4] = ((Pose *)g_hero_item_attach_records)->f[0xA08 / 4] = -turn_mode_82 * 0.3f;
    } else if (((Hero *)g_hero_state)->i[0x229C / 4] == 2 || ((Hero *)g_hero_state)->i[0x229C / 4] == 4) {
        cam_set_limits_first(0.04f, 0.2f);
        cam_set_limits_second(0.04f, 0.2f);
        cam_set_limits_third(0.04f, 0.2f);
        cam_set_limits_fourth(0.02f, 0.2f);
        turn_substate = ((Hero *)g_hero_state)->f[0x1A8 / 4];
        if (turn_substate > 1.4f) turn_substate = 1.4f;
        else if (turn_substate < -1.4f) turn_substate = -1.4f;
        ((Pose *)g_hero_item_attach_records)->f[0x118 / 4] = turn_substate * 0.29f;
        ((Pose *)g_hero_item_attach_records)->f[0x1C0 / 4] = turn_substate * -0.27f;
        ((Pose *)g_hero_item_attach_records)->f[0x278 / 4] = turn_substate * 0.87f;
        ((Pose *)g_hero_item_attach_records)->f[0x958 / 4] = -turn_substate * 0.35f;
        ((Pose *)g_hero_item_attach_records)->f[0xB68 / 4] = ((Pose *)g_hero_item_attach_records)->f[0xAB8 / 4] = ((Pose *)g_hero_item_attach_records)->f[0xA08 / 4] = -turn_substate * 0.3f;
    }
}

/* func_L00_002B8930 is implemented in L00_002B8930-motion.c. */

/* func_L00_002B8CB8 is implemented in L00_002B8CB8-g8.c. */

/* func_L00_002B8E48 is matched in its own unit, src/levels/shared/hero/hero_compute_angles_to_local_dir.c (-frac2-qcopy -frac2-qcopy-barrier). */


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
        QM_c *d = (QM_c *)matrix, *s = (QM_c *)(g_hero_state);
        d->q[0] = s->q[0];
        d->q[1] = s->q[1];
        d->q[2] = s->q[2];
        d->q[3] = s->q[3];
    }
    d = FastVecDot(target_up, &matrix->r[2]);
    tilt_angle = mat_fast_helper_a(d, square_root(1.0f - d * d));
    FastVecCross(&axis, target_up, &matrix->r[2]);
    if (axis.f[2] < 0.99f) {
        axis_heading = mat_fast_helper_a(axis.f[0], axis.f[1]);
        angles.f[0] = 0.0f;
        angles.f[1] = 0.0f;
        angles.f[2] = -axis_heading;
        mat_fast_helper_b(&step_matrix, &angles);
        multiply_matrix(matrix, &step_matrix, matrix);
        transform_vector(&axis, &axis, &step_matrix);
        axis_elevation = mat_fast_helper_a(axis.f[2], axis.f[0]);
        angles.f[0] = 0.0f;
        angles.f[2] = 0.0f;
        angles.f[1] = -axis_elevation;
        mat_fast_helper_b(&elevation_matrix, &angles);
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
        math_approach_with_velocity(&eased_tilt, tilt_angle, (float *)(g_hero_state + 0xA4), ease_a, ease_b, ease_c, 0);
        angles.f[0] = 0.0f;
        angles.f[2] = eased_tilt;
    }
    angles.f[1] = 0.0f;
    mat_fast_helper_b(&step_matrix, &angles);
    multiply_matrix(matrix, &step_matrix, matrix);
    angles.f[1] = axis_elevation;
    angles.f[2] = 0.0f;
    mat_fast_helper_b(&elevation_matrix, &angles);
    multiply_matrix(matrix, &elevation_matrix, matrix);
    angles.f[2] = axis_heading;
    angles.f[1] = 0.0f;
    mat_fast_helper_b(&step_matrix, &angles);
    multiply_matrix(matrix, &step_matrix, matrix);
    if (out_angles) mat_get_euler_angles(matrix, out_angles);
    else mat_get_euler_angles(matrix, g_hero_state + 0x90);
}
