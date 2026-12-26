#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobyTurnVars {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ void *unk_30;
} MobyTurnVars;

extern void FastVecSub(void *, void *, void *);
extern unsigned int moby_get_motion_params(unsigned int);
extern float moby_turn_toward_direction(void *, unsigned int, void *, int);

/* Turns the object to face its target object. */
void moby_turn_toward_target(Moby *object)
{
    MobyTurnVars *data = object->pvars;
    char *other = data->unk_30;
    if (other != 0) {
        float vector[4];
        FastVecSub(vector, (float *)(other + 0x10), object->position);
        moby_turn_toward_direction(object, moby_get_motion_params((unsigned int)object), vector, 0);
    }
}
