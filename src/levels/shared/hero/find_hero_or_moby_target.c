/* The -G8 sibling of hero_start_turn_sway_anim.c for the target search: the moby list count is read through
   $gp as well as through its absolute address. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/math.h"
#include "vector_math.h"
#define WBYTE(p,o) (*(unsigned char *)((char *)(p)+(o)))
#define WSHORT(p,o) (*(short *)((char *)(p)+(o)))
typedef struct {
    float pos[4], velocity[4], previous[4], next[4];
    char *moby;
    int result;
} SearchOutput;
extern short g_decoy_moby_index_list_l04[] MACRO_ADDR __attribute__((sda));
extern Moby *g_moby_pool_start_l04;

/* Picks the hero, or the closest listed moby of class 0xCB or 0x76C in state 3 that lies within
   distance and passes the area (or region) tests, and fills out with its position and motion.
   Returns 0 for the hero, 1 for a moby and 2 when neither qualifies. */
int FindHeroOrMobyTarget(Moby *source, SearchOutput *out, int *areas, int count, void *region,
                      int regionCount, float distance)
{
    Moby *best = g_hero.moby;
    int result = 0;
    char *velocity, *previous, *next;
    int i, j, valid;
    Moby *m;
    float d;

    if (g_hero.state.control_mode == HERO_MODE_CUTSCENE || g_hero.state.current == HERO_STATE_STAND_STILL) {
        best = 0;
        result = 2;
        velocity = (char *)out->velocity;
        previous = (char *)out->previous;
        next = (char *)out->next;
    } else if (count > 0) {
        int i, limit;

        i = 0;
        limit = count - 1;
        do {
            velocity = (char *)out->velocity;
            previous = (char *)out->previous;
            next = (char *)out->next;
        } while (0);
        for (; i < limit; i++) {
            if (IsPointInCuboid(g_hero.motion.pos, areas[i])) {
                best = 0;
                result = 2;
                break;
            }
        }
    } else {
        velocity = (char *)out->velocity;
        previous = (char *)out->previous;
        next = (char *)out->next;
        if (region && regionCount > 0
            && !point_in_path_xy(g_hero.motion.pos, region, regionCount)) {
            best = 0;
            result = 2;
        }
    }
    for (j = 1; j <= g_decoy_moby_index_list_l04[0]; j++) {
        m = &g_moby_pool_start_l04[g_decoy_moby_index_list_l04[j]];
        if (m && (WSHORT(m, 0xAA) == MOBY_CLASS_DECOY || WSHORT(m, 0xAA) == 0x76C /* moby class 1900 */) && WBYTE(m, 0x20) != 0xFE
            && WBYTE(m, 0x20) != 0xFD && WBYTE(m, 0x20) == 3) {
            valid = 1;
            d = vec_distance_xy(source->position, m->position);
            if (distance <= d) {
                valid = 0;
            } else if (count > 0) {
                for (i = 0; i < count - 1; i++) {
                    if (IsPointInCuboid(m->position, areas[i])) {
                        valid = 0;
                        break;
                    }
                }
            } else if (region && regionCount > 0 && !point_in_path_xy(m->position, region, regionCount)) {
                valid = 0;
            }
            if (valid) {
                result = 1;
                best = m;
                distance = d;
            }
        }
    }
    if (best) {
        out->moby = best;
        qcopy(out, best->position);
        qcopy(velocity, best->rot);
        if (best == g_hero.moby) {
            qcopy(previous, g_hero.motion.near_ground_point);
            qcopy(next, g_hero.motion.body_center);
        } else {
            qcopy(next, out);
            out->next[2] += 0.6f;
            qcopy(previous, next);
        }
    } else {
        out->moby = 0;
        qzero(out);
        qzero(velocity);
        qzero(next);
        qzero(previous);
    }
    out->result = result;
    return result;
}
