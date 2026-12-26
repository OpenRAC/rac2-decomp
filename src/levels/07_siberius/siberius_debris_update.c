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
extern void part_spawn_masked_debris(void *, int, void *, float, float, float, float, int);
extern void DeleteMoby(void *);

/* Updates a falling Siberius debris piece (moby class 4776): it drifts down, hurts what it touches, then bursts into an effect and disappears. */
void siberius_debris_update(Moby *moby)
{
    SiberiusDebrisVars *vars = moby->pvars;
    VecQuad effect;
    float length, ratio;
    switch (moby->state) {
    case 0:
        moby->flags |= MOBY_OWN_MATRIX;
        euler_rotation_basis(moby->rot_rows, moby->rot);
        if (vars->size_kind == 1) FastVecScale(moby->rot_rows[2], moby->rot_rows[2], 2.0f);
        else if (vars->size_kind == -1) FastVecScale(moby->rot_rows[2], moby->rot_rows[2], 0.5f);
        if (vars->has_landed == 0) {
            vars->velocity = 0;
            vars->unk_14 = 0;
            vars->fall_speed = -(math_random_float_range(3.0f, 6.0f) * 0.016666668f);
        } else FastVecScale(&vars->velocity, &vars->velocity, 0.016666668f);
        vars->gravity = math_random_float_range(13.0f, 20.0f) * 0.00027777778f;
        length = FastVecLength(moby->rot_rows[2]);
        ratio = moby->scale / moby->pclass->scale;
        ratio *= length * -10.0f;
        vars->ratio = ratio;
        if (vars->ground_z == 0.0f)
            vars->ground_z = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit(moby, 0x4010000, 0) && !vars->unbreakable)
            moby_set_state(moby, 2, -1);
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        FastVecAdd(moby->position, moby->position, &vars->velocity);
        vars->fall_speed -= vars->gravity;
        if (vars->has_landed) {
            moby_compute_local_point(moby, &effect, 0.0f, 0.0f, vars->ratio);
            coll_sweep_from_object(moby, &effect, 0x4010000, 0, 1, 0, 2.0f * (moby->scale / moby->pclass->scale), 8.0f, 1.0f);
        }
        if (moby->position[2] + vars->ratio < vars->ground_z)
            moby_set_state(moby, 4, -1);
        break;
    case 4:
        PlayMobySound(0, 0, moby);
        if (moby->in_view) {
            effect = 0;
            ((float *)&effect)[2] = 0.050000004f;
            part_spawn_masked_debris(moby, 3, &effect, 3.0f, 6.0f, 3.0f, 6.0f, 255);
        }
        DeleteMoby(moby);
        break;
    }
}
