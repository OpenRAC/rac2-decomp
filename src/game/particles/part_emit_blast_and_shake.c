/* KEPT: built with -G8 for the settings below and with -g, which gives retail's order of the loops. */
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/particles/fading_puff.h"
#include "vector_math.h"

/* The part of the active camera that this file uses. */
typedef struct {
    u8 unk_000[0x140];
    /* 0x140 */ f32 position[4];
    u8 unk_150[0x10];
    /* 0x160 */ f32 shake_strength;
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ s32 shake_time; /* in frames */
    /* 0x16C */ s32 unk_16C;
} CameraView;

#define PER_FRAME 0.016666668f /* 1/60: from a speed in a second to one in a frame */
#define PER_FRAME_TWICE 0.00027777778f /* 1/3600: the same for a gravity */
#define MAX_PITCH 1.3962636f /* 80 degrees */
#define QUARTER_TURN 1.5707964897155762f
#define SMOKE_TEXTURE_OFFSET 0xD4 /* entry 53 of the texture tables */

extern CameraView g_active_camera;
extern char g_hero_state_block[]; /* a vector that points up (assumed) */
extern char g_effect_definitions[];
extern char g_default_effect_vector[] __attribute__((sda));
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int,
                         float, float, float, float, int, float, int, int, int, int, int);
extern int math_fast_helper_a(void *sphere, float distance); /* 1: the sphere is in view and near (assumed) */
extern void cam_set_zoom_effect(float distance);
extern float mat_fast_helper_a(float x, float y); /* atan2 (assumed) */
extern void vec_build_spherical_offset(void *out, float length, float yaw, float pitch);
extern Particle *SpawnSpinningSparkParticle(void *position, float unk_a, float unk_b, float size_factor, float size, int spin_speed, void *velocity, int color, int unk_c);
extern Particle *part_spawn_gravity_fade(void *position, void *velocity, int life, int color, int spin_speed, int start_alpha, int end_alpha, int position_w, float start_size, float end_size, float gravity);
/* KEPT: the two spawners again, by other names and with their arguments in another order: retail sets up the float and
   the integer arguments in turns. The first is part_spawn_gravity_fade, the second SpawnSpinningSparkParticle. */
extern Particle *func_002C65A0_layer(void *, void *, int, int, int, int, int,
                                   float, float, float, int) __asm__("func_002C65A0");
extern Particle *func_002BDCE8_smoke(void *, float, float, float, int, float,
                                   void *, int, int) __asm__("func_002BDCE8");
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

/* Sets off the particles of a blast: 20 sparks, 32 puffs of three layers, and 20 bits of smoke that move up or down
   (assumed). When the blast is in view and near, the camera shakes. */
