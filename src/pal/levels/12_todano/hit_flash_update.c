#include "common.h"
#include "pvars/flash4364.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/audio.h"

extern double g_hit_flash_explode_value_a __attribute__((sda));
extern double g_hit_flash_explode_value_b __attribute__((sda));
extern double g_hit_flash_explode_value_c __attribute__((sda));
extern void part_explode_object_into_pieces_pal(void *, void *, void *, void *, int, int, int, int, int, int, int);
extern int g_hit_flash_explode_value_d __attribute__((sda));

/* Hand-adapted from hit_trigger_update. */
/* Waits until the hero hits it, then plays a flash, a sound and an effect (PAL: 50 Hz timings). */
void hit_flash_update_l12_pal(Moby *self) {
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
        part_explode_object_into_pieces_pal(self, &g_hit_flash_explode_value_c, &g_hit_flash_explode_value_b, &g_hit_flash_explode_value_a, 0xFFFF, 0, g_hit_flash_explode_value_d, 0,
                    0xFFFF, 0xFF, 0);
        moby_spawn_child_l00(self, 0x110D, 0);
        DeleteMoby(self);
        break;
    }
}
