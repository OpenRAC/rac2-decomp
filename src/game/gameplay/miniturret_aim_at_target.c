#include "names.h"
/* func_00304F28: the motion pointer is a byte pointer (its scale is at +0x10), the child's
 * entity is read once for the copy and the +0xE0 argument, and the copy is
 * qcopy(), so the buffer address is set up before the motion is saved. */
#include "common.h"
#include "structs/moby.h"
#include "pvars/miniturret.h"

extern char *moby_get_private_value_0(char *);
extern void moby_get_facing_direction(void *object, float *out);
extern void FastVecScale(char *local, void *value, float scale);
extern void FastVecAdd(void *out, void *a, void *b);
extern void FastVecSub(void *out, void *a, void *b);
extern void vec_scale_to_length(char *out, char *in, float length);
extern void invert_rotation_matrix(float *out, float *in);
extern void matrix_mul_vec3(void *out, void *a, void *b);

/* Aims the Miniturret at its locked target. Drops the target and goes idle when the target is gone. */
void miniturret_aim_at_target(Moby *object)
{
    float vec[28];
    MiniturretVars *vars = object->pvars;
    char *target_info = moby_get_private_value_0((void *)vars->target);
    char *target;

    moby_get_facing_direction(object->position, &vec[4]);
    target = (void *)vars->target;
    qcopy(vec, target + 0x10);
    if (target_info != 0) {
        FastVecScale((char *)&vec[12], target + 0xE0, *(float *)(target_info + 0x10));
        FastVecAdd(vec, vec, &vec[12]);
    }
    if ((void *)vars->target == 0
            || *(unsigned char *)(((char *)(void *)vars->target) + 0x20) == 0xFE
            || *(unsigned char *)(((char *)(void *)vars->target) + 0x20) == 0xFD
            || !(*(unsigned short *)(((char *)(void *)vars->target) + 0x34) & 0x1000)) {
        object->state = 3;
        vars->target = 0;
        return;
    }
    moby_transform_joint_to_world(object, 0, &vec[8]);
    FastVecSub(&vec[12], vec, &vec[8]);
    vec_scale_to_length(&vars->timer_20, (char *)&vec[12], 1.0f);
    invert_rotation_matrix(&vec[16], object->rot_rows);
    matrix_mul_vec3(&vars->timer_20, &vars->timer_20, &vec[16]);
}
