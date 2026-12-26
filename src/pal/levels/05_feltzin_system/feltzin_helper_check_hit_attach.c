#include "common.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"

#include "pvars/homing_helper.h"
#include "structs/moby.h"

extern void hero_apply_damage_pal(float value);
extern char g_collision_l05_result[];
extern char g_camera_l05_state[];

/* Builds the sub-record's three planes and blends them onto the object's transform. */

/* Blends the sub-record into the object's transform once three guards clear. */
void feltzin_helper_check_hit_attach_pal(Moby *object, char *arg1)
{
    HomingHelperVars *vars = object->pvars;
    char buf[16];
    char buf2[16];
    char *target_rec;
    char *hit_result;
    int hit_object;

    target_rec = moby_get_motion_data(vars->target_slot);
    moby_transform_joint_to_world(object, 0, buf);
    FastVecSub(buf2, buf, object->position);
    if (CollLine(arg1, buf, 0, object, 0) == 0)
        return;
    hit_result = g_collision_l05_result;
    hit_object = *(int *)(hit_result + 0x18);
    if (hit_object == 0)
        return;
    if (hit_object != *(int *)(target_rec + 0x120))
        return;
    FastVecAdd(object->position, buf2, hit_result + 0x20);
    hero_apply_damage_pal(2.0f);
    {
        char *hero_state = g_camera_l05_state;

        *(float *)(hero_state + 0x160) = 0.05f;
        *(int *)(hero_state + 0x168) = 0x19;
        *(int *)(hero_state + 0x16C) = 0;
    }
    object->state = 4;
}
