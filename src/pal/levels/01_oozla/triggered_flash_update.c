#include "common.h"
#include "pvars/triggered_flash.h"
#include "structs/moby.h"

extern double g_fade_in_param_c __attribute__((sda));
extern double g_fade_in_param_b __attribute__((sda));
extern double g_fade_in_param_a __attribute__((sda));
extern void moby_set_state(unsigned char *, int, int);
extern void *moby_get_hit(unsigned char *, int, int);
extern void part_explode_object_into_pieces_pal(void *, void *, void *, void *, int, int, int, int, int, int, int);
extern void DeleteMoby(void *);
extern int g_oozla_intro_timer;
extern int ref_L01_00412E00_00 __attribute__((sda));

/* Breakable flash object: waits for a hit, then bursts into pieces and removes itself (PAL copy). */
void triggered_flash_update_pal(Moby *moby) {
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
        part_explode_object_into_pieces_pal(moby, &g_fade_in_param_a, &g_fade_in_param_b, &g_fade_in_param_c, 0xFFFF, 0, -1, 0,
                    0xFFFF, 0xFF, 0);
        DeleteMoby(moby);
        break;
    }
}
