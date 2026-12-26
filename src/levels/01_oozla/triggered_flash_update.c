#include "common.h"
#include "pvars/triggered_flash.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/particles.h"


extern double g_flash_burst_param_c __attribute__((sda));
extern double g_flash_burst_param_b __attribute__((sda));
extern double g_flash_burst_param_a __attribute__((sda));
extern void func_00364DF8(int, int, void *);
extern void func_00329F80(void *, int, int);

/* Hand-adapted from hit_trigger_update. */
extern int g_level_unused_word __attribute__((sda));
extern int g_oozla_intro_timer;
extern int ref_L01_00412E00_00 __attribute__((sda));
/* Counts itself, waits for the player to trigger it and then flashes an effect. */
void triggered_flash_update(Moby *moby) {
    TriggeredFlashVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        ref_L01_00412E00_00 = ref_L01_00412E00_00 + 1;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit(moby, 0x04010000, 0) != 0 && vars->stays_on == 0) {
            ref_L01_00412E00_00 = g_oozla_intro_timer - 1;
            moby_set_state(moby, 2, -1);
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces(moby, &g_flash_burst_param_a, &g_flash_burst_param_b, &g_flash_burst_param_c, 0xFFFF, 0, -1, 0,
                    0xFFFF, 0xFF, 0);
        DeleteMoby(moby);
        break;
    }
}
