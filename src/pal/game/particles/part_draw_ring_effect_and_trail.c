#include "include_asm.h"
#include "names.h"
extern void gfx_append_vu1_preset_c(void);
extern void gfx_draw_shockwave_ring(void *);
extern void part_draw_spinning_billboard_pair(void *, void *, int, float);
extern float g_ring_effect_draw_limit __attribute__((sda));

/* Draws the shockwave ring while it lasts and the spinning billboard pair of the trail. */
void part_draw_ring_effect_and_trail_pal(char *owner)
{
    char *data;
    gfx_append_vu1_preset_c();
    data = *(char **)(owner + 0x68);
    if (*(float *)(data + 0x64) < g_ring_effect_draw_limit)
        gfx_draw_shockwave_ring(owner);
    if (*(int *)(data + 0x78))
        part_draw_spinning_billboard_pair(data + 0x30, data + 0x40, 0, 0.2f);
}
