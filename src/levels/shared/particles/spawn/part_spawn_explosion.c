#include "structs/explosion.h"
#include "structs/camera_view.h"
#include "structs/particle.h"
#include "structs/particles/fading_puff.h"
#include "vector_math.h"

typedef int Quad __attribute__((mode(TI)));

/* KEPT: some prototypes have their floats after the integers and some between them; the order decides which argument is
   worked out first. */
extern Particle *part_spawn_gravity_fade(void *position, void *velocity, int life, int color, int spin_speed,
                                         int start_alpha, int end_alpha, float start_size, float end_size,
                                         float gravity, int position_w);
extern Particle *part_spawn_fading_drift(void *position, void *velocity, int life, int color, int spin_speed,
                                         int start_alpha, int end_alpha, float start_size, float end_size,
                                         float gravity, int picture);
extern Particle *part_spawn_trail_2(void *origin, void *velocity, int life, float gravity);
extern Moby *part_spawn_shockwave_ring(void *parent, void *position, void *unk_vector, int duration, int red,
                                       int green, int blue, int alpha, float scale);
extern void SpawnExplosionEffects(void *owner, void *direction, void *position, float radius, float damage,
                                  int sparks, int flashes, int smoke, float glow, float white, float cutoff,
                                  float scale, int sound, float blast, int shake, int debris, int quality,
                                  int channels, int flags);
extern Particle *SpawnSpinningSparkParticle(void *position, float jitter, float size_factor_min, int spin_speed,
                                            void *velocity, int color, float size_factor_max, float size,
                                            int carry);
/* The angle of a direction. */
extern void math_build_axis_angle_quat(void *quaternion, int axis, float angle);

extern float g_explosion_inner_radius_scale __attribute__((sda));
extern float g_explosion_outer_radius_scale __attribute__((sda));
extern int g_explosion_effect_type __attribute__((sda)); /* the life of the flash, in frames */
/* KEPT: with its whole size: sda makes the compiler use the symbol, and the assembler keeps a 16-byte object out of
   small data. */
extern float g_default_l13_effect_vector[4] __attribute__((sda)); /* 0, 0, 0 (assumed) */
extern CameraView g_camera_l13_state; /* the camera */
extern u8 *g_explosion_effect_table[] NOT_SDA; /* the pictures of each PARTICLE_* type */

/* Makes a blue explosion at a moby: a flash, puffs that fly to the side where the camera is, trails, a shockwave and
   glows, as much of each as its data says. */