void part_emit_blast_and_shake(Moby *moby)
{
    float sphere[4], to_camera[4], center[4], position[4], velocity[4], other[4];
    int i, spin_speed;
    float angle;
    float *eye;

    qcopy(sphere, moby->position);
    sphere[3] = 2;
    if (math_fast_helper_a(sphere, 48) == 1) {
        cam_set_zoom_effect(fast_vec_dist(moby->position, g_active_camera.position));
        g_active_camera.unk_16C = 0;
        g_active_camera.shake_time = 40;
        g_active_camera.shake_strength = 0.1f;
    }
    eye = g_active_camera.position;
    SpawnExplosionEffects(moby, g_default_effect_vector, moby->position, 0, 0, 0, 0, 0, 0, 0, 9, 0, -1, 20, 0, 0, -1, 0, 0x810001);
    /* The moby itself moves towards the camera, so that it is in front of what it stands in. */
    FastVecSub(to_camera, eye, moby->position);
    vec_scale_to_length(to_camera, to_camera, g_blast_delta_length);
    FastVecAdd(center, moby->position, to_camera);
    qcopy(moby->position, center);
    angle = mat_fast_helper_a(g_active_camera.position[0] - moby->position[0], g_active_camera.position[1] - moby->position[1]);

    /* Sparks, towards the camera's side. */
    spin_speed = 1;
    for (i = 0; i < 20; i++) {
        float speed, pitch, yaw;
        Particle *particle;
        FadingPuff *puff;

        spin_speed = -spin_speed;
        position[0] = center[0] + math_random_signed_float_range(0, g_blast_spark_spread);
        position[1] = center[1] + math_random_signed_float_range(0, g_blast_spark_spread);
        position[2] = center[2] + math_random_signed_float_range(0, g_blast_spark_spread);
        speed = math_random_float_range(0.016666668f, 0.033333335f);
        pitch = math_random_signed_float_range(0, MAX_PITCH);
        yaw = math_random_signed_float_range(0, QUARTER_TURN);
        vec_build_spherical_offset(velocity, speed, FastAddRotations(angle, yaw), pitch);
        particle = SpawnSpinningSparkParticle(position, 0, 1, 1.01f, g_blast_spark_size * PARTICLE_SIZE_ONE, spin_speed, velocity, g_blast_spark_param, 1);
        if (particle) {
            particle->timer = math_random_int_range(40, 70);
            particle->draw_range = FloatToInt(4) + 64;
            puff = (FadingPuff *)particle->data;
            puff->state = PUFF_FADES_IN_TO_MAX;
            puff->fade_in_time = IntToFloat(math_random_int_range(1, 10));
            puff->max_alpha = 64;
            puff->max_timer = particle->timer;
        }
    }

    /* Puffs: two bright layers that turn in opposite ways and a large dark one. */
    for (i = 0; i < 32; i++) {
        float size, speed, yaw, particle_size;
        int spin, life;
        Particle *particle;
        int definitions = (int)g_effect_definitions;

        spin = FloatToInt(math_random_signed_float_range(2, 5));
        life = math_random_int_range(g_blast_kind_min, g_blast_kind_max);
        position[0] = center[0] + math_random_signed_float_range(0, g_blast_position_spread);
        position[1] = center[1] + math_random_signed_float_range(0, g_blast_position_spread);
        position[2] = center[2] + math_random_signed_float_range(0, g_blast_position_spread);
        size = math_random_float_range(g_blast_size_min, g_blast_size_max);
        speed = math_random_float_range(g_blast_speed_min, g_blast_speed_max);
        yaw = FastAddRotations(angle, math_random_signed_float_range(0, MAX_PITCH));
        velocity[0] = math_fast_sin_or_cos_a(yaw) * PER_FRAME * speed;
        velocity[1] = math_fast_sin_or_cos_b(yaw) * PER_FRAME * speed;
        velocity[2] = 0;
        velocity[2] = math_random_float_range(g_blast_velocity_z_min, g_blast_velocity_z_max) * PER_FRAME;
        particle_size = size * PARTICLE_SIZE_ONE;
        part_spawn_gravity_fade(position, velocity, life, 0x7F7F7F, spin, 127, 127, 1, particle_size, 2100, g_blast_fade_life_scale * PER_FRAME_TWICE);
        other[0] = position[0] + math_random_signed_float_range(0, 0.01f);
        other[1] = position[1] + math_random_signed_float_range(0, 0.01f);
        other[2] = position[2] + math_random_signed_float_range(0, 0.01f);
        func_002C65A0_layer(other, velocity, life, 0x7F7F7F, -spin, 127, 127, particle_size, 2100, g_blast_fade_life_scale * PER_FRAME_TWICE, 1);
        particle = part_spawn_gravity_fade(position, velocity, life, 0x202080, -(spin << 1), 48, 48, 1, size * 1260000 /* 6 * PARTICLE_SIZE_ONE */, 4200, g_blast_fade_life_scale * PER_FRAME_TWICE);
        if (particle) {
            particle->texture = **(char **)(definitions + SMOKE_TEXTURE_OFFSET);
        }
    }

    /* Smoke, from a point one unit nearer to the camera. */
    FastVecSub(position, g_active_camera.position, center);
    vec_scale_to_length(position, position, 1);
    FastVecAdd(center, center, position);
    {
        int i;

        for (i = 0; i < 20; i++) {
            float size;
            int life, spin;
            Particle *particle;
            FadingPuff *puff;

            FastVecScale(velocity, g_hero_state_block, -(math_random_float_range(g_blast_back_speed_min, g_blast_back_speed_max) * PER_FRAME));
            life = math_random_int_range(g_blast_kind_alt_min, g_blast_kind_alt_max);
            spin = FloatToInt(math_random_signed_float_range(1, 2));
            size = math_random_float_range(g_blast_energy_min, g_blast_energy_max) * PARTICLE_SIZE_ONE;
            other[0] = center[0] + math_random_signed_float_range(0, g_blast_other_spread);
            other[1] = center[1] + math_random_signed_float_range(0, g_blast_other_spread);
            other[2] = center[2] + math_random_signed_float_range(0, g_blast_other_spread);
            particle = func_002BDCE8_smoke(other, 0, 1, 1.01f, spin, size, velocity, 0x7F202020, 1);
            if (particle) {
                particle->timer = life;
                particle->blend = PARTICLE_BLENDS;
                particle->draw_range = FloatToInt(4) + 64;
                puff = (FadingPuff *)particle->data;
                puff->fade_in_time = IntToFloat(math_random_int_range(7, 15));
                puff->state = PUFF_FADES_IN_TO_MAX;
                puff->max_alpha = g_blast_sub_byte;
                puff->max_timer = particle->timer;
            }
        }
    }
}
