#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/joba_arena.h"

extern u8 *g_group_id_lists[];
extern u8 *g_moby_l11_table __attribute__((section(".sdata")));
extern void joba_boss_start_random_action(u8 *, int, float, float);
extern int snd_start_in_slot(int, int, int);
extern int FastDecTimer(short *);
/* Tallies the group's living members and their health, records the losses in
 * the four-slot history and stores their weighted sum at 0x14C. Built with -g:
 * the debug line layout gives retail's single nop before div.s. */
/* Counts the fighters still alive and their health, and keeps a short history of how many were lost recently. The arena uses that history to judge how well the player is doing. */
void arena_update_loss_history(Moby *object)
{
    JobaArenaVars *state = object->pvars;
    short *list;
    short *groupList;
    int active, i, slot, kind;
    float total, weights, energy, motion;
    Moby *member;
    u8 *detail, *members;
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
        if (member != 0 && member->state != 254 && member->state != 253 && member->state != 1) {
            kind = member->oclass;
            if (kind == 0xd98 /* Joba security robot */) {
                MemberHealth *hp = member->pvars;
                total += hp->health;
                if (hp->health > 0.0f) active++;
            } else if (kind == 0xdcf /* Joba smasher robot */) {
                MemberHealth *hp = member->pvars;
                total += hp->health;
                if (hp->health > 0.0f) active++;
            } else if (kind == 0xdf4 /* moby class 3572 */) {
                MemberHealth *hp = member->pvars;
                total += hp->health;
                if (hp->health > 0.0f) active++;
            } else if (kind == 0xdf7 /* moby class 3575 */) {
                MemberHealth *hp = member->pvars;
                total += hp->health;
                if (hp->health > 0.0f) active++;
            } else if (kind == 0xdf9 /* Joba fighter */) {
                MemberHealth *hp = member->pvars;
                total += hp->health;
                if (hp->health > 0.0f) active++;
            } else if (kind == 0xd37 /* moby class 3383 */) {
                MemberHealth *hp = member->pvars;
                total += hp->health;
                state->unk_200++;
                if (hp->health > 0.0f) active++;
            } else if (kind == 0xd4a /* moby class 3402 */) {
                MemberHealth *hp = member->pvars;
                active++;
                total += hp->health;
            } else if (kind == 0xd4b /* moby class 3403 */) {
                MemberHealth *hp = member->pvars;
                total += hp->health;
                if (hp->health > 0.0f) active++;
            } else if (kind == MOBY_CLASS_ARACHNOID) {
                MemberHealth *hp = member->pvars;
                active++;
                total += hp->health;
            }
        }
    } while (*list++ >= 0);
    player = &g_hero;
    joba_boss_start_random_action(object, state->active-active, state->unk_144-total,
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
        state->timer=600;
    }
}
