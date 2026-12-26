#include "common.h"
#include "pvars/yeedil_turret.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/audio.h"

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilMobyGetVars {
    /* 0x00 */ u8 pad_00[0xAC];
    /* 0xAC */ u32 unk_AC;
} YeedilMobyGetVars;


extern char *SpawnExplosion(void *a0, float f12, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int s1, int s2, int s3, int s4, float f13);

extern int coll_sweep_from_object(char *, char *, float, int, float, float, int, int, int);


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

/* Blows up the projectile with a burst of sparks, adds an impact mark if it hit something, and removes it. */
void projectile_explode(Moby *moby, char *hitKind) {
    SpawnExplosion(moby->position, 0.333f, 0, 5, 4, 4, 4, 7, 0, 0, 0, 0, 0, 20.0f);
    if (hitKind != 0) {
        coll_sweep_from_object(moby->parent, moby->position, 1.5f, (int)hitKind, 4.0f, 1.0f, 0, 1, 0);
    }
    DeleteMoby(moby);
}

/* Plays a burst of particles at the object and stops its sound if one is playing. */
void turret_death_burst(Moby *moby) {
    union {
        VecQuad q;
        float f[4];
    } offset;
    YeedilTurretVars *state;

    offset.q = 0;
    offset.f[2] = 0.3f;
    matrix_mul_vec3(&offset, &offset, moby->rot_rows);
    FastVecAdd(&offset, &offset, moby->position);
    SpawnExplosion(&offset, 0.666f, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1, 0, 0, 0, 20.0f);
    state = moby->pvars;
    if (state->voice_index != -1) {
        snd_stop_voice(state->voice_index);
        state->voice_index = -1;
    }
}

/* turret_spawn_from_group is defined in turret_spawn_from_group.c (it reaches a global
   through $gp).  Its near miss is nonmatching/levels/func_L20_0044AC38.c. */
