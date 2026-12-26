#include "common.h"
#include "pvars/desert_dune_monster.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern s32 g_moby_array __attribute__((sda));
extern f32 math_random_float_range(f32, f32);
extern f32 FastCos(f32);
extern f32 FastSin(f32);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, f32);
extern void FastVecSub(void *, void *, void *);
extern f32 FastVecLength(void *);
extern void vec_scale_to_length(void *, void *, f32);
extern void moby_update_ground_probe(char *);
extern int moby_apply_damage_to_object_pal(char *, char *, int);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern s32 g_beam_slot_state[];
extern s32 g_beam_start_light_ids[];
extern s32 g_beam_end_light_ids[];
extern s32 g_beam_slot_key[];

/* The record's whole per-frame pass: the sibling step, the aim vector copied out of the
   sub-object, the shared sprite pass, then the dispatch the shared tag call returns. */
void creature_update_hit_reaction_pal(Moby *moby) {
    DesertDuneMonsterVars *vars = moby->pvars;
    int result;

    moby_update_ground_probe(moby);
    moby->scale = moby->pclass->scale;
    moby_halve_linked_scale(moby);
    result = moby_apply_damage_to_object_pal(moby, &vars->reaction.fade.timer, 0);
    if (result == 0) {
        return;
    }
    if (result == 1) {
        float vec[4];

        FastVecSub(vec, moby->position, g_hero.motion.pos);
        vec_scale_to_length(vars->unk_1A0, vec, 0.20000002f);
    } else {
        if (result == 4) {
            vars->reaction.no_motion = 0;
            vars->reaction.area_path = -1;
        }
        group_advance_turn(moby);
    }
    creature_release_sounds(moby);
}

