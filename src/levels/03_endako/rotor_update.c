#include "common.h"
#include "units.h"
#include "game/audio.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/math.h"
/* State update: advances the spin and two wobble angles, fades out on its trigger and keeps the sound slot. */
#include "structs/moby.h"

extern f32 g_rotor_spin_speed __attribute__((sda));
extern f32 g_rotor_roll_speed __attribute__((sda));
extern f32 g_rotor_speed_table[2] __attribute__((sda));
extern char g_sound_l03_slot_table[];
typedef struct { f32 scale; f32 spin; f32 wobble[2]; f32 roll; f32 fade; s32 slot; } SpinState;
extern void rotor_draw(void);

/* Updates the spinning, wobbling rotor object. It keeps turning, fades out when its trigger is on, and looks after its looping sound. */
void rotor_update(char *moby)
{
    Moby *self = moby;
    SpinState *state = self->pvars;

    switch (self->state) {
    case 0:
        self->scale = self->pclass->scale * state->scale;
        moby_set_state(self, 1, -1);
        self->flags |= MOBY_HIDDEN;
        self->in_view = 0;
        state->fade = 1.0f;
        break;
    case 1: {
        f32 angle_scale = DEG_PER_SEC(1);
        f32 *speed_table = g_rotor_speed_table;
        f32 *wobble_angle = state->wobble;
        s32 i;

        state->spin = FastAddRotations(state->spin, g_rotor_spin_speed * angle_scale);
        state->roll = FastAddRotations(state->roll, g_rotor_roll_speed * angle_scale);
        for (i = 1; i >= 0; i--) {
            *wobble_angle = FastAddRotations(*wobble_angle, *speed_table * 0.00029088825f);
            wobble_angle++;
            speed_table++;
        }
        gfx_add_draw_callback_first(rotor_draw, self);
        if (flag_is_third_pending_set(self) != 0) {
            ApproachValue(&state->fade, 0.0f, PER_SEC(2));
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
