#include "common.h"
#include "units.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"

#include "pvars/armed_enemy.h"
#include "structs/moby.h"

extern void anim_start_blended_pal(void *, int, int, int);
extern int armed_enemy_has_partner_in_group(char *);

/* Picks the idle variant the actor should play, from its distance and heading. */
int armed_enemy_try_close_attack_pal(Moby *object) {
    ArmedEnemyVars *state = object->pvars;
    float dist;
    float ang;

    if (armed_enemy_has_partner_in_group(object) != 0)
        return 0;
    dist = 100.0f;
    ang = 1.0f;
    if (state->partner != 0) {
        dist = vec_distance_xy(object->position, state->partner->position);
        ang = fast_arc_tan(state->partner->position[0] - object->position[0],
                            state->partner->position[1] - object->position[1]);
    }
    if (dist < 4.0f) {
        if (FastDiffRots(ang, object->rot[2]) < DEG_PER_SEC(900)) {
            if (math_random_int_below(5) == 0) {
                moby_set_state(object, ARMED_ENEMY_LAUGHS, ARMED_ENEMY_GESTURES);
                if (object->next_seq != 7)
                    anim_start_blended_pal(object, 7, 0, 0x8);
            } else if (state->child != 0) {
                moby_set_state(object, ARMED_ENEMY_ENDS_SWING, ARMED_ENEMY_IS_PUSHED);
                if (object->next_seq != 0xD)
                    anim_start_blended_pal(object, 0xD, 8, 0xC);
            } else {
                moby_set_state(object, ARMED_ENEMY_ENDS_SPIN, ARMED_ENEMY_IS_PUSHED);
                if (object->next_seq != 0xA)
                    anim_start_blended_pal(object, 0xA, 8, 0xC);
            }
            return 1;
        }
    }
    return 0;
}
