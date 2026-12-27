#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
typedef float Vector[4] __attribute__((aligned(16)));
extern Moby *g_moby_pool_start_l06;
extern short g_decoy_moby_index_list_l06[] __attribute__((sda));

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ u8 pad_3C[0x4];
    /* 0x40 */ u8 *best;
    /* 0x44 */ s32 kind;
} MobyFindNearestTarget;

/* Find the nearest active target and fill the target's position frames. */
int moby_find_nearest_target(Moby *moby, MobyFindNearestTarget *target, float distance)
{
    Moby *best = g_hero.moby;
    int kind = 0;
    int index;
    if (g_hero.state.control_mode == HERO_MODE_CUTSCENE ||
        g_hero.state.current == HERO_STATE_STAND_STILL) {
        best = 0;
        kind = 2;
    }
    for (index = 1; index <= g_decoy_moby_index_list_l06[0]; index++) {
        Moby *candidate = &g_moby_pool_start_l06[g_decoy_moby_index_list_l06[index]];
        if (candidate &&
            (candidate->oclass == MOBY_CLASS_DECOY ||
             candidate->oclass == MOBY_CLASS_GOLD_DECOY) &&
            candidate->state != MOBY_FREE &&
            candidate->state != MOBY_DELETED &&
            candidate->state == 3) {
            float current = vec_distance_xy(moby->position, candidate->position);
            if (current < distance) {
                best = candidate;
                distance = current;
                kind = 1;
            }
        }
    }
    if (best) {
        target->best = best;
        qcopy(target, best->position);
        qcopy(((u8 *)target + 0x10), best->rot);
        if (best == g_hero.moby) {
            qcopy(((u8 *)target + 0x20), g_hero.motion.near_ground_point);
            qcopy(((u8 *)target + 0x30), g_hero.motion.body_center);
        } else {
            qcopy(((u8 *)target + 0x30), target);
            target->unk_38 += 0.6f;
            qcopy(((u8 *)target + 0x20), ((u8 *)target + 0x30));
        }
    } else {
        *(int *)&target->best = 0;
        qzero(target);
        qzero(((u8 *)target + 0x10));
        qzero(((u8 *)target + 0x30));
        qzero(((u8 *)target + 0x20));
    }
    target->kind = kind;
    return kind;
}
