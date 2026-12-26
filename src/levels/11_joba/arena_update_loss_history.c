#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

#define S16(p,o) (*(short *)((p)+(o)))
#define U16(p,o) (*(unsigned short *)((p)+(o)))
#define I32(p,o) (*(int *)((p)+(o)))
#define F32(p,o) (*(float *)((p)+(o)))
extern u8 *g_group_id_lists[];
extern u8 *g_moby_l11_table __attribute__((section(".sdata")));
extern u8 g_hero_state[];
extern void joba_boss_start_random_action(u8 *, int, float, float);
extern int snd_start_in_slot(int, int, int);
extern int FastDecTimer(short *);
/* Tallies the group's living members and their health, records the losses in
 * the four-slot history and stores their weighted sum at 0x14C. Built with -g:
 * the debug line layout gives retail's single nop before div.s. */
/* Counts the fighters still alive and their health, and keeps a short history of how many were lost recently. The arena uses that history to judge how well the player is doing. */
void arena_update_loss_history(Moby *object)
{
    u8 *state = object->pvars;
    short *list;
    short *groupList;
    int active, i, slot, kind;
    float total, weights, energy, motion;
    u8 *member, *detail, *members;
    typedef struct { u8 pad[0x20]; float health; } MemberHealth;
    typedef struct { int value; int pad[3]; } HistInt;
    typedef struct { float value; int pad[3]; } HistFloat;
    struct HistoryFields { int count; float energy, motion; int pad; };
    struct StateHistory { u8 pad[0x50]; struct HistoryFields history[4]; };
    struct StateClassCount { u8 pad[0x200]; unsigned short count; };
    u8 *counts;
    u8 *energies;
    u8 *motions;
    u8 *player;
    if (I32(state,0xc0) == 255) return;
    groupList = (short *)g_group_id_lists[I32(state,0xc0)];
    if (groupList == 0) return;
    list = groupList;
    if (object->state == 9 && object->unk_BC == 0) return;
    ((struct StateClassCount *)state)->count = 0;
    active=0; total=0.0f;
    members=g_moby_l11_table;
    do {
        member = members + ((*list & 0x7fff) << 8);
        if (member != 0 && member[0x20] != 254 && member[0x20] != 253 && member[0x20] != 1) {
            kind = S16(member,0xaa);
            if (kind == 0xd98 /* Joba security robot */) {
                MemberHealth *hp = *(MemberHealth **)(member+0x68);
                total += hp->health;
                if (hp->health > 0.0f) active++;
            } else if (kind == 0xdcf /* Joba smasher robot */) {
                MemberHealth *hp = *(MemberHealth **)(member+0x68);
                total += hp->health;
                if (hp->health > 0.0f) active++;
            } else if (kind == 0xdf4 /* moby class 3572 */) {
                MemberHealth *hp = *(MemberHealth **)(member+0x68);
                total += hp->health;
                if (hp->health > 0.0f) active++;
            } else if (kind == 0xdf7 /* moby class 3575 */) {
                MemberHealth *hp = *(MemberHealth **)(member+0x68);
                total += hp->health;
                if (hp->health > 0.0f) active++;
            } else if (kind == 0xdf9 /* Joba fighter */) {
                MemberHealth *hp = *(MemberHealth **)(member+0x68);
                total += hp->health;
                if (hp->health > 0.0f) active++;
            } else if (kind == 0xd37 /* moby class 3383 */) {
                MemberHealth *hp = *(MemberHealth **)(member+0x68);
                total += hp->health;
                U16(state,0x200)++;
                if (hp->health > 0.0f) active++;
            } else if (kind == 0xd4a /* moby class 3402 */) {
                MemberHealth *hp = *(MemberHealth **)(member+0x68);
                active++;
                total += hp->health;
            } else if (kind == 0xd4b /* moby class 3403 */) {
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
    player = g_hero_state;
    joba_boss_start_random_action(object, I32(state,0x140)-active, F32(state,0x144)-total,
        F32(state,0x148)-(float)I32(player,0x24cc));
    if (F32(state,0x148)-(float)I32(player,0x24cc) > 0.0f)
        snd_start_in_slot(0x17,0,0);
    if (active < I32(state,0x140))
        ((struct StateHistory *)state)->history[S16(state,0x1ec)].count += I32(state,0x140)-active;
    if (total < F32(state,0x144))
        ((struct StateHistory *)state)->history[S16(state,0x1ec)].energy += F32(state,0x144)-total;
    if ((float)I32(player,0x24cc) < F32(state,0x148))
        ((struct StateHistory *)state)->history[S16(state,0x1ec)].motion += F32(state,0x148)-(float)I32(player,0x24cc);
    F32(state,0x144) = total;
    I32(state,0x140) = active;
    F32(state,0x148) = (float)I32(player,0x24cc);
    weights=0.0f; energy=0.0f; motion=0.0f;
    for (i=4;i>0;i--) {
        float countTerm, energyTerm, motionTerm;
        float denominator = 5.0f-(float)i;
        float weight = 1.0f / denominator; energyTerm = weight*((struct StateHistory *)state)->history[(S16(state,0x1ec)+i)%4].energy;
        countTerm = weight*(float)((struct StateHistory *)state)->history[(S16(state,0x1ec)+i)%4].count;
        motionTerm = weight*((struct StateHistory *)state)->history[(S16(state,0x1ec)+i)%4].motion;
        energy += energyTerm;
        motion += motionTerm;
        weights += countTerm;
    }
    F32(state,0x14c) = energy*0.2f + weights + motion * -2.0f;
    if (FastDecTimer((short *)(state+0x1ee))) {
        S16(state,0x1ec) = (short)(U16(state,0x1ec)+1)%4;
        ((struct StateHistory *)state)->history[S16(state,0x1ec)].count=0;
        ((struct StateHistory *)state)->history[S16(state,0x1ec)].energy=0;
        ((struct StateHistory *)state)->history[S16(state,0x1ec)].motion=0;
        S16(state,0x1ee)=600;
    }
}
