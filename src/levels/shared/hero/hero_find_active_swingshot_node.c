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

/* Finds the nearest Swingshot Node that is switched on and in front of the hero. It also copies
 * the node's settings and says if the hero can reach it. */
int hero_find_active_swingshot_node(void)
{
    Moby *node;
    unsigned char *best;
    float closest;
    float first[4], second[4];
    int blocked[4];
    if (g_hero.state.control_mode == HERO_MODE_GRAPPLE) return g_hero.grapple_target_in_sight;
    {
        best = 0;
        closest = 100000000.0f;
        g_hero.grapple_target_in_sight = 0;
        for (node = g_moby_l00_list_head; node; node = node->next) {
            char *data;
            float horizontal, vertical, heading, range, score;
            if (node->oclass != MOBY_CLASS_SWINGSHOT_NODE) continue;
            if (node->flags & MOBY_HIDDEN) continue;
            if ((node->flags & MOBY_IS_TARGET) == 0) continue;
            data = node->pvars;
            if (*(int *)data != 0) continue;
            if (*(float *)(data + 0x20) != 0.0f &&
                *(float *)(data + 0x20) < fast_vec_dist(g_hero.motion.pos, node->position)) continue;
            horizontal = 0.5235988497734069824f;
            vertical = -1.0f;
            if (g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON)
                horizontal = vertical = 0.087266474962234497f;
            heading = g_hero.motion.rot[2];
            if (g_hero.state.control_mode == HERO_MODE_GRIND) heading = g_hero.rail_dir_yaw;
            range = 30.0f;
            if (*(float *)(data + 0x20) != 0.0f) range = *(float *)(data + 0x20);
            score = hero_score_target_by_heading(node, blocked, heading, range, horizontal, vertical);
            if (blocked[0] != 0) continue;
            if (vec_distance_xy(g_hero.motion.pos, node->position) < 4.0f) continue;
            if ((unsigned char)node->in_view == 0) score += 10.0f;
            if (*(int *)(data + 0x1C) >= 0 && IsPointInCuboid(&g_hero.motion, *(int *)(data + 0x1C))) continue;
            if (score < closest) { closest = score; best = node; }
        }
        if (best) {
            unsigned char *data;
            float value;
            g_hero.grapple_target = best;
            *(Vector *)first = *(Vector *)&g_hero.motion;
            first[2] += 0.5f;
            *(Vector *)second = *(Vector *)(best + 0x10);
            data = *(unsigned char **)(best + 0x68);
            g_hero.grapple_hangs = *(int *)(data + 8);
            value = *(float *)(data + 4);
            g_hero.grapple_target_dist = closest;
            g_hero.grapple_target_radius = value;
            if (!CollLine(first, second, 2, 0, 0)) g_hero.grapple_target_in_sight = 1;
        }
    }
    return g_hero.grapple_target_in_sight;
}
