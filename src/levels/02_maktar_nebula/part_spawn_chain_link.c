#include "common.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "globals/chain_link_palette.h"

/* part_spawn_chain_link is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give retail's grouped `lq`/`sq`
   with register addresses and keep the instructions around the copy on their own side of it. */

#include "structs/vector.h"

extern ChainLinkPalette g_particle_texture_table_l02;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u8 *prev;
    /* 0x14 */ u8 pad_14[0xA];
    /* 0x1E */ s16 unk_1E;
} PartSpawnChainLinkTail;

/* Creates one link of the glowing chain, joins it to the previous link and returns it. */
char *part_spawn_chain_link(VecQuad *pos, Particle *prev, int flag, float scale) {
    Particle *node = part_alloc(PARTICLE_LINKED_EFFECT);
    PartSpawnChainLinkTail *tail;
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
            tail->unk_1E = 1;
        } else {
            vec_copy(node->position, prev->position);
            node->position[2] -= 0.15f;
            tail->unk_1E = 0;
        }
        if (flag == 0)
            tail->unk_1E = 0xFF;
        node->texture = g_particle_texture_table_l02.ids_078[0];
        if (prev != 0) {
            ptail = prev->data;
            if (node->texture == prev->texture)
                node->texture = g_particle_texture_table_l02.ids_078[1];
            tail->prev = prev;
            *(char **)(ptail + 0x14) = node;
        } else {
            tail->prev = 0;
        }
    }
    return node;
}
