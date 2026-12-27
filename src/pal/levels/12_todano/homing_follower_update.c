#include "common.h"
#include "pal_units.h"
#include "pvars/homing_follower.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"

extern Moby *g_homing_follower_check_moby_base __attribute__((sda));
extern Moby *g_homing_follower_parent_moby_base;
extern float g_homing_follower_free_speed __attribute__((sda));
extern float g_homing_follower_free_side_speed __attribute__((sda));

/* Per-state step of a homing object: state 0 starts it, state 1 steers it by the thing it
   follows (or just turns it) and then spins a short delay loop. */
void homing_follower_update_pal(Moby *object) {
    HomingFollowerVars *vars = object->pvars;
    float targetOffset[4];
    float sideDir[4];
    float push[4];
    float sideSpeed;
    int spinCount;

    switch (object->state) {
    case 0:
        vars->ride.flags |= 4;
        object->parts_left = 3;
        moby_set_state(object, 1, -1);
        break;
    case 1:
        if (vars->parent_index == -1 ||
            moby_is_state_two(&g_homing_follower_check_moby_base[vars->parent_index]) == 0) {
            vec_scale_to_length(vars->ride.step, object->rot_rows[1], -(g_homing_follower_free_speed * PAL_SPEED(PER_SEC(1))));
            object->anim_speed = g_homing_follower_free_side_speed;
        } else {
            moby_transform_point_and_rotation_by_parent(object, &g_homing_follower_parent_moby_base[vars->parent_index], object->position,
                          object->rot, targetOffset, sideDir);
            targetOffset[2] = 0.0f;
            FastVecSub(push, targetOffset, object->position);
            vec_copy(targetOffset, push);
            targetOffset[2] = 0.0f;
            sideDir[0] = FastCos(object->rot[2] + DEG(270));
            sideDir[1] = FastSin(object->rot[2] + DEG(270));
            sideDir[2] = 0.0f;
            sideSpeed = FastVecDot(targetOffset, sideDir);
            push[0] = FastCos(object->rot[2]) * sideSpeed * 0.1f;
            push[1] = FastSin(object->rot[2]) * sideSpeed * 0.1f;
            push[2] = 0.0f;
            moby_ride_from_poses(&vars->ride, push, object->rot, object->rot);
            object->anim_speed = sideSpeed * PAL_TO_USA_SPEED(59.999996f);
        }
        spinCount = 6;
        while (--spinCount >= 0)
            ;
        break;
    }
}
