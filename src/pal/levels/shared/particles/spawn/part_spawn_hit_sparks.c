#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "vector_math.h"

#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "enums/item_id.h"

/* part_l00_spawn_hit_sparks_pal, the PAL copy of part_l00_spawn_hit_sparks: the same C, where the particle life 60 becomes 50,
 * 1/60 becomes 0.02 and the last argument of both particle calls gains * 1.44f. */

extern CameraSystem g_camera_l00;
extern int g_spherical_world_l00 MACRO_ADDR;
extern float g_hit_l00_sparks_size_min __attribute__((sda)), g_hit_l00_sparks_size_max __attribute__((sda));
extern float g_hit_l00_sparks_speed_min __attribute__((sda)), g_hit_l00_sparks_speed_max __attribute__((sda));
extern float g_hit_l00_sparks_velocity_z_min __attribute__((sda)), g_hit_l00_sparks_velocity_z_max __attribute__((sda)), g_hit_l00_sparks_gravity __attribute__((sda));
extern char *part_spawn_ground_effect(void *, int, unsigned int, float, float, int, int, void *, int, float);

/* Sprays a burst of sparks out from a hit point, with a color that depends on the weapon type (PAL: 50 Hz timings). */
void part_l00_spawn_hit_sparks_pal(float *origin, int count, int mode)
{
    float velocity[4] __attribute__((aligned(16)));
    float previous[4] __attribute__((aligned(16)));
    float difference[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float projection[4] __attribute__((aligned(16)));
    float size, rotation;
    int direction;
    unsigned int color;
    Particle *particle;

    FastVecSub(difference, g_camera_l00.pos, origin);
    if (g_spherical_world_l00 == 0) {
        difference[2] = 0.0f;
        axis[0] = 0.0f;
        axis[1] = 0.0f;
        axis[2] = 1.0f;
        axis[3] = 1.0f;
    } else {
        FastVecSub(projection, origin, g_hero.motion.gravity_point);
        vec_scale_to_length(axis, projection, 1.0f);
        FastVecScale(projection, axis, FastVecDot(axis, difference));
        FastVecSub(difference, difference, projection);
    }
    if (count <= 0)
        return;
    do {
        size = math_random_float_range(g_hit_l00_sparks_size_min, g_hit_l00_sparks_size_max);
        direction = math_random_int_below(2);
        if (direction == 0)
            direction--;
        rotation = math_random_float_range(-1.0471977f, 1.0471977f);
        math_apply_axis_rotation_to_quat(velocity, difference, axis, rotation);
        vec_scale_to_length(velocity, velocity, math_random_float_range(g_hit_l00_sparks_speed_min, g_hit_l00_sparks_speed_max) * PAL_SPEED(0.016666668f));
        velocity[2] = math_random_float_range(g_hit_l00_sparks_velocity_z_min, g_hit_l00_sparks_velocity_z_max) * PAL_SPEED(0.016666668f);
        qcopy(previous, origin);
        origin[0] += math_random_signed_float_range(0.0f, 0.15f);
        origin[1] += math_random_signed_float_range(0.0f, 0.15f);
        origin[2] += math_random_signed_float_range(0.0f, 0.15f);
        if ((&g_weapon_table_l00[g_item_slot_to_record[ITEM_CHOPPER]])->level)
            color = mode ? 0x802080 : 0x802020;
        else
            color = 0x202080;
        particle = part_spawn_ground_effect(origin, 50, color | 0x7F000000, size * 0.1f, size, 0, direction, velocity, 1, g_hit_l00_sparks_gravity * 1.44f);
        if (particle)
            particle->draw_range = FloatToInt(4.0f) + 112;
        particle = part_spawn_ground_effect(origin, 50, 0x7F7F7F7F, size * 0.07f, size * 0.7f, 1, -direction, velocity, 1, g_hit_l00_sparks_gravity * 1.44f);
        if (particle)
            particle->draw_range = FloatToInt(4.0f) + 112;
    } while (--count);
}
