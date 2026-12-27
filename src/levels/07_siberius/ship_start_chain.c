#include "common.h"
#include "structs/path.h"
#include "units.h"
#include "structs/moby.h"
#include "pvars/siberius_ship.h"
#include "structs/vector.h"
#include "vector_math.h"

/* Quadword copies, the spelling -frac2-qcopy lowers to lq/sq through address registers. */

extern void ship_build_joint_pointers(u8 *a);
extern void group_walk_entities(u8 *a);
extern void boss_place_attached_parts(u8 *a);
extern LevelPath *g_paths_l07[];
extern u16 *g_moby_group_lists_l07[];
extern f32 g_ship_chain_fast_scale __attribute__((sda));
extern f32 g_ship_chain_slow_scale __attribute__((sda));
extern f32 g_ship_chain_time_offsets[5] SDATA(D_L07_001B1770);
extern s32 g_moby_group_count_l07;
/* `sda` on an array of unknown size: cc1 emits the one-instruction load, which the assembler
   expands absolute (`lui $r` / `lw $r,%lo($r)`), as retail has it. */
extern Moby *g_moby_pool_start_l07[] __attribute__((sda));

/* The chain of the state record: five times at +0xE0 and the five members at +0xF4. Indexing
   the member arrays (not pointer arithmetic) keeps `times[i - 1]`'s own scaled index and the
   base-first address additions retail has. */
typedef struct {
    u8 pad[0xE0];
    f32 times[5];
    u8 *ents[5];
} SiberiusChain;

/* Starts the chain of the object's group: the rates at +0x1A0/+0x1A4 from 1 / the length of
   record g_paths_l07[state + 0x90] (its points at +0x10 and +0x20), then for i = 1 to 4 every
   entity of the group whose class is 0x11D9 + i: shown, scaled like the object, its time
   accumulated from g_ship_chain_time_offsets, stored as member i and set up. */
void ship_start_chain(Moby *moby)
{
    SiberiusShipVars *state = moby->pvars;
    LevelPath *base;
    f32 inv, slow, fast;
    f32 scale;
    s32 i;
    u16 *entry;
    Moby *member;
    SiberiusShipVars *member_vars;

    base = g_paths_l07[state->pathid];
    inv = 1.0f / fast_vec_dist((unsigned char *)base->points, &base->points[1]);
    fast = inv * PER_SEC(1) * g_ship_chain_fast_scale;
    slow = inv * PER_SEC_SQ(1) * g_ship_chain_slow_scale;
    state->fly_height = 0;
    state->ship_part = moby;
    state->ride.flags |= 2;
    state->unk_0E0 = 0;
    state->chain_speed_slow = slow;
    state->chain_speed_fast = fast;
    vec_copy(state->ride.last_rot, moby->rot);
    ship_build_joint_pointers(moby);
    moby->flags |= MOBY_HIDDEN;
    moby->in_view = 0;
    scale = moby->scale / moby->pclass->scale;
    if (moby->group != MOBY_NO_GROUP) {
        for (i = 1; i < 5; i++) {
            for (entry = g_moby_group_lists_l07[moby->group];
                 moby->group != MOBY_NO_GROUP && moby->group <= g_moby_group_count_l07 && entry != 0 &&
                 ((entry != 0 && (s16)entry[-1] >= 0) || entry == g_moby_group_lists_l07[moby->group]);
                 entry++) {
                member = &g_moby_pool_start_l07[0][*entry & 0x7FFF];
                if (member == 0)
                    break;
                if (member->oclass == i + 0x11D9 /* moby class 4569 + i */) {
                    member->flags |= MOBY_HIDDEN;
                    member->in_view = 0;
                    member->scale = member->pclass->scale * scale;
                    member_vars = member->pvars;
                    member->flags |= MOBY_NO_UPDATE | MOBY_HAS_BLOCKS;
                    member_vars->blocks.ride = &member_vars->ride;
                    member_vars->ride.flags = 2;
                    vec_copy(member_vars->ride.last_rot, member->rot);
                    ((SiberiusChain *)state)->times[i] =
                        ((SiberiusChain *)state)->times[i - 1] + g_ship_chain_time_offsets[i];
                    ((SiberiusChain *)state)->ents[i] = member;
                    group_walk_entities(member);
                    boss_place_attached_parts(member);
                    ship_build_joint_pointers(member);
                }
            }
        }
    }
}
