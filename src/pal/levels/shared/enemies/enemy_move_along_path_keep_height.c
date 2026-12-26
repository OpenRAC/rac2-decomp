#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "pvars/robot_guard.h"
extern char *g_path_zone_table[];
extern float g_enemy_height_limit SDATA(D_L12_001B0B14);
extern float g_robot_guard_climb_speed SDATA(D_L12_001B0A54);
extern char g_str_debug_ground_height[];
extern int moby_l01_turn_toward_target_pal(void *, void *);
extern float fast_arc_tan(float, float);
extern void StepAngleTowardTarget(void *, float, float, int);
extern float coll_probe_ground_height_below(float, void *, int);
extern double __extendsfdf2(float);
extern void STUB_printf(const char *, ...);

/* Moves the enemy toward its next path point while keeping it above the ground, and turns it toward the target (PAL: 50 Hz speeds). */
void enemy_move_along_path_keep_height_pal(Moby *object)
{
    RobotGuardVars *state = object->pvars;
    float old_height = object->position[2];
    char *path = g_path_zone_table[state->path];
    int flags;
    float ground;
    float probe_radius;
    float target_height;
    char *position;

    state->move.velocity[2] = 0;
    flags = moby_l01_turn_toward_target_pal(object, path + ((state->path_point << 4) + 0x10));
    if (object->behavior == ROBOT_GUARD_GOES_TO_POINT) {
        char *target = state->target;
        float angle = fast_arc_tan(*(float *)(target + 0x10) - object->position[0],
                                   *(float *)(target + 0x14) - object->position[1]);
        StepAngleTowardTarget(&object->rot[2], angle, 7.2000003f, 0);
    }
    probe_radius = 0.5f;
    position = object->position;
    ground = coll_probe_ground_height_below(probe_radius, position, 0);
    if (flags & 0x20) {
        if (state->move.ground_material == 0 || object->position[2] - ground > g_enemy_height_limit) {
            object->position[2] = old_height;
        } else if (object->position[2] < state->min_height) {
            object->position[2] = state->min_height;
        } else {
            char *sink = g_str_debug_ground_height;
            float floor = coll_probe_ground_height_below(probe_radius, position, 0);
            double height_difference = __extendsfdf2(object->position[2] - floor);
            STUB_printf(sink, height_difference, object->uid);
        }
    }
    target_height = *(float *)(path + (state->path_point << 4) + 0x18);
    if (object->position[2] < target_height) {
        target_height -= object->position[2];
        if (target_height > 0.8f) {
            object->position[2] += g_robot_guard_climb_speed * 0.020000001f;
            if (object->position[2] < ground)
                object->position[2] = ground;
        }
    }
    target_height = *(float *)(path + (state->path_point << 4) + 0x18);
    if (object->position[2] > target_height) {
        target_height -= object->position[2];
        if (target_height < -0.8f) {
            object->position[2] -= g_robot_guard_climb_speed * 0.020000001f;
            if (object->position[2] < ground)
                object->position[2] = ground;
        }
    }
    if (flags & 0x80)
        state->returns_to_path = 0;
}
