/* part_init_effect_slots_pal, the PAL copy of part_init_effect_slots: the same C, where the slots'
   initial value is an int scaled for 50 Hz, computed in a count-up loop. */
#include "common.h"
#include "units.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

typedef struct {
    u8 pad[0x40];
    unsigned short initialValues[4];
    u8 pad48[8];
    float randomValues[4];
    void * particles[8];
} Controller;

extern int g_effect_slot_start_value __attribute__((sda));
extern float g_effect_anchor_init_length __attribute__((sda));
extern Moby *g_effect_owner_moby;
extern u8 g_effect_anchor_table[], g_effect_anchor_axes[];

/* Initialize the particle slots and their direction tables. */
void part_init_effect_slots_pal(Moby *moby) {
    Controller * vars = moby->pvars;
    int i;
    float angle, pitch;

    for (i = 0; i < 4; i++) vars->randomValues[i] = (float)math_random_int_below(255);
    for (i = 0; i < 4; i++)
        vars->initialValues[i] = PAL_FRAMES(g_effect_slot_start_value);
    for (i = 7; i >= 0; i--) vars->particles[i] = 0;
    if (g_effect_owner_moby == 0) {
        u8 * axis_x = moby->rot_rows, *axis_y, *axis_z = moby->rot_rows[2];
        u8 * anchors, *anchor_axes;
        euler_rotation_basis(axis_x, moby->rot);
        g_effect_owner_moby = moby;
        moby->update_dist = 255;
        anchors = g_effect_anchor_table;
        vec_scale_to_length(anchors, axis_x, g_effect_anchor_init_length);
        anchor_axes = g_effect_anchor_axes;
        vec_copy(anchor_axes, axis_z);
        axis_y = moby->rot_rows[1];
        vec_scale_to_length(anchors + 0x10, axis_y, g_effect_anchor_init_length);
        vec_copy(anchor_axes + 0x10, axis_x);
        vec_scale_to_length(anchors + 0x20, axis_z, g_effect_anchor_init_length);
        vec_copy(anchor_axes + 0x20, axis_y);
        FastVecAdd(anchors + 0x30, axis_x, axis_z);
        vec_scale_to_length(anchors + 0x30, anchors + 0x30, g_effect_anchor_init_length);
        FastVecCross(anchor_axes + 0x30, anchors + 0x30, axis_y);
        FastVecAdd(anchors + 0x40, axis_x, axis_y);
        vec_scale_to_length(anchors + 0x40, anchors + 0x40, g_effect_anchor_init_length);
        FastVecCross(anchor_axes + 0x40, anchors + 0x40, axis_z);
        FastVecSub(anchors + 0x50, axis_y, axis_z);
        vec_scale_to_length(anchors + 0x50, anchors + 0x50, g_effect_anchor_init_length);
        FastVecCross(anchor_axes + 0x50, anchors + 0x50, axis_x);
        FastVecSub(anchors + 0x60, axis_x, axis_z);
        vec_scale_to_length(anchors + 0x60, anchors + 0x60, g_effect_anchor_init_length);
        FastVecCross(anchor_axes + 0x60, anchors + 0x60, axis_y);
        FastVecSub(anchors + 0x70, axis_x, axis_y);
        vec_scale_to_length(anchors + 0x70, anchors + 0x70, g_effect_anchor_init_length);
        FastVecCross(anchor_axes + 0x70, anchors + 0x70, axis_z);
    }
    angle = math_random_float_range(0.0f, (2 * PI));
    pitch = math_random_float_range(-(PI / 2), (PI / 2));
    vec_build_spherical_offset((u8 *)vars + 0x10, 1.0f, angle, pitch);
    *(float *)((u8 *)vars + 0x1C) = math_random_signed_float_range(0.785398f, 1.5707964f);
}
