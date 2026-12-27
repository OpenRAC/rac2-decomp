#include "names.h"
/* KEPT: built with -G8 (config/cflags.txt), because retail reads the two float constants from small data. */
#include "common.h"
#include "vector_math.h"

#define AXIS_COUNT 8

extern float g_nanotech_ball_slot_offsets_l00[][4];
extern float g_nanotech_ball_slot_axes_l00[][4];
extern float g_effect_vector_rotation_angle __attribute__((sda));
extern float g_nanotech_base_length_l00 __attribute__((sda));

/* Turns each of the eight axes of a nanotech ball about its basis vector and sets them all to one length. */
void part_init_effect_vector_table(void)
{
    int i;

    for (i = 0; i < AXIS_COUNT; i++) {
        math_apply_axis_rotation_to_quat(g_nanotech_ball_slot_offsets_l00[i], g_nanotech_ball_slot_offsets_l00[i],
                                         g_nanotech_ball_slot_axes_l00[i], g_effect_vector_rotation_angle);
        vec_scale_to_length(g_nanotech_ball_slot_offsets_l00[i], g_nanotech_ball_slot_offsets_l00[i], g_nanotech_base_length_l00);
    }
}
