#include "common.h"
#include "units.h"
#include "pvars/joba_turret_enemy.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"


/* Picks a spot near a point for the flamethrower robot to walk to, a little off to one side of the line between them. */
void flamethrower_robot_pick_wander_point(Moby *object, VecQuad *point)
{
    JobaTurretEnemyVars *state = object->pvars;
    float dx, dy;
    if (state->active != 0) {
        float angle, scale;
        dx = object->position[0] - *(float *)point;
        dy = object->position[1] - *(float *)((char *)point + 4);
        angle = fast_arc_tan(dx, dy) + math_random_float_range(-DEG(45), DEG(45));
        scale = 15.0f;
        qcopy(state->flame_goal, point);
        state->flame_goal[0] += FastCos(angle) * scale;
        state->flame_goal[1] += FastSin(angle) * scale;
        state->flame_goal[2] = math_random_float_range(0.0f, 4.0f) + 466.0f;
    } else {
        float angle, k;
        dx = object->position[0] - *(float *)point;
        dy = object->position[1] - *(float *)((char *)point + 4);
        angle = fast_arc_tan(dx, dy);
        angle += math_random_float_range(-DEG(45), DEG(45));
        k = math_random_float_range(-2.0f, 2.0f);
        k += 8.0f;
        qcopy(state->flame_goal, point);
        state->flame_goal[0] = state->flame_goal[0] + k * FastCos(angle);
        k *= FastSin(angle);
        state->flame_goal[1] += k;
    }
}
