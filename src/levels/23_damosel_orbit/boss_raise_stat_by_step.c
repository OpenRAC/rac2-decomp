#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselOrbitBossRaiseVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x2CA];
    /* 0x2F0 */ s16 unk_2F0;
    /* 0x2F2 */ s16 unk_2F2;
    /* 0x2F4 */ s16 unk_2F4;
    /* 0x2F6 */ u8 pad_2F6[0x2];
    /* 0x2F8 */ s16 unk_2F8;
    /* 0x2FA */ s16 boss_hud_stat;
    /* 0x2FC */ s16 unk_2FC;
    /* 0x2FE */ s16 unk_2FE;
} DamoselOrbitBossRaiseVars;

extern int g_boss_hud_stat_index __attribute__((sda));

extern int D_L23_001B374C_2;

extern int g_boss_hud_stat_value __attribute__((sda));

extern int D_L23_001B3750_2;

extern int g_boss_hud_display_timer;

extern int g_boss_stat_step_value __attribute__((sda));

extern char g_hud_counters[];

/* Raises one of three level values by its step and clamps it to its limit. Retail reads the
 * entry word again after the stores to the globals; built with -fno-gcse, as here, this cc1
 * does too (gcse otherwise keeps the earlier load across those stores). The stores through
 * $gp and through $at are retail's two forms of the same globals. */
int boss_raise_stat_by_step(Moby *obj, int unused, int mode, int flag) {
    DamoselOrbitBossRaiseVars *state = obj->pvars;
    char *entry = g_hud_counters + flag * 16;
    int result = 0;

    switch (mode) {
    case 0:
        if (flag) {
            Hero *g = &g_hero;

            if (g->vehicle_hud_time < state->unk_2F4) {
                g->vehicle_hud_time = g->vehicle_hud_time + state->unk_2F0;
                if (state->unk_2F4 < g->vehicle_hud_time)
                    g->vehicle_hud_time = state->unk_2F4;
                result = 1;
                g_boss_hud_stat_index = 0;
            }
        } else {
            float lim = (float)state->unk_24;

            if (state->unk_20 < lim) {
                state->unk_20 = state->unk_20 + (float)state->unk_2F2;
                if (lim < state->unk_20)
                    state->unk_20 = lim;
                result = 1;
            }
        }
        break;
    case 1:
        if (*(int *)(entry + 8) < state->boss_hud_stat) {
            if (state->boss_hud_stat < *(int *)(entry + 8) + state->unk_2F8)
                g_boss_hud_stat_value = state->boss_hud_stat - *(int *)(entry + 8);
            else
                D_L23_001B3750_2 = state->unk_2F8;
            *(int *)(entry + 8) = *(int *)(entry + 8) + state->unk_2F8;
            if (state->boss_hud_stat < *(int *)(entry + 8))
                *(int *)(entry + 8) = state->boss_hud_stat;
            result = 1;
            if (flag)
                g_boss_hud_stat_index = 1;
        }
        break;
    case 2:
        if (*(int *)(entry + 12) < state->unk_2FE) {
            *(int *)(entry + 12) = *(int *)(entry + 12) + state->unk_2FC;
            if (state->unk_2FE < *(int *)(entry + 12))
                *(int *)(entry + 12) = state->unk_2FE;
            result = 1;
            if (flag)
                D_L23_001B374C_2 = 2;
        }
        break;
    }
    if (result)
        g_boss_hud_display_timer = g_boss_stat_step_value;
    return result;
}
