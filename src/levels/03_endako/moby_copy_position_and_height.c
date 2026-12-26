#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EndakoMobyCopyVars {
    /* 0x00 */ u8 pad_00[0xF8];
    /* 0xF8 */ f32 unk_F8;
} EndakoMobyCopyVars;

typedef int TI128 __attribute__((mode(TI)));

/* Copies the moby's position and a stored height value into a 3-float output. */
void moby_copy_position_and_height(Moby *moby, char *out) {
    EndakoMobyCopyVars *vars = moby->pvars;

    *(TI128 *)out = *(TI128 *)moby->position;
    *(float *)(out + 8) = vars->unk_F8;
}
