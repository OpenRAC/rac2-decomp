#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/guard.h"


/* path_hand_state_to_nearest_pal, the PAL copy of path_hand_state_to_nearest: the same C, with the value
   stored in f2E0 scaled to 50 Hz. A unit of its own: it needs the opt-in quadword-copy profile and its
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

extern s32 g_guard_cooldown_max __attribute__((sda));

extern u8 *g_path_zone_table[];


/* Hands the object's path state to the nearest eligible entity of its group. */
void path_hand_state_to_nearest_pal(Moby *moby)
{
    GuardVars *state = moby->pvars;
    Moby *nearest;
    f32 nearest_dist;
    f32 vec[4];
    u16 *list_entry;
    Moby *other;
    PathState *other_state;
    f32 dist;

    if (state->shield_path != -1) {
        *(VecQuad *)vec = *(VecQuad *)(g_path_zone_table[state->shield_path] + 0x10);
        nearest = 0;
        nearest_dist = 100000.0f;
        for (list_entry = g_moby_l12_group_lists[moby->group];
             moby->group != MOBY_NO_GROUP && moby->group <= g_moby_l12_group_count && list_entry != 0 &&
             ((list_entry != 0 && (s16)list_entry[-1] >= 0) || list_entry == g_moby_l12_group_lists[moby->group]);
             list_entry++) {
            other = D_L12_001B2E9C_base[0] + ((*list_entry & 0x7FFF) << 8);
            if (other == 0)
                break;
            other_state = other->pvars;
            dist = vec_distance_xy(other->position, vec);
            if (other_state != 0 && (other_state->f302 & 1)) {
                if (dist < nearest_dist) {
                    nearest_dist = dist;
                    nearest = other;
                }
            }
        }
        if (nearest != 0) {
            PathState *dest_state = nearest->pvars;

            dest_state->f2B0 = state->walk_path;
            dest_state->f2B4 = state->leave_area;
            dest_state->f2B8 = state->target_in_leave_area;
            dest_state->f2BC = state->follows_shield;
            dest_state->f2C0 = state->shield_path;
            dest_state->f2D0 = state->starts_absent;
            dest_state->f2D4 = state->shield_moby;
            dest_state->f2E0 = ((s32)g_guard_cooldown_max * 5 + 2) / 6;
            dest_state->f2DC = state->shield_path;
            dest_state->f2EA = 1;
            dest_state->f302 = 2;
            dest_state->f303 = (*(u8 *)((u8 *)state + 0x303));
        }
    }
}
