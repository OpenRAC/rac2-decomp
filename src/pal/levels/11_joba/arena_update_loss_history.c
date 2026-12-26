/* func_PAL_L11_00445BB8, the PAL copy of func_L11_00440360: the same C with the 600-frame timer
   becomes 500; the callee is PAL's func_PAL_L11_0044B820. */
#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/joba_arena.h"

extern u8 *g_group_id_lists[];
extern u8 *g_moby_l11_table __attribute__((section(".sdata")));
extern void joba_boss_start_random_action_pal(u8 *, int, float, float);
extern int snd_start_in_slot(int, int, int);
extern int FastDecTimer(short *);
/* Tallies the group's living members and their health, records the losses in
 * the four-slot history and stores their weighted sum at 0x14C. Built with -g:
 * the debug line layout gives retail's single nop before div.s. */
void arena_update_loss_history_pal(Moby *object)
{
    JobaArenaVars *state = object->pvars;
    short *list;
    short *groupList;
    int active, i, slot, kind;
    float total, weights, energy, motion;
    u8 *member, *detail, *members;
    typedef struct { u8 pad[0x20]; float health; } MemberHealth;
    struct HistoryFields { int count; float energy, motion; int pad; };
    struct StateHistory { u8 pad[0x50]; struct HistoryFields history[4]; };
    struct StateClassCount { u8 pad[0x200]; unsigned short count; };
    u8 *counts;
    u8 *energies;
    u8 *motions;
    Hero *player;
    if (state->unk_C0 == 255) return;
    groupList = (short *)g_group_id_lists[state->unk_C0];
    if (groupList == 0) return;
    list = groupList;
    if (object->state == 9 && object->unk_BC == 0) return;
    ((struct StateClassCount *)state)->count = 0;
    active=0; total=0.0f;
    members=g_moby_l11_table;
    do {
        member = members + ((*list & 0x7fff) << 8);
        if (member != 0 && member[0x20] != 254 && member[0x20] != 253 && member[0x20] != 1) {
            kind = *(short *)(member + 0xaa);
            if (kind == 0xd98) {
                MemberHealth *hp = *(MemberHealth **)(member+0x68);
                total += hp->health;
                if (hp->health > 0.0f) active++;
            } else if (kind == 0xdcf) {
                MemberHealth *hp = *(MemberHealth **)(member+0x68);
                total += hp->health;
                if (hp->health > 0.0f) active++;
            } else if (kind == 0xdf4) {
                MemberHealth *hp = *(MemberHealth **)(member+0x68);
                total += hp->health;
                if (hp->health > 0.0f) active++;
            } else if (kind == 0xdf7) {
                MemberHealth *hp = *(MemberHealth **)(member+0x68);
                total += hp->health;
                if (hp->health > 0.0f) active++;
            } else if (kind == 0xdf9) {
                MemberHealth *hp = *(MemberHealth **)(member+0x68);
                total += hp->health;
                if (hp->health > 0.0f) active++;
            } else if (kind == 0xd37) {
                MemberHealth *hp = *(MemberHealth **)(member+0x68);
                total += hp->health;
                state->unk_200++;
                if (hp->health > 0.0f) active++;
            } else if (kind == 0xd4a) {
                MemberHealth *hp = *(MemberHealth **)(member+0x68);
                active++;
                total += hp->health;
            } else if (kind == 0xd4b) {
                MemberHealth *hp = *(MemberHealth **)(member+0x68);
                total += hp->health;
                if (hp->health > 0.0f) active++;
            } else if (kind == MOBY_CLASS_ARACHNOID) {
                MemberHealth *hp = *(MemberHealth **)(member+0x68);
                active++;
                total += hp->health;
            }
        }
    } while (*list++ >= 0);
    player = &g_hero;
    joba_boss_start_random_action_pal(object, state->active-active, state->unk_144-total,
        state->unk_148-(float)player->health.hp);
    if (state->unk_148-(float)player->health.hp > 0.0f)
        snd_start_in_slot(0x17,0,0);
    if (active < state->active)
        ((struct StateHistory *)state)->history[state->unk_1EC].count += state->active-active;
    if (total < state->unk_144)
        ((struct StateHistory *)state)->history[state->unk_1EC].energy += state->unk_144-total;
    if ((float)player->health.hp < state->unk_148)
        ((struct StateHistory *)state)->history[state->unk_1EC].motion += state->unk_148-(float)player->health.hp;
    state->unk_144 = total;
    state->active = active;
    state->unk_148 = (float)player->health.hp;
    weights=0.0f; energy=0.0f; motion=0.0f;
    for (i=4;i>0;i--) {
        float countTerm, energyTerm, motionTerm;
        float denominator = 5.0f-(float)i;
        float weight = 1.0f / denominator; energyTerm = weight*((struct StateHistory *)state)->history[(state->unk_1EC+i)%4].energy;
        countTerm = weight*(float)((struct StateHistory *)state)->history[(state->unk_1EC+i)%4].count;
        motionTerm = weight*((struct StateHistory *)state)->history[(state->unk_1EC+i)%4].motion;
        energy += energyTerm;
        motion += motionTerm;
        weights += countTerm;
    }
    state->unk_14C = energy*0.2f + weights + motion * -2.0f;
    if (FastDecTimer((short *)&state->timer)) {
        state->unk_1EC = (short)((unsigned short)state->unk_1EC+1)%4;
        ((struct StateHistory *)state)->history[state->unk_1EC].count=0;
        ((struct StateHistory *)state)->history[state->unk_1EC].energy=0;
        ((struct StateHistory *)state)->history[state->unk_1EC].motion=0;
        state->timer=500;
    }
}
