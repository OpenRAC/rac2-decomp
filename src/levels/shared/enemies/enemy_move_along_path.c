#include "common.h"
#include "structs/moby.h"
#include "pvars/trooper.h"
#include "structs/hero.h"

struct family_27f9_object;
extern float moby_turn_toward_position(struct family_27f9_object *, float *, float *, float, float, float);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern float vec_spring_to_target(void *, void *, void *, float, float, float);
extern void coll_move_resolve_collisions(char *, char *, void *, void *, char *);
extern char *g_path_l09_table[];
extern char g_default_particle_vec[] MACRO_ADDR;

/* Moves the enemy toward its target and along its path, and keeps it from sliding through walls. */
void enemy_move_along_path(Moby *object)
{
    float endpoint[4] __attribute__((aligned(16)));
    float before[4] __attribute__((aligned(16)));
    TrooperVars *state = object->pvars;
    char *data;
    char *path;
    qcopy(before, object->position);
    moby_turn_toward_position((struct family_27f9_object *)object, state->aim.moby,
        &state->turn_velocity, state->move.turn_accel, state->move.turn_braking,
        state->move.max_turn_speed);
    if (state->after_entry_path != 255) {
        path = g_path_l09_table[state->after_entry_path];
        qcopy(endpoint, path + *(int *)path * 16);
        FastVecSub(endpoint, endpoint, path + 0x10);
        FastVecAdd(endpoint, endpoint, g_hero.motion.pos);
        data = *(char **)(object->pvars + 0x18);
        vec_spring_to_target(object->position, endpoint, &state->step_velocity, state->move.accel,
            state->move.braking, state->move.max_speed);
        coll_move_resolve_collisions(object, data, before, g_default_particle_vec, 0);
    }
}
