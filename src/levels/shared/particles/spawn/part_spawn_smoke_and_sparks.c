#include "structs/moby.h"
#include "names.h"
#include "structs/particle.h"
#include "structs/particles/fading_puff.h"
#include "vector_math.h"

#define PUFF_COUNT 20

/* KEPT: the order of the arguments in these prototypes is part of the bytes. */
extern Moby *flare_spawn(float *position, float size, int shake_camera, int puff_count, int puff_count_2,
                         int puff_count_3, int glow_count, int trail_count, int has_flash, int has_shockwave,
                         int unk_1C);
extern Particle *SpawnSpinningSparkParticle(void *position, float jitter, float size_factor_min,
                                            float size_factor_max, float size, int spin_speed, void *velocity,
                                            unsigned int color, int carry);
extern Particle *part_spawn_cloud(void *position, void *velocity, int life, int alpha, unsigned int rgb,
                                  int spin_speed, float size, float size_step, float velocity_scale,
                                  float up_speed, float carry);
/* The angle of a direction. */

extern char g_camera_l00_position[];
extern char g_hero_state_block[]; /* up (assumed) */
extern u8 *g_part_tex_by_type[]; /* the pictures of each PARTICLE_* type */

/* Makes a cloud of 20 grey puffs and 20 bright glows that fly to the side where the camera is. The glows are red, with
   a small explosion, when is_red is set, and green otherwise. */
void part_spawn_smoke_and_sparks(float *position, int unused, int is_red)
{
    float to_camera[4];
    float velocity[4];
    float point[4];
    float camera_yaw;
    float speed;
    float pitch;
    float yaw;
    float value; /* first the speed of a puff, then its size */
    int spin_speed;
    int i;
    unsigned int color;
    Particle *particle;
    FadingPuff *puff;

    if (is_red != 0) {
        color = 0x7F2020FF;
        flare_spawn(position, 0.25f, 0, 15, 10, 0, 20, 0, 0, 1, 0);
    } else {
        color = 0x7F20FF20;
    }
    FastVecSub(to_camera, g_camera_l00_position, position);
    camera_yaw = fast_arc_tan(to_camera[0], to_camera[1]);

    for (i = PUFF_COUNT - 1; i >= 0; i--) {
        value = math_random_float_range(0.2f, 3.0f);
        FastVecScale(velocity, g_hero_state_block, -(value * 0.016666668f));
        spin_speed = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
        value = math_random_float_range(0.3f, 0.75f) * PARTICLE_SIZE_ONE;
        point[0] = position[0] + math_random_signed_float_range(0.0f, 0.2f);
        point[1] = position[1] + math_random_signed_float_range(0.0f, 0.2f);
        point[2] = position[2] + math_random_signed_float_range(0.0f, 0.2f);
        particle = SpawnSpinningSparkParticle(point, 0.0f, 1.0f, 1.01f, value, spin_speed, velocity, 0x7F202020, 0);
        if (particle != 0) {
            puff = (FadingPuff *)particle->data;
            particle->blend = PARTICLE_BLENDS;
            particle->timer = 90;
            particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 4);
            puff->fade_in_time = IntToFloat(5);
            puff->state = PUFF_FADES_IN_TO_MAX;
            puff->max_alpha = 48;
            puff->max_timer = particle->timer;
        }
        speed = math_random_float_range(1.0f, 2.0f);
        pitch = math_random_float_range(0.0f, 1.3962636f);
        yaw = FastAddRotations(camera_yaw, math_random_signed_float_range(0.0f, 1.3962636f));
        vec_build_spherical_offset(velocity, speed * 0.016666668f, yaw, pitch);
        point[0] = position[0] + math_random_signed_float_range(0.0f, 0.1f);
        point[1] = position[1] + math_random_signed_float_range(0.0f, 0.1f);
        point[2] = position[2] + math_random_signed_float_range(0.0f, 0.1f);
        particle = part_spawn_cloud(point, velocity, 30, 127, color, spin_speed,
                                    math_random_float_range(0.25f, 0.7f) * PARTICLE_SIZE_ONE, 500.0f, 1.0f, 0.0f,
                                    0.0f);
        if (particle != 0) {
            particle->texture = g_part_tex_by_type[PARTICLE_FADING_DRIFT_ALT][6];
        }
    }
}
