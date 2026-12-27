#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "vector_math.h"
/* part_l00_spawn_impact_spark_burst_2_pal, the PAL copy of part_l00_spawn_impact_spark_burst_2: the same C, where rename part_spawn_spinning_particle becomes part_spawn_spinning_particle_pal. */
#include "structs/vector.h"

extern CameraSystem g_camera_l00;
extern Vec4 g_zero_vector_l00 MACRO_ADDR;
extern void *part_spawn_spinning_particle_pal(float, float, void *, void *, int, int, int, int, int, int, int);
extern void *part_spawn_pulled_particle(float, void *, float, int, int, int, int, float *, int, int, short, int);

/* Both effect constructors replace the copied position W before consumption;
 * 0033E888 likewise replaces velocity W with its rotation value. */
void part_l00_spawn_impact_spark_burst_2_pal(float *position, void *unused, int short_life)
{
    Vec4f velocity, offset, point;
    int i = 1;
    float pitch, yaw, life;
    do {
        pitch = math_random_float_range(-DEG(55), -DEG(80));
        yaw = math_random_angle();
        vec_build_spherical_offset(&velocity, math_random_float_range(0.0f, 0.5f) * PAL_SPEED(PER_SEC(1)), yaw, pitch);
        FastVecSub(&offset, g_camera_l00.pos, position);
        vec_scale_to_length(&offset, &offset, 0.15f);
        FastVecAdd(position, position, &offset);
        life = math_random_float_range(30000.0f, 60000.0f);
        point.x = position[0] + math_random_signed_float_range(0.0f, 0.15f);
        point.y = position[1] + math_random_signed_float_range(0.0f, 0.15f);
        point.z = position[2] + math_random_signed_float_range(0.0f, 0.15f);
        if (short_life)
            part_spawn_spinning_particle_pal(life, 0.5f, &point, &velocity, 0x4F93E5FF, 0x102434EE,
                              math_random_int_range(8, 17), 1, -1, -1, 1);
        else
            part_spawn_spinning_particle_pal(life, 0.5f, &point, &velocity, 0x4F93E5FF, 0x102434EE,
                              math_random_int_range(21, 50), 1, -1, -1, 1);
    } while (--i >= 0);
    part_spawn_pulled_particle(0.1f, position, 1.05f, 33, 0x64FFFFFF, 2, 4, (float *)&g_zero_vector_l00, 0, 1, 6, 1);
    part_spawn_pulled_particle(0.4f, position, 2.05f, 25, 0x3C388EF7, 2, 0, (float *)&g_zero_vector_l00, 0, 0, 6, 1);
    part_spawn_pulled_particle(0.15f, position, 1.65f, 33, 0x32388EF7, 0, 2, (float *)&g_zero_vector_l00, 0, 4, 6, 1);
    part_spawn_pulled_particle(0.5f, position, 2.35f, 22, 0x3C0063F7, 2, 0, (float *)&g_zero_vector_l00, 3, 0, 6, 1);
    part_spawn_pulled_particle(0.3f, position, 1.75f, 22, 0x1E0063F7, 1, -2, (float *)&g_zero_vector_l00, 3, 4, 6, 1);
    part_spawn_pulled_particle(1.25f, position, 1.7f, 58, 0x2D002DFF, 0, 0, (float *)&g_zero_vector_l00, 4, 3, 6, 1);
    part_spawn_pulled_particle(0.9f, position, 0.7f, 8, 0x3C787878, 2, 2, (float *)&g_zero_vector_l00, 0, 2, 6, 1);
    part_spawn_pulled_particle(1.7f, position, 0.7f, 8, 0x3C787878, 2, -1, (float *)&g_zero_vector_l00, 1, 2, 6, 1);
    part_spawn_pulled_particle(2.0f, position, 1.5f, 8, 0x23787878, 2, 1, (float *)&g_zero_vector_l00, 1, 2, 6, 1);
}
