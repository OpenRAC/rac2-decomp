#include "names.h"
/* Copies the quad at +0x10 of the object to the stack with the approved qcopy helper and
   stores func_L08_003D8290(&copy, v + 3, v - 20), v the float at +0x3E8 of its state, at
   +0x434 of the state. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TaboraMobyStoreVars {
    /* 0x00 */ u8 pad_00[0x3E8];
    /* 0x3E8 */ f32 base_height;
    /* 0x3EC */ u8 pad_3EC[0x48];
    /* 0x434 */ f32 unk_434;
} TaboraMobyStoreVars;

typedef unsigned int ti_word __attribute__((mode(TI)));
extern float coll_find_ground_height_between(void *, float, float);

/* Finds the ground height below the object and stores it in its private data. */
void moby_store_ground_height(Moby *moby) {
    ti_word position;
    TaboraMobyStoreVars *vars = moby->pvars;
    float base_height;
    qcopy(&position, moby->position);
    base_height = vars->base_height;
    vars->unk_434 = coll_find_ground_height_between(&position, base_height + 3.0f, base_height - 20.0f);
}