void part_spawn_explosion(Moby *moby)
{
    float position[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    float rotation[4];
    ExplosionVars *vars = moby->pvars;

    /* The flash in the middle. */
    {
        float start_size, end_size;
        int i;
        Particle *effect;

        start_size = g_explosion_inner_radius_scale * vars->scale * PARTICLE_SIZE_ONE;
        end_size = g_explosion_outer_radius_scale * vars->scale * PARTICLE_SIZE_ONE;
        effect = part_spawn_gravity_fade(moby->position, g_default_l13_effect_vector, g_explosion_effect_type,
                                         0x388EF7, 0, 100, 0, start_size, end_size, 0.0f, 0);
        if (effect) {
            effect->texture = g_explosion_effect_table[PARTICLE_DELAYED_SIZE_ALPHA][0];
        }
        effect = part_spawn_gravity_fade(moby->position, g_default_l13_effect_vector, g_explosion_effect_type,
                                         0xF76300, 0, 100, 0, start_size, end_size, 0.0f, 0);
        if (effect) {
            effect->texture = g_explosion_effect_table[PARTICLE_DELAYED_SIZE_ALPHA][0];
        }
        for (i = 1; i >= 0; i--) {
            effect = part_spawn_gravity_fade(moby->position, g_default_l13_effect_vector, g_explosion_effect_type,
                                             0xF78E38, 0, 127, 0, start_size, end_size, 0.0f, 0);
            if (effect) {
                effect->texture = g_explosion_effect_table[PARTICLE_DELAYED_SIZE_ALPHA][5];
            }
        }
        for (i = 1; i >= 0; i--) {
            effect = part_spawn_gravity_fade(moby->position, g_default_l13_effect_vector, g_explosion_effect_type,
                                             0xF78E38, 0, 127, 0, start_size, end_size, 0.0f, 0);
            if (effect) {
                effect->texture = g_explosion_effect_table[PARTICLE_DELAYED_SIZE_ALPHA][6];
            }
        }
    }
    {
        int i;

        /* Puffs, each with a large faint one that turns the other way. */
        for (i = 0; i < vars->puff_count; i++) {
            float heading, angle, size, speed;
            int spin_speed, life;
            Particle *effect;

            heading = mat_fast_helper_a(g_camera_l13_state.position[0] - moby->position[0],
                                        g_camera_l13_state.position[1] - moby->position[1]);
            spin_speed = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
            life = math_random_int_range(30, 50);
            position[0] = moby->position[0] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            position[1] = moby->position[1] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            position[2] = moby->position[2] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            size = math_random_float_range(0.6f, 1.0f) * vars->scale;
            speed = math_random_float_range(9.0f, 12.0f) * vars->scale;
            angle = FastAddRotations(heading, math_random_signed_float_range(0.0f, DEGREES_80));
            velocity[0] = math_fast_sin_or_cos_a(angle) * PER_SECOND * speed;
            velocity[1] = math_fast_sin_or_cos_b(angle) * PER_SECOND * speed;
            velocity[2] = 0.0f;
            speed = math_random_float_range(0.0f, 12.0f) * vars->scale;
            velocity[2] = speed * PER_SECOND;
            part_spawn_fading_drift(position, velocity, life, 0xFF7F40, spin_speed, 127, 127,
                                    size * PARTICLE_SIZE_ONE, vars->scale * (PARTICLE_SIZE_ONE / 100.0f),
                                    EXPLOSION_GRAVITY, 1);
            spin_speed *= 2;
            effect = part_spawn_fading_drift(position, velocity, life, 0xFF2000, -spin_speed, 48, 48,
                                             size * (6.0f * PARTICLE_SIZE_ONE),
                                             vars->scale * (PARTICLE_SIZE_ONE / 50.0f), EXPLOSION_GRAVITY, 0);
            if (effect) {
                effect->texture = g_explosion_effect_table[PARTICLE_SIZE_ALPHA_TWEEN][0];
            }
        }
    }
    {
        int i;

        for (i = 0; i < vars->puff_count_2; i++) {
            float heading, angle, size, speed;
            int spin_speed, life;

            heading = mat_fast_helper_a(g_camera_l13_state.position[0] - moby->position[0],
                                        g_camera_l13_state.position[1] - moby->position[1]);
            spin_speed = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
            life = math_random_int_range(30, 50);
            position[0] = moby->position[0] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            position[1] = moby->position[1] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            position[2] = moby->position[2] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            size = math_random_float_range(0.75f, 1.5f) * vars->scale;
            speed = math_random_float_range(9.0f, 12.0f) * vars->scale;
            angle = FastAddRotations(heading, math_random_signed_float_range(0.0f, DEGREES_80));
            velocity[0] = math_fast_sin_or_cos_a(angle) * PER_SECOND * speed;
            velocity[1] = math_fast_sin_or_cos_b(angle) * PER_SECOND * speed;
            velocity[2] = 0.0f;
            speed = math_random_float_range(0.0f, 12.0f) * vars->scale;
            velocity[2] = speed * PER_SECOND;
            part_spawn_fading_drift(position, velocity, life, 0xFF8F00, spin_speed, 127, 127,
                                    size * PARTICLE_SIZE_ONE, vars->scale * (PARTICLE_SIZE_ONE / 100.0f),
                                    EXPLOSION_GRAVITY, 5);
        }
    }
    {
        int i;

        for (i = 0; i < vars->puff_count_3; i++) {
            float heading, angle, size, speed;
            int spin_speed, life;

            heading = mat_fast_helper_a(g_camera_l13_state.position[0] - moby->position[0],
                                        g_camera_l13_state.position[1] - moby->position[1]);
            spin_speed = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
            life = math_random_int_range(30, 50);
            position[0] = moby->position[0] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            position[1] = moby->position[1] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            position[2] = moby->position[2] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            size = math_random_float_range(0.6f, 1.0f) * vars->scale;
            speed = math_random_float_range(9.0f, 12.0f) * vars->scale;
            angle = FastAddRotations(heading, math_random_signed_float_range(0.0f, DEGREES_80));
            velocity[0] = math_fast_sin_or_cos_a(angle) * PER_SECOND * speed;
            velocity[1] = math_fast_sin_or_cos_b(angle) * PER_SECOND * speed;
            velocity[2] = 0.0f;
            speed = math_random_float_range(0.0f, 12.0f) * vars->scale;
            velocity[2] = speed * PER_SECOND;
            part_spawn_fading_drift(position, velocity, life, 0xFF6430, spin_speed, 127, 127,
                                    size * PARTICLE_SIZE_ONE, vars->scale * (PARTICLE_SIZE_ONE / 100.0f),
                                    EXPLOSION_GRAVITY, 3);
        }
    }
    {
        int i;

        /* Trails that fly off in a cone around the front of the moby. */
        for (i = 0; i < vars->trail_count; i++) {
            float speed, roll, turn;
            int life;

            speed = math_random_float_range(15.0f, 20.0f) * vars->scale * PER_SECOND;
            FastVecScale(position, moby->rot_rows[0], speed);
            roll = math_random_signed_float_range(DEGREES_15, DEGREES_80);
            turn = math_random_signed_float_range(DEGREES_15, DEGREES_80);
            math_build_axis_angle_quat(rotation, (int)moby->rot_rows[1], roll);
            vec_rotate_by_quaternion(velocity, position, rotation);
            math_build_axis_angle_quat(rotation, (int)moby->rot_rows[0], turn);
            vec_rotate_by_quaternion(velocity, velocity, rotation);
            life = math_random_int_range(20, 35);
            part_spawn_trail_2(moby->position, velocity, life, EXPLOSION_GRAVITY);
        }
    }
    if (vars->has_shockwave) {
        *(Quad *)velocity = 0;
        velocity[2] = vars->scale * 0.13333334f;
        *(Quad *)position = *(Quad *)velocity;
        part_spawn_shockwave_ring(moby, moby->position, position, 16, 0, 0, 255, 40, vars->scale * 3.5f);
    }
    SpawnExplosionEffects(moby, g_default_l13_effect_vector, moby->position, 0.0f, 0.0f, 0, 0, 0, 0.0f, 0.0f, 9.0f,
                          0.0f, -1, vars->scale * 20.0f, 0, 0, -1, 0, 0x810001);
    {
        int spin_side = 1, i;
        float angle;

        angle = mat_fast_helper_a(g_camera_l13_state.position[0] - moby->position[0],
                                  g_camera_l13_state.position[1] - moby->position[1]);
        /* Slow glows, to the side where the camera is. */
        for (i = 0; i < vars->glow_count; i++) {
            float radius, roll, turn;
            Particle *effect;

            position[0] = moby->position[0] + math_random_signed_float_range(0.0f, 1.0f) * vars->scale;
            spin_side = -spin_side;
            position[1] = moby->position[1] + math_random_signed_float_range(0.0f, 1.0f) * vars->scale;
            position[2] = moby->position[2] + math_random_signed_float_range(0.0f, 1.0f) * vars->scale;
            radius = math_random_float_range(1.0f * PER_SECOND, 2.0f * PER_SECOND) * vars->scale;
            roll = math_random_signed_float_range(0.0f, DEGREES_80);
            turn = FastAddRotations(angle, math_random_signed_float_range(0.0f, DEGREES_90));
            vec_build_spherical_offset(velocity, radius, turn, roll);
            effect = SpawnSpinningSparkParticle(position, 0.0f, 1.0f, spin_side, velocity, 0x7FFFA060, 1.01f,
                                                vars->scale * (1.5f * PARTICLE_SIZE_ONE), 0);
            if (effect) {
                FadingPuff *puff = (FadingPuff *)effect->data;

                effect->timer = math_random_int_range(40, 70);
                effect->draw_range = PARTICLE_DRAW_RANGE(1.0f, 4);
                puff->state = PUFF_FADES_IN_TO_MAX;
                puff->fade_in_time = IntToFloat(math_random_int_range(1, 10));
                puff->max_alpha = 64;
                puff->max_timer = effect->timer;
            }
        }
    }
}
