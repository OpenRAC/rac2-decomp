#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
/* hero_ease_update in its own unit (flags in config/cflags.txt: -O2 -G0 -ffunction-sections -frac2-qcopy -frac2-qcopy-barrier). */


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
    if (node->rot_target.f[0] == 0.0f &&
        node->rot_target.f[1] == 0.0f &&
        node->rot_target.f[2] == 0.0f &&
        node->pos_target.f[0] == 0.0f &&
        node->pos_target.f[1] == 0.0f &&
        node->pos_target.f[2] == 0.0f &&
        math_fabs(node->pos.f[0]) < 0.003f &&
        math_fabs(node->pos.f[1]) < 0.003f &&
        math_fabs(node->pos.f[2]) < 0.003f &&
        node->scale == 1.0f &&
        math_fabs(node->rot.f[0]) < 0.005f &&
        math_fabs(node->rot.f[1]) < 0.005f &&
        math_fabs(node->rot.f[2]) < 0.005f) {
        if (node->attached != 0)
            moby_detach_manipulator((char *)owner, (char *)node);
    } else {
        angles = node->rot.f;
        position = &node->pos.q;
        math_approach_with_velocity(angles, node->rot_target.f[0], node->rot_vel.f,
                     node->accel, node->max_speed, 0.0f, 2);
        math_approach_with_velocity(&node->rot.f[1], node->rot_target.f[1], &node->rot_vel.f[1],
                     node->accel, node->max_speed, 0.0f, 2);
        math_approach_with_velocity(&node->rot.f[2], node->rot_target.f[2], &node->rot_vel.f[2],
                     node->accel, node->max_speed, 0.0f, 2);
        math_spring_float_to_goal((float *)position, node->pos_vel.f,
                     node->pos_target.f[0], node->accel, node->max_speed, 0.0f);
        math_spring_float_to_goal(&node->pos.f[1], &node->pos_vel.f[1],
                     node->pos_target.f[1], node->accel, node->max_speed, 0.0f);
        math_spring_float_to_goal(&node->pos.f[2], &node->pos_vel.f[2],
                     node->pos_target.f[2], node->accel, node->max_speed, 0.0f);
        if (node->attached == 0)
            AttachManipulator(owner, node->attach_joint, node);
        mat_build_rotation_from_angles(node->quat.f, angles);
        node->translation.q = *position;
        node->scale3.f[0] = node->scale;
        node->scale3.f[1] = node->scale;
        node->scale3.f[2] = node->scale;
    }
    vec_clear_128(&node->pos_target.q);
    vec_clear_128(&node->rot_target.q);
    node->scale = 1.0f;
}
