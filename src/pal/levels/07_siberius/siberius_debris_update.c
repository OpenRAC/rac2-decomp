#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
typedef int TI128 __attribute__((mode(TI)));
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
    char *state = object->pvars;
    TI128 effect;
    float length, ratio;
    switch (object->state) {
    case 0:
        object->flags |= 0x100;
        euler_rotation_basis(object->rot_rows, object->rot);
        if (*(int *)(state + 0xc) == 1) FastVecScale(object->rot_rows[2], object->rot_rows[2], 2.0f);
        else if (*(int *)(state + 0xc) == -1) FastVecScale(object->rot_rows[2], object->rot_rows[2], 0.5f);
        if (*(int *)(state + 0x24) == 0) {
            *(int *)(state + 0x10) = 0;
            *(int *)(state + 0x14) = 0;
            *(float *)(state + 0x18) = -(math_random_float_range(3.0f, 6.0f) * 0.020000001f);
        } else FastVecScale(state + 0x10, state + 0x10, 0.020000001f);
        *(float *)(state + 4) = math_random_float_range(13.0f, 20.0f) * 0.00040000002f;
        length = FastVecLength(object->rot_rows[2]);
        ratio = object->scale / *(float *)(object->pclass + 0x24);
        ratio *= length * -10.0f;
        *(float *)(state + 0x20) = ratio;
        if (*(float *)(state + 8) == 0.0f)
            *(float *)(state + 8) = coll_probe_ground_height_below(object->position, 0, 0.5f);
        moby_set_state(object, 1, -1);
        break;
    case 1:
        if (moby_get_hit(object, 0x4010000, 0) && !*(int *)state)
            moby_set_state(object, 2, -1);
        object->hit_slot = 255;
        break;
    case 2:
        FastVecAdd(object->position, object->position, state + 0x10);
        *(float *)(state + 0x18) -= *(float *)(state + 4);
        if (*(int *)(state + 0x24)) {
            moby_compute_local_point(object, &effect, 0.0f, 0.0f, *(float *)(state + 0x20));
            coll_sweep_from_object(object, &effect, 0x4010000, 0, 1, 0, 2.0f * (object->scale / *(float *)(object->pclass + 0x24)), 8.0f, 1.0f);
        }
        if (object->position[2] + *(float *)(state + 0x20) < *(float *)(state + 8))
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
