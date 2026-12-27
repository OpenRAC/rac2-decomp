#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "pvars/joba_fighter.h"

extern float g_fighter_retreat_distance SDATA(D_L11_001B1DA0);
extern float g_fighter_close_distance SDATA(D_L11_001B1DA4);
extern int g_fighter_retreat_chance SDATA(D_L11_001B1DA8);

/* Chooses the next action from the distance to the target: action 4 without one, action 7
   when close or the way ahead is blocked, action 9 when far or the random roll fails. */
void fighter_choose_action(Moby *object)
{
    JobaFighterVars *state = object->pvars;
    unsigned char *target = state->target;
    float distance;
    Vec4 copy, probe;

    if (target == 0) {
        moby_set_state(object, JOBA_FIGHTER_WALKS_ABOUT, JOBA_FIGHTER_WAITS);
        return;
    }

    distance = vec_distance_xy(object->position, target + 0x10);
    if (distance < g_fighter_close_distance) {
        moby_set_state(object, JOBA_FIGHTER_RUNS, JOBA_FIGHTER_FIGHTS);
    } else {
        probe.q = 0;
        probe.f[0] = object->position[0];
        probe.f[1] = object->position[1];
        probe.f[2] = object->position[2];
        probe.f[3] = 0.5f;
        copy.q = (VecQuad)probe.q;
        if (fast_bsphere_check(&copy, 128.0f) <= 0) {
            moby_set_state(object, JOBA_FIGHTER_RUNS, JOBA_FIGHTER_FIGHTS);
        } else if (distance > g_fighter_retreat_distance || math_random_int_below(g_fighter_retreat_chance) == 0) {
            moby_set_state(object, JOBA_FIGHTER_CHARGES, JOBA_FIGHTER_FIGHTS);
        } else {
            moby_set_state(object, JOBA_FIGHTER_RUNS, JOBA_FIGHTER_FIGHTS);
        }
    }
}
