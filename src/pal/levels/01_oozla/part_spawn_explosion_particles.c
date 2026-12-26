#include "names.h"
/* func_PAL_L01_003DE970, the PAL copy of func_L01_003DA3F0: the same C at 50 Hz, with the frame
 * constants rescaled and the particle lifetimes passed through the 5/6 scale. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct OozlaPartSpawn3Vars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 blast;
} OozlaPartSpawn3Vars;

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
extern float g_explosion_l01_speed_min __attribute__((sda));
extern float g_explosion_l01_speed_max __attribute__((sda));
extern float g_explosion_rise_min __attribute__((sda));
extern float g_explosion_rise_max __attribute__((sda));
extern float g_explosion_gravity __attribute__((sda));
extern float g_explosion_vel_scale __attribute__((sda));
extern float g_explosion_accel_scale __attribute__((sda));
extern float g_explosion_spread_max __attribute__((sda));
extern float g_explosion_particle_size __attribute__((sda));
extern void vec_add_random_offset(void *, float);
extern float math_random_angle(void);
extern float math_random_float_range(float, float);
extern void FastVecScale(void *,void *, float);
extern float FastCos(float), FastSin(float);
extern int FastTweenColor(int, int, float);
extern int FloatToInt(float);
extern void *part_spawn_trail(void *,void *,void *,int,int,int,int,int,int);
extern void SpawnExplosionEffects(void *,void *,int,int,int,int,int,int,int,int,int, int, float, float,float, float,float, float,float);
/* Emits randomized particle trails, then the owner's explosion effect. */
void part_l01_spawn_explosion_particles_pal(Moby *moby, void *direction)
{
    float pos[4] __attribute__((aligned(16)));
    float vel[4] __attribute__((aligned(16)));
    float acc[4] __attribute__((aligned(16)));
    OozlaPartSpawn3Vars *vars = moby->pvars;
    int i, j, color_a, color_b, life;
    float angle, speed, rise, spread, scale, lifetime, maximum;
    u8 *position;

    for (i = 0; i < g_explosion_outer_count; i++) {
        position = moby->position;
        qcopy(pos, position);
        vec_add_random_offset(pos, g_explosion_pos_offset_a);
        pos[2] += 0.25f;
        angle = math_random_angle();
        speed = math_random_float_range(g_explosion_l01_speed_min, g_explosion_l01_speed_max);
        rise = math_random_float_range(g_explosion_rise_min, g_explosion_rise_max);
        spread = math_random_float_range(0.0f, g_explosion_spread_max);
        FastVecScale(vel, direction, spread * 0.020000001f);
        vel[0] += FastCos(angle) * 0.020000001f * speed;
        vel[1] += FastSin(angle) * 0.020000001f * speed;
        vel[2] += rise * 0.020000001f;
        qcopy(acc, vel);
        acc[2] -= g_explosion_gravity * ((float)(((s32)g_explosion_particle_life * 5 + 2) / 6) * 0.00040000002f);
        for (j = 0; j < g_explosion_inner_count; j++) {
            scale = math_random_float_range(0.5f, 1.5f);
            vel[3] = scale * g_explosion_vel_scale;
            acc[3] = scale * g_explosion_accel_scale;
            vec_add_random_offset(pos, g_explosion_pos_offset_b);
            vec_add_random_offset(acc, g_explosion_accel_jitter * 0.020000001f);
            color_a = FastTweenColor(g_explosion_start_color_a, g_explosion_start_color_b,
                              math_random_float_range(0.0f, 1.0f));
            color_b = FastTweenColor(g_explosion_end_color_a, g_explosion_end_color_b,
                              math_random_float_range(0.0f, 1.0f));
            lifetime = (float)g_explosion_lifetime;
            maximum = lifetime * 2.5f;
            life = FloatToInt((math_random_float_range(lifetime * 0.5f, maximum) * 5.0f + 2.0f) * 0.16666667f);
            part_spawn_trail(pos, vel, acc, color_a, color_b, ((s32)g_explosion_trail_sprite * 5 + 2) / 6,
                          ((s32)g_explosion_particle_life * 5 + 2) / 6, life, -1);
        }
    }
    SpawnExplosionEffects(moby, vars, 0, 4, 0, 0, -1, 0, 0, -1, 1, 0x810001,
                  g_explosion_particle_size, vars->blast, 4.0f, 2.0f,
                  9.0f, 1.2f, 0.0f);
}
