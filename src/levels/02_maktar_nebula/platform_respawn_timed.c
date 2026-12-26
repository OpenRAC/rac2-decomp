#include "common.h"
#include "structs/moby.h"

extern int g_platform_pulse_colors __attribute__((sda));
extern int g_platform_pulse_color_end NOT_SDA;
extern int PulseColor(int, int, float);
extern void moby_set_state(char *, int, int);
extern void moby_set_flag_bit(char *, int);
extern int moby_fuse_linked_objects(void *, void *, void *, void *, int);

/* Puts the timed platform back in its starting place, ready to be used again. */
void platform_respawn_timed(Moby *self)
{
    char *state = self->pvars;

    *(int *)(state + 0xD8) = 0;
    self->glow_color = PulseColor(g_platform_pulse_colors, g_platform_pulse_color_end, *(float *)(state + 0xD8));
    moby_set_state(self, 1, -1);
    qcopy(self->position, state + 0xA0);
    qcopy(state + 0x60, state + 0xA0);
    qzero_nc(state + 0x50);
    self->in_view = 1;
    self->flags = (self->flags & 0xFFFE) | 0x1000;
    moby_set_flag_bit(self, 0);
    moby_fuse_linked_objects(self, self->position, self->rot, 0, 0);
}
