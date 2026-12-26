#include "common.h"
#include "units.h"
#include "pvars/timed_particle_emitter.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/particles/fading_puff.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"

extern struct Particle *part_spawn_trail_2(void *origin, void *velocity, int life, float gravity);


#define DEGREE DEG(1)
#define PER_SECOND PER_SEC(1) /* 1 / 60 */


extern void cam_update_screen_fade(void);
extern void gfx_register_final_draw_callback(void *draw, void *moby);
extern void draw_moby_glow_sprites(void);
/* What the arguments after life are is not known here. */
extern void *part_spawn_spinning_particle(void *position, void *velocity, unsigned color_start, unsigned color_end,
                                          float size, int life, int, int, int, int, float);
/* KEPT: two floats come first, which sets up the arguments in retail's order. */
extern Particle *SpawnSpinningSparkParticle(void *position, float jitter, float min_growth, float max_growth, int spin_speed, void *velocity, float size, unsigned color, int position_w);
extern f32 g_default_vector[] __attribute__((sda));
extern float g_effect_spin_speed_a __attribute__((sda)); /* these four: degrees per frame */
extern float g_effect_spin_speed_b __attribute__((sda));
extern float g_effect_spin_speed_c __attribute__((sda));
extern float g_effect_spin_speed_d __attribute__((sda));
extern int g_effect_timer_limit __attribute__((sda));
extern int g_screen_fade_timer __attribute__((sda));
extern int g_emitter_trail_life_min __attribute__((sda)); /* these two: the life of a trail */
extern int g_emitter_trail_life_max __attribute__((sda));
extern float g_effect_dir_speed_min __attribute__((sda)); /* these two: units per second */
extern float g_effect_dir_speed_max __attribute__((sda));
extern float g_effect_trail_speed_scale __attribute__((sda)); /* the gravity of a trail, units per second squared */
extern float g_glow_radius_max __attribute__((sda));
extern float g_glow_radius_min __attribute__((sda));

/* Updates a blast that shines for a while: at the start it throws trails to all sides, near the end smoke rises behind
   it, and sparks spin where its glow meets the ground. */
