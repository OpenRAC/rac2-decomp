#include "common.h"
#include "pvars/lancer.h"
#include "structs/moby.h"

extern float g_lancer_horizontal_arc __attribute__((section(".data")));
extern float g_lancer_range __attribute__((section(".data")));
extern float g_lancer_vertical_arc __attribute__((section(".data")));
extern float ref_L00_003A7AF0_00 __attribute__((sda));
extern int g_lancer_state_int __attribute__((sda));
extern int g_other_weapon_state_int __attribute__((sda));
extern int AcquireEntitySlot(char *, int, void *);
extern char *level_get_slot_body(int, int);
extern char *mem_round_up_to_16(int);

/* Sets up a new Lancer-class (or similar) object: clears its state, picks its sound table and sets the turn rates. */
void lancer_init(Moby *object)
{
    LancerVars *state = object->pvars;
    int local[4];
    int value, i;
    int index;
    int *table;
    int kind;
    float range;
    state->target_class = -1;
    state->cooldown_left = 0.1f;
    *(s32 *)&state->locked = 0;
    state->empty_delay = 0;
    state->is_lit = 0;
    state->recoil = 0;
    state->light = -1;
    state->fire_frames = 0;
    state->unk_2C = 0;
    *(s32 *)&state->last_target = 0;
    state->rumble = -1;
    if (object->oclass == MOBY_CLASS_LANCER)
        state->spark_delay = g_lancer_state_int;
    else
        state->spark_delay = g_other_weapon_state_int;
    object->glow_color = 0xFF0020FF;
    index = AcquireEntitySlot(object, 0, local);
    state->owner_index = index;
    if (local[0] == 0) {
        table = (int *)level_get_slot_body(object->oclass, (short)index);
        value = mem_round_up_to_16((int)(table + 16));
        for (i = 0; i < 16; i++) {
            table[i] = value;
            value += 640;
        }
    }
    kind = object->oclass;
    g_lancer_horizontal_arc = 0.104719766f;
    range = 30.0f;
    if (kind == MOBY_CLASS_LANCER) {
        range = 20.0f;
        g_lancer_range = range;
    } else {
        ref_L00_003A7AF0_00 = range;
    }
    g_lancer_vertical_arc = 0.104719766f;
}
