#include "common.h"
#include "pvars/yeedil_boss.h"
#include "structs/moby.h"
#include "game/moby.h"

extern Moby *g_moby_pool_start_l20 __attribute__((sda));
extern void *glow_effect_create(char *, char *, int, int);

/* Sets up the linked child moby at the target and returns it, or returns nothing if it is busy. (PAL) */
char *moby_activate_linked_child_pal(Moby *moby, char *target) {
    YeedilBossVars *state = moby->pvars;
    Moby *child_address = &g_moby_pool_start_l20[state->child_index];

    if (moby_is_first_state(child_address) != 0) {
        moby_start_path_movement(child_address, moby, target);
        glow_effect_create((char *)child_address, (char *)(child_address->position), 0x12C, 0);
        return (char *)child_address;
    }
    return 0;
}
