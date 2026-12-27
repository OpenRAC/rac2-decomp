#include "common.h"
#include "units.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/security_robot.h"
#include "structs/vector.h"

/* Starts the idle animation: one pose while the robot holds an item, another without. */
void security_robot_play_idle_pal(Moby *object)
{
    if (((SecurityRobotVars *)object->pvars)->child != 0) {
        moby_set_state(object, 4, SECURITY_ROBOT_WANDERS);
        if (object->next_seq != 0)
            anim_start_blended_pal(object, 0, 0, 0x8);
    } else {
        moby_set_state(object, 5, SECURITY_ROBOT_WANDERS);
        if (object->next_seq != 1)
            anim_start_blended_pal(object, 1, 0, 0x8);
    }
}

extern int joba_group_has_three_live_objects(char *object);
extern void anim_start_blended_pal(char *, int, int, int);

/* Picks the attack variant the actor plays against its target: the aim vector comes from the
   state's target record, or the shared default, and a close and well aimed target starts one
   of three attacks. */
int security_robot_try_start_attack_pal(Moby *object)
{
    SecurityRobotVars *state = object->pvars;
    float targetPos[4];
    float offset[4];
    float angleToTarget;
    char *targetRecord;

    if (joba_group_has_three_live_objects(object) != 0)
        return 0;
    targetRecord = state->partner;
    if (targetRecord != 0)
        vec_copy(targetPos, targetRecord + 0x10);
    else
        vec_copy(targetPos, &g_hero.motion);
    if (state->active != 0) {
        FastVecSub(offset, targetPos, object->position);
        angleToTarget = vec_get_heading_angle(object, offset, state->last_target);
    } else {
        angleToTarget = FastDiffRots(fast_arc_tan(targetPos[0] - object->position[0], targetPos[1] - object->position[1]),
                            object->rot[2]);
    }
    if (fast_vec_dist(object->position, targetPos) < 4.0f) {
        if (angleToTarget < DEG_PER_SEC(900)) {
            if (math_random_int_below(4) == 0) {
                moby_set_state(object, SECURITY_ROBOT_LAUGHS, SECURITY_ROBOT_GESTURES);
                if (object->next_seq != 7)
                    anim_start_blended_pal(object, 7, 0, 0x8);
            } else if (state->child != 0) {
                moby_set_state(object, 0xE, SECURITY_ROBOT_IS_PUSHED);
                if (object->next_seq != 9)
                    anim_start_blended_pal(object, 9, 8, 0xC);
            } else {
                moby_set_state(object, 0xD, SECURITY_ROBOT_IS_PUSHED);
                if (object->next_seq != 8)
                    anim_start_blended_pal(object, 8, 8, 0xC);
            }
            return 1;
        }
    }
    return 0;
}
