/* SPDX-License-Identifier: MIT */
#include "names.h"
#include "common.h"
#include "pal_units.h"
#include "pvars/hero_lightning_burst.h"
#include "structs/trail_node.h"
#include "structs/vector.h"
#include "vector_math.h"

/* Takes the first free trail node for an owner, starts it at a place (from the hero) and counts it in the owner's own
   data. */
void part_claim_trail_node_pal(Moby *owner, void *position, int max_alpha)
{
    TrailNode *nodes = g_trail_nodes;
    int divisor = 6; /* KEPT: its own variable, for the order of the loads */
    int second_color = 0x800000; /* blue */
    HeroLightningBurstVars *node_count = owner->pvars;
    f32 *velocity = nodes->velocity;
    TrailNode *node = nodes;
    TrailNode *end = node + TRAIL_NODE_COUNT;
    float turn;
    int life;

    do {
        if (node->owner == 0) {
            node->owner = owner;
            node->max_alpha = max_alpha;
            vec_copy(node->position, position);
            vec_clear_128(velocity);
            node->second_color = second_color;
            node->size = math_random_float_range(0.1f, 0.3f);
            node->second_size = math_random_float_range(0.4f, 0.5f);
            life = ((s32)math_random_int_range(25, 40) * 5 + 2) / divisor;
            node->timer = life;
            node->life = life;
            node->angle = math_random_angle();
            turn = math_random_signed_float_range(180.0f, 360.0f);
            node->turn_speed = turn * PAL_SPEED(DEG_PER_SEC(1));
            node_count->node_count += 1;
            break;
        }
        node++;
        velocity = (f32 *)((TrailNode *)velocity + 1);
        /* KEPT: the addresses are compared as signed numbers. */
    } while ((long)node < (long)end);
}
