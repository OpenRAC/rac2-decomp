#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
typedef float Row[4];
extern int g_transform_history_filter_target __attribute__((sda));
extern float mat_measure_difference(Row *, Row *);
/* Saves the latest object transform in a history and, when asked, averages the recent ones (leaving out odd ones) to give a smooth result. */
void FilterTransformHistory_pal(Moby *object, void *matrix, int smooth)
{
    Row sum[4];
    /* Retail accumulates into this scratch array without clearing it. */
    float difference_totals[16];
    int i, j, sample_count, rejected, accepted;
    Row *cursor;
    float largest_score;
    int write_index = g_hero.item_history_index;
    {
        Row *history = ((Row *)g_hero.item_history);
        copy_matrix3x4(history + write_index * 3, matrix);
        mat_normalize_columns(history + g_hero.item_history_index * 3);
    }
    g_hero.item_history_index = (g_hero.item_history_index + 1) % 16;
    g_hero.item_history_count++;
    if (g_hero.item_history_count > 16)
        g_hero.item_history_count = 16;
    if (!smooth)
        return;
    for (cursor = sum, j = 2; j >= 0; j--, cursor++)
        vec_clear_128(cursor);
    if (g_hero.state.current == HERO_STATE_RUN)
        g_transform_history_filter_target = 5;
    else
        g_transform_history_filter_target = 11;
    if (g_hero.item_history_delay < g_transform_history_filter_target)
        g_hero.item_history_delay++;
    else if (g_hero.item_history_delay > g_transform_history_filter_target)
        g_hero.item_history_delay--;
    sample_count = g_hero.item_history_delay;
    if (sample_count < 2)
        sample_count = 2;
    if (g_hero.item_anim_active && g_hero.item_anim_frames < 8) {
        if (sample_count > 3)
            sample_count = 3;
    }
    if (g_hero.item_history_count < sample_count)
        return;
    rejected = 0;
    for (i = 0; i < sample_count; i++) {
        int sample_a = (g_hero.item_history_index + 15 - i) % 16;
        for (j = 0; j < sample_count; j++) {
            if (i != j) {
                int sample_b = (g_hero.item_history_index + 15 - j) % 16;
                difference_totals[i] += mat_measure_difference(((Row *)g_hero.item_history) + sample_a * 3,
                                              ((Row *)g_hero.item_history) + sample_b * 3);
            }
        }
    }
    largest_score = 0.0f;
    for (i = 0; i < sample_count; i++) {
        if (largest_score < difference_totals[i])
            largest_score = difference_totals[i];
    }
    for (i = 0; i < sample_count; i++) {
        if (largest_score * 0.2f < difference_totals[i])
            rejected++;
    }
    accepted = 0;
    for (i = 0; i < sample_count; i++) {
        if (largest_score * 0.2f < difference_totals[i] && rejected > 0 && rejected < 3)
            continue;
        accepted++;
        {
            int sample = (g_hero.item_history_index + 15 - i) % 16;
            {
                Row *row = ((Row *)g_hero.item_history) + sample * 3;
                Row *out;
                for (out = sum, j = 2; j >= 0; out++, j--, row++)
                    FastVecAdd(out, out, row);
            }
        }
    }
    for (cursor = sum, j = 2; j >= 0; j--, cursor++)
        FastVecScale(cursor, cursor, 1.0f / (float)accepted);
    mat_get_euler_angles(sum, object->rot);
}
