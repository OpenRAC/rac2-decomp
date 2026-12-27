#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/particle.h"
#include "vector_math.h"
/* part_spawn_sprite_pair_burst_pal, the PAL copy of part_spawn_sprite_pair_burst: the same C, where the speed scale becomes 0.02, the sprite lifetime 50 and the sprite gravity is scaled by 1.44. */
#include "pvars/feltzin_projectile.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float g_sprite_burst_speed_min __attribute__((sda));
extern float g_sprite_burst_speed_max __attribute__((sda));
extern float g_sprite_burst_lift_min __attribute__((sda));
extern float g_sprite_burst_lift_max __attribute__((sda));
extern float g_sprite_burst_gravity __attribute__((sda));
extern float g_sprite_burst_size_min __attribute__((sda));
extern float g_sprite_burst_size_max __attribute__((sda));
extern CameraSystem g_camera_l05;
extern u8 *g_particle_texture_table_l05[] NOT_SDA;
extern char *part_spawn_ground_effect(void *, u32, f32, f32, u32, u32, s32, void *, f32, s32);

/* Emits count pairs of sprites (part_spawn_ground_effect) at a jittered pos, each heading along
   the direction to g_camera_eye_l05 turned by a random angle about the up axis. */
void part_spawn_sprite_pair_burst_pal(float *position, int count, int color, Moby *owner)
{
    float velocity[4], unused_position[4], direction[4], up[4], half[4];
    int i, spin_side;
    float size, angle;
    Particle *particle;

    *(VecQuad *)up = 0;
    up[2] = 1.0f;
    up[3] = 1.0f;
    if (((FeltzinProjectileVars *)owner->pvars)->kind) {
        g_sprite_burst_speed_min = 0.1f;
        g_sprite_burst_speed_max = 6.0f;
        g_sprite_burst_lift_min = 2.0f;
        g_sprite_burst_lift_max = 10.0f;
    }
    FastVecSub(direction, g_camera_l05.pos, position);
    vec_scale_to_length(half, direction, 0.5f);
    direction[2] = 0.0f;
    for (i = 0; i < count; i++) {
        size = math_random_float_range(g_sprite_burst_size_min, g_sprite_burst_size_max);
        spin_side = math_random_int_below(2);
        if (!spin_side)
            spin_side = spin_side - 1;
        angle = math_random_float_range(-DEG(60), DEG(60));
        math_apply_axis_rotation_to_quat(velocity, direction, up, angle);
        vec_scale_to_length(velocity, velocity, math_random_float_range(g_sprite_burst_speed_min, g_sprite_burst_speed_max) * 0.020000001f);
        velocity[2] = math_random_float_range(g_sprite_burst_lift_min, g_sprite_burst_lift_max) * 0.020000001f;
        FastVecAdd(unused_position, position, half);
        position[0] += math_random_signed_float_range(0.0f, 0.15f);
        position[1] += math_random_signed_float_range(0.0f, 0.15f);
        position[2] += math_random_signed_float_range(0.0f, 0.15f);
        particle = part_spawn_ground_effect(position, 50, size * 0.1f, size, color, 0, spin_side, velocity, g_sprite_burst_gravity * 1.44f, 0);
        if (particle) {
            particle->texture = g_particle_texture_table_l05[PARTICLE_FADING_DRIFT_ALT][6];
            particle->draw_range = FloatToInt(4.0f) + 0x70;
        }
        particle = part_spawn_ground_effect(position, 50, size * 0.07f, size * 0.7f, 0x7F7F7F7F, 1, -spin_side, velocity,
                               g_sprite_burst_gravity * 1.44f, 0);
        if (particle) {
            particle->texture = g_particle_texture_table_l05[PARTICLE_FADING_DRIFT_ALT][6];
            particle->draw_range = FloatToInt(4.0f) + 0x70;
        }
    }
}
