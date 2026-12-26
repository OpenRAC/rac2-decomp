#include "common.h"
#include "structs/moby.h"
#include "pvars/siberius_ship.h"
#include "structs/vector.h"
#include "vector_math.h"

/* Quadword copies, the spelling -frac2-qcopy lowers to lq/sq through address registers. */

extern void ship_build_joint_pointers(u8 *a);
extern void group_walk_entities(u8 *a);
extern void boss_place_attached_parts(u8 *a);
extern u8 *g_path_l07_table[];
extern u16 *g_moby_l07_group_lists[];
extern f32 g_ship_chain_fast_scale __attribute__((sda));
extern f32 g_ship_chain_slow_scale __attribute__((sda));
extern f32 g_ship_chain_time_offsets[5] SDATA(D_L07_001B1770);
extern s32 g_entity_group_count;
/* `sda` on an array of unknown size: cc1 emits the one-instruction load, which the assembler
   expands absolute (`lui $r` / `lw $r,%lo($r)`), as retail has it. */
extern u8 *g_moby_l07_array[] __attribute__((sda));

/* The chain of the state record: five times at +0xE0 and the five members at +0xF4. Indexing
   the member arrays (not pointer arithmetic) keeps `times[i - 1]`'s own scaled index and the
   base-first address additions retail has. */
typedef struct {
    u8 pad[0xE0];
    f32 times[5];
    u8 *ents[5];
} SiberiusChain;

/* Starts the chain of the object's group: the rates at +0x1A0/+0x1A4 from 1 / the length of
   record g_path_l07_table[state + 0x90] (its points at +0x10 and +0x20), then for i = 1 to 4 every
   entity of the group whose class is 0x11D9 + i: shown, scaled like the object, its time
   accumulated from g_ship_chain_time_offsets, stored as member i and set up. */
void ship_start_chain(Moby *moby)
{
    SiberiusShipVars *state = moby->pvars;
    u8 *base;
    f32 inv, slow, fast;
    f32 scale;
    s32 i;
    u16 *entry;
    Moby *member;
    SiberiusShipVars *member_vars;

    base = g_path_l07_table[state->pathid];
    inv = 1.0f / fast_vec_dist(base + 0x10, base + 0x20);
    fast = inv * 0.016666668f * g_ship_chain_fast_scale;
    slow = inv * 0.00027777778f * g_ship_chain_slow_scale;
    *(s32 *)&state->fly_height = 0;
    state->ship_part = moby;
    state->draw_flags |= 2;
    state->unk_0E0 = 0;
    state->unk_1A4 = slow;
    state->unk_1A0 = fast;
    *(VecQuad *)state->start_rotation = *(VecQuad *)moby->rot;
    ship_build_joint_pointers(moby);
    moby->flags |= MOBY_HIDDEN;
    moby->in_view = 0;
    scale = moby->scale / moby->pclass->scale;
    if (moby->group != MOBY_NO_GROUP) {
        for (i = 1; i < 5; i++) {
            for (entry = g_moby_l07_group_lists[moby->group];
                 moby->group != MOBY_NO_GROUP && moby->group <= g_entity_group_count && entry != 0 &&
                 ((entry != 0 && (s16)entry[-1] >= 0) || entry == g_moby_l07_group_lists[moby->group]);
                 entry++) {
                member = g_moby_l07_array[0] + ((*entry & 0x7FFF) << 8);
                if (member == 0)
                    break;
                if (member->oclass == i + 0x11D9 /* moby class 4569 + i */) {
                    member->flags |= MOBY_HIDDEN;
                    member->in_view = 0;
                    member->scale = member->pclass->scale * scale;
                    member_vars = member->pvars;
                    member->flags |= MOBY_NO_UPDATE | MOBY_HAS_BLOCKS;
                    member_vars->blocks.ride = member_vars->pad_020;
                    member_vars->draw_flags = 2;
                    *(VecQuad *)(member_vars->start_rotation) = *(VecQuad *)member->rot;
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
