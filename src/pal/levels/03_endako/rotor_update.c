#include "common.h"
#include "pal_units.h"
#include "game/audio.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/math.h"

#include "structs/moby.h"
#include "structs/voice.h"
extern f32 g_rotor_spin_speed __attribute__((sda));
extern f32 g_rotor_roll_speed __attribute__((sda));
extern f32 g_rotor_speed_table[2] __attribute__((sda));
typedef struct { f32 scale; f32 spin; f32 wobble[2]; f32 roll; f32 fade; s32 slot; } SpinState;
extern void rotor_draw(void);

/* Updates a spinning rotor: spins and wobbles it, draws it, fades it out when hit, and loops its sound. (PAL) */
void rotor_update_pal(char *moby)
{
    Moby *self = moby;
    SpinState *vars = self->pvars;

    switch (self->state) {
    case 0:
        self->scale = self->pclass->scale * vars->scale;
        moby_set_state(self, 1, -1);
        self->flags |= MOBY_HIDDEN;
        self->in_view = 0;
        vars->fade = 1.0f;
        break;
    case 1: {
        f32 angle_scale = PAL_SPEED(DEG_PER_SEC(1));
        f32 *speed_table = g_rotor_speed_table;
        f32 *wobble_angle = vars->wobble;
        s32 i;

        vars->spin = FastAddRotations(vars->spin, g_rotor_spin_speed * angle_scale);
        vars->roll = FastAddRotations(vars->roll, g_rotor_roll_speed * angle_scale);
        for (i = 1; i >= 0; i--) {
            *wobble_angle = FastAddRotations(*wobble_angle, *speed_table * 0.0003490659f);
            wobble_angle++;
            speed_table++;
        }
        gfx_add_draw_callback_first(rotor_draw, self);
        if (flag_is_third_pending_set(self) != 0) {
            ApproachValue(&vars->fade, 0.0f, PAL_SPEED(PER_SEC(2)));
            if (vars->fade <= 0.0f) {
                moby_set_state(self, 2, -1);
                self->collision = 0;
            }
        }
        break;
    }
    }
    if (self->state == 1) {

        if (g_sound_state.voices[vars->slot].moby != self || g_sound_state.voices[vars->slot].state == 0)
            vars->slot = PlayMobySound(0, 4, self);
    } else {
        s32 slot_index = vars->slot;

        if (slot_index != -1) {

            if (g_sound_state.voices[slot_index].moby == self && g_sound_state.voices[slot_index].state != 0)
                snd_stop_voice(slot_index);
        }
        vars->slot = -1;
    }
}
