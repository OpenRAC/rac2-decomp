#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct LancerVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ u8 pad_14[0x10];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 pad_38[0x4];
    /* 0x3C */ s32 unk_3C;
} LancerVars;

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
    state->unk_04 = -1;
    state->unk_0C = 0.1f;
    state->unk_00 = 0;
    state->unk_06 = 0;
    state->unk_10 = 0;
    state->unk_08 = 0;
    state->unk_24 = -1;
    state->unk_28 = 0;
    state->unk_2C = 0;
    state->unk_30 = 0;
    state->unk_3C = -1;
    if (object->oclass == MOBY_CLASS_LANCER)
        state->unk_34 = g_lancer_state_int;
    else
        state->unk_34 = g_other_weapon_state_int;
    object->glow_color = 0xFF0020FF;
    index = AcquireEntitySlot(object, 0, local);
    state->unk_12 = index;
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
