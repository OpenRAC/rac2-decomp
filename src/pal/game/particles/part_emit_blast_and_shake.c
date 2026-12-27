#include "common.h"
#include "structs/particles/fading_puff.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "structs/camera.h"

extern CameraSystem g_camera;
extern char g_particle_texture_table_l00[];
extern Vec4 g_zero_vector __attribute__((sda));
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int,
                         float, float, float, float, int, float, int, int, int, int, int);
extern void cam_set_zoom_effect_pal(float);
extern char *SpawnSpinningSparkParticle_pal(void *, float, float, float, float, int, void *, int, int);
extern char *part_spawn_gravity_fade(void *, void *, int, int, int, int, int, int, float, float, float);
/* Alternate typed interleavings preserve the EE integer and FP argument banks. */
extern char *func_002C65A0_layer(void *, void *, int, int, int, int, int,
                                   float, float, float, int) __asm__("func_002C65A0");
extern char *func_PAL_002BE9A8_smoke(void *, float, float, float, int, float,
                                   void *, int, int) __asm__("func_PAL_002BE9A8");
extern float g_blast_delta_length __attribute__((sda));
extern float g_blast_spark_spread __attribute__((sda));
extern float g_blast_spark_size __attribute__((sda));
extern float g_blast_position_spread __attribute__((sda));
extern float g_blast_size_min __attribute__((sda));
extern float g_blast_size_max __attribute__((sda));
extern float g_blast_speed_min __attribute__((sda));
extern float g_blast_speed_max __attribute__((sda));
extern float g_blast_velocity_z_min __attribute__((sda));
extern float g_blast_velocity_z_max __attribute__((sda));
extern float g_blast_fade_life_scale __attribute__((sda));
extern float g_blast_energy_min __attribute__((sda));
extern float g_blast_energy_max __attribute__((sda));
extern float g_blast_other_spread __attribute__((sda));
extern float g_blast_back_speed_min __attribute__((sda));
extern float g_blast_back_speed_max __attribute__((sda));
extern int g_blast_spark_param __attribute__((sda));
extern int g_blast_kind_min __attribute__((sda));
extern int g_blast_kind_max __attribute__((sda));
extern int g_blast_kind_alt_min __attribute__((sda));
extern int g_blast_kind_alt_max __attribute__((sda));
extern unsigned char g_blast_sub_byte __attribute__((sda));

