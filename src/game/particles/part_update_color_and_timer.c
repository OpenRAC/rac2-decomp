#include "common.h"
#include "structs/particle.h"

extern int g_color_timer_decrement __attribute__((sda));
extern int color_decrease_alpha(void *packed, int amount);

/* Updates a particle that loses the same amount of alpha each frame until its timer runs out. */
void part_update_color_and_timer(Particle *particle)
{
    color_decrease_alpha(&particle->color, g_color_timer_decrement);
    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
    }
}
