#include "common.h"
#include "structs/path.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "vector_math.h"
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
    u8 *racers[24], **next_racer;
    HoverbikeRacerVars *vars = player->pvars;
    Moby *racer;
    HoverbikeRacerVars *racer_vars;
    LevelPath *route;
    int *racer_slot = vars->slots_1E4;
    int i, j, racer_count = 1, finish_a, finish_b, slots_left;
    float length, distance;

    next_racer = racers + 1;
    *(u8 **)(vars->pad_39C) = player;
    racers[0] = player;
    for (slots_left = 19; slots_left >= 0; slots_left--, racer_slot++) {
        if (*racer_slot != -1) {
            racer = &g_moby_pool_start_l04[*racer_slot];
            racer_vars = (HoverbikeRacerVars *)racer->pvars;
            *next_racer++ = racer;
            racer_count++;
            if (racer_vars->unk_1A0 == 0) {
                route = g_paths_l04[vars->primary];
                length = (float)route->count * route->points[0].w;
                distance = length - racer_vars->unk_11C +
                           length * (float)(g_current_lap[0] - racer_vars->unk_160);
                if (distance <= 0.0f) {
                    distance = math_random_float_range(10.0f, 20.0f);
                }
                racer_vars->unk_1A0 = FloatToInt(distance * 2.4999998f);
                if (racer_vars->unk_1A0 < 5) {
                    racer_vars->unk_1A0 = 5;
                }
                racer_vars->unk_1A0 += g_race_time_ticks[0];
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
                        finish_a = *(int *)((racer->pvars) + 0x1A0);
                    }
                }
                {
                    Moby *racer = racers[j + 1];
                    if (racer->oclass == MOBY_CLASS_HOVERBIKE_RACE) {
                        finish_b = g_race_time_ticks[0];
                    } else if (racer->oclass == MOBY_CLASS_ENEMY_HOVERBIKE) {
                        finish_b = *(int *)((racer->pvars) + 0x1A0);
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
    *(u8 **)(vars->pad_39C) = racers[0];
    for (i = 0; i < racer_count; i++) {
        Moby *racer;
        HoverbikeRacerVars *racer_vars;
        racer = racers[i];
        if (racer->oclass == MOBY_CLASS_HOVERBIKE_RACE) {
            vars->unk_320 = i + 1;
            if (i == racer_count - 1) {
                *(u8 **)(&vars->pad_39C[4]) = 0;
            } else {
                *(u8 **)(&vars->pad_39C[4]) = racers[i + 1];
            }
        } else if (racer->oclass == MOBY_CLASS_ENEMY_HOVERBIKE) {
            racer_vars = (HoverbikeRacerVars *)racer->pvars;
            *(u8 *)((char *)racer_vars + 0xA2) = i + 1;
            if (i == racer_count - 1) {
                racer_vars->unk_1A4 = 0;
            } else {
                racer_vars->unk_1A4 = racers[i + 1];
            }
        }
    }
}
