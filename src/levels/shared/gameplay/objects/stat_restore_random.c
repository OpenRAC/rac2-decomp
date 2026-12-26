#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct StatRestoreVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x2FE];
    /* 0x322 */ s16 unk_322;
    /* 0x324 */ u8 pad_324[0x6];
    /* 0x32A */ s16 unk_32A;
    /* 0x32C */ u8 pad_32C[0x2];
    /* 0x32E */ s16 unk_32E;
} StatRestoreVars;

extern int math_random_int_below(int);
extern int g_space_ship_max_health;
extern int *g_space_ship_pickup_slots;

/* Restores one of three stats on the object, picking one at random and topping up the first one that is below its maximum. */
void stat_restore_random(Moby *obj)
{
    StatRestoreVars *vars = obj->pvars;
    int choice = math_random_int_below(3);
    int limit = g_space_ship_max_health;
    int *stats;
    int limitCopy;
    int startChoice;

    if ((f32)(limit / 6) >= vars->unk_20) {
        choice = 0;
    }
    stats = g_space_ship_pickup_slots;
    limitCopy = limit;
    startChoice = choice;
    do {
        if (choice == 0) {
            if (vars->unk_20 < (f32)(limitCopy / 3)) {
                vars->unk_20 = vars->unk_20 + (f32)vars->unk_322;
                return;
            }
        } else if (choice == 1) {
            if (stats[2] < vars->unk_32A) {
                stats[2] = stats[2] + vars->unk_32A / 2;
                if (stats[2] > vars->unk_32A) {
                    stats[2] = vars->unk_32A;
                }
                return;
            }
        } else if (choice == 2) {
            if (stats[3] < vars->unk_32E) {
                stats[3] = stats[3] + vars->unk_32E / 2;
                if (stats[3] > vars->unk_32E) {
                    stats[3] = vars->unk_32E;
                }
                return;
            }
        }
        choice = (choice + 1) % 3;
    } while (choice != startChoice);
}

