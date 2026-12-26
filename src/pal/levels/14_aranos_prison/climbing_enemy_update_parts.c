#include "include_asm.h"

#include "common.h"
#include "pvars/climbing_enemy.h"
#include "structs/moby.h"

extern int fast_dec_word_timer(void *);
extern void group_sync_counter(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float FastAddRotations(float, float);
extern void enemy_attach_turn_child_parts_pal(void *, void *, int, void *, float);
extern void value_set_and_smooth_pal(void *, void *, int, int, float);
extern int fast_dec_word_timer(void *);

/* Spins the climbing enemy's parts to follow its movement each frame (faster while in state 1). */
void climbing_enemy_update_parts_pal(Moby *moby) {
    ClimbingEnemyVars *vars = moby->pvars;
    float delta[4] __attribute__((aligned(16)));
    fast_dec_word_timer(&vars->attack_delay);
    fast_dec_word_timer(&vars->timer_310);
    if (moby->state_time < 65535)
        ++moby->state_time;
    group_sync_counter(moby, &vars->group_glow_time);
    FastVecSub(delta, moby->position, vars->start_position);
    qcopy(vars->start_position, moby->position);
    if (moby->behavior == 1) {
        vars->parts_angle = FastAddRotations(vars->parts_angle, 0.25132746f);
        enemy_attach_turn_child_parts_pal(moby, &vars->body_parts, 1, delta, vars->parts_angle);
    } else {
        vars->parts_angle = FastAddRotations(vars->parts_angle, 0.013962637f);
        enemy_attach_turn_child_parts_pal(moby, &vars->body_parts, 0, delta, vars->parts_angle);
    }
    value_set_and_smooth_pal(moby, &vars->joint7_turn, 7, 1, 2.0f);
}

