#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/security_robot.h"

typedef int Rac2TI128 __attribute__((mode(TI)));

extern int joba_group_has_three_live_objects(char *object);
extern void FastVecSub(void *, void *, void *);
extern float vec_get_heading_angle(char *object, float *src, char *third);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern float fast_vec_dist(void *, void *);
extern int math_random_int_below(int);
extern void moby_set_state(char *, int, int);
extern void anim_start_blended(char *, int, int, int);

/* Picks the attack variant the actor plays against its target: the aim vector comes from the
   state's target record, or the shared default, and a close and well aimed target starts one
   of three attacks. */
int security_robot_try_start_attack(Moby *object)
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
        *(Rac2TI128 *)targetPos = *(Rac2TI128 *)(targetRecord + 0x10);
    else
        *(Rac2TI128 *)targetPos = *(Rac2TI128 *)&g_hero.motion;
    if (state->active != 0) {
        FastVecSub(offset, targetPos, object->position);
        angleToTarget = vec_get_heading_angle(object, offset, state->unk_2F0);
    } else {
        angleToTarget = FastDiffRots(fast_arc_tan(targetPos[0] - object->position[0], targetPos[1] - object->position[1]),
                            object->rot[2]);
    }
    if (fast_vec_dist(object->position, targetPos) < 4.0f) {
        if (angleToTarget < 0.26179942f) {
            if (math_random_int_below(4) == 0) {
                moby_set_state(object, 0xC, 5);
                if (object->next_seq != 7)
                    anim_start_blended(object, 7, 0, 0xA);
            } else if (state->child != 0) {
                moby_set_state(object, 0xE, 6);
                if (object->next_seq != 9)
                    anim_start_blended(object, 9, 8, 0xF);
            } else {
                moby_set_state(object, 0xD, 6);
                if (object->next_seq != 8)
                    anim_start_blended(object, 8, 8, 0xF);
            }
            return 1;
        }
    }
    return 0;
}
