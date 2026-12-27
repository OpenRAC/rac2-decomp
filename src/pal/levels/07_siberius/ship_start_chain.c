#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "pvars/siberius_ship.h"
#include "structs/vector.h"
extern void ship_build_joint_pointers(u8 *a);
extern void group_walk_entities(u8 *a);
extern void boss_place_attached_parts(u8 *a);
extern LevelPath *g_paths_l07[];
extern u16 *g_moby_group_lists_l07[];
extern f32 g_ship_chain_fast_scale __attribute__((sda));
extern f32 g_ship_chain_slow_scale __attribute__((sda));
extern f32 g_ship_chain_time_offsets[5] SDATA(D_L07_001B1770);
extern s32 g_moby_group_count_l07;
extern Moby *g_moby_pool_start_l07[] __attribute__((sda));
typedef struct {
    u8 pad[0xE0];
    f32 times[5];
    u8 *ents[5];
} SiberiusChain;

/* Starts the chain of the object's group: the rates at +0x1A0/+0x1A4 from 1 / the length of
   record g_paths_l07[state + 0x90] (its points at +0x10 and +0x20), then for i = 1 to 4 every
   entity of the group whose class is 0x11D9 + i: shown, scaled like the object, its time
   accumulated from g_ship_chain_time_offsets, stored as member i and set up. */
void ship_start_chain_pal(Moby *moby)
{
    SiberiusShipVars *vars = moby->pvars;
    LevelPath *path;
    f32 inv_length, slow, fast;
    f32 scale;
    s32 i;
    u16 *group_ptr;
    Moby *member;
    SiberiusShipVars *member_vars;

    path = g_paths_l07[vars->pathid];
    inv_length = 1.0f / fast_vec_dist((unsigned char *)path->points, &path->points[1]);
    fast = inv_length * PAL_SPEED(PER_SEC(1)) * g_ship_chain_fast_scale;
    slow = inv_length * PAL_ACCEL(PER_SEC_SQ(1)) * g_ship_chain_slow_scale;
    vars->fly_height = 0;
    vars->ship_part = moby;
    vars->draw_flags |= 2;
    vars->unk_0E0 = 0;
    vars->unk_1A4 = slow;
    vars->unk_1A0 = fast;
    vec_copy(vars->start_rotation, moby->rot);
    ship_build_joint_pointers(moby);
    moby->flags |= MOBY_HIDDEN;
    moby->in_view = 0;
    scale = moby->scale / moby->pclass->scale;
    if (moby->group != MOBY_NO_GROUP) {
        for (i = 1; i < 5; i++) {
            for (group_ptr = g_moby_group_lists_l07[moby->group];
                 moby->group != MOBY_NO_GROUP && moby->group <= g_moby_group_count_l07 && group_ptr != 0 &&
                 ((group_ptr != 0 && (s16)group_ptr[-1] >= 0) || group_ptr == g_moby_group_lists_l07[moby->group]);
                 group_ptr++) {
                member = &g_moby_pool_start_l07[0][*group_ptr & 0x7FFF];
                if (member == 0)
                    break;
                if (member->oclass == i + 0x11D9) {
                    member->flags |= MOBY_HIDDEN;
                    member->in_view = 0;
                    member->scale = member->pclass->scale * scale;
                    member_vars = member->pvars;
                    member->flags |= MOBY_NO_UPDATE | MOBY_HAS_BLOCKS;
                    member_vars->blocks.ride = member_vars->pad_020;
                    member_vars->draw_flags = 2;
                    vec_copy(member_vars->start_rotation, member->rot);
                    ((SiberiusChain *)vars)->times[i] =
                        ((SiberiusChain *)vars)->times[i - 1] + g_ship_chain_time_offsets[i];
                    ((SiberiusChain *)vars)->ents[i] = member;
                    group_walk_entities(member);
                    boss_place_attached_parts(member);
                    ship_build_joint_pointers(member);
                }
            }
        }
    }
}
