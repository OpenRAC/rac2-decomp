#include "common.h"
#include "structs/path.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "globals/moby_entry_data.h"
/* initialize_path_moby_group_pal, the PAL copy of InitializePathMobyGroup: the same C, where expr 0.016666668f becomes 0.020000001f; wrap state PAL_FRAMES({e}); rewrap math_random_int_range(g_spawn_timer_min, g_spawn_timer_max). */
/* Path group setup, motion and spacing update. This unit needs -g for division padding. */
#include "structs/moby.h"
extern unsigned short *g_moby_group_lists_l06[];
extern MobyEntryData *g_moby_pool_start_l06;
extern LevelPath *g_paths_l06[];
/* Tuning ranges, read only here. The upper bounds are read-only declarations: retail schedules
   their loads ahead of the stores before them and keeps them absolute; the lower bounds go to
   the call slots, where the assembler addresses them through $gp. */
extern int g_spawn_timer_min;
extern const int g_spawn_timer_max;
extern float g_spawn_spin_min;
extern const float g_spawn_spin_max;

/* Space the group's objects around a path and initialize their movement. */
void initialize_path_moby_group_pal(int group)
{
    unsigned short *entry = g_moby_group_lists_l06[group];
    LevelPath *path;
    char *state, *last;
    float reciprocal, path_length;
    int count, reverse, closed;
    if (!entry)
        return;
    state = g_moby_pool_start_l06[*entry & 0x7FFF].state;
    path = (char *)g_paths_l06[*(int *)state];
    count = 0;
    reciprocal = fast_vec_dist((char *)path->points, &path->points[1]);
    reciprocal = 1.0f / reciprocal;
    path_length = (float)path->count;
    closed = 1;
    if (!(fast_vec_dist((char *)path->points, (char *)((u8 *)path + (path->count) * 16)) < 5.0f))
        closed = 0;
    do {
        last = (char *)&g_moby_pool_start_l06[*entry & 0x7FFF];
        count++;
    } while ((short)*entry++ >= 0);
    entry = g_moby_group_lists_l06[group];
    reverse = count - 1;
    do {
        Moby *moby = (char *)&g_moby_pool_start_l06[*entry & 0x7FFF];
        float position;
        state = moby->pvars;
        *(float *)(state + 0x14) = (reciprocal * (0.020000001f)) *
                                  math_random_float_range(*(float *)(state + 8), *(float *)(state + 0xC));
        *(float *)(state + 0x18) = (reciprocal * 0.00040000002f) *
                                  (*(float *)(state + 0xC) - *(float *)(state + 8));
        position = IntToFloat(reverse);
        reverse--;
        position = position / IntToFloat(count);
        position *= path_length;
        *(char **)(state + 0x34) = last;
        *(float *)(state + 0x60) = reciprocal;
        *(char **)(state + 0x30) = (char *)path;
        *(int *)(state + 0x40) = closed;
        *(float *)(state + 0x38) = *(float *)(state + 0x14);
        *(float *)(state + 0x5C) = *(float *)(state + 0x14);
        *(float *)(state + 0x1C) = reciprocal * 3.5f;
        *(float *)(state + 0x10) = position;
        vec_clear_128(state + 0x20);
        *(float *)(state + 0x20) = math_random_signed_float_range(0.0f, *(float *)(state + 4));
        *(float *)(state + 0x28) = math_random_signed_float_range(0.0f, *(float *)(state + 4));
        *(int *)(state + 0x48) = (((int)(math_random_int_range(g_spawn_timer_min, g_spawn_timer_max)) * 5 + 2) / 6);
        *(float *)(state + 0x4C) = math_random_angle();
        *(float *)(state + 0x50) = math_random_signed_float_range(g_spawn_spin_min, g_spawn_spin_max) * 0.0003490659f;
        moby->state = 1;
        moby->draw_dist = 0xFF;
        *(int *)(state + 0x54) = -1;
        last = moby;
    } while ((short)*entry++ >= 0);
}

/* Advance a moving object's path and keep its spacing from the next object. */