void UpdateTimedParticleEmitter(Moby *moby)
{
    TimedParticleEmitterVars *emitter = moby->pvars;
    float a[4], b[4], c[4], spark_position[4], line_end[4], line_step[4];
    float time_left, height_above_ground, radius, ground_height, ratio;
    Particle *spark;
    int i, count, life, spin_speed, remaining;

    vec_transform_or_copy(moby->position, moby->position);
    cam_update_screen_fade();
    emitter->angles = FastAddRotations(emitter->angles, g_effect_spin_speed_a * DEGREE);
    emitter->unk_04 = FastAddRotations(emitter->unk_04, g_effect_spin_speed_b * DEGREE);
    emitter->unk_08 = FastAddRotations(emitter->unk_08, DEG_PER_SEC_SQ(900) /* a quarter of a degree */);
    emitter->unk_0C = FastAddRotations(emitter->unk_0C, -DEG_PER_SEC_SQ(900));
    emitter->unk_10 = FastAddRotations(emitter->unk_10, g_effect_spin_speed_c * DEGREE);
    emitter->unk_14 = FastAddRotations(emitter->unk_14, g_effect_spin_speed_d * DEGREE);
    FastDecTimer(&emitter->second_time);
    FastDecTimer(&emitter->near_time);
    fast_dec_word_timer(&emitter->shake_time);
    if (FastDecTimer(&emitter->first_time) && (emitter->second_time == 0)) {
        if (!g_screen_fade_timer) {
            DeleteMoby(moby);
        }
        return;
    }

    gfx_register_final_draw_callback((void *)draw_moby_glow_sprites, moby);

    /* In the first frames: 20 trails in random directions, each 15 to 80 degrees off the moby's own. */
    if (emitter->second_time >= g_effect_timer_limit - 6) {
        float per_second = PER_SECOND;

        for (i = 0; i < 20; i++) {
            float pitch, roll;

            FastVecScale(a, moby->rot_rows[0],
                         math_random_float_range(g_effect_dir_speed_min, g_effect_dir_speed_max) * per_second);
            pitch = math_random_signed_float_range(DEG_PER_SEC(900), DEG(80));
            roll = math_random_signed_float_range(DEG_PER_SEC(900), DEG(80));
            math_build_axis_angle_quat(c, moby->rot_rows[1], pitch);
            vec_rotate_by_quaternion(b, a, c);
            math_build_axis_angle_quat(c, moby->rot_rows[0], roll);
            vec_rotate_by_quaternion(b, b, c);
            life = math_random_int_range(g_emitter_trail_life_min, g_emitter_trail_life_max);
            vec_add_transformed_or_copy(b, b, moby->position);
            part_spawn_trail_2(moby->position, b, life, g_effect_trail_speed_scale * PER_SEC_SQ(1) /* 1 / 3600 */);
        }
    }

    /* While the timer is 13 to 39: smoke from behind the moby. */
    if ((unsigned)((unsigned short)emitter->second_time - 13) < 27) {
        float pitch, yaw, size;

        pitch = math_random_float_range(-DEG(55), -DEG(80)); /* 55 to 80 degrees */
        yaw = math_random_angle();
        vec_build_spherical_offset(a, math_random_float_range(0.0f, 0.5f) * PER_SECOND, yaw, pitch);
        size = math_random_float_range(0.25f, 0.75f) * PARTICLE_SIZE_ONE;
        FastVecScale(b, moby->rot_rows[0], -0.45f);
        FastVecAdd(b, moby->position, b);
        c[0] = b[0] + math_random_signed_float_range(0.0f, 0.25f);
        c[1] = b[1] + math_random_signed_float_range(0.0f, 0.25f);
        c[2] = b[2] + math_random_signed_float_range(0.0f, 0.25f);
        vec_add_transformed_or_copy(a, a, c);
        part_spawn_spinning_particle(c, a, 0x4F93E5FF, 0x102434EE, size, math_random_int_range(30, 45), 1, -1, -1, 0,
                                     0.5f);
    }

    /* A row of sparks across the glow, just above the ground. */
    time_left = IntToFloat(emitter->second_time);
    radius = (g_glow_radius_min + (g_glow_radius_max - g_glow_radius_min) * (time_left * emitter->second_rate)) * 1.5f;
    ground_height = emitter->height;
    height_above_ground = moby->position[2] - ground_height;
    if ((height_above_ground > 0.0f) && (height_above_ground < radius) && (emitter->second_time >= 26)) {
        float half_width;

        ratio = height_above_ground / radius;
        half_width = ratio * -0.65f + 0.75f;
        count = FloatToInt((1.0f - ratio) * 30.0f);
        if (count <= 0) {
            count = 1;
        }

        *(VecQuad *)a = 0;
        a[2] = 1.0f;
        a[3] = 1.0f;
        FastVecCross(b, a, moby->rot_rows[0]);
        vec_scale_to_length(b, b, radius * half_width);
        qcopy(c, moby->position);
        c[2] = ground_height + 0.25f;
        FastVecAdd(spark_position, c, b);
        FastVecSub(line_end, c, b);
        FastVecSub(line_step, line_end, spark_position);
        FastVecScale(line_step, line_step, 1.0f / (float)count);

        for (remaining = 0; remaining < count; remaining++) {
            float size;

            spin_speed = math_random_int_below(16);
            if (math_random_int_below(2)) {
                spin_speed = -spin_speed;
            }
            size = math_random_float_range(0.2f, 1.5f) * PARTICLE_SIZE_ONE;
            spark = SpawnSpinningSparkParticle(spark_position, 0.3f, 1.0f, 0.9f, spin_speed, g_default_vector, size, 0x7F204080, 1);
            FastVecAdd(spark_position, spark_position, line_step);
            if (spark) {
                FadingPuff *puff = (FadingPuff *)spark->data;

                spark->timer = math_random_int_range(8, 25);
                spark->draw_range = FloatToInt(4.0f) + 64;
                puff->state = PUFF_FADES_OUT_FROM_MAX;
                puff->max_alpha = math_random_int_range(80, 127);
                puff->max_timer = spark->timer;
            }
        }
    }
}
