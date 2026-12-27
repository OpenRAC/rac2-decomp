#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/math.h"

extern int g_spark_local_offset __attribute__((sda));
extern int g_spark_quad_color_l18 __attribute__((sda));
extern float g_spark_quad_width __attribute__((sda));
extern float g_spark_quad_height __attribute__((sda));

extern int g_spark_alt_local_offset __attribute__((sda));
extern int g_spark_alt_quad_color __attribute__((sda));
extern float g_spark_alt_quad_width __attribute__((sda));
extern float g_spark_alt_quad_height __attribute__((sda));

extern int g_spark_second_local_offset __attribute__((sda));
extern int g_spark_second_quad_color __attribute__((sda));
extern float g_spark_second_quad_width __attribute__((sda));
extern float g_spark_second_quad_height __attribute__((sda));

/* Spawns a spark effect at the first bone point of the object, using the first set of effect values. */
void part_spawn_spark_first_bone(Moby *moby) {
    u8 buf[0x50];
    u8 *bone_pos = buf + 0x10;
    moby_transform_joint_point(*(s32 *)(moby->pvars + 0x7C0), 1, bone_pos);
    transform_vector(buf, &g_spark_local_offset, bone_pos);
    FastVecAdd(buf, buf, buf + 0x40);
    gfx_draw_billboard_quad_l00(buf, g_spark_quad_color_l18, g_spark_quad_width, g_spark_quad_height);
}
/* Spawns a spark effect at the first bone point of the object, using the second set of effect values. */
void part_spawn_spark_first_bone_alt(Moby *moby) {
    u8 buf[0x50];
    u8 *bone_pos = buf + 0x10;
    moby_transform_joint_point(*(s32 *)(moby->pvars + 0x7C0), 1, bone_pos);
    transform_vector(buf, &g_spark_alt_local_offset, bone_pos);
    FastVecAdd(buf, buf, buf + 0x40);
    gfx_draw_billboard_quad_l00(buf, g_spark_alt_quad_color, g_spark_alt_quad_width, g_spark_alt_quad_height);
}
/* Spawns a spark effect at the chosen point of the second bone, using a third set of effect values. */
void part_spawn_spark_second_bone(Moby *moby, s32 bone_index) {
    u8 buf[0x50];
    u8 *bone_pos = buf + 0x10;
    moby_transform_joint_point(*(s32 *)(moby->pvars + 0x7C4), bone_index, bone_pos);
    transform_vector(buf, &g_spark_second_local_offset, bone_pos);
    FastVecAdd(buf, buf, buf + 0x40);
    gfx_draw_billboard_quad_l00(buf, g_spark_second_quad_color, g_spark_second_quad_width, g_spark_second_quad_height);
}


extern int g_beam_color_2_l18 __attribute__((sda));
extern float g_beam_width_end_l18 __attribute__((sda));
extern float g_beam_width_start_l18 __attribute__((sda));
extern u8 g_beam_local_offset[1] __attribute__((sda));
extern float g_beam_max_distance_2_l18 __attribute__((sda));
extern Vec4 g_camera_eye_alt4;
extern float g_beam_width_param __attribute__((sda));
extern float g_beam_length_param __attribute__((sda));
extern int g_beam_color_l18 __attribute__((sda));
extern float g_beam_max_distance_l18 __attribute__((sda));

extern char g_leader_exhaust_offset_left[1] __attribute__((sda));
extern char g_leader_exhaust_offset_right[] __attribute__((sda));

/* Runs the effect twice: once against the shared table at 0x1B1480 and once
   against the level's own copy at 0x1B1490. */
void gfx_draw_beams_both_tables(u8 *moby)
{
    u8 *moby_copy = moby;

    gfx_draw_beam_from_offset(moby, g_leader_exhaust_offset_left);
    gfx_draw_beam_from_offset(moby_copy, g_leader_exhaust_offset_right);
}

/* Draws a glowing beam from a point on the object, but only when it is long enough to see. */
void gfx_draw_beam_from_bone_point(Moby *moby, s32 bone_index) {
    u8 buf[0x70];
    float distance;
    u8 *bone_pos = buf + 0x10;

    moby_transform_joint_point(*(s32 *)(moby->pvars + 0x7C4), bone_index, bone_pos);
    transform_vector(buf, g_beam_local_offset, bone_pos);
    FastVecAdd(buf, buf, buf + 0x40);
    FastVecSub(buf + 0x50, &g_camera_eye_alt4, buf);
    vec_scale_to_length(buf + 0x50, buf + 0x50, 1.0f);
    qcopy(buf + 0x60, bone_pos);
    distance = FastVecDot(buf + 0x50, buf + 0x60);
    if (g_beam_max_distance_2_l18 < distance) {
        gfx_draw_billboard_quad_l00(buf, math_lerp_int_fraction(g_beam_color_2_l18 & 0xFFFFFF,
                                         g_beam_color_2_l18, distance * distance),
                      g_beam_width_start_l18, g_beam_width_end_l18);
    }
}


/* Draws a glowing beam from the object towards a given offset, but only when it is long enough to see. */
void gfx_draw_beam_from_offset(Moby *moby, void *local_offset) {
    u8 buf[0x30];
    u8 *dir;
    u8 *base_pos = moby->rot_rows;
    float distance;
    matrix_mul_vec3(buf, local_offset, base_pos);
    FastVecAdd(buf, moby->position, buf);
    dir = buf + 0x10;
    FastVecSub(dir, &g_camera_eye_alt4, buf);
    vec_scale_to_length(dir, dir, 1.0f);
    vec_scale_to_length(buf + 0x20, base_pos, -1.0f);
    distance = FastVecDot(dir, buf + 0x20);
    if (g_beam_max_distance_l18 < distance) {
        gfx_draw_billboard_quad_l00(buf, math_lerp_int_fraction(g_beam_color_l18 & 0xFFFFFF,
                                         g_beam_color_l18, distance * distance),
                      g_beam_length_param, g_beam_width_param);
    }
}
