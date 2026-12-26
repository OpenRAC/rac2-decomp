#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EndakoMobyStartVars {
    /* 0x00 */ u8 pad_00[0xA0];
    /* 0xA0 */ s32 unk_A0;
    /* 0xA4 */ u8 pad_A4[0x8];
    /* 0xAC */ s32 unk_AC;
} EndakoMobyStartVars;

typedef int TI128 __attribute__((mode(TI)));

extern void func_31B920(char *moby, int vector, int a2);

/* Clears two fields of the moby's private data, stores a vector there and switches the moby to state 3. */
void moby_start_fall_state(Moby *moby, char *vector) {
    EndakoMobyStartVars *vars = moby->pvars;

    vars->unk_AC = 0;
    vars->unk_A0 = 0;
    *(TI128 *)((char *)vars + 0x80) = *(TI128 *)vector;
    func_31B920(moby, 3, -1);
}
