#include "common.h"
#include "pvars/space_ship.h"
#include "structs/moby.h"
#include "structs/hero.h"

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
    SpaceShipVars *state = obj->pvars;
    char *entry = g_ship_pickup_table + flag * 16;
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
                g_pickup_message_kind = 0;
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
    case 1: {
        int lim = state->ammo_max;
        if (*(int *)(entry + 8) < lim) {
            if (flag) {
                int step = state->ammo_step;
                g_pickup_message_kind = 1;
                if (lim < *(int *)(entry + 8) + step)
                    g_pickup_message_amount = lim - *(int *)(entry + 8);
                else
                    D_L22_001B2ACC_2 = step;
            }
            *(int *)(entry + 8) = *(int *)(entry + 8) + state->ammo_step;
            if (state->ammo_max < *(int *)(entry + 8))
                *(int *)(entry + 8) = state->ammo_max;
            result = 1;
        }
        break;
    }
    case 2:
        if (*(int *)(entry + 0xC) < state->second_ammo_max) {
            *(int *)(entry + 0xC) = *(int *)(entry + 0xC) + state->second_ammo_step;
            if (state->second_ammo_max < *(int *)(entry + 0xC))
                *(int *)(entry + 0xC) = state->second_ammo_max;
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
