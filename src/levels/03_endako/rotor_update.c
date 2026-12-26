#include "names.h"
/* State update: advances the spin and two wobble angles, fades out on its trigger and keeps the sound slot. */
#include "common.h"
#include "structs/moby.h"

extern f32 g_rotor_spin_speed __attribute__((sda));
extern f32 g_rotor_roll_speed __attribute__((sda));
extern f32 g_rotor_speed_table[2] __attribute__((sda));
extern char g_sound_l03_slot_table[];
typedef struct { f32 scale; f32 spin; f32 wobble[2]; f32 roll; f32 fade; s32 slot; } SpinState;
extern void moby_set_state(char *moby, s32 a1, s32 a2);
extern f32  FastAddRotations(f32 moby, f32 a1);
extern void gfx_add_draw_callback_first(void *moby, void *a1);
extern void rotor_draw(void);
extern s32  flag_is_third_pending_set(char *moby);
extern f32  ApproachValue(f32 *moby, f32 a1, f32 a2);
extern void snd_stop_voice(s32 moby);
extern s32  PlayMobySound(s32 moby, s32 a1, char *a2);

/* Updates the spinning, wobbling rotor object. It keeps turning, fades out when its trigger is on, and looks after its looping sound. */
void rotor_update(char *moby)
{
    Moby *self = moby;
    SpinState *state = self->pvars;

    switch (self->state) {
    case 0:
        self->scale = *(f32 *)((s32)((u8 *)self->pclass) + 0x24) * state->scale;
        moby_set_state(self, 1, -1);
        self->flags |= MOBY_HIDDEN;
        self->in_view = 0;
        state->fade = 1.0f;
        break;
    case 1: {
        f32 angle_scale = 0.000290888245f;
        f32 *speed_table = g_rotor_speed_table;
        f32 *wobble_angle = state->wobble;
        s32 i;

        state->spin = FastAddRotations(state->spin, g_rotor_spin_speed * angle_scale);
        state->roll = FastAddRotations(state->roll, g_rotor_roll_speed * angle_scale);
        for (i = 1; i >= 0; i--) {
            *wobble_angle = FastAddRotations(*wobble_angle, *speed_table * 0.000290888245f);
            wobble_angle++;
            speed_table++;
        }
        gfx_add_draw_callback_first(rotor_draw, self);
        if (flag_is_third_pending_set(self) != 0) {
            ApproachValue(&state->fade, 0.0f, 0.0333333351f);
            if (state->fade <= 0.0f) {
                moby_set_state(self, 2, -1);
                self->collision = 0;
            }
        }
        break;
    }
    }
    if (self->state == 1) {
        char *sound_slot = g_sound_l03_slot_table + state->slot * 0x70;

        if (*(char **)(sound_slot + 0x88) != self || *(u8 *)(sound_slot + 0x74) == 0)
            state->slot = PlayMobySound(0, 4, self);
    } else {
        s32 slot_index = state->slot;

        if (slot_index != -1) {
            char *sound_slot = g_sound_l03_slot_table + slot_index * 0x70;

            if (*(char **)(sound_slot + 0x88) == self && *(u8 *)(sound_slot + 0x74) != 0)
                snd_stop_voice(slot_index);
        }
        state->slot = -1;
    }
}
