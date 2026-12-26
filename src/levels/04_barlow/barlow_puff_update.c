#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

extern void *moby_get_hit(unsigned char *obj, int a1, int a2);
extern int PlayMobySound(int a0, int a1, unsigned char *obj);
extern void vec_random_direction(float *vec, float f12, float f13);
extern float math_fabs(float value);
extern void SpawnTintedEffects(unsigned char *obj, float *pos, int a2, int a3, float *vel, float f12, float f13, float f14, float f15, int color, int t2);
extern void DeleteMoby(unsigned char *obj);

/* Throws two puffs of the effect at the object's position, lifted by 0.75, then flags the object and updates it twice. */
void barlow_puff_update(Moby *obj)
{
    float vel[4];
    float pos[4];

    if (moby_get_hit(obj, 0x10000, 0) != 0) {
        PlayMobySound(0, 0, obj);
        qcopy(pos, obj->position);
        pos[2] += 0.75f;
        vec_random_direction(vel, 0.06666667f, 0.100000009f);
        vel[2] = math_fabs(vel[2]) * 1.5f;
        SpawnTintedEffects(obj, pos, 15, 1, vel, 0.5f, 3.0f, 0.75f, 1.25f, 0x50404040, 0);
        vec_random_direction(vel, 0.06666667f, 0.100000009f);
        vel[2] = math_fabs(vel[2]) * 1.5f;
        SpawnTintedEffects(obj, pos, 15, 1, vel, 0.5f, 3.0f, 0.75f, 1.25f, 0x50404040, 0);
        obj->hit_slot = MOBY_NO_HIT;
        DeleteMoby(obj);
        DeleteMoby(obj);
    }
}


/* func_L04_00469800 lives in the sibling small-data unit (L04_0045C068-g8.c). */

/* func_L04_0046E428 lives in L04_0046E428.c. */
