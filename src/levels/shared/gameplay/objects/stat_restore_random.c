#include "common.h"
#include "pvars/space_ship.h"
#include "structs/moby.h"

extern int math_random_int_below(int);
extern int g_space_ship_max_health;
extern int *g_space_ship_pickup_slots;

/* Restores one of three stats on the object, picking one at random and topping up the first one that is below its maximum. */
void stat_restore_random(Moby *obj)
{
    SpaceShipVars *vars = obj->pvars;
    int choice = math_random_int_below(3);
    int limit = g_space_ship_max_health;
    int *stats;
    int limitCopy;
    int startChoice;

    if ((f32)(limit / 6) >= vars->info.health) {
        choice = 0;
    }
    stats = g_space_ship_pickup_slots;
    limitCopy = limit;
    startChoice = choice;
    do {
        if (choice == 0) {
            if (vars->info.health < (f32)(limitCopy / 3)) {
                vars->info.health = vars->info.health + (f32)vars->health_step;
                return;
            }
        } else if (choice == 1) {
            if (stats[2] < vars->ammo_max) {
                stats[2] = stats[2] + vars->ammo_max / 2;
                if (stats[2] > vars->ammo_max) {
                    stats[2] = vars->ammo_max;
                }
                return;
            }
        } else if (choice == 2) {
            if (stats[3] < vars->second_ammo_max) {
                stats[3] = stats[3] + vars->second_ammo_max / 2;
                if (stats[3] > vars->second_ammo_max) {
                    stats[3] = vars->second_ammo_max;
                }
                return;
            }
        }
        choice = (choice + 1) % 3;
    } while (choice != startChoice);
}

