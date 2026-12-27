#include "common.h"
#include "structs/level_chunks.h"
#include "units.h"
#include "pvars/siberius_entity_actions.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/animation.h"

/* entity_finish_update copies a 16-byte vector, which needs the grouped quadword
   copy: it is in this sibling file, and config/cflags.txt gives it the
   -frac2-qcopy flag. */

/* The 16-byte vector the object and the entity keep. */


extern LevelChunks g_level_chunks_l07;

extern void RideMobyBelow(char *);


extern void enemy_attach_turn_child_parts(float, char *, char *, int, void *);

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
    vec_copy(dst, src);
    if (g_level_chunks_l07.current != 0)
        RideMobyBelow(moby);
    if (moby->behavior == SIBERIUS_ENTITY_FIGHTS) {
        smoothedAngle = FastAddRotations(vars->smoothed_angle, PER_SEC(DEG(720)));
        vars->smoothed_angle = smoothedAngle;
        enemy_attach_turn_child_parts(smoothedAngle, moby, &vars->first_blade, 1, &oldPos);
    } else {
        smoothedAngle = FastAddRotations(vars->smoothed_angle, PER_SEC(DEG(40)));
        vars->smoothed_angle = smoothedAngle;
        enemy_attach_turn_child_parts(smoothedAngle, moby, &vars->first_blade, 0, &oldPos);
    }
    joint_turn_set_cheat_scale(moby, &vars->joint7_turn, 7, 1, 2.5f);
}
