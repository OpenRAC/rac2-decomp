#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/guard.h"

/* path_hand_state_to_nearest is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give
   retail's grouped `lq`/`sq` with register addresses and keep the instructions around the
   copy on their own side of it. */


extern u16 *g_moby_l12_group_lists[];

/* The path-follower state of an entity: the record fields the nearest-entity hand-over touches. */
typedef struct {
    u8 pad00[0x2B0];
    s32 f2B0;
    s32 f2B4;
    s32 f2B8;
    s32 f2BC;
    s32 f2C0;
    u8 pad2C4[0x2D0 - 0x2C4];
    s32 f2D0;
    s32 f2D4;
    u8 pad2D8[0x2DC - 0x2D8];
    s32 f2DC;
    u16 f2E0;
    u8 pad2E2[0x2EA - 0x2E2];
    u8 f2EA;
    u8 pad2EB[0x302 - 0x2EB];
    u8 f302;
    u8 f303;
} PathState;

extern u8 *D_L12_001B2E9C_base[3] __asm__("D_L12_001B2E9C") __attribute__((sda));

extern s32 g_moby_l12_group_count;

extern u16 D_L12_001B1840_h __asm__("D_L12_001B1840") __attribute__((sda));

extern u8 *g_path_zone_table[];


/* Hands the object's path state to the nearest eligible entity of its group. */
void path_hand_state_to_nearest(Moby *moby)
{
    GuardVars *state = moby->pvars;
    Moby *bestEntity;
    f32 bestDistance;
    f32 origin[4];
    u16 *entry;
    Moby *entity;
    PathState *entityState;
    f32 distance;

    if (state->shield_path != -1) {
        *(VecQuad *)origin = *(VecQuad *)(g_path_zone_table[state->shield_path] + 0x10);
        bestEntity = 0;
        bestDistance = 100000.0f;
        for (entry = g_moby_l12_group_lists[moby->group];
             moby->group != MOBY_NO_GROUP && moby->group <= g_moby_l12_group_count && entry != 0 &&
             ((entry != 0 && (s16)entry[-1] >= 0) || entry == g_moby_l12_group_lists[moby->group]);
             entry++) {
            entity = D_L12_001B2E9C_base[0] + ((*entry & 0x7FFF) << 8);
            if (entity == 0)
                break;
            entityState = entity->pvars;
            distance = vec_distance_xy(entity->position, origin);
            if (entityState != 0 && (entityState->f302 & 1)) {
                if (distance < bestDistance) {
                    bestDistance = distance;
                    bestEntity = entity;
                }
            }
        }
        if (bestEntity != 0) {
            PathState *target = bestEntity->pvars;

            target->f2B0 = state->walk_path;
            target->f2B4 = state->leave_area;
            target->f2B8 = state->target_in_leave_area;
            target->f2BC = state->follows_shield;
            target->f2C0 = state->shield_path;
            target->f2D0 = state->starts_absent;
            target->f2D4 = state->shield_moby;
            target->f2E0 = D_L12_001B1840_h;
            target->f2DC = state->shield_path;
            target->f2EA = 1;
            target->f302 = 2;
            target->f303 = (*(u8 *)((u8 *)state + 0x303));
        }
    }
}
