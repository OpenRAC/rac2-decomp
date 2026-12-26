#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/audio.h"
#include "vector_math.h"

#include "pvars/siberius_debris.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int coll_sweep_from_object(void *, void *, int, int, int, int, float, float, float);
extern void part_spawn_masked_debris_pal(void *, int, void *, float, float, float, float, int);

/* Updates a falling Siberius debris piece (moby class 4776): it drifts down, hurts what it touches, then bursts into an effect and disappears (PAL: 50 Hz timings). */
void siberius_debris_update_pal(Moby *object)
{
    SiberiusDebrisVars *state = object->pvars;
    VecQuad effect;
    float length, ratio;
    switch (object->state) {
    case 0:
        object->flags |= MOBY_OWN_MATRIX;
        euler_rotation_basis(object->rot_rows, object->rot);
        if (state->size_kind == 1) FastVecScale(object->rot_rows[2], object->rot_rows[2], 2.0f);
        else if (state->size_kind == -1) FastVecScale(object->rot_rows[2], object->rot_rows[2], 0.5f);
        if (state->has_landed == 0) {
            state->velocity = 0;
            state->unk_14 = 0;
            state->fall_speed = -(math_random_float_range(3.0f, 6.0f) * PAL_SPEED(PER_SEC(1)));
        } else FastVecScale(&state->velocity, &state->velocity, PAL_SPEED(PER_SEC(1)));
        state->gravity = math_random_float_range(13.0f, 20.0f) * PAL_ACCEL(PER_SEC_SQ(1));
        length = FastVecLength(object->rot_rows[2]);
        ratio = object->scale / object->pclass->scale;
        ratio *= length * -10.0f;
        state->ratio = ratio;
        if (state->ground_z == 0.0f)
            state->ground_z = coll_probe_ground_height_below(object->position, 0, 0.5f);
        moby_set_state(object, 1, -1);
        break;
    case 1:
        if (moby_get_hit(object, 0x4010000, 0) && !state->unbreakable)
            moby_set_state(object, 2, -1);
        object->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        FastVecAdd(object->position, object->position, &state->velocity);
        state->fall_speed -= state->gravity;
        if (state->has_landed) {
            moby_compute_local_point(object, &effect, 0.0f, 0.0f, state->ratio);
            coll_sweep_from_object(object, &effect, 0x4010000, 0, 1, 0, 2.0f * (object->scale / object->pclass->scale), 8.0f, 1.0f);
        }
        if (object->position[2] + state->ratio < state->ground_z)
            moby_set_state(object, 4, -1);
        break;
    case 4:
        PlayMobySound(0, 0, object);
        if (object->in_view) {
            effect = 0;
            ((float *)&effect)[2] = 0.060000002f;
            part_spawn_masked_debris_pal(object, 3, &effect, 3.0f, 6.0f, 3.0f, 6.0f, 255);
        }
        DeleteMoby(object);
        break;
    }
}
