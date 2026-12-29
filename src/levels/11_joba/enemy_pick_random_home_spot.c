#include "common.h"
#include "units.h"
#include "pvars/joba_enemy3.h"
#include "structs/moby.h"
#include "vector_math.h"

#include "common.h"
#include "structs/vector.h"

/* Picks a random resting spot near a point, a short way from the object, and stores it as the object's home spot. */
void enemy_pick_random_home_spot(Moby *moby, Moby *target)
{
    JobaEnemy3Vars *vars = moby->pvars;
    float delta_x, delta_y;
    if (vars->was_hit != 0) {
        float sum, scale;
        delta_x = moby->position[0] - target->bsphere[0];
        delta_y = moby->position[1] - target->bsphere[1];
        sum = fast_arc_tan(delta_x, delta_y) + math_random_float_range(-DEG(45), DEG(45));
        scale = 15.0f;
        qcopy(vars->home, target);
        vars->home[0] += FastCos(sum) * scale;
        vars->home[1] += FastSin(sum) * scale;
        vars->home[2] = math_random_float_range(0.0f, 4.0f) + 466.0f;
    } else {
        float sum, k;
        delta_x = moby->position[0] - target->bsphere[0];
        delta_y = moby->position[1] - target->bsphere[1];
        sum = fast_arc_tan(delta_x, delta_y);
        sum += math_random_float_range(-DEG(45), DEG(45));
        k = math_random_float_range(-2.0f, 2.0f);
        k += 8.0f;
        qcopy(vars->home, target);
        vars->home[0] = vars->home[0] + k * FastCos(sum);
        k *= FastSin(sum);
        vars->home[1] += k;
    }
}
