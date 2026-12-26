#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "pvars/homing_helper.h"
#include "structs/vector.h"
extern char *moby_get_motion_data(char *);
extern void donor_transform_copy(char *);
extern void FastVecSub(char *, char *, char *);
extern void FastVecAdd(char *, char *, char *);
extern void FastVecScale(char *, char *, float);
extern void vec_clear_128(char *);
extern void feltzin_helper_clear_slot(int, int);
extern int fast_dec_word_timer(void *);
extern int moby_get_sub_object_stored_value(void *);
extern void euler_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void mat_transform_via_copy(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern float IntToFloat(int);
extern float math_square(float);
extern void quaternion_nlerp(void *, void *, void *, float);
extern void quaternion_to_rotation_basis(void *, void *);
extern void object_step_along_direction(char *, int);
extern void feltzin_helper_check_hit_attach_pal(char *, char *);
extern void part_spawn_explosion_with_sparks_pal(void *, void *, int, float, float);
extern void DeleteMoby(void *);
extern int feltzin_helper_end_if_hit(char *);

/* Steers a homing helper toward its target moby in stages, then hits and explodes. */
void homing_helper_update_pal(Moby *object)
{
    char matrix[0x30];
    char delta[0x10], rot0[0x10], rot1[0x10], rot2[0x10], point[0x10];
    Vec4 up;
    char *target, *position;
    HomingHelperVars *state = object->pvars;
    target = moby_get_motion_data(state->unk_50);
    up.q = 0;
    up.f[2] = 1.0f;
    switch (object->state) {
    case 0:
        object->collision = 0;
        object->state = 1;
        /* fall through */
    case 1:
        donor_transform_copy(object);
        if (!moby_get_sub_object_stored_value(state->unk_50)) object->state = 4;
        break;
    case 2: {
        char *forward = (char *)object->rot_rows;
        char *right;
        char *normal;
        char *velocity;
        char *drift;
        float fraction;
        qcopy(state, forward);
        right = ((char *)object->rot_rows[1]);
        qcopy(state->unk_10, right);
        normal = ((char *)object->rot_rows[2]);
        qcopy(state->unk_20, normal);
        position = ((char *)object->position);
        velocity = (char *)state + 0x40;
        euler_rotation_basis(matrix, velocity);
        multiply_matrix3x3(forward, forward, matrix);
        mat_transform_via_copy(rot0, forward);
        FastVecSub(delta, *(char **)(target + 0x120) + 0x10, position);
        vec_scale_to_length(forward, delta, 1.0f);
        FastVecCross(right, forward, &up);
        vec_scale_to_length(right, right, state->mode ? -1.0f : 1.0f);
        drift = (char *)state + 0x30;
        FastVecCross(normal, right, forward);
        mat_transform_via_copy(rot1, forward);
        fraction = IntToFloat(state->unk_58);
        fraction /= IntToFloat(150);
        quaternion_nlerp(rot2, rot0, rot1, math_square(1.0f - fraction));
        quaternion_to_rotation_basis(rot2, forward);
        object_step_along_direction(object, 0);
        FastVecAdd(position, drift, position);
        FastVecScale(drift, drift, .99f);
        FastVecScale(velocity, velocity, .99f);
        if (state->unk_58 < 45) object->collision = *(int *)((char *)object->pclass + 0x10);
        if (fast_dec_word_timer(&state->unk_58)) {
            object->state = 3;
            vec_clear_128(velocity);
            *(int *)&state->unk_5C = 0;
        }
        break;
    }
    case 3: {
        char *forward = (char *)object->rot_rows;
        char *right;
        char *normal;
        char *drift;
        if (!object->in_view) object->state = 4;
        qcopy(state, forward);
        right = ((char *)object->rot_rows[1]);
        qcopy(state->unk_10, right);
        normal = ((char *)object->rot_rows[2]);
        qcopy(state->unk_20, normal);
        moby_transform_joint_to_world(object, 0, delta);
        FastVecSub(delta, *(char **)(target + 0x120) + 0x10, delta);
        vec_scale_to_length(forward, delta, 1.0f);
        FastVecCross(right, forward, &up);
        vec_scale_to_length(right, right, state->mode ? -1.0f : 1.0f);
        drift = (char *)state + 0x30;
        FastVecCross(normal, right, forward);
        *(int *)&object->rot_rows[0][3] = 0;
        *(int *)&object->rot_rows[1][3] = 0;
        *(int *)&object->rot_rows[2][3] = 0;
        vec_scale_to_length(delta, delta, state->unk_5C);
        FastVecAdd(delta, delta, drift);
        object_step_along_direction(object, 0);
        moby_transform_joint_to_world(object, 0, point);
        FastVecAdd(object->position, delta, object->position);
        FastVecScale(drift, drift, .99f);
        state->unk_5C += 0.14f;
        feltzin_helper_check_hit_attach_pal(object, point);
        break;
    }
    case 4:
        part_spawn_explosion_with_sparks_pal(object, object->position, -1, 3.0f, 13.0f);
        feltzin_helper_clear_slot((int)state->unk_50, state->mode);
        DeleteMoby(object);
        return;
    }
    feltzin_helper_end_if_hit(object);
}
