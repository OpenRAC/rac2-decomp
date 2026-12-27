#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/swingshot_node.h"
#include "game/math.h"
#include "game/collision.h"


extern unsigned char *g_moby_list_head_l00 __attribute__((sda));
extern float hero_score_target_by_heading(void *, int *, float, float, float, float);

/* Finds the nearest Swingshot Node in front of the hero and notes whether the hero can grab it. */
void hero_find_swingshot_node_in_front(void)
{
    Moby *node = g_moby_list_head_l00;
    Moby *best = 0;
    float closest = 100000000.0f;
    float first[4], second[4];
    int blocked[4];
    g_hero.swing_target_in_sight = 0;
    for (; node; node = node->next) {
        SwingshotNodeVars *data;
        float horizontal, vertical, range, score, heading;
        if (node->oclass != MOBY_CLASS_SWINGSHOT_NODE_2) continue;
        data = node->pvars;
        if (node->flags & MOBY_HIDDEN) continue;
        if (3.0f < g_hero.motion.pos[2] - node->position[2]) continue;
        if (data->max_range != 0.0f &&
            data->max_range < fast_vec_dist(g_hero.motion.pos, node->position)) continue;
        horizontal = DEG(45);
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) horizontal = DEG(70);
        vertical = DEG(45);
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) vertical = DEG(65);
        if (g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON)
            horizontal = vertical = DEG(5);
        heading = g_hero.motion.rot[2];
        range = 16.0f;
        if (data->max_range != 0.0f) range = data->max_range;
        score = hero_score_target_by_heading(node, blocked, heading, range, horizontal, vertical);
        if (blocked[0] != 0) continue;
        if ((unsigned char)node->in_view == 0) score += 10.0f;
        if (data->clip_volume >= 0 && IsPointInCuboid(g_hero.motion.pos, data->clip_volume)) continue;
        if (score < closest) { closest = score; best = node; }
    }
    g_hero.swing_target = best;
    if (best) {
        vec_copy(first, &g_hero.motion);
        first[2] += 0.5f;
        vec_copy(second, best->position);
        if (!CollLine(first, second, 2, 0, 0)) {
            g_hero.swing_target_in_sight = 1;
            g_hero.swing_target_dist = closest;
        }
    }
}
