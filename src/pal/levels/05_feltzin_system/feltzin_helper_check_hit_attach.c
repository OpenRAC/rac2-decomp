#include "common.h"
#include "structs/flight_motion.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"

#include "pvars/homing_helper.h"
#include "structs/moby.h"

extern void hero_apply_damage_pal(float value);
extern CollisionHit g_collision_hit_l05;
extern CameraSystem g_camera_l05;

/* Builds the sub-record's three planes and blends them onto the object's transform. */

/* Blends the sub-record into the object's transform once three guards clear. */
void feltzin_helper_check_hit_attach_pal(Moby *object, char *arg1)
{
    HomingHelperVars *vars = object->pvars;
    char buf[16];
    char buf2[16];
    FlightMotion *target_rec;
    CollisionHit *hit_result;
    int hit_object;

    target_rec = moby_get_motion_data(vars->target_slot);
    moby_transform_joint_to_world(object, 0, buf);
    FastVecSub(buf2, buf, object->position);
    if (CollLine(arg1, buf, 0, object, 0) == 0)
        return;
    hit_result = &g_collision_hit_l05;
    hit_object = hit_result->moby;
    if (hit_object == 0)
        return;
    if (hit_object != (int)target_rec->target)
        return;
    FastVecAdd(object->position, buf2, hit_result->point.i);
    hero_apply_damage_pal(2.0f);
    {
        CameraSystem *hero_state = &g_camera_l05;

        hero_state->shake[0].amplitude = 0.05f;
        hero_state->shake[0].frames = 0x19;
        hero_state->shake[0].frames_max = 0;
    }
    object->state = 4;
}
