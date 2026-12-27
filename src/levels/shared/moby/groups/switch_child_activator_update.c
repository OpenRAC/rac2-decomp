#include "common.h"
#include "structs/impact.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/math.h"
typedef struct { int unused, timer, remaining, cooldown; int index[4]; char *child[4]; } SwitchState;
extern Moby *g_moby_pool_start_l00;
extern int g_switch_activator_timer __attribute__((sda)), g_switch_activator_cooldown __attribute__((sda));
/* Activates one waiting child at a time and expires after three trigger contacts. */
void switch_child_activator_update(Moby *actor) {
    SwitchState *state = actor->pvars;
    Impact *contact;
    char **slot;
    Moby *child;
    int i;
    switch (actor->state) {
    case 0:
        actor->state = 1;
        state->timer = g_switch_activator_timer;
        state->remaining = 3;
        state->child[0] = &g_moby_pool_start_l00[state->index[0]];
        state->child[1] = &g_moby_pool_start_l00[state->index[1]];
        state->child[2] = &g_moby_pool_start_l00[state->index[2]];
        state->child[3] = &g_moby_pool_start_l00[state->index[3]];
        break;
    case 1:
        contact = moby_get_hit(actor, 0x10000, 0);
        fast_dec_word_timer(&state->cooldown);
        if (contact && state->cooldown == 0) {
            actor->hit_slot = MOBY_NO_HIT;
            state->cooldown = g_switch_activator_cooldown;
            if (--state->remaining <= 0) { DeleteMoby(actor); return; }
        }
        if (((Moby *)state->child[0])->state == 0x50 ||
            ((Moby *)state->child[1])->state == 0x50 ||
            ((Moby *)state->child[2])->state == 0x50 ||
            ((Moby *)state->child[3])->state == 0x50) {
            if (fast_dec_word_timer(&state->timer)) {
                state->timer = g_switch_activator_timer;
                slot = state->child;
                for (i = 0; i < 4; i++, slot++) {
                    if (((Moby *)state->child[i])->state == 0x50) {
                        ((Moby *)state->child[i])->state = 0x51;
                        child = *slot;
                        vec_copy(child->position, actor->position);
                        child->hit_slot = MOBY_NO_HIT;
                        return;
                    }
                }
            }
        }
        break;
    }
}
