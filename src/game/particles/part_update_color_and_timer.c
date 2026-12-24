#include "structs/particle.h"

extern int g_color_timer_decrement __attribute__((sda));
extern int moby_decrement_top_byte(void *packed, int amount);

/* Updates a particle that loses the same amount of alpha each frame until its timer runs out. */
void part_update_color_and_timer(Particle *particle)
{
    moby_decrement_top_byte(&particle->color, g_color_timer_decrement);
    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
    }
}
