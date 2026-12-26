#include "structs/moby.h"
#include "names.h"
#include "vector_math.h"

typedef int TI128 __attribute__((mode(TI)));

/* The own data of the moby that breaks. */
typedef struct {
    /* 0x000 */ u8 unk_000[0x1C0];
    /* 0x1C0 */ f32 direction[4]; /* its parts fly this way (assumed) */
    /* 0x1D0 */ u8 unk_1D0[0x130];
    /* 0x300 */ u8 attached_parts[4]; /* its size is not known */
} BreakingMoby;

extern void group_destroy_attached_parts(Moby *moby, void *parts);
extern void SetDeathBits(Moby *moby, int, int);
extern Moby *SpawnExplosion(void *position, int, int, int, int, int, int, int, float scale, float, int, int, int,
                            void *);
extern int PlayMobySound(int sound, int, Moby *moby);
extern void part_spawn_masked_debris(Moby *moby, int part_mask, void *velocity, float, float, float, float, int alpha);

/* Destroys a moby: it explodes with a sound, and its parts fly away. */
void moby_explode_into_parts(Moby *moby)
{
    BreakingMoby *vars;
    TI128 center[1];
    TI128 velocity;

    vars = moby->pvars;
    group_destroy_attached_parts(moby, vars->attached_parts);
    SetDeathBits(moby, 0, 3);
    /* The explosion is a little above the moby's position. */
    center[0] = 0;
    ((float *)center)[2] = 0.75f;
    matrix_mul_vec3(center, center, moby->rot_rows);
    FastVecAdd(center, center, moby->position);
    SpawnExplosion(center, 0, 25, 20, 20, 20, 45, 1, 0.6f, 20.0f, 1, 0, 0, 0);
    PlayMobySound(6, 0, moby);
    vec_scale_to_length(&velocity, vars->direction, 0.050000004f);
    part_spawn_masked_debris(moby, 0x3F8 /* parts 3 to 9 */, &velocity, 3.0f, 6.0f, 3.0f, 6.0f, 255);
}
