#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilTurretDeathVars {
    /* 0x00 */ u8 pad_00[0x1B8];
    /* 0x1B8 */ s32 voice_index;
} YeedilTurretDeathVars;

extern char *SpawnExplosion(void *a0, int a1, int a2, int a3, int a4, int a5, int a6,
                          int a7, float f12, float f13, int s1, int s2, int s3,
                          int s4);
extern int coll_sweep_from_object(char *, char *, int, int, float, float, float, int, int);
extern void DeleteMoby(char *object);

/* func_L20_00449FD0 is defined in L20_00449178-g8.c (this unit has no $gp access for it). */

void projectile_explode_pal(Moby *moby, char *hit_kind) {
    SpawnExplosion(moby->position, 0, 5, 4, 4, 4, 7, 0, 0.333f, 20.0f, 0, 0, 0, 0);
    if (hit_kind != 0) {
        coll_sweep_from_object(moby->parent, moby->position, (int)hit_kind, 0, 1.5f,
                      4.0f, 1.0f, 1, 0);
    }
    DeleteMoby(moby);
}






typedef int TI128 __attribute__((mode(TI)));
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void snd_stop_voice(int);

/* func_L20_0044A658 is defined in L20_00449178-g8.c (it reaches data through $gp). */

/* func_L20_0044A838 is defined in L20_00449178-g8.c (this unit has no $gp access for it). */

/* func_L20_0044A8F0 is defined in L20_00449178-g8.c (it reaches data through $gp). */

/* func_L20_0044AA88 is defined in L20_00449178-g8.c (this unit has no $gp access for it). */

void turret_death_burst_pal(Moby *moby) {
    union {
        TI128 q;
        float f[4];
    } v;
    YeedilTurretDeathVars *state;

    v.q = 0;
    v.f[2] = 0.3f;
    matrix_mul_vec3(&v, &v, moby->rot_rows);
    FastVecAdd(&v, &v, moby->position);
    SpawnExplosion(&v, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 0.666f, 20.0f, 1, 0,
                  0, 0);
    state = moby->pvars;
    if (state->voice_index != -1) {
        snd_stop_voice(state->voice_index);
        state->voice_index = -1;
    }
}



