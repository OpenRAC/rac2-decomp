#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
/* func_L00_002A5048 in its own unit (flags in config/cflags.txt: -O2 -G0 -ffunction-sections -frac2-qcopy -frac2-qcopy-barrier). */

extern void *attachment_get_owner_by_kind(int);
extern float math_approach_with_velocity(float *, float, float *, float, float, float, int);
extern float math_spring_float_to_goal(float *, float *, float, float, float, float);

/* Update an active attachment's orientation/position and link or retire its record. */
void hero_ease_update(HeroEase *node)
{
    u8 *owner = attachment_get_owner_by_kind(node->kind);
    float *angles;
    VecQuad *position;

    if (owner == 0)
        return;
    if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
        int kind = node->kind;
        if (kind == 4 || kind == 2 || kind == 5 || kind == 3)
            return;
    } else if (node->kind == 0) {
        return;
    }
    if (node->rot_target[0] == 0.0f &&
        node->rot_target[1] == 0.0f &&
        node->rot_target[2] == 0.0f &&
        node->pos_target[0] == 0.0f &&
        node->pos_target[1] == 0.0f &&
        node->pos_target[2] == 0.0f &&
        math_fabs(node->pos[0]) < 0.003f &&
        math_fabs(node->pos[1]) < 0.003f &&
        math_fabs(node->pos[2]) < 0.003f &&
        node->scale == 1.0f &&
        math_fabs(node->rot[0]) < 0.005f &&
        math_fabs(node->rot[1]) < 0.005f &&
        math_fabs(node->rot[2]) < 0.005f) {
        if ((node->attached) != 0)
            moby_detach_manipulator((char *)owner, (char *)node);
    } else {
        angles = (float *)(node->rot);
        position = (VecQuad *)(node->pos);
        math_approach_with_velocity(angles, node->rot_target[0], (float *)(node->rot_vel),
                     node->accel, node->max_speed, 0.0f, 2);
        math_approach_with_velocity((float *)(&node->rot[1]), node->rot_target[1], (float *)(&node->rot_vel[1]),
                     node->accel, node->max_speed, 0.0f, 2);
        math_approach_with_velocity((float *)(&node->rot[2]), node->rot_target[2], (float *)(&node->rot_vel[2]),
                     node->accel, node->max_speed, 0.0f, 2);
        math_spring_float_to_goal((float *)position, (float *)(node->pos_vel),
                     node->pos_target[0], node->accel, node->max_speed, 0.0f);
        math_spring_float_to_goal((float *)(&node->pos[1]), (float *)(&node->pos_vel[1]),
                     node->pos_target[1], node->accel, node->max_speed, 0.0f);
        math_spring_float_to_goal((float *)(&node->pos[2]), (float *)(&node->pos_vel[2]),
                     node->pos_target[2], node->accel, node->max_speed, 0.0f);
        if ((node->attached) == 0)
            AttachManipulator(owner, node->attach_joint, node);
        mat_build_rotation_from_angles(node->quat, angles);
        *(VecQuad *)node->translation = *position;
        node->scale3[0] = node->scale;
        node->scale3[1] = node->scale;
        node->scale3[2] = node->scale;
    }
    vec_clear_128((VecQuad *)(node->pos_target));
    vec_clear_128((VecQuad *)(node->rot_target));
    node->scale = 1.0f;
}
