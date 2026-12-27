#include "common.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "structs/hero.h"
#include "structs/vector.h"


extern int g_game_mode_delay __attribute__((sda));

/* Waits so many frames before a requested game mode starts. */
void game_mode_set_delay_pal(int value) {
    g_game_mode_delay = value;
}


extern int moby_step_controller_pal(void *, void *, float);

extern int moby_step_controller_pal(void *, void *, float);
