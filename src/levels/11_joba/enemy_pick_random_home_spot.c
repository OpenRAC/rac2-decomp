#include "common.h"
#include "units.h"
#include "pvars/joba_enemy3.h"
#include "structs/moby.h"
#include "vector_math.h"

#include "common.h"
#include "structs/vector.h"


/* Same body as smasher_robot_pick_wander_point, with this function's own callees. */
/* Picks a random resting spot near a point, a short way from the object, and stores it as the object's home spot. */
void enemy_pick_random_home_spot(Moby *moby, VecQuad *target)
{
    JobaEnemy3Vars *vars = moby->pvars;
    float f12, f13;
    if (vars->was_hit != 0) {
        float sum, scale;
        f12 = moby->position[0] - *(float *)target;
        f13 = moby->position[1] - *(float *)((char *)target + 4);
        sum = fast_arc_tan(f12, f13) + math_random_float_range(-DEG(45), DEG(45));
        scale = 15.0f;
        qcopy(vars->home, target);
        vars->home[0] += FastCos(sum) * scale;
        vars->home[1] += FastSin(sum) * scale;
        vars->home[2] = math_random_float_range(0.0f, 4.0f) + 466.0f;
    } else {
        float sum, k;
        f12 = moby->position[0] - *(float *)target;
        f13 = moby->position[1] - *(float *)((char *)target + 4);
        sum = fast_arc_tan(f12, f13);
        sum += math_random_float_range(-DEG(45), DEG(45));
        k = math_random_float_range(-2.0f, 2.0f);
        k += 8.0f;
        qcopy(vars->home, target);
        vars->home[0] = vars->home[0] + k * FastCos(sum);
        k *= FastSin(sum);
        vars->home[1] += k;
    }
}
