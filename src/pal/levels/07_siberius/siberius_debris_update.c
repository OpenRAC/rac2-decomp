#include "include_asm.h"

#include "common.h"
#include "pvars/siberius_debris.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void euler_rotation_basis(u8 *, u8 *);
extern void FastVecAdd(u8 *, u8 *, u8 *);
extern void FastVecScale(void *, void *, float);
extern float FastVecLength(void *);
extern float math_random_float_range(float, float);
extern float coll_probe_ground_height_below(void *, int, float);
extern void moby_set_state(void *, int, int);
extern void *moby_get_hit(void *, int, int);
extern void moby_compute_local_point(void *, void *, float, float, float);
extern int coll_sweep_from_object(void *, void *, int, int, int, int, float, float, float);
extern int PlayMobySound(int, int, void *);
extern void part_spawn_masked_debris_pal(void *, int, void *, float, float, float, float, int);
extern void DeleteMoby(void *);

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
            state->fall_speed = -(math_random_float_range(3.0f, 6.0f) * 0.020000001f);
        } else FastVecScale(&state->velocity, &state->velocity, 0.020000001f);
        state->gravity = math_random_float_range(13.0f, 20.0f) * 0.00040000002f;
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
