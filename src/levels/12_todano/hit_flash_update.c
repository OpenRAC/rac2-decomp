#include "common.h"
#include "pvars/flash4364.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/audio.h"


extern double ref_L12_00420838_00 __attribute__((sda));
extern double ref_L12_00420838_01 __attribute__((sda));
extern double ref_L12_00420838_02 __attribute__((sda));
extern int ref_L12_00420838_03 __attribute__((sda));

/* Hand-adapted from hit_trigger_update. */
/* Waits until the hero hits it, then plays a flash, a sound and an effect. */
void hit_l12_flash_update(Moby *self) {
    Flash4364Vars *vars = self->pvars;

    switch (self->state) {
    case 0:
        moby_set_state(self, 1, -1);
        break;
    case 1:
        if (moby_get_hit(self, 0x04010000, 0) != 0 && vars->unk_00 == 0) {
            moby_set_state(self, 2, -1);
            PlayMobySound(0, 0, self);
        }
        self->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces(self, &ref_L12_00420838_02, &ref_L12_00420838_01, &ref_L12_00420838_00, 0xFFFF, 0, ref_L12_00420838_03, 0,
                    0xFFFF, 0xFF, 0);
        moby_l00_spawn_child(self, 0x110D, 0);
        DeleteMoby(self);
        break;
    }
}
