#include "common.h"
#include "structs/moby.h"

extern int FastDecTimer(short *);
extern void FastVecAdd(char *, char *, char *);
extern void part_kill(void *);
extern unsigned char *g_part_tex_falling_drift_table[];
extern float g_falling_spin_param __attribute__((sda));

/* Falling drift particle: moves by its velocity plus a shared vector, spins, and is freed when
   it passes its height limit. */
void part_update_falling_drift_pal(Moby *self)
{
    char *state = &self->state;
    char *pos;

    if (FastDecTimer((short *)((char *)self + 0xA)))
        *(float *)(state + 8) -= *(float *)(state + 0x18);
    pos = self->position;
    FastVecAdd(pos, pos, state);
    FastVecAdd(pos, pos, *(char **)(state + 0x1C));
    ((char *)self)[8] = (unsigned char)((char *)self)[8] + *(unsigned char *)(state + 0x14);
    if ((unsigned char)((char *)self)[2] == g_part_tex_falling_drift_table[0][0])
        self->bsphere[3] += g_falling_spin_param * 4200.0005f;
    if (self->position[2] < *(float *)(state + 0x10))
        part_kill(self);
}
