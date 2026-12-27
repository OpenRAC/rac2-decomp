#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "vector_math.h"

#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "enums/item_id.h"

#define ANGLE_60 DEG(60) /* 60 degrees */
#define SPARK_LIFE 60 /* frames */
#define SPARK_ALPHA 0x7F000000
#define WHITE 0x7F7F7F7F

/* part_spawn_hit_sparks_l00_pal, the PAL copy of part_spawn_hit_sparks_l00: the same C, where the particle life 60 becomes 50,
 * 1/60 becomes 0.02 and the last argument of both particle calls gains * 1.44f. */

extern CameraSystem g_camera_l00;
extern int g_spherical_world_l00 MACRO_ADDR;
extern float g_hit_sparks_size_min_l00 __attribute__((sda)), g_hit_sparks_size_max_l00 __attribute__((sda));
extern float g_hit_sparks_speed_min_l00 __attribute__((sda)), g_hit_sparks_speed_max_l00 __attribute__((sda));
extern float g_hit_sparks_velocity_z_min_l00 __attribute__((sda)), g_hit_sparks_velocity_z_max_l00 __attribute__((sda)), g_hit_sparks_gravity_l00 __attribute__((sda));
extern char *part_spawn_ground_effect(void *, int, unsigned int, float, float, int, int, void *, int, float);

/* Sprays a burst of sparks out from a hit point, with a color that depends on the weapon type (PAL: 50 Hz timings). */
void part_spawn_hit_sparks_l00_pal(float *position, int count, int mode)
{
    float velocity[4] __attribute__((aligned(16)));
    float unused_copy[4] __attribute__((aligned(16)));
    float to_camera[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float size, angle;
    int side;
    unsigned int color;
    Particle *particle;

    /* The way to the camera without its part along the axis, which is up (assumed). */
    FastVecSub(to_camera, g_camera_l00.pos, position);
    if (g_spherical_world_l00 == 0) {
        to_camera[2] = 0.0f;
        axis[0] = 0.0f;
        axis[1] = 0.0f;
        axis[2] = 1.0f;
        axis[3] = 1.0f;
    } else {
        FastVecSub(offset, position, g_hero.motion.gravity_point);
        vec_scale_to_length(axis, offset, 1.0f);
        FastVecScale(offset, axis, FastVecDot(axis, to_camera));
        FastVecSub(to_camera, to_camera, offset);
    }
    if (count <= 0)
        return;
    do {
        size = math_random_float_range(g_hit_sparks_size_min_l00, g_hit_sparks_size_max_l00);
        side = math_random_int_below(2);
        if (side == 0)
            side--;
        angle = math_random_float_range(-1.0471977f, 1.0471977f);
        math_apply_axis_rotation_to_quat(velocity, to_camera, axis, angle);
        vec_scale_to_length(velocity, velocity,
                            math_random_float_range(g_hit_sparks_speed_min_l00, g_hit_sparks_speed_max_l00)
                                * PAL_SPEED(0.016666668f) /* 1 / 60 */);
        velocity[2] = math_random_float_range(g_hit_sparks_velocity_z_min_l00, g_hit_sparks_velocity_z_max_l00)
                      * PAL_SPEED(0.016666668f);
        /* BUG: the position is saved, but the sparks and the next pair use the moved one. */
        qcopy(unused_copy, position);
        position[0] += math_random_signed_float_range(0.0f, 0.15f);
        position[1] += math_random_signed_float_range(0.0f, 0.15f);
        position[2] += math_random_signed_float_range(0.0f, 0.15f);
        if ((&g_weapon_table_l00[g_item_slot_to_record[ITEM_CHOPPER]])->level)
            color = mode ? 0x802080 : 0x802020;
        else
            color = 0x202080;
        particle = part_spawn_ground_effect(position, 50, color | 0x7F000000, size * 0.1f, size, 0, side, velocity, 1, g_hit_sparks_gravity_l00 * 1.44f);
        if (particle)
            particle->draw_range = FloatToInt(4.0f) + 112;
        particle = part_spawn_ground_effect(position, 50, 0x7F7F7F7F, size * 0.07f, size * 0.7f, 1, -side, velocity, 1, g_hit_sparks_gravity_l00 * 1.44f);
        if (particle)
            particle->draw_range = FloatToInt(4.0f) + 112;
    } while (--count);
}
