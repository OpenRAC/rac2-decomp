#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ArmedEnemyReleaseHeldObjectVars {
    /* 0x00 */ u8 pad_00[0x2E4];
    /* 0x2E4 */ void *unk_2E4;
} ArmedEnemyReleaseHeldObjectVars;

typedef int TI128 __attribute__((mode(TI)));
extern void armed_enemy_release_held_object(char *, TI128 *);
extern void vec_random_direction(char *, float, float);
extern void FastVecAdd(void *, void *, void *);
extern char *part_spawn_flying_fragment_pal(char *, int, char *, char *, int, int, float *, void *, void *, float);
extern void DeleteMoby(char *);
extern char g_zero_l02_vector[] __attribute__((sda));

/* When the actor is drawn and still holds its sub-object, builds a vector from 0.1 and 1/6,
   offsets it by the vector at D_L02_001A8F20 and passes both to func_PAL_L02_0032D5F8 with the
   sub-object's +0x10 and +0xF0 records; then releases the sub-object in every case. The
   caller's quadword is copied to the stack (as retail does) and not read again. */
void armed_enemy_release_held_object_pal(Moby *self, TI128 *pos) {
    ArmedEnemyReleaseHeldObjectVars *state = self->pvars;
    float copy[4];
    float vec[4];

    *(TI128 *)copy = *pos;
    if (self->in_view != 0 && state->unk_2E4 != 0) {
        vec_random_direction((char *)vec, 0.120000005f, 0.20000002f);
        FastVecAdd(vec, vec, g_zero_l02_vector);
        part_spawn_flying_fragment_pal(self, 0x9D8, ((char *)state->unk_2E4) + 0x10, ((char *)state->unk_2E4) + 0xF0,
                    0, 0, vec, g_zero_l02_vector, g_zero_l02_vector, 0.004f);
    }
    DeleteMoby(state->unk_2E4);
    state->unk_2E4 = 0;
}

