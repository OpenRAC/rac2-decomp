/* KEPT: built with -G8, because retail reaches the angle and the length through $gp. */
#include "common.h"
#include "vector_math.h"

#define ANCHOR_COUNT 8

extern f32 g_effect_anchor_axes[][4];
extern f32 g_effect_anchor_table[][4];
extern float g_anchor_table_rotation __attribute__((sda));
extern float g_anchor_table_length __attribute__((sda));
/* out = vector turned around axis. */

/* Turns each of the eight anchors a step around its own axis and sets it back to the same length. */
void part_rotate_anchor_table(void)
{
    int i;

    for (i = 0; i < ANCHOR_COUNT; i++) {
        f32 *anchor = g_effect_anchor_table[i];

        math_apply_axis_rotation_to_quat(anchor, anchor, g_effect_anchor_axes[i], g_anchor_table_rotation);
        vec_scale_to_length(anchor, anchor, g_anchor_table_length);
    }
}
