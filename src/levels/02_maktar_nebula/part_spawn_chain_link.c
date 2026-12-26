#include "common.h"
#include "structs/particle.h"
#include "vector_math.h"

/* part_spawn_chain_link is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give retail's grouped `lq`/`sq`
   with register addresses and keep the instructions around the copy on their own side of it. */

#include "structs/vector.h"

typedef struct {
    u8 pad00[0x78];
    u8 *ids;
} L02_Palette;

extern L02_Palette g_chain_link_palette;

/* Creates one link of the glowing chain, joins it to the previous link and returns it. */
char *part_spawn_chain_link(VecQuad *pos, char *prev, int flag, float scale) {
    Particle *node = part_alloc(0x1E);
    char *tail;
    char *ptail;

    if (node != 0) {
        tail = node->data;
        node->color = 0x80808080;
        node->draw_range = FloatToInt(4.0f) + 0x40;
        node->blend = 0x44;
        node->spin = 0x20;
        node->size = scale * 210000.0f;
        node->shape = 0;
        if (pos != 0) {
            *(VecQuad *)node->position = *pos;
            *(short *)(tail + 0x1E) = 1;
        } else {
            *(VecQuad *)node->position = *(VecQuad *)(prev + 0x10);
            node->position[2] -= 0.15f;
            *(short *)(tail + 0x1E) = 0;
        }
        if (flag == 0)
            *(short *)(tail + 0x1E) = 0xFF;
        node->texture = g_chain_link_palette.ids[0];
        if (prev != 0) {
            ptail = prev + 0x20;
            if (node->texture == *(u8 *)(prev + 2))
                node->texture = g_chain_link_palette.ids[1];
            *(char **)(tail + 0x10) = prev;
            *(char **)(ptail + 0x14) = node;
        } else {
            *(char **)(tail + 0x10) = 0;
        }
    }
    return node;
}
