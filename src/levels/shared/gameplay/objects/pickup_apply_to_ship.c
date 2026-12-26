#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PickupApplyVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x2FA];
    /* 0x320 */ s16 unk_320;
    /* 0x322 */ s16 unk_322;
    /* 0x324 */ s16 unk_324;
    /* 0x326 */ u8 pad_326[0x2];
    /* 0x328 */ s16 unk_328;
    /* 0x32A */ s16 unk_32A;
    /* 0x32C */ s16 unk_32C;
    /* 0x32E */ s16 unk_32E;
} PickupApplyVars;

extern int g_pickup_message_kind __attribute__((sda));

extern int D_L22_001B2AC8_2;

extern int g_pickup_message_amount __attribute__((sda));

extern int D_L22_001B2ACC_2;

extern int g_pickup_message_timer;

extern int g_pickup_ship_value __attribute__((sda));

extern char g_ship_pickup_table[];

/* Raises one of three level values by its step and clamps it to its limit. Retail reads the
 * entry word again after the stores to the globals; built with -fno-gcse, as here, this cc1
 * does too (gcse otherwise keeps the earlier load across those stores). The stores through
 * $gp and through $at are retail's two forms of the same globals. */
/* Gives the ship the effect of a pickup: more health, more ammo for one side, or more of the third value. Returns 1 when something was raised. */
int pickup_apply_to_ship(Moby *obj, int unused, int mode, int flag) {
    PickupApplyVars *state = obj->pvars;
    char *entry = g_ship_pickup_table + flag * 16;
    int result = 0;

    switch (mode) {
    case 0:
        if (flag) {
            Hero *g = &g_hero;

            if (g->vehicle_hud_time < state->unk_324) {
                g->vehicle_hud_time = g->vehicle_hud_time + state->unk_320;
                if (state->unk_324 < g->vehicle_hud_time)
                    g->vehicle_hud_time = state->unk_324;
                result = 1;
                g_pickup_message_kind = 0;
            }
        } else {
            float lim = (float)state->unk_24;

            if (state->unk_20 < lim) {
                state->unk_20 = state->unk_20 + (float)state->unk_322;
                if (lim < state->unk_20)
                    state->unk_20 = lim;
                result = 1;
            }
        }
        break;
    case 1: {
        int lim = state->unk_32A;
        if (*(int *)(entry + 8) < lim) {
            if (flag) {
                int step = state->unk_328;
                g_pickup_message_kind = 1;
                if (lim < *(int *)(entry + 8) + step)
                    g_pickup_message_amount = lim - *(int *)(entry + 8);
                else
                    D_L22_001B2ACC_2 = step;
            }
            *(int *)(entry + 8) = *(int *)(entry + 8) + state->unk_328;
            if (state->unk_32A < *(int *)(entry + 8))
                *(int *)(entry + 8) = state->unk_32A;
            result = 1;
        }
        break;
    }
    case 2:
        if (*(int *)(entry + 12) < state->unk_32E) {
            *(int *)(entry + 12) = *(int *)(entry + 12) + state->unk_32C;
            if (state->unk_32E < *(int *)(entry + 12))
                *(int *)(entry + 12) = state->unk_32E;
            result = 1;
            if (flag)
                D_L22_001B2AC8_2 = 2;
        }
        break;
    }
    if (result)
        g_pickup_message_timer = g_pickup_ship_value;
    return result;
}
