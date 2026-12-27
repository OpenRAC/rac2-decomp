#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/particles.h"

/* part_spawn_explosion_particles_l01_pal, the PAL copy of part_spawn_explosion_particles_l01: the same C at 50 Hz, with the frame
 * constants rescaled and the particle lifetimes passed through the 5/6 scale. */
#include "pvars/falling_object2852.h"
#include "structs/moby.h"

extern int g_explosion_outer_count __attribute__((sda));
extern int g_explosion_inner_count __attribute__((sda));
extern int g_explosion_particle_life __attribute__((sda));
extern int g_explosion_lifetime __attribute__((sda));
extern int g_explosion_start_color_a __attribute__((sda));
extern int g_explosion_end_color_a __attribute__((sda));
extern int g_explosion_start_color_b __attribute__((sda));
extern int g_explosion_end_color_b __attribute__((sda));
extern int g_explosion_trail_sprite __attribute__((sda));
extern float g_explosion_pos_offset_a __attribute__((sda));
extern float g_explosion_pos_offset_b __attribute__((sda));
extern float g_explosion_accel_jitter __attribute__((sda));
extern float g_explosion_speed_min_l01 __attribute__((sda));
extern float g_explosion_speed_max_l01 __attribute__((sda));
extern float g_explosion_rise_min __attribute__((sda));
extern float g_explosion_rise_max __attribute__((sda));
extern float g_explosion_gravity __attribute__((sda));
extern float g_explosion_vel_scale __attribute__((sda));
extern float g_explosion_accel_scale __attribute__((sda));
extern float g_explosion_spread_max __attribute__((sda));
extern float g_explosion_particle_size __attribute__((sda));
extern void SpawnExplosionEffects(void *,void *,int,int,int,int,int,int,int,int,int, int, float, float,float, float,float, float,float);
/* Emits randomized particle trails, then the owner's explosion effect. */
void part_spawn_explosion_particles_l01_pal(Moby *moby, void *direction)
{
    float pos[4] __attribute__((aligned(16)));
    float vel[4] __attribute__((aligned(16)));
    float acc[4] __attribute__((aligned(16)));
    FallingObject2852Vars *vars = moby->pvars;
    int i, j, start_color, end_color, life;
    float angle, speed, rise, spread, scale, lifetime, maximum;
    u8 *position;

    for (i = 0; i < g_explosion_outer_count; i++) {
        position = moby->position;
        qcopy(pos, position);
        vec_add_random_offset(pos, g_explosion_pos_offset_a);
        pos[2] += 0.25f;
        angle = math_random_angle();
        speed = math_random_float_range(g_explosion_speed_min_l01, g_explosion_speed_max_l01);
        rise = math_random_float_range(g_explosion_rise_min, g_explosion_rise_max);
        spread = math_random_float_range(0.0f, g_explosion_spread_max);
        FastVecScale(vel, direction, spread * PAL_SPEED(PER_SEC(1)));
        vel[0] += FastCos(angle) * PAL_SPEED(PER_SEC(1)) * speed;
        vel[1] += FastSin(angle) * PAL_SPEED(PER_SEC(1)) * speed;
        vel[2] += rise * PAL_SPEED(PER_SEC(1));
        qcopy(acc, vel);
        acc[2] -= g_explosion_gravity * ((float)(PAL_FRAMES(g_explosion_particle_life)) * PAL_ACCEL(PER_SEC_SQ(1)));
        for (j = 0; j < g_explosion_inner_count; j++) {
            scale = math_random_float_range(0.5f, 1.5f);
            vel[3] = scale * g_explosion_vel_scale;
            acc[3] = scale * g_explosion_accel_scale;
            vec_add_random_offset(pos, g_explosion_pos_offset_b);
            vec_add_random_offset(acc, g_explosion_accel_jitter * PAL_SPEED(PER_SEC(1)));
            start_color = FastTweenColor(g_explosion_start_color_a, g_explosion_start_color_b,
                              math_random_float_range(0.0f, 1.0f));
            end_color = FastTweenColor(g_explosion_end_color_a, g_explosion_end_color_b,
                              math_random_float_range(0.0f, 1.0f));
            lifetime = (float)g_explosion_lifetime;
            maximum = lifetime * 2.5f;
            life = FloatToInt((math_random_float_range(lifetime * 0.5f, maximum) * 5.0f + 2.0f) * 0.16666667f);
            part_spawn_trail(pos, vel, acc, start_color, end_color, PAL_FRAMES(g_explosion_trail_sprite),
                          PAL_FRAMES(g_explosion_particle_life), life, -1);
        }
    }
    SpawnExplosionEffects(moby, vars, 0, 4, 0, 0, -1, 0, 0, -1, 1, 0x810001,
                  g_explosion_particle_size, vars->blast, 4.0f, 2.0f,
                  9.0f, 1.2f, 0.0f);
}
