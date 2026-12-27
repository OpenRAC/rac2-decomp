#include "common.h"
#include "structs/particle.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/vector.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/math.h"
#include "game/moby.h"

/* part_spawn_blue_explosion_pal, the PAL copy of part_spawn_blue_explosion: the same C, where emitter
 * counts and lifetimes take the 50 Hz scale, per-frame rates become 6/5 (0.00405556 becomes
 * 0.00584, 1/60 becomes 0.02, 0.05 becomes 0.06), 16 becomes 13, and the two-pass loops
 * count up. It has the same instructions as part_spawn_large_explosion_pal. */

extern float g_fire_explosion_inner_scale __attribute__((sda)), g_fire_explosion_outer_scale __attribute__((sda));
extern int g_blue_explosion_flash_life __attribute__((sda));
/* Keep the full vector size: sda selects symbolic address formation in cc1,
 * while the assembler keeps this 16 - byte object absolute under -G8. */
extern Vec4 g_zero_vector_l05 __attribute__((sda));
extern CameraSystem g_camera_l05;
extern u8 *g_particle_texture_table_l05[] NOT_SDA;
/* Integer and FP arguments retain their respective EE ABI bank order. */
typedef struct BurstPayload {
    u8 pad00[4];
    int kind;
    u8 pad08[2];
    u8 alpha, fade;
    u8 pad0C[0x10];
    float size;
} BurstPayload;
extern Particle *SpawnSpinningSparkParticle(void *, float, float, int, void *, int, float, float, int);
typedef struct BurstSettings {
    u8 pad00[0x14];
    float scale;
    u8 pad18[8];
    int count20, count24, count28, count2C, count30, enabled34;
} BurstSettings;
/* Spawns the big fire explosion: layered glow and flame particles, sparks, a shockwave ring, and a flash if the hero is near (PAL: 50 Hz timings). */
void part_spawn_blue_explosion_pal(Moby *moby)
{
    float position[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    float rotation[4];
    BurstSettings *vars = moby->pvars;

    /* The initial emitters share one result variable; later groups own theirs. */
    {
        float start_size, end_size;
        int i;
        Particle *effect;
        start_size = g_fire_explosion_inner_scale * vars->scale * 210000.0f;
        end_size = g_fire_explosion_outer_scale * vars->scale * 210000.0f;
        effect = part_spawn_gravity_fade(moby->position, &g_zero_vector_l05, PAL_FRAMES(g_blue_explosion_flash_life), 0xF78E38,
            0, 100, 0, start_size, end_size, 0.0f, 0);
        if (effect) effect->texture = g_particle_texture_table_l05[PARTICLE_DELAYED_SIZE_ALPHA][0];
        effect = part_spawn_gravity_fade(moby->position, &g_zero_vector_l05, PAL_FRAMES(g_blue_explosion_flash_life), 0xF76300,
            0, 100, 0, start_size, end_size, 0.0f, 0);
        if (effect) effect->texture = g_particle_texture_table_l05[PARTICLE_DELAYED_SIZE_ALPHA][0];
        for (i = 0; i < 2; i++) {
            effect = part_spawn_gravity_fade(moby->position, &g_zero_vector_l05, PAL_FRAMES(g_blue_explosion_flash_life),
                0xF78E38, 0, 127, 0, start_size, end_size, 0.0f, 0);
            if (effect) effect->texture = g_particle_texture_table_l05[PARTICLE_DELAYED_SIZE_ALPHA][5];
        }
        for (i = 0; i < 2; i++) {
            effect = part_spawn_gravity_fade(moby->position, &g_zero_vector_l05, PAL_FRAMES(g_blue_explosion_flash_life),
                0xF78E38, 0, 127, 0, start_size, end_size, 0.0f, 0);
            if (effect) effect->texture = g_particle_texture_table_l05[PARTICLE_DELAYED_SIZE_ALPHA][6];
        }
    }
    {
        int i;
        for (i = 0; i < vars->count20; i++) {
            /* Heading and perturbed angle have separate lifetimes. Speed is reused
             * for the later vertical component. */
            float size;
            int spin_speed, life;
            Particle *effect;
            spin_speed = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
            life = math_random_int_range(40, 50);
            position[0] = moby->position[0] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            position[1] = moby->position[1] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            position[2] = moby->position[2] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            size = math_random_float_range(0.6f, 1.0f) * vars->scale;
            part_spawn_random_direction_effect(velocity, 0.3f, 0.6f);
            part_spawn_fading_drift(position, velocity, PAL_FRAMES(life), 0x407FFF, spin_speed, 127, 127,
                size * 210000.0f, vars->scale * 2100.0f, 0.00584f, 1);
            spin_speed *= 2;
            effect = part_spawn_fading_drift(position, velocity, PAL_FRAMES(life), 0xFF2000, -spin_speed, 48, 48,
                size * 1260000.0f, vars->scale * 4200.0f, 0.00584f, 0);
            if (effect) effect->texture = g_particle_texture_table_l05[PARTICLE_SIZE_ALPHA_TWEEN][0];
        }
    }
    {
        int i;
        for (i = 0; i < vars->count24; i++) {
            float size;
            int spin_speed, life;
            spin_speed = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
            life = math_random_int_range(40, 50);
            position[0] = moby->position[0] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            position[1] = moby->position[1] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            position[2] = moby->position[2] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            size = math_random_float_range(0.75f, 1.5f) * vars->scale;
            part_spawn_random_direction_effect(velocity, 0.3f, 0.6f);
            part_spawn_fading_drift(position, velocity, PAL_FRAMES(life), 0xFF8F00, spin_speed, 127, 127,
                size * 210000.0f, vars->scale * 2100.0f, 0.00584f, 5);
        }
    }
    {
        int i;
        for (i = 0; i < vars->count28; i++) {
            float size;
            int spin_speed, life;
            spin_speed = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
            life = math_random_int_range(40, 50);
            position[0] = moby->position[0] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            position[1] = moby->position[1] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            position[2] = moby->position[2] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            size = math_random_float_range(0.6f, 1.0f) * vars->scale;
            part_spawn_random_direction_effect(velocity, 0.3f, 0.6f);
            part_spawn_fading_drift(position, velocity, PAL_FRAMES(life), 0xFF6430, spin_speed, 127, 127,
                size * 210000.0f, vars->scale * 2100.0f, 0.00584f, 3);
        }
    }
    {
        int i;
        for (i = 0; i < vars->count30; i++) {
            float speed, roll, turn;
            int life;
            speed = math_random_float_range(15.0f, 20.0f) * vars->scale * 0.020000001f;
            FastVecScale(position, moby->rot_rows[0], speed);
            roll = math_random_signed_float_range(0.26179942f, 1.3962636f);
            turn = math_random_signed_float_range(0.26179942f, 1.3962636f);
            math_build_axis_angle_quat(rotation, moby->rot_rows[1], roll);
            vec_rotate_by_quaternion(velocity, position, rotation);
            math_build_axis_angle_quat(rotation, moby->rot_rows[0], turn);
            vec_rotate_by_quaternion(velocity, velocity, rotation);
            life = math_random_int_range(20, 35);
            part_spawn_trail_2(moby->position, velocity, PAL_FRAMES(life), 0.00584f);
        }
    }
    if (vars->enabled34) {
        *(VecQuad *)velocity = 0;
        velocity[2] = vars->scale * PAL_SPEED(0.05f);
        vec_copy(position, velocity);
        part_spawn_shockwave_ring(moby, moby->position, position, 13, 255, 0, 0, 40, vars->scale * 3.0f);
    }
    SpawnExplosionEffects(moby, &g_zero_vector_l05, moby->position, 0.0f, 0.0f, 0, 0, 0, 0.0f, 0.0f, 9.0f, 0.0f, -1,
        vars->scale * 20.0f, 0, 0, -1, 0, 0x810001);
    {
        int spin_side = 1, i;
        float angle;
        angle = fast_arc_tan(g_camera_l05.pos[0] - moby->position[0],
            g_camera_l05.pos[1] - moby->position[1]);
        for (i = 0; i < vars->count2C; i++) {
            float radius, roll, turn;
            Particle *effect;
            position[0] = moby->position[0] + math_random_signed_float_range(0.0f, 1.0f) * vars->scale;
            spin_side = -spin_side;
            position[1] = moby->position[1] + math_random_signed_float_range(0.0f, 1.0f) * vars->scale;
            position[2] = moby->position[2] + math_random_signed_float_range(0.0f, 1.0f) * vars->scale;
            radius = math_random_float_range(0.020000001f, 0.040000003f) * vars->scale;
            roll = math_random_signed_float_range(0.0f, 1.3962636f);
            turn = FastAddRotations(angle, math_random_signed_float_range(0.0f, 1.5707965f));
            vec_build_spherical_offset(velocity, radius, turn, roll);
            effect = SpawnSpinningSparkParticle(position, 0.0f, 1.0f, spin_side, velocity, 0x7F60A0FF, 1.01f,
                vars->scale * 315000.0f, 0);
            if (effect) {
                Particle *particle = effect;
                BurstPayload *payload = (BurstPayload *)particle->data;
                particle->timer = PAL_FRAMES(math_random_int_range(40, 70));
                particle->draw_range = FloatToInt(4.0f) + 64;
                payload->kind = 3;
                payload->size = IntToFloat(PAL_FRAMES(math_random_int_range(1, 10)));
                payload->alpha = 64;
                payload->fade = (u16)particle->timer;
            }
        }
    }
}
