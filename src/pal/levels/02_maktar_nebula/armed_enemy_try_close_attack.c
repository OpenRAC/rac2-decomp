#include "include_asm.h"

#include "common.h"
#include "pvars/armed_enemy.h"
#include "structs/moby.h"

extern int math_random_int_below(int);
extern void moby_set_state(void *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern int armed_enemy_has_partner_in_group(char *);
extern u8 *g_moby_l02_pool[] __attribute__((sda));
extern int math_random_int_below(int);
extern float vec_distance_xy(char *, char *);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern int math_random_int_below(int);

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
        dist = vec_distance_xy(object->position, ((char *)state->partner) + 0x10);
        ang = fast_arc_tan(*(float *)(((char *)state->partner) + 0x10) - object->position[0],
                            *(float *)(((char *)state->partner) + 0x14) - object->position[1]);
    }
    if (dist < 4.0f) {
        if (FastDiffRots(ang, object->rot[2]) < 0.26179942f) {
            if (math_random_int_below(5) == 0) {
                moby_set_state(object, 0xC, 5);
                if (object->next_seq != 7)
                    anim_start_blended_pal(object, 7, 0, 0x8);
            } else if ((s32)state->child != 0) {
                moby_set_state(object, 0x12, 6);
                if (object->next_seq != 0xD)
                    anim_start_blended_pal(object, 0xD, 8, 0xC);
            } else {
                moby_set_state(object, 0xF, 6);
                if (object->next_seq != 0xA)
                    anim_start_blended_pal(object, 0xA, 8, 0xC);
            }
            return 1;
        }
    }
    return 0;
}

