#include "common.h"
#include "pal_units.h"
#include "pvars/desert_dune_monster.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"

extern void moby_update_ground_probe(char *);
extern int moby_apply_damage_to_object_pal(char *, char *, int);

/* The record's whole per-frame pass: the sibling step, the aim vector copied out of the
   sub-object, the shared sprite pass, then the dispatch the shared tag call returns. */
void creature_update_hit_reaction_pal(Moby *moby) {
    DesertDuneMonsterVars *vars = moby->pvars;
    int hitResult;

    moby_update_ground_probe(moby);
    moby->scale = moby->pclass->scale;
    moby_halve_linked_scale(moby);
    hitResult = moby_apply_damage_to_object_pal(moby, &vars->reaction.fade.timer, 0);
    if (hitResult == 0) {
        return;
    }
    if (hitResult == 1) {
        float vec[4];

        FastVecSub(vec, moby->position, g_hero.motion.pos);
        vec_scale_to_length(vars->push, vec, PAL_SPEED(PER_SEC(10)));
    } else {
        if (hitResult == 4) {
            vars->reaction.no_motion = 0;
            vars->reaction.area_path = -1;
        }
        group_advance_turn(moby);
    }
    creature_release_sounds(moby);
}
