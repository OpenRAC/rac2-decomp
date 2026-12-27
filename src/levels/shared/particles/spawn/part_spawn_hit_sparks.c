#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/weapon_row.h"
#include "structs/particle.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "enums/item_id.h"

#define ANGLE_60 DEG(60) /* 60 degrees */
#define SPARK_LIFE 60 /* frames */
#define SPARK_ALPHA 0x7F000000
#define WHITE 0x7F7F7F7F


extern CameraSystem g_camera_l00;
extern int g_spherical_world_l00 MACRO_ADDR; /* set on a round world (assumed) */
extern float g_hit_l00_sparks_size_min __attribute__((sda));
extern float g_hit_l00_sparks_size_max __attribute__((sda));
extern float g_hit_l00_sparks_speed_min __attribute__((sda)); /* speeds are in units a second */
extern float g_hit_l00_sparks_speed_max __attribute__((sda));
extern float g_hit_l00_sparks_velocity_z_min __attribute__((sda));
extern float g_hit_l00_sparks_velocity_z_max __attribute__((sda));
extern float g_hit_l00_sparks_gravity __attribute__((sda));
extern Particle *part_spawn_ground_effect(void *position, int life, float end_size, float start_size, unsigned int color, int turn, int spin_speed, void *velocity, float gravity, int carry);

/* Throws count pairs of sparks up and towards the camera, a coloured one and a smaller white one that spins the other
   way. The colour depends on the weapon and the mode. The caller's position moves a little with each pair. */
void part_l00_spawn_hit_sparks(float *position, int count, int mode)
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
    if (count <= 0) {
        return;
    }
    do {
        size = math_random_float_range(g_hit_l00_sparks_size_min, g_hit_l00_sparks_size_max);
        side = math_random_int_below(2);
        if (side == 0) {
            side--;
        }
        angle = math_random_float_range(-ANGLE_60, ANGLE_60);
        math_apply_axis_rotation_to_quat(velocity, to_camera, axis, angle);
        vec_scale_to_length(velocity, velocity,
                            math_random_float_range(g_hit_l00_sparks_speed_min, g_hit_l00_sparks_speed_max)
                                * 0.016666668f /* 1 / 60 */);
        velocity[2] = math_random_float_range(g_hit_l00_sparks_velocity_z_min, g_hit_l00_sparks_velocity_z_max)
                      * 0.016666668f;
        /* BUG: the position is saved, but the sparks and the next pair use the moved one. */
        qcopy(unused_copy, position);
        position[0] += math_random_signed_float_range(0.0f, 0.15f);
        position[1] += math_random_signed_float_range(0.0f, 0.15f);
        position[2] += math_random_signed_float_range(0.0f, 0.15f);
        /* KEPT: the offset comes first in the sum. */
        if ((&g_weapon_table_l00[g_item_slot_to_record[ITEM_CHOPPER]])->level) {
            color = mode ? 0x802080 : 0x802020;
        } else {
            color = 0x202080;
        }
        particle = part_spawn_ground_effect(position, SPARK_LIFE, size * 0.1f, size, color | SPARK_ALPHA, 0, side, velocity, g_hit_l00_sparks_gravity, 1);
        if (particle) {
            particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
        }
        particle = part_spawn_ground_effect(position, SPARK_LIFE, size * 0.07f, size * 0.7f, WHITE, 1, -side, velocity, g_hit_l00_sparks_gravity, 1);
        if (particle) {
            particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
        }
    } while (--count);
}
