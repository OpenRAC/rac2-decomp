#include "common.h"
#include "structs/path.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "vector_math.h"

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
void race_sort_racers_by_finish_time_pal(Moby *object) {
    u8 *list[24], **out;
    RaceSortRacersByFinishTimeVars *state = object->pvars;
    Moby *obj;
    u8 *p;
    LevelPath *route;
    int *slot = (int *)((u8 *)state + 0x1E4);
    int i, j, n = 1, a, b, k;
    float length, distance;

    out = list + 1;
    state->unk_39C = object;
    list[0] = object;
    for (k = 19; k >= 0; k--, slot++) {
        if (*slot != -1) {
            obj = &g_moby_pool_start_l04[*slot];
            p = obj->pvars;
            *out++ = obj;
            n++;
            if (*(int *)(p + 0x1A0) == 0) {
                route = g_paths_l04[state->unk_1A8];
                length = (float)route->count * route->points[0].w;
                distance = length - *(float *)(p + 0x11C) +
                           length * (float)(g_current_lap[0] - *(int *)(p + 0x160));
                if (distance <= 0.0f) {
                    distance = math_random_float_range(10.0f, 20.0f);
                }
                *(int *)(p + 0x1A0) = FloatToInt(distance * 2.4999998f);
                if (*(int *)(p + 0x1A0) < 5) {
                    *(int *)(p + 0x1A0) = 5;
                }
                *(int *)(p + 0x1A0) += g_race_time_ticks[0];
            }
        }
    }
    {
        int i;
        for (i = 0; i < n - 1; i++) {
            for (j = 0; j < n - i - 1; j++) {
                a = 0;
                b = 0;
                {
                    Moby *obj = list[j];
                    if (obj->oclass == MOBY_CLASS_HOVERBIKE_RACE) {
                        a = g_race_time_ticks[0];
                    } else if (obj->oclass == MOBY_CLASS_ENEMY_HOVERBIKE) /* moby class 2861: enemy hoverbike */ {
                        a = *(int *)(obj->pvars + 0x1A0);
                    }
                }
                {
                    Moby *obj = list[j + 1];
                    if (obj->oclass == MOBY_CLASS_HOVERBIKE_RACE) {
                        b = g_race_time_ticks[0];
                    } else if (obj->oclass == MOBY_CLASS_ENEMY_HOVERBIKE) /* moby class 2861: enemy hoverbike */ {
                        b = *(int *)(obj->pvars + 0x1A0);
                    }
                }
                if (b < a) {
                    Moby *obj = list[j];
                    list[j] = list[j + 1];
                    list[j + 1] = obj;
                }
            }
        }
    }
    state->unk_39C = list[0];
    for (i = 0; i < n; i++) {
        Moby *obj;
        u8 *p;
        obj = list[i];
        if (obj->oclass == MOBY_CLASS_HOVERBIKE_RACE) {
            state->unk_320 = i + 1;
            if (i == n - 1) {
                state->unk_3A0 = 0;
            } else {
                state->unk_3A0 = list[i + 1];
            }
        } else if (obj->oclass == MOBY_CLASS_ENEMY_HOVERBIKE) /* moby class 2861: enemy hoverbike */ {
            p = obj->pvars;
            p[0xA2] = i + 1;
            if (i == n - 1) {
                *(u8 **)(p + 0x1A4) = 0;
            } else {
                *(u8 **)(p + 0x1A4) = list[i + 1];
            }
        }
    }
}
