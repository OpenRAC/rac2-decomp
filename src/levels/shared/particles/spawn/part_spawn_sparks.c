#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/particle.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"


#define SPARK_LIFE 60

extern CameraSystem g_camera_l00;
/* KEPT: MACRO_ADDR and no array size, so that at -G8 the flag is still loaded from its full address. */
extern int g_spherical_world_l00[] MACRO_ADDR;
/* Speeds are in units per second, sizes in parts of PARTICLE_SIZE_ONE. */
extern float g_spark_speed_min_2_l00 __attribute__((sda));
extern float g_spark_speed_max_2_l00 __attribute__((sda));
extern float g_spark_vertical_speed_min __attribute__((sda));
extern float g_spark_vertical_speed_max __attribute__((sda));
extern float g_spark_size_min_2_l00 __attribute__((sda));
extern float g_spark_size_max_2_l00 __attribute__((sda));
/* out = vector turned around axis. */
/* KEPT: the floats stand between the others; they go to registers of their own. */
extern Particle *part_spawn_ground_effect(void *position, int life, float end_size, float start_size,
                                          unsigned int color, int turn, int spin_speed, void *velocity,
                                          float gravity, int carry);

/* Spawns count pairs of blue lights at a position, a big one and a smaller one that spins the other way. They are
   meant to fly towards the camera, up to 60 degrees to the side, but do not move. */
void part_spawn_sparks(void *position, int count, float gravity)
{
    float velocity[4], to_camera[4], axis[4], view[4];

    FastVecSub(to_camera, g_camera_l00.pos, position);
    if (g_spherical_world_l00[0] == 0) {
        to_camera[2] = 0.0f;
        axis[0] = 0.0f;
        axis[1] = 0.0f;
        axis[3] = axis[2] = 1.0f;
    } else {
        /* Leaves only the part of to_camera that is square to the view. */
        FastVecSub(view, position, g_hero.motion.gravity_point);
        vec_scale_to_length(axis, view, 1.0f);
        FastVecScale(view, axis, FastVecDot(axis, to_camera));
        FastVecSub(to_camera, to_camera, view);
    }
    if (count > 0) {
        do {
            Particle *particle;
            float angle;
            float size = math_random_float_range(g_spark_size_min_2_l00, g_spark_size_max_2_l00);
            int side = math_random_int_below(2);

            if (!side) {
                side--;
            }
            angle = math_random_float_range(-DEG(60), DEG(60)); /* 60 degrees */
            math_apply_axis_rotation_to_quat(velocity, to_camera, axis, angle);
            vec_scale_to_length(velocity, velocity,
                                math_random_float_range(g_spark_speed_min_2_l00, g_spark_speed_max_2_l00)
                                    * (1.0f / 60.0f));
            velocity[2] = math_random_float_range(g_spark_vertical_speed_min, g_spark_vertical_speed_max)
                          * (1.0f / 60.0f);
            /* BUG: this clears the velocity that was just worked out, so the lights only fall (assumed). */
            vec_clear_128((VecQuad *)velocity);
            particle = part_spawn_ground_effect(position, SPARK_LIFE, size * 0.1f, size, 0x7F7F2020, 0, side, velocity,
                                                gravity, 1);
            if (particle) {
                particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
            }
            particle = part_spawn_ground_effect(position, SPARK_LIFE, size * 0.07f, size * 0.7f, 0x7FFF4040, 1, -side,
                                                velocity, gravity, 1);
            if (particle) {
                particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
            }
        } while (--count);
    }
}
