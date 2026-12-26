#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobyStoreVars {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 pad_34[0x4];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
} MobyStoreVars;

typedef int TI128 __attribute__((mode(TI)));

extern int g_moby_l14_pool __attribute__((sda));

/* Stores the object's position in its state and looks up the table entries it links to. */
void moby_store_pos_lookup_links(Moby *obj, int c) {
    MobyStoreVars *state = obj->pvars;
    TI128 *src = (TI128 *)obj->position;
    int v;

    *(TI128 *)((char *)state + 0x50) = *src;
    *(TI128 *)((char *)state + 0x60) = *src;
    v = state->unk_1C;
    if (v >= 0) {
        state->unk_28 = g_moby_l14_pool + (v << 8);
    }
    v = state->unk_20;
    if (v >= 0) {
        state->unk_2C = g_moby_l14_pool + (v << 8);
    }
    v = state->unk_24;
    if (v >= 0) {
        state->unk_30 = g_moby_l14_pool + (v << 8);
    }
    v = state->unk_38;
    if (v >= 0) {
        state->unk_3C = g_moby_l14_pool + (v << 8);
    }
}
