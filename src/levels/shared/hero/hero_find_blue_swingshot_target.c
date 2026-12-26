#include "names.h"
/* func_L00_002C40C0 (544 bytes, 25 places), in its own -G8 unit: the list head
 * D_L00_001B1EA8 is read through $gp, and this function's view of g_hero differs
 * from the HeroProbeState declared in L00_002C2DE8-g8.c. The byte and flag tests read
 * their fields into int locals first: a zero-extending load from memory is one RTL insn,
 * while a test shortened to QImode/HImode loads and extends separately. Those two insns
 * decide loop.c's hoisting (threshold * savings * lifetime >= loop insns): 0x99D moves in
 * the first loop pass, then the ((HeroSelectionState *)g_hero) copy, 1 and 0x1D in the rerun, as in retail. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern unsigned char *g_moby_l00_list_head __attribute__((sda));
extern int flag_is_third_pending_set(void *);
extern float hero_score_target_by_heading(char *, float, float, int *, float, float);
extern float vec_distance_xy(void *, void *);
extern int CollLine(void *, void *, int, void *, int);

/* Looks through the object list for the best Blue Swingshot Target in front of the hero. It remembers
 * the closest one that is in view, and says if the hero can reach it. */
int hero_find_blue_swingshot_target(void)
{
    Moby *node;
    unsigned char *best;
    float score, closest;
    float first[4], second[4];
    int blocked;
    if (g_hero.state.control_mode == HERO_MODE_PULL) return g_hero.pull_target_in_sight;
    best = 0;
    closest = 100000000.0f;
    g_hero.pull_target_in_sight = 0;
    node = g_moby_l00_list_head;
    if (node) {
        do {
            float horizontal, vertical, heading;
            int flags, active;
            if (node->oclass != MOBY_CLASS_BLUE_SWINGSHOT_TARGET) continue;
            flags = node->flags;
            if (flags & 1) continue;
            if (flag_is_third_pending_set(node)) continue;
            horizontal = 0.5235988497734069824f;
            vertical = -1.0f;
            if (g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON)
                horizontal = vertical = 0.087266474962234497f;
            heading = g_hero.motion.rot[2];
            if (g_hero.state.control_mode == HERO_MODE_GRIND) heading = g_hero.rail_dir_yaw;
            score = hero_score_target_by_heading((char *)node, heading, 30.0f, &blocked, horizontal, vertical);
            if (blocked != 0) continue;
            if (vec_distance_xy((&g_hero.motion), node->position) < 4.0f) continue;
            active = node->in_view;
            if (active == 0) score += 10.0f;
            if (score < closest) { closest = score; best = node; }
        } while ((node = node->next) != 0);
    }
    if (best) {
        g_hero.pull_target = best;
        qcopy(first, (&g_hero.motion));
        first[2] += 0.5f;
        qcopy(second, best + 0x10);
        if (!CollLine(first, second, 2, 0, 0)) g_hero.pull_target_in_sight = 1;
    }
    return g_hero.pull_target_in_sight;
}
