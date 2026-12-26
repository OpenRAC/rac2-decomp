#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
typedef float Vector[4] __attribute__((aligned(16)));
extern char *g_moby_l06_table;
extern short g_target_index_list[] __attribute__((sda));
extern float vec_distance_xy(char *, char *);

/* Find the nearest active target and fill the target's position frames. */
int moby_find_nearest_target(Moby *moby, char *target, float distance)
{
    Moby *best = g_hero.moby;
    int kind = 0;
    int index;
    if (g_hero.state.control_mode == HERO_MODE_CUTSCENE ||
        g_hero.state.current == HERO_STATE_STAND_STILL) {
        best = 0;
        kind = 2;
    }
    for (index = 1; index <= g_target_index_list[0]; index++) {
        Moby *candidate = g_moby_l06_table + (g_target_index_list[index] << 8);
        if (candidate &&
            (candidate->oclass == MOBY_CLASS_DECOY ||
             candidate->oclass == 0x76C /* moby class 1900 */) &&
            candidate->state != MOBY_FREE &&
            candidate->state != MOBY_DELETED &&
            candidate->state == 3) {
            float current = vec_distance_xy(moby->position, candidate->position);
            if (current < distance) {
                best = candidate;
                distance = current;
                kind = 1;
            }
        }
    }
    if (best) {
        *(char **)(target + 0x40) = best;
        qcopy(target, (best->position));
        qcopy((target + 0x10), (best->rot));
        if (best == g_hero.moby) {
            qcopy((target + 0x20), g_hero.motion.near_ground_point);
            qcopy((target + 0x30), g_hero.motion.body_center);
        } else {
            qcopy((target + 0x30), target);
            *(float *)(target + 0x38) += 0.6f;
            qcopy((target + 0x20), (target + 0x30));
        }
    } else {
        *(int *)(target + 0x40) = 0;
        qzero(target);
        qzero((target + 0x10));
        qzero((target + 0x30));
        qzero((target + 0x20));
    }
    *(int *)(target + 0x44) = kind;
    return kind;
}
