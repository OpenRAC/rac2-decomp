#include "names.h"
/* Choose a randomized point around the supplied full vector and store it in the private state.
 * The shared helper transfers the complete aligned 16-byte input vector.
 */
#include "common.h"
#include "pvars/flamethrower_robot.h"
#include "structs/moby.h"

extern float fast_arc_tan(float,float),math_random_float_range(float,float);
extern float FastCos(float),FastSin(float);

/* Picks a random spot near the target, a few steps away from the object, and stores it as the place the robot should walk to. */
void robot_pick_random_walk_target(Moby *moby, float *target) {
    float angle, distance, offset_x, cos_angle;
    FlamethrowerRobotVars *vars;

    angle = fast_arc_tan(moby->position[0] - target[0], moby->position[1] - target[1]);
    angle = angle + math_random_float_range(-0.7853982448577881f, 0.7853982448577881f);
    distance = math_random_float_range(-2.0f, 2.0f) + 8.0f;
    vars = moby->pvars;
    qcopy(vars->flame_goal, target);
    offset_x = distance * FastCos(angle);
    vars->flame_goal[0] = vars->flame_goal[0] + offset_x;
    cos_angle = FastSin(angle);
    vars->flame_goal[1] = vars->flame_goal[1] + distance * cos_angle;
}
