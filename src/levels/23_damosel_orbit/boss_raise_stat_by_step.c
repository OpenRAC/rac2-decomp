#include "common.h"
#include "pvars/mothership.h"
#include "structs/moby.h"
#include "structs/hero.h"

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
    MothershipVars *state = obj->pvars;
    char *entry = g_hud_counters + flag * 16;
    int result = 0;

    switch (mode) {
    case 0:
        if (flag) {
            Hero *g = &g_hero;

            if (g->vehicle_hud_time < state->hud_time_max) {
                g->vehicle_hud_time = g->vehicle_hud_time + state->hud_time_step;
                if (state->hud_time_max < g->vehicle_hud_time)
                    g->vehicle_hud_time = state->hud_time_max;
                result = 1;
                g_boss_hud_stat_index = 0;
            }
        } else {
            float lim = (float)state->info.max_health;

            if (state->info.health < lim) {
                state->info.health = state->info.health + (float)state->health_step;
                if (lim < state->info.health)
                    state->info.health = lim;
                result = 1;
            }
        }
        break;
    case 1:
        if (*(int *)(entry + 8) < state->boss_hud_stat) {
            if (state->boss_hud_stat < *(int *)(entry + 8) + state->stat_step)
                g_boss_hud_stat_value = state->boss_hud_stat - *(int *)(entry + 8);
            else
                D_L23_001B3750_2 = state->stat_step;
            *(int *)(entry + 8) = *(int *)(entry + 8) + state->stat_step;
            if (state->boss_hud_stat < *(int *)(entry + 8))
                *(int *)(entry + 8) = state->boss_hud_stat;
            result = 1;
            if (flag)
                g_boss_hud_stat_index = 1;
        }
        break;
    case 2:
        if (*(int *)(entry + 0xC) < state->second_stat_max) {
            *(int *)(entry + 0xC) = *(int *)(entry + 0xC) + state->second_stat_step;
            if (state->second_stat_max < *(int *)(entry + 0xC))
                *(int *)(entry + 0xC) = state->second_stat_max;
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
