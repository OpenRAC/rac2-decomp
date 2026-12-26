#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

typedef int Vector __attribute__((mode(TI)));

extern unsigned char *g_moby_l00_list_head __attribute__((sda));
extern float hero_score_target_by_heading(void *, int *, float, float, float, float);
extern float fast_vec_dist(void *, void *);
extern float vec_distance_xy(void *, void *);
extern int IsPointInCuboid(void *, int);
extern int CollLine(void *, void *, int, void *, int);

/* Finds the nearest Swingshot Node in front of the hero and notes whether the hero can grab it. */
void hero_find_swingshot_node_in_front(void)
{
    Moby *node = g_moby_l00_list_head;
    unsigned char *best = 0;
    float closest = 100000000.0f;
    float first[4], second[4];
    int blocked[4];
    g_hero.swing_target_in_sight = 0;
    for (; node; node = node->next) {
        char *data;
        float horizontal, vertical, range, score, heading;
        if (node->oclass != MOBY_CLASS_SWINGSHOT_NODE_2) continue;
        data = node->pvars;
        if (node->flags & MOBY_HIDDEN) continue;
        if (3.0f < g_hero.motion.pos[2] - node->position[2]) continue;
        if (*(float *)(data + 0x20) != 0.0f &&
            *(float *)(data + 0x20) < fast_vec_dist(g_hero.motion.pos, node->position)) continue;
        horizontal = 0.785398244857788086f;
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) horizontal = 1.221730589866638184f;
        vertical = 0.785398244857788086f;
        if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL) vertical = 1.134464144706726074f;
        if (g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON)
            horizontal = vertical = 0.087266474962234497f;
        heading = g_hero.motion.rot[2];
        range = 16.0f;
        if (*(float *)(data + 0x20) != 0.0f) range = *(float *)(data + 0x20);
        score = hero_score_target_by_heading(node, blocked, heading, range, horizontal, vertical);
        if (blocked[0] != 0) continue;
        if ((unsigned char)node->in_view == 0) score += 10.0f;
        if (*(int *)(data + 0x1C) >= 0 && IsPointInCuboid(&g_hero.motion, *(int *)(data + 0x1C))) continue;
        if (score < closest) { closest = score; best = node; }
    }
    g_hero.swing_target = best;
    if (best) {
        *(Vector *)first = *(Vector *)&g_hero.motion;
        first[2] += 0.5f;
        *(Vector *)second = *(Vector *)(best + 0x10);
        if (!CollLine(first, second, 2, 0, 0)) {
            g_hero.swing_target_in_sight = 1;
            g_hero.swing_target_dist = closest;
        }
    }
}
