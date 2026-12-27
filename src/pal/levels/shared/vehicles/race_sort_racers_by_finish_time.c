#include "common.h"
#include "structs/path.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "pvars/enemy_hoverbike.h"
#include "pvars/hoverbike_racer.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RaceSortRacersByFinishTimeVars {
    /* 0x00 */ u8 pad_00[0x1A8];
    /* 0x1A8 */ s32 unk_1A8;
    /* 0x1AC */ u8 pad_1AC[0x174];
    /* 0x320 */ s32 unk_320;
    /* 0x324 */ u8 pad_324[0x78];
    /* 0x39C */ void *unk_39C;
    /* 0x3A0 */ void *unk_3A0;
} RaceSortRacersByFinishTimeVars;

extern Moby *g_moby_pool_start_l04;
extern LevelPath *g_paths_l04[];
extern int g_current_lap[] __attribute__((sda));
extern int g_race_time_ticks[] __attribute__((sda));

/* Collects the racers, sorts their recorded times, and records each rank and
   the next racer in the ordered list. */
void race_sort_racers_by_finish_time_pal(Moby *player) {
    Moby *racers[24], **next_racer;
    HoverbikeRacerVars *vars = player->pvars;
    Moby *racer;
    EnemyHoverbikeVars *racer_vars;
    LevelPath *route;
    int *racer_slot = vars->slots_1E4;
    int i, j, racer_count = 1, finish_a, finish_b, slots_left;
    float length, distance;

    next_racer = racers + 1;
    vars->first_racer = player;
    racers[0] = player;
    for (slots_left = 19; slots_left >= 0; slots_left--, racer_slot++) {
        if (*racer_slot != -1) {
            racer = &g_moby_pool_start_l04[*racer_slot];
            racer_vars = racer->pvars;
            *next_racer++ = racer;
            racer_count++;
            if (racer_vars->finish_time == 0) {
                route = g_paths_l04[vars->primary];
                length = (float)route->count * route->points[0].w;
                distance = length - racer_vars->race_distance +
                           length * (float)(g_current_lap[0] - racer_vars->mode);
                if (distance <= 0.0f) {
                    distance = math_random_float_range(10.0f, 20.0f);
                }
                racer_vars->finish_time = FloatToInt(distance * 2.4999998f);
                if (racer_vars->finish_time < 5) {
                    racer_vars->finish_time = 5;
                }
                racer_vars->finish_time += g_race_time_ticks[0];
            }
        }
    }
    {
        int i;
        for (i = 0; i < racer_count - 1; i++) {
            for (j = 0; j < racer_count - i - 1; j++) {
                finish_a = 0;
                finish_b = 0;
                {
                    Moby *racer = racers[j];
                    if (racer->oclass == MOBY_CLASS_HOVERBIKE_RACE) {
                        finish_a = g_race_time_ticks[0];
                    } else if (racer->oclass == MOBY_CLASS_ENEMY_HOVERBIKE) {
                        finish_a = ((EnemyHoverbikeVars *)racer->pvars)->finish_time;
                    }
                }
                {
                    Moby *racer = racers[j + 1];
                    if (racer->oclass == MOBY_CLASS_HOVERBIKE_RACE) {
                        finish_b = g_race_time_ticks[0];
                    } else if (racer->oclass == MOBY_CLASS_ENEMY_HOVERBIKE) {
                        finish_b = ((EnemyHoverbikeVars *)racer->pvars)->finish_time;
                    }
                }
                if (finish_b < finish_a) {
                    Moby *racer = racers[j];
                    racers[j] = racers[j + 1];
                    racers[j + 1] = racer;
                }
            }
        }
    }
    vars->first_racer = racers[0];
    for (i = 0; i < racer_count; i++) {
        Moby *racer;
        EnemyHoverbikeVars *racer_vars;
        racer = racers[i];
        if (racer->oclass == MOBY_CLASS_HOVERBIKE_RACE) {
            vars->unk_320 = i + 1;
            if (i == racer_count - 1) {
                vars->next_racer = 0;
            } else {
                vars->next_racer = racers[i + 1];
            }
        } else if (racer->oclass == MOBY_CLASS_ENEMY_HOVERBIKE) {
            racer_vars = racer->pvars;
            racer_vars->place = i + 1;
            if (i == racer_count - 1) {
                racer_vars->next_racer = 0;
            } else {
                racer_vars->next_racer = racers[i + 1];
            }
        }
    }
}
