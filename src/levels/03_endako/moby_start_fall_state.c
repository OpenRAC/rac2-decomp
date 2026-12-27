#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EndakoMobyStartVars {
    /* 0x00 */ u8 pad_00[0x80];
    /* 0x80 */ f32 fall_velocity[4];
    /* 0x90 */ u8 pad_90[0x10];
    /* 0xA0 */ s32 unk_A0;
    /* 0xA4 */ u8 pad_A4[0x8];
    /* 0xAC */ s32 unk_AC;
} EndakoMobyStartVars;


/* Clears two fields of the moby's private data, stores a vector there and switches the moby to state 3. */
void moby_start_fall_state(Moby *moby, char *vector) {
    EndakoMobyStartVars *vars = moby->pvars;

    vars->unk_AC = 0;
    vars->unk_A0 = 0;
    vec_copy(vars->fall_velocity, vector);
    moby_set_state(moby, 3, -1);
}
