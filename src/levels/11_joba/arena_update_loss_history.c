#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/joba_arena.h"
#include "game/audio.h"
#include "game/math.h"

extern u8 *g_moby_group_lists_l11[];
extern Moby *g_moby_pool_start_l11 __attribute__((section(".sdata")));
extern void joba_boss_start_random_action(u8 *, int, float, float);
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
    u8 *detail;
    Moby *members;
    typedef struct { u8 pad[0x20]; float health; } MemberHealth;
    struct HistoryFields { int count; float energy, motion; int pad; };
    struct StateHistory { u8 pad[0x50]; struct HistoryFields history[4]; };
    struct StateClassCount { u8 pad[0x200]; unsigned short count; };
    u8 *counts;
    u8 *energies;
    u8 *motions;
    if (state->crowd_list == 255) return;
    groupList = (short *)g_moby_group_lists_l11[state->crowd_list];
    if (groupList == 0) return;
    list = groupList;
    if (object->state == 9 && object->command == 0) return;
    state->frames = 0;
    active=0; total=0.0f;
    members=g_moby_pool_start_l11;
    do {
        member = (unsigned char *)&members->bsphere[((*list & 0x7fff)) * 64];
        if (member != 0 && member->state != MOBY_FREE && member->state != MOBY_DELETED && member->state != 1) {
            kind = member->oclass;
            if (kind == MOBY_CLASS_SECURITY_ROBOT /* Joba security robot */) {
                MemberHealth *hp = member->pvars;
                total += hp->health;
                if (hp->health > 0.0f) active++;
            } else if (kind == MOBY_CLASS_SMASHER_ROBOT /* Joba smasher robot */) {
                MemberHealth *hp = member->pvars;
                total += hp->health;
                if (hp->health > 0.0f) active++;
            } else if (kind == MOBY_CLASS_FLAMETHROWER_ROBOT) {
                MemberHealth *hp = member->pvars;
                total += hp->health;
                if (hp->health > 0.0f) active++;
            } else if (kind == MOBY_CLASS_DRONE) {
                MemberHealth *hp = member->pvars;
                total += hp->health;
                if (hp->health > 0.0f) active++;
            } else if (kind == MOBY_CLASS_JOBA_COMBAT_ACTOR /* Joba fighter */) {
                MemberHealth *hp = member->pvars;
                total += hp->health;
                if (hp->health > 0.0f) active++;
            } else if (kind == MOBY_CLASS_FLYING_ENEMY_2) {
                MemberHealth *hp = member->pvars;
                total += hp->health;
                state->frames++;
                if (hp->health > 0.0f) active++;
            } else if (kind == MOBY_CLASS_ROTOR_GROUP_STATE) {
                MemberHealth *hp = member->pvars;
                active++;
                total += hp->health;
            } else if (kind == MOBY_CLASS_TUMBLE_AND_FIRE_STATES) {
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
    joba_boss_start_random_action(object, state->enemies_left-active, state->round_energy-total,
        state->round_health-(float)g_hero.health.hp);
    if (state->round_health-(float)g_hero.health.hp > 0.0f)
        snd_start_in_slot(0x17,0,0);
    if (active < state->enemies_left)
        ((struct StateHistory *)state)->history[state->round].count += state->enemies_left-active;
    if (total < state->round_energy)
        ((struct StateHistory *)state)->history[state->round].energy += state->round_energy-total;
    if ((float)g_hero.health.hp < state->round_health)
        ((struct StateHistory *)state)->history[state->round].motion += state->round_health-(float)g_hero.health.hp;
    state->round_energy = total;
    state->enemies_left = active;
    state->round_health = (float)g_hero.health.hp;
    weights=0.0f; energy=0.0f; motion=0.0f;
    for (i=4;i>0;i--) {
        float countTerm, energyTerm, motionTerm;
        float denominator = 5.0f-(float)i;
        float weight = 1.0f / denominator; energyTerm = weight*((struct StateHistory *)state)->history[(state->round+i)%4].energy;
        countTerm = weight*(float)((struct StateHistory *)state)->history[(state->round+i)%4].count;
        motionTerm = weight*((struct StateHistory *)state)->history[(state->round+i)%4].motion;
        energy += energyTerm;
        motion += motionTerm;
        weights += countTerm;
    }
    state->score_now = energy*0.2f + weights + motion * -2.0f;
    if (FastDecTimer((short *)&state->timer_1EE)) {
        state->round = (short)((unsigned short)state->round+1)%4;
        ((struct StateHistory *)state)->history[state->round].count=0;
        ((struct StateHistory *)state)->history[state->round].energy=0;
        ((struct StateHistory *)state)->history[state->round].motion=0;
        state->timer_1EE=600;
    }
}
