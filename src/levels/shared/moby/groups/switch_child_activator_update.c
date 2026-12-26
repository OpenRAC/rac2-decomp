#include "common.h"
typedef int Quad __attribute__((mode(TI)));
typedef struct { int unused, timer, remaining, cooldown; int index[4]; char *child[4]; } SwitchState;
extern char *g_moby_array_base;
extern int g_switch_activator_timer __attribute__((sda)), g_switch_activator_cooldown __attribute__((sda));
extern void *moby_get_hit(void *, u32, s32);
extern int fast_dec_word_timer(int *);
extern void DeleteMoby(void *);
/* Activates one waiting child at a time and expires after three trigger contacts. */
void switch_child_activator_update(char *actor) {
    SwitchState *state = *(SwitchState **)(actor + 0x68);
    char *contact, **slot, *child;
    int i;
    switch (*(unsigned char *)(actor + 0x20)) {
    case 0:
        *(unsigned char *)(actor + 0x20) = 1;
        state->timer = g_switch_activator_timer;
        state->remaining = 3;
        state->child[0] = g_moby_array_base + state->index[0] * 0x100;
        state->child[1] = g_moby_array_base + state->index[1] * 0x100;
        state->child[2] = g_moby_array_base + state->index[2] * 0x100;
        state->child[3] = g_moby_array_base + state->index[3] * 0x100;
        break;
    case 1:
        contact = moby_get_hit(actor, 0x10000, 0);
        fast_dec_word_timer(&state->cooldown);
        if (contact && state->cooldown == 0) {
            *(unsigned char *)(actor + 0xA8) = 0xFF;
            state->cooldown = g_switch_activator_cooldown;
            if (--state->remaining <= 0) { DeleteMoby(actor); return; }
        }
        if (*(unsigned char *)(state->child[0] + 0x20) == 0x50 ||
            *(unsigned char *)(state->child[1] + 0x20) == 0x50 ||
            *(unsigned char *)(state->child[2] + 0x20) == 0x50 ||
            *(unsigned char *)(state->child[3] + 0x20) == 0x50) {
            if (fast_dec_word_timer(&state->timer)) {
                state->timer = g_switch_activator_timer;
                slot = state->child;
                for (i = 0; i < 4; i++, slot++) {
                    if (*(unsigned char *)(state->child[i] + 0x20) == 0x50) {
                        *(unsigned char *)(state->child[i] + 0x20) = 0x51;
                        child = *slot;
                        *(Quad *)(child + 0x10) = *(Quad *)(actor + 0x10);
                        *(unsigned char *)(child + 0xA8) = 0xFF;
                        return;
                    }
                }
            }
        }
        break;
    }
}
