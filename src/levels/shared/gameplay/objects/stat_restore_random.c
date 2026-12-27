#include "common.h"
#include "structs/space_ship_ammo.h"
#include "pvars/space_ship.h"
#include "structs/moby.h"
#include "vector_math.h"

extern int g_space_ship_max_health;
extern SpaceShipAmmo *g_space_ship_ammo;

/* Restores one of three stats on the object, picking one at random and topping up the first one that is below its maximum. */
void stat_restore_random(Moby *obj)
{
    SpaceShipVars *vars = obj->pvars;
    int choice = math_random_int_below(3);
    int limit = g_space_ship_max_health;
    SpaceShipAmmo *stats;
    int limitCopy;
    int startChoice;

    if ((f32)(limit / 6) >= vars->info.health) {
        choice = 0;
    }
    stats = g_space_ship_ammo;
    limitCopy = limit;
    startChoice = choice;
    do {
        if (choice == 0) {
            if (vars->info.health < (f32)(limitCopy / 3)) {
                vars->info.health = vars->info.health + (f32)vars->health_step;
                return;
            }
        } else if (choice == 1) {
            if (stats->ammo < vars->ammo_max) {
                stats->ammo = stats->ammo + vars->ammo_max / 2;
                if (stats->ammo > vars->ammo_max) {
                    stats->ammo = vars->ammo_max;
                }
                return;
            }
        } else if (choice == 2) {
            if (stats->second_ammo < vars->second_ammo_max) {
                stats->second_ammo = stats->second_ammo + vars->second_ammo_max / 2;
                if (stats->second_ammo > vars->second_ammo_max) {
                    stats->second_ammo = vars->second_ammo_max;
                }
                return;
            }
        }
        choice = (choice + 1) % 3;
    } while (choice != startChoice);
}
