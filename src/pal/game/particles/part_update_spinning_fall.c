#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"

extern unsigned char *g_part_tex_spinning_fall_table[];
extern float g_falling_spin_param __attribute__((sda));

/* Spinning particle that falls with growing speed once its timer ends and is freed when it
   passes its height limit. (PAL: 50 Hz timings) */
void part_update_spinning_fall_pal(Moby *self)
{
    char *state = &self->state;
    if (FastDecTimer((short *)((char *)self + 0xA)))
        *(float *)(state + 8) -= *(float *)(state + 0x18);
    FastVecAdd(self->position, self->position, state);
    ((char *)self)[8] = (unsigned char)((char *)self)[8] + *(unsigned char *)(state + 0x14);
    if ((unsigned char)((char *)self)[2] == g_part_tex_spinning_fall_table[0][0])
        self->bsphere[3] += g_falling_spin_param * PAL_SPEED(3500.0002f);
    if (self->position[2] < *(float *)(state + 0x10))
        part_kill(self);
}
