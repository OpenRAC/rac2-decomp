#include "common.h"
#include "pvars/mothership.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern int g_boss_hud_stat_index;

extern int g_boss_hud_stat_value;

extern int g_boss_hud_display_timer;

extern int g_boss_stat_step_value __attribute__((sda));

extern char g_hud_counters[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 boss_hud_stat;
    /* 0x0C */ s32 second_stat_max;
} BossRaiseStatByStepEntry;

/* Raises one of three level values by its step and clamps it to its limit. Retail reads the
 * entry word again after the stores to the globals; built with -fno-gcse, as here, this cc1
 * does too (gcse otherwise keeps the earlier load across those stores). The stores through
 * $gp and through $at are retail's two forms of the same globals. */
int boss_raise_stat_by_step(Moby *obj, int unused, int mode, int flag) {
    MothershipVars *state = obj->pvars;
    BossRaiseStatByStepEntry *entry = g_hud_counters + flag * 16;
    int result = 0;

    switch (mode) {
    case 0:
        if (flag) {

            if (g_hero.vehicle_hud_time < state->hud_time_max) {
                g_hero.vehicle_hud_time = g_hero.vehicle_hud_time + state->hud_time_step;
                if (state->hud_time_max < g_hero.vehicle_hud_time)
                    g_hero.vehicle_hud_time = state->hud_time_max;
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
        if (entry->boss_hud_stat < state->boss_hud_stat) {
            if (state->boss_hud_stat < entry->boss_hud_stat + state->stat_step)
                g_boss_hud_stat_value = state->boss_hud_stat - entry->boss_hud_stat;
            else
                g_boss_hud_stat_value = state->stat_step;
            entry->boss_hud_stat = entry->boss_hud_stat + state->stat_step;
            if (state->boss_hud_stat < entry->boss_hud_stat)
                entry->boss_hud_stat = state->boss_hud_stat;
            result = 1;
            if (flag)
                g_boss_hud_stat_index = 1;
        }
        break;
    case 2:
        if (entry->second_stat_max < state->second_stat_max) {
            entry->second_stat_max = entry->second_stat_max + state->second_stat_step;
            if (state->second_stat_max < entry->second_stat_max)
                entry->second_stat_max = state->second_stat_max;
            result = 1;
            if (flag)
                g_boss_hud_stat_index = 2;
        }
        break;
    }
    if (result)
        g_boss_hud_display_timer = g_boss_stat_step_value;
    return result;
}
