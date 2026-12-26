#include "include_asm.h"

#include "common.h"
#include "pvars/armed_enemy.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void armed_enemy_release_held_object(char *, VecQuad *);
extern void vec_random_direction(char *, float, float);
extern void FastVecAdd(void *, void *, void *);
extern char *part_spawn_flying_fragment_pal(char *, int, char *, char *, int, int, float *, void *, void *, float);
extern void DeleteMoby(char *);
extern char g_zero_l02_vector[] __attribute__((sda));

/* When the actor is drawn and still holds its sub-object, builds a vector from 0.1 and 1/6,
   offsets it by the vector at D_L02_001A8F20 and passes both to func_PAL_L02_0032D5F8 with the
   sub-object's +0x10 and +0xF0 records; then releases the sub-object in every case. The
   caller's quadword is copied to the stack (as retail does) and not read again. */
void armed_enemy_release_held_object_pal(Moby *self, VecQuad *pos) {
    ArmedEnemyVars *state = self->pvars;
    float copy[4];
    float vec[4];

    *(VecQuad *)copy = *pos;
    if (self->in_view != 0 && (void *)state->child != 0) {
        vec_random_direction((char *)vec, 0.120000005f, 0.20000002f);
        FastVecAdd(vec, vec, g_zero_l02_vector);
        part_spawn_flying_fragment_pal(self, 0x9D8, ((char *)(void *)state->child) + 0x10, ((char *)(void *)state->child) + 0xF0,
                    0, 0, vec, g_zero_l02_vector, g_zero_l02_vector, 0.004f);
    }
    DeleteMoby((void *)state->child);
    state->child = 0;
}