/* Emits three particle groups around the object and sets camera shake when visible. */
void part_emit_blast_and_shake_pal(Moby *moby)
{
    float sphere[4], to_camera[4], center[4], position[4], velocity[4], other[4];
    int i, j, spin_speed;
    float angle;
    float *eye;

    qcopy(sphere, moby->position);
    sphere[3] = 2;
    if (fast_bsphere_check(sphere, 48) == 1) {
        cam_set_zoom_effect_pal(fast_vec_dist(moby->position, g_camera.pos));
        g_camera.shake[0].frames_max = 0;
        g_camera.shake[0].frames = PAL_FRAMES(40);
        g_camera.shake[0].amplitude = 0.1f;
    }
    eye = g_camera.pos;
    SpawnExplosionEffects_pal(moby, &g_zero_vector, moby->position, 0, 0, 0, 0, 0, 0, 0, 9, 0, -1, 20, 0, 0, -1, 0, 0x810001);
    /* The moby itself moves towards the camera, so that it is in front of what it stands in. */
    FastVecSub(to_camera, eye, moby->position);
    vec_scale_to_length(to_camera, to_camera, g_blast_delta_length);
    FastVecAdd(center, moby->position, to_camera);
    qcopy(moby->position, center);
    angle = fast_arc_tan(g_camera.pos[0] - moby->position[0], g_camera.pos[1] - moby->position[1]);

    /* Sparks, towards the camera's side. */
    spin_speed = 1;
    for (i = 0; i < 20; i++) {
        float speed, a, yaw;
        char *particle, *puff;

        spin_speed = -spin_speed;
        position[0] = center[0] + math_random_signed_float_range(0, g_blast_spark_spread);
        position[1] = center[1] + math_random_signed_float_range(0, g_blast_spark_spread);
        position[2] = center[2] + math_random_signed_float_range(0, g_blast_spark_spread);
        speed = math_random_float_range(PAL_SPEED(PER_SEC(1)), PAL_SPEED(PER_SEC(2)));
        a = math_random_signed_float_range(0, 1.3962636f);
        yaw = math_random_signed_float_range(0, 1.5707965f);
        vec_build_spherical_offset(velocity, speed, FastAddRotations(angle, yaw), a);
        particle = SpawnSpinningSparkParticle_pal(position, 0, 1, 1.01f, g_blast_spark_size * 210000, spin_speed, velocity, g_blast_spark_param, 1);
        if (particle) {
            *(short *)((u8 *)particle + 0xA) = ((s32)math_random_int_range(40, 70) * 5 + 2) / 6;
            ((u8 *)particle)[9] = FloatToInt(4) + 64;
            puff = (u8 *)particle + 0x20;
            *(int *)(puff + 4) = 3;
            *(float *)(puff + 0x1C) = IntToFloat(((s32)math_random_int_range(1, 10) * 5 + 2) / 6);
            puff[0xA] = 64;
            puff[0xB] = particle[0xA];
        }
    }
    for (j = 0; j < 32; j++) {
        float size, speed, a, energy;
        int spin, life;
        Particle *particle;
        int definitions = (int)g_particle_texture_table_l00;

        spin = FloatToInt(math_random_signed_float_range(2, 5));
        life = math_random_int_range(g_blast_kind_min, g_blast_kind_max);
        position[0] = center[0] + math_random_signed_float_range(0, g_blast_position_spread);
        position[1] = center[1] + math_random_signed_float_range(0, g_blast_position_spread);
        position[2] = center[2] + math_random_signed_float_range(0, g_blast_position_spread);
        size = math_random_float_range(g_blast_size_min, g_blast_size_max);
        speed = math_random_float_range(g_blast_speed_min, g_blast_speed_max);
        a = FastAddRotations(angle, math_random_signed_float_range(0, 1.3962636f));
        velocity[0] = FastCos(a) * PAL_SPEED(PER_SEC(1)) * speed;
        velocity[1] = FastSin(a) * PAL_SPEED(PER_SEC(1)) * speed;
        velocity[2] = 0;
        velocity[2] = math_random_float_range(g_blast_velocity_z_min, g_blast_velocity_z_max) * PAL_SPEED(PER_SEC(1));
        energy = size * 210000;
        part_spawn_gravity_fade(position, velocity, PAL_FRAMES(life), 0x7F7F7F, spin, 127, 127, 1, energy, 2100, g_blast_fade_life_scale * 0.00040000002f);
        other[0] = position[0] + math_random_signed_float_range(0, 0.01f);
        other[1] = position[1] + math_random_signed_float_range(0, 0.01f);
        other[2] = position[2] + math_random_signed_float_range(0, 0.01f);
        func_002C65A0_layer(other, velocity, PAL_FRAMES(life), 0x7F7F7F, -spin, 127, 127, energy, 2100, g_blast_fade_life_scale * 0.00040000002f, 1);
        particle = part_spawn_gravity_fade(position, velocity, PAL_FRAMES(life), 0x202080, -(spin << 1), 48, 48, 1, size * 1260000, 4200, g_blast_fade_life_scale * 0.00040000002f);
        if (particle) particle->texture = **(char **)(definitions + 0xD4);
    }

    /* Smoke, from a point one unit nearer to the camera. */
    FastVecSub(position, g_camera.pos, center);
    vec_scale_to_length(position, position, 1);
    FastVecAdd(center, center, position);
    {
        int i;

        for (i = 0; i < 20; i++) {
            float energy;
            int life, spin;
            char *particle, *puff;

            FastVecScale(velocity, g_hero.gravity_dir, -(math_random_float_range(g_blast_back_speed_min, g_blast_back_speed_max) * PAL_SPEED(PER_SEC(1))));
            life = PAL_FRAMES(math_random_int_range(g_blast_kind_alt_min, g_blast_kind_alt_max));
            spin = FloatToInt(math_random_signed_float_range(1, 2));
            energy = math_random_float_range(g_blast_energy_min, g_blast_energy_max) * 210000;
            other[0] = center[0] + math_random_signed_float_range(0, g_blast_other_spread);
            other[1] = center[1] + math_random_signed_float_range(0, g_blast_other_spread);
            other[2] = center[2] + math_random_signed_float_range(0, g_blast_other_spread);
            particle = func_PAL_002BE9A8_smoke(other, 0, 1, 1.01f, spin, energy, velocity, 0x7F202020, 1);
            if (particle) {
                *(short *)((u8 *)particle + 0xA) = life;
                ((u8 *)particle)[3] = PARTICLE_BLENDS;
                ((u8 *)particle)[9] = FloatToInt(4) + 64;
                puff = (u8 *)particle + 0x20;
                *(float *)(puff + 0x1C) = IntToFloat(((s32)math_random_int_range(7, 15) * 5 + 2) / 6);
                *(int *)(puff + 4) = PUFF_FADES_IN_TO_MAX;
                puff[0xA] = g_blast_sub_byte;
                puff[0xB] = particle[0xA];
            }
        }
    }
}
