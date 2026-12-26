#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MaktarPlatformRespawnVars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ u8 pad_70[0x30];
    /* 0xA0 */ f32 unk_A0[4];
    /* 0xB0 */ u8 pad_B0[0x28];
    /* 0xD8 */ s32 unk_D8;
} MaktarPlatformRespawnVars;

extern int g_platform_pulse_colors __attribute__((sda));
extern int g_platform_pulse_color_end NOT_SDA;
extern int PulseColor(int, int, float);
extern void moby_set_state(char *, int, int);
extern void moby_set_flag_bit(char *, int);
extern int moby_fuse_linked_objects(void *, void *, void *, void *, int);

/* Puts the timed platform back in its starting place, ready to be used again. */
void platform_respawn_timed(Moby *self)
{
    MaktarPlatformRespawnVars *state = self->pvars;

    *(int *)((char *)state + 0xD8) = 0;
    self->glow_color = PulseColor(g_platform_pulse_colors, g_platform_pulse_color_end, *(float *)&state->unk_D8);
    moby_set_state(self, 1, -1);
    qcopy(self->position, state->unk_A0);
    qcopy(state->unk_60, state->unk_A0);
    qzero_nc((char *)state + 0x50);
    self->in_view = 1;
    self->flags = (self->flags & ~MOBY_HIDDEN) | MOBY_IS_TARGET;
    moby_set_flag_bit(self, 0);
    moby_fuse_linked_objects(self, self->position, self->rot, 0, 0);
}
