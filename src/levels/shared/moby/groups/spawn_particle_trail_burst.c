#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"

extern struct Particle *part_spawn_cloud(struct Moby *position, void *velocity, int life, int alpha, int rgb,
    int spin_speed, float size, float size_step, float velocity_scale, float up_speed, float carry);


extern char g_camera_l00_position[];
extern void *part_spawn_ground_effect(void *, int, float, float, u32, int, int, void *, float, int);

/* Fifteen particles thrown from the point, as in part_l00_spawn_spark_spray_2, then five pairs of trail
   effects around it, differently coloured and with opposite random signs. */
void SpawnParticleTrailBurst(float *point)
{
    float delta[4];
    float direction[4];
    float position[4];
    float base_angle;
    float scale;
    float angle;
    float elevation;
    float speed;
    float trail_scale;
    int kind;
    int sign;
    int i;
    int j;
    Particle *effect;

    FastVecSub((char *)delta, g_camera_l00_position, (char *)point);
    base_angle = fast_arc_tan(delta[0], delta[1]);
    for (i = 0; i < 15; i++) {
        scale = math_random_float_range(0.5f, 1.25f);
        kind = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
        elevation = math_random_float_range(0.0f, 1.3962636f);
        angle = FastAddRotations(base_angle, math_random_signed_float_range(0.0f, 1.3962636f));
        vec_build_spherical_offset(direction, scale * 0.016666668f, angle, elevation);
        position[0] = point[0] + math_random_signed_float_range(0.0f, 0.2f);
        position[1] = point[1] + math_random_signed_float_range(0.0f, 0.2f);
        position[2] = point[2] + math_random_signed_float_range(0.0f, 0.2f);
        part_spawn_cloud(position, direction, 30, 127, 0x007F7F7F, kind,
                      math_random_float_range(0.1f, 0.3f) * 210000.0f, 500.0f, 1.0f, 0.0f, 0.0f);
    }
    for (j = 0; j < 5; j++) {
        trail_scale = math_random_float_range(0.25f, 0.75f);
        sign = math_random_int_below(2);
        if (sign == 0)
            sign--;
        speed = math_random_float_range(1.0f, 4.0f);
        vec_random_direction(direction, speed * 0.016666668f, speed * 0.016666668f);
        *(VecQuad *)position = *(VecQuad *)point;
        position[0] += math_random_signed_float_range(0.0f, 0.15f);
        position[1] += math_random_signed_float_range(0.0f, 0.15f);
        position[2] += math_random_signed_float_range(0.0f, 0.15f);
        effect = part_spawn_ground_effect(position, 60, trail_scale * 0.1f, trail_scale, 0x7FFF1010, 0, sign, direction, 0.003f, 0);
        if (effect != 0)
            effect->draw_range = FloatToInt(4.0f) + 112;
        effect = part_spawn_ground_effect(position, 60, trail_scale * 0.05f, trail_scale * 0.5f, 0x7F7F7F7F, 1, -sign, direction, 0.003f, 0);
        if (effect != 0)
            effect->draw_range = FloatToInt(4.0f) + 112;
    }
}
