#include "common.h"
#include "pvars/siberius_entity_actions.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* func_L07_003E6E00 copies a 16-byte vector, which needs the grouped quadword
   copy: it is in this sibling file, and config/cflags.txt gives it the
   -frac2-qcopy flag. */

/* The 16-byte vector the object and the entity keep. */

extern int fast_dec_word_timer(char *);

extern void value_set_and_smooth(char *, char *, int, int, float);

extern int g_cutscene_l07_active_flag;

extern void RideMobyBelow(char *);

extern void group_sync_counter(char *, char *);

extern void FastVecSub(void *, void *, void *);

extern float FastAddRotations(float, float);

extern void enemy_attach_turn_child_parts(char *, char *, int, void *, float);

/* Clear the two resource slots, step the state counter, refresh the object's
   transform and hand the entity to the shared launcher. */
/* Finishes the entity's frame: counts up its timer, saves its old position and hands it to the
   shared launcher. */
void entity_finish_update(Moby *moby)
{
    SiberiusEntityActionsVars *vars;
    char *src;
    char *dst;
    VecQuad oldPos;
    unsigned short timer;
    float smoothedAngle;

    vars = moby->pvars;
    fast_dec_word_timer(&vars->call_delay);
    fast_dec_word_timer(&vars->timer_348);
    timer = moby->state_time;
    if (timer <= 0xFFFE)
        moby->state_time = timer + 1;
    group_sync_counter(moby, &vars->group_glow_time);
    src = moby->position;
    dst = vars->vec_2E0;
    FastVecSub(&oldPos, src, dst);
    *(VecQuad *)dst = *(VecQuad *)src;
    if (g_cutscene_l07_active_flag != 0)
        RideMobyBelow(moby);
    if (moby->behavior == 2) {
        smoothedAngle = FastAddRotations(vars->smoothed_angle, 0.20943954586982727f);
        vars->smoothed_angle = smoothedAngle;
        enemy_attach_turn_child_parts(moby, &vars->first_blade, 1, &oldPos, smoothedAngle);
    } else {
        smoothedAngle = FastAddRotations(vars->smoothed_angle, 0.011635531f);
        vars->smoothed_angle = smoothedAngle;
        enemy_attach_turn_child_parts(moby, &vars->first_blade, 0, &oldPos, smoothedAngle);
    }
    value_set_and_smooth(moby, &vars->joint7_turn, 7, 1, 2.5f);
}
