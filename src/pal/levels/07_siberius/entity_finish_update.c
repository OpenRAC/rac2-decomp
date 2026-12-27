#include "common.h"
#include "structs/level_chunks.h"
#include "pal_units.h"
#include "pvars/siberius_entity_actions.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"

extern void value_set_and_smooth_pal(char *, char *, int, int, float);
extern LevelChunks g_level_chunks_l07;
extern void RideMobyBelow(char *);
extern void enemy_attach_turn_child_parts_pal(char *, char *, int, void *, float);

/* Clear the two resource slots, step the state counter, refresh the object's
   transform and hand the entity to the shared launcher. */
void entity_finish_update_pal(Moby *moby)
{
    SiberiusEntityActionsVars *vars;
    char *src;
    char *dst;
    VecQuad oldPos;
    unsigned short timer;
    float angle;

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
        angle = FastAddRotations(vars->smoothed_angle, PAL_SPEED(PER_SEC(DEG(720))));
        vars->smoothed_angle = angle;
        enemy_attach_turn_child_parts_pal(moby, &vars->first_blade, 1, &oldPos, angle);
    } else {
        angle = FastAddRotations(vars->smoothed_angle, 0.013962637f);
        vars->smoothed_angle = angle;
        enemy_attach_turn_child_parts_pal(moby, &vars->first_blade, 0, &oldPos, angle);
    }
    value_set_and_smooth_pal(moby, &vars->joint7_turn, 7, 1, 2.5f);
}
