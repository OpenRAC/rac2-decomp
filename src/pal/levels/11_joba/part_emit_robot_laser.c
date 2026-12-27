#include "common.h"
#include "pal_frames.h"
#include "vector_math.h"
/* part_emit_robot_laser_pal, the PAL copy of part_emit_robot_laser: the same C, where expr 0.016666668f becomes 0.020000001f; wrap math_random_int_range(g_robot_laser_color_range[0], g_robot_laser_color_range[1]) (((. */
#include "pvars/joba_arena.h"
#include "structs/moby.h"

extern Moby *g_moby_pool_start_l11[] __attribute__((sda));
extern float g_laser_speed_range_l11[] __attribute__((sda));
extern float g_arena_spawn_delay_range[] __attribute__((sda));
extern s32 g_robot_laser_particle_count __attribute__((sda));
extern float g_robot_laser_param_table[] __attribute__((sda));
extern float g_robot_laser_scale_min __attribute__((sda));
extern s32 g_robot_laser_kind_a __attribute__((sda));
extern s32 g_robot_laser_kind_b[] __attribute__((sda));
extern s32 g_robot_laser_color_range[] __attribute__((sda));
extern float g_robot_laser_radius_min __attribute__((sda));
extern float g_robot_laser_radius_max[] __attribute__((sda));
extern float g_robot_laser_offset[4] __attribute__((sda));
extern void *part_spawn_hero_relative(void *, void *, s32, float, s32, s32, s32);

/* (PAL copy of part_emit_robot_laser.) */
/* Advances four animation phases and emits particles around the referenced object.
   The bounds share their measured parameter block; offset reads retain the
   absolute form while the separate scalar scale bound uses small data.
   part_spawn_hero_relative keeps the EE integer and FP argument banks in order. */
void part_emit_robot_laser_pal(Moby *object)
{
    float position[4], velocity[4];
    JobaArenaVars *state = object->pvars;
    float *p = (float *)state->row_x;
    int i, j;
    float angle, radius, scale;
    int color, kind;
    u8 life;
    u8 shade;

    for (j = 3; j >= 0; j--, p++) {
        p[-4] += p[0];
        if (p[-4] >= 1.0f) {
            p[-4] = 0;
            p[0] = math_random_float_range(g_laser_speed_range_l11[0], g_laser_speed_range_l11[1]) * (0.020000001f);
            p[-8] = math_random_float_range(g_arena_spawn_delay_range[0], g_arena_spawn_delay_range[1]);
        }
    }
    for (i = 0; i < g_robot_laser_particle_count; i++) {
        qzero_nc(velocity);
        velocity[2] = math_random_float_range(g_robot_laser_param_table[0], g_robot_laser_param_table[1]) * (0.020000001f);
        matrix_mul_vec3(velocity, velocity, g_moby_pool_start_l11[0][state->linked_moby].rot_rows[0]);
        angle = math_random_angle();
        radius = math_random_float_range(g_robot_laser_radius_min, g_robot_laser_radius_max[0]);
        position[0] = FastCos(angle) * radius;
        position[1] = FastSin(angle) * radius;
        position[2] = 0;
        matrix_mul_vec3(position, position, g_moby_pool_start_l11[0][state->linked_moby].rot_rows[0]);
        FastVecAdd(position, position, g_moby_pool_start_l11[0][state->linked_moby].position);
        FastVecAdd(position, position, g_robot_laser_offset);
        color = PAL_FRAMES(math_random_int_range(g_robot_laser_color_range[0], g_robot_laser_color_range[1]));
        scale = math_random_float_range(g_robot_laser_scale_min, g_robot_laser_param_table[3]);
        kind = math_random_int_below(2) ? g_robot_laser_kind_a : g_robot_laser_kind_b[0];

        life = color;
        shade = math_random_int_below(255);
        part_spawn_hero_relative(position, velocity, kind, scale, life, shade, 0);
    }
}
