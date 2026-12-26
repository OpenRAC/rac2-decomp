#include "common.h"
#include "structs/moby.h"

typedef int Vector __attribute__((mode(TI)));
typedef struct {
    unsigned char pad0[0x80]; float position[4];
    unsigned char pad1[8]; float heading;
    unsigned char pad2[0x64C - 0x9C]; float alternate_heading;
    unsigned char pad3[0xAA4 - 0x650]; void *selected_aa4; int ready_aa8;
    unsigned char pad4[12]; int value_ab8;
    unsigned char pad5[4]; int value_ac0; float score_ac4;
    unsigned char pad6[8]; void *selected_ad0;
    unsigned char pad7[4]; float score_ad8;
    unsigned char pad8[2]; short ready_ade;
    unsigned char pad9[0xB10 - 0xAE0]; void *selected_b10; int ready_b14;
    unsigned char pad10[0x2294 - 0xB18]; int mode, field_2298, state;
} HeroSelectionState;
extern HeroSelectionState g_hero_state;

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
    g_hero_state.ready_ade = 0;
    for (; node; node = node->next) {
        char *data;
        float horizontal, vertical, range, score, heading;
        if (node->oclass != MOBY_CLASS_SWINGSHOT_NODE_2) continue;
        data = node->pvars;
        if (node->flags & 1) continue;
        if (3.0f < g_hero_state.position[2] - node->position[2]) continue;
        if (*(float *)(data + 0x20) != 0.0f &&
            *(float *)(data + 0x20) < fast_vec_dist(g_hero_state.position, node->position)) continue;
        horizontal = 0.785398244857788086f;
        if (g_hero_state.mode == 0x2C) horizontal = 1.221730589866638184f;
        vertical = 0.785398244857788086f;
        if (g_hero_state.mode == 0x2C) vertical = 1.134464144706726074f;
        if (g_hero_state.mode == 1 || g_hero_state.mode == 0x1D)
            horizontal = vertical = 0.087266474962234497f;
        heading = g_hero_state.heading;
        range = 16.0f;
        if (*(float *)(data + 0x20) != 0.0f) range = *(float *)(data + 0x20);
        score = hero_score_target_by_heading(node, blocked, heading, range, horizontal, vertical);
        if (blocked[0] != 0) continue;
        if ((unsigned char)node->in_view == 0) score += 10.0f;
        if (*(int *)(data + 0x1C) >= 0 && IsPointInCuboid(g_hero_state.position, *(int *)(data + 0x1C))) continue;
        if (score < closest) { closest = score; best = node; }
    }
    g_hero_state.selected_ad0 = best;
    if (best) {
        *(Vector *)first = *(Vector *)g_hero_state.position;
        first[2] += 0.5f;
        *(Vector *)second = *(Vector *)(best + 0x10);
        if (!CollLine(first, second, 2, 0, 0)) {
            g_hero_state.ready_ade = 1;
            g_hero_state.score_ad8 = closest;
        }
    }
}
