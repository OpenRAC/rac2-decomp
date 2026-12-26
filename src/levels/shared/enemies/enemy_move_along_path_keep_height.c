#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "pvars/robot_guard.h"
#include "vector_math.h"
#include "game/moby.h"


extern char *g_path_zone_table[];
extern float g_enemy_height_limit SDATA(D_L12_001B0B14);
extern float g_robot_guard_climb_speed SDATA(D_L12_001B0A54);
extern char g_str_debug_ground_height[];
extern void StepAngleTowardTarget(void *, int, float, float);
extern float coll_probe_ground_height_below(void *, int, float);
extern double __extendsfdf2(float);
extern void STUB_printf(const char *, ...);

/* Moves the enemy toward its next path point while keeping it above the ground, and turns it toward the target. */
void enemy_move_along_path_keep_height(Moby *object)
{
    RobotGuardVars *state = object->pvars;
    float oldHeight = object->position[2];
    char *path = g_path_zone_table[state->path];
    int flags;
    float ground;
    float probeRadius;
    float targetHeight;
    char *position;

    state->move.velocity[2] = 0;
    flags = moby_l01_turn_toward_target(object, path + ((state->path_point << 4) + 0x10));
    if (object->behavior == ROBOT_GUARD_GOES_TO_POINT) {
        Moby *target = state->target;
        float angle = fast_arc_tan(target->position[0] - object->position[0],
                                   target->position[1] - object->position[1]);
        StepAngleTowardTarget(&object->rot[2], 0, angle, PER_SEC(360));
    }
    probeRadius = 0.5f;
    position = object->position;
    ground = coll_probe_ground_height_below(position, 0, probeRadius);
    if (flags & 0x20) {
        if (state->move.ground_material == 0 || object->position[2] - ground > g_enemy_height_limit) {
            object->position[2] = oldHeight;
        } else if (object->position[2] < state->min_height) {
            object->position[2] = state->min_height;
        } else {
            char *sink = g_str_debug_ground_height;
            float floor = coll_probe_ground_height_below(position, 0, probeRadius);
            double heightDifference = __extendsfdf2(object->position[2] - floor);
            STUB_printf(sink, heightDifference, object->uid);
        }
    }
    targetHeight = *(float *)(path + (state->path_point << 4) + 0x18);
    if (object->position[2] < targetHeight) {
        targetHeight -= object->position[2];
        if (targetHeight > 0.8f) {
            object->position[2] += g_robot_guard_climb_speed * PER_SEC(1);
            if (object->position[2] < ground)
                object->position[2] = ground;
        }
    }
    targetHeight = *(float *)(path + (state->path_point << 4) + 0x18);
    if (object->position[2] > targetHeight) {
        targetHeight -= object->position[2];
        if (targetHeight < -0.8f) {
            object->position[2] -= g_robot_guard_climb_speed * PER_SEC(1);
            if (object->position[2] < ground)
                object->position[2] = ground;
        }
    }
    if (flags & 0x80)
        state->returns_to_path = 0;
}
