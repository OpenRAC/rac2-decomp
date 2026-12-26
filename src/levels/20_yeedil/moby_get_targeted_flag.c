#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilMobyGetVars {
    /* 0x00 */ u8 pad_00[0xAC];
    /* 0xAC */ u32 unk_AC;
} YeedilMobyGetVars;

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilTurretDeathVars {
    /* 0x00 */ u8 pad_00[0x1B8];
    /* 0x1B8 */ s32 voice_index;
} YeedilTurretDeathVars;

typedef int TI128 __attribute__((mode(TI)));

extern void moby_set_state(char *, int, int);

extern char *SpawnExplosion(void *a0, int a1, int a2, int a3, int a4, int a5, int a6,
                          int a7, float f12, float f13, int s1, int s2, int s3,
                          int s4);

extern int coll_sweep_from_object(char *, char *, int, int, float, float, float, int, int);

extern void DeleteMoby(char *object);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void snd_stop_voice(int);

/* func_L20_00449178 is defined in L20_00449178-state-g8.c. */

/* func_L20_00449338 is defined in L20_00449178-g8.c (it reaches data through $gp). */

/* func_L20_00449850 is defined in L20_00449850-g8.c (it reaches data through $gp). */

/* func_L20_004499E8 is defined in L20_00449178-g8.c (this unit has no $gp access for it). */

/* Returns the flag that says whether this object has been marked as targeted. */
u32 moby_get_targeted_flag(Moby *moby) {
    YeedilMobyGetVars *state = moby->pvars;

    return state->unk_AC;
}

/* Puts the object back into its quiet idle state and clears its visibility flags. */
void moby_reset_to_idle(Moby *moby) {
    moby->flags &= ~MOBY_IS_TARGET;
    moby_set_state(moby, 1, -1);
    moby->collision = 0;
    moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
}

/* func_L20_00449AE8 is defined in L20_00449178-g8.c (this unit has no $gp access for it). */

/* func_L20_00449BB0 is defined in L20_00449178-g8.c (this unit has no $gp access for it). */

/* func_L20_00449CE0 is defined in L20_00449CE0-g16.c. */

/* func_L20_00449FD0 is defined in L20_00449178-g8.c (this unit has no $gp access for it). */

/* Blows up the projectile with a burst of sparks, adds an impact mark if it hit something, and removes it. */
void projectile_explode(Moby *moby, char *hitKind) {
    SpawnExplosion(moby->position, 0, 5, 4, 4, 4, 7, 0, 0.333f, 20.0f, 0, 0, 0, 0);
    if (hitKind != 0) {
        coll_sweep_from_object(moby->parent, moby->position, (int)hitKind, 0, 1.5f,
                      4.0f, 1.0f, 1, 0);
    }
    DeleteMoby(moby);
}

/* func_L20_0044A1C8 is defined in L20_0044A1C8-g8.c (it reaches data through $gp). */

/* func_L20_0044A658 is defined in L20_00449178-g8.c (it reaches data through $gp). */

/* func_L20_0044A838 is defined in L20_00449178-g8.c (this unit has no $gp access for it). */

/* func_L20_0044A8F0 is defined in L20_00449178-g8.c (it reaches data through $gp). */

/* func_L20_0044AA88 is defined in L20_00449178-g8.c (this unit has no $gp access for it). */

/* Plays a burst of particles at the object and stops its sound if one is playing. */
void turret_death_burst(Moby *moby) {
    union {
        TI128 q;
        float f[4];
    } offset;
    YeedilTurretDeathVars *state;

    offset.q = 0;
    offset.f[2] = 0.3f;
    matrix_mul_vec3(&offset, &offset, moby->rot_rows);
    FastVecAdd(&offset, &offset, moby->position);
    SpawnExplosion(&offset, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 0.666f, 20.0f, 1, 0,
                  0, 0);
    state = moby->pvars;
    if (state->voice_index != -1) {
        snd_stop_voice(state->voice_index);
        state->voice_index = -1;
    }
}

/* func_L20_0044AC38 is defined in L20_0044AC38-g8.c (it reaches a global
   through $gp).  Its near miss is nonmatching/levels/func_L20_0044AC38.c. */

/* func_L20_0044AE58 is defined in L20_0044AE58-g8.c. */

/* func_L20_0044B100 is defined in L20_00449178-g8.c (this unit has no $gp access for it). */
