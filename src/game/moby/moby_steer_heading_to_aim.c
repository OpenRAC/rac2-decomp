#include "names.h"
/* func_003309A0: -G8 unit. The two globals are read both absolutely and through $gp, so
 * each has an sda name (_1) for the $gp form. The aim vector d is a float[4] copied with
 * qcopy(), which gives retail's frame (a, b, c, d, e, then the 0x30-byte matrix); one float
 * carries the cosine and then the turn, so it lives in $f20 as retail has it. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobySteerVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
} MobySteerVars;

typedef int TI128 __attribute__((mode(TI)));

extern float g_vehicle_steer_damping;
extern float g_vehicle_steer_damping_sda __attribute__((sda));
extern s32 g_vehicle_steer_active_flag;
extern s32 g_vehicle_steer_active_flag_sda __attribute__((sda));
extern char g_camera_basis_vectors[];

extern float FastVecLength(void *);
extern void vec_scale_to_length(void *, void *, float);
extern void matrix_mul_vec3(void *, void *, char *);
extern float FastVecDot(void *, void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, char *);
extern void FastVecCross(void *, void *, void *);
extern float FastArcSin(float);
extern float FastSin(float);
extern float FastCos(float);
extern void quaternion_to_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);

/* Steers the object's heading toward the vector stored in its record: builds the aim vector, measures the angle to the current heading and turns the heading by a tenth of the remainder. */
void moby_steer_heading_to_aim(Moby *obj)
{
    float aim[4] __attribute__((aligned(16)));
    float projection[4] __attribute__((aligned(16)));
    float target[4] __attribute__((aligned(16)));
    float turn_axis[4] __attribute__((aligned(16)));
    float turn_quat[4] __attribute__((aligned(16)));
    float turn_matrix[12] __attribute__((aligned(16)));
    MobySteerVars *vars = obj->pvars;
    char *heading, *facing;
    float angle_cos;

    aim[0] = vars->unk_50;
    aim[1] = vars->unk_54;
    g_vehicle_steer_damping = g_vehicle_steer_damping * 0.7f;
    aim[2] = 0.0f;
    aim[3] = 0.0f;
    g_vehicle_steer_active_flag_sda = 0;
    if (FastVecLength(aim) != 0.0f) {
        heading = obj->rot_rows[2];
        facing = obj->rot_rows;
        vec_scale_to_length(aim, aim, 1.0f);
        matrix_mul_vec3(aim, aim, g_camera_basis_vectors);
        angle_cos = FastVecDot(aim, heading);
        FastVecScale(projection, heading, angle_cos);
        FastVecSub(aim, aim, projection);
        vec_scale_to_length(aim, aim, 1.0f);
        vec_scale_to_length(target, aim, 10.0f);
        FastVecAdd(target, target, obj->position);
        FastVecCross(turn_axis, facing, aim);
        if (FastVecLength(turn_axis) == 0.0f)
            qcopy(turn_axis, facing);
        angle_cos = FastVecDot(facing, aim);
        g_vehicle_steer_damping_sda = 1.0f - angle_cos;
        if (angle_cos > 0.75f)
            g_vehicle_steer_active_flag = 1;
        angle_cos = 1.5707964f - FastArcSin(angle_cos);
        angle_cos = angle_cos * 0.1f;
        FastVecScale(turn_quat, turn_axis, FastSin(angle_cos));
        turn_quat[3] = FastCos(angle_cos);
        quaternion_to_rotation_basis(turn_quat, turn_matrix);
        multiply_matrix3x3(facing, turn_matrix, facing);
    }
}
