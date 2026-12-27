#include "common.h"
#include "structs/path.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "pvars/trooper.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/math.h"

struct family_27f9_object;
extern LevelPath *g_paths_l09[];
extern Vec4 g_zero_vector_l09 MACRO_ADDR;

/* Moves the enemy toward its target and along its path, and keeps it from sliding through walls. */
void enemy_move_along_path(Moby *object)
{
    float endpoint[4] __attribute__((aligned(16)));
    float before[4] __attribute__((aligned(16)));
    TrooperVars *state = object->pvars;
    char *data;
    LevelPath *path;
    qcopy(before, object->position);
    moby_turn_toward_position((struct family_27f9_object *)object, state->aim.moby,
        &state->turn_velocity, state->move.turn_accel, state->move.turn_braking,
        state->move.max_turn_speed);
    if (state->after_entry_path != 255) {
        path = g_paths_l09[state->after_entry_path];
        qcopy(endpoint, (char *)((u8 *)path + (path->count) * 16));
        FastVecSub(endpoint, endpoint, path->points);
        FastVecAdd(endpoint, endpoint, g_hero.motion.pos);
        data = ((TrooperVars *)object->pvars)->blocks.move;
        vec_spring_to_target(object->position, endpoint, &state->step_velocity, state->move.accel,
            state->move.braking, state->move.max_speed);
        coll_move_resolve_collisions(object, data, before, &g_zero_vector_l09, 0);
    }
}
