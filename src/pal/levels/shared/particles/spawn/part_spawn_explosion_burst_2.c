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
#include "globals/part_tex_by_type.h"

/* part_spawn_explosion_burst_2_l00_pal, the PAL copy of part_spawn_explosion_burst_2_l00: the same C, where the
 * frame counts are scaled to 50 Hz and the per-frame rates grow by 6/5 (36/25 for
 * the acceleration). The two-pass emitter loops count up here: loop.c reverses them,
 * so their counter is set after the hoisted divisor, as retail has it. It is also
 * part_spawn_explosion_l13_pal's C with this level's colours. */

extern float g_explosion_burst2_inner_scale __attribute__((sda)), g_explosion_burst2_outer_scale __attribute__((sda));
extern int g_explosion_burst2_flash_life __attribute__((sda));
/* Keep the full vector size: sda selects symbolic address formation in cc1,
 * while the assembler keeps this 16 - byte object absolute under -G8. */
extern Vec4 g_zero_vector_l00 __attribute__((sda));
extern CameraSystem g_camera_l00;
extern PartTexByType g_particle_texture_table_l00 NOT_SDA;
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
/* Sets off a bigger explosion with fire, sparks, smoke and a shockwave (PAL: 50 Hz speeds and lifetimes). */
void part_spawn_explosion_burst_2_l00_pal(Moby *moby)
{
    float position[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    float rotation[4];
    BurstSettings *vars = moby->pvars;

    /* The initial emitters share one result variable; later groups own theirs. */
    {
        float inner, outer;
        int glow_index;
        Particle *effect;
        inner = g_explosion_burst2_inner_scale * vars->scale * 210000.0f;
        outer = g_explosion_burst2_outer_scale * vars->scale * 210000.0f;
        effect = part_spawn_gravity_fade(moby->position, &g_zero_vector_l00, PAL_FRAMES(g_explosion_burst2_flash_life), 0x388EF7, 0, 100, 0, inner,
            outer, 0.0f, 0);
        if (effect) effect->texture = g_particle_texture_table_l00.fire_colors[0];
        effect = part_spawn_gravity_fade(moby->position, &g_zero_vector_l00, PAL_FRAMES(g_explosion_burst2_flash_life), 0x63F7, 0, 100, 0, inner,
            outer, 0.0f, 0);
        if (effect) effect->texture = g_particle_texture_table_l00.fire_colors[0];
        for (glow_index = 0; glow_index < 2; glow_index++) {
            effect = part_spawn_gravity_fade(moby->position, &g_zero_vector_l00, PAL_FRAMES(g_explosion_burst2_flash_life), 0x388EF7, 0, 127, 0,
                inner, outer, 0.0f, 0);
            if (effect) effect->texture = g_particle_texture_table_l00.fire_colors[5];
        }
        for (glow_index = 0; glow_index < 2; glow_index++) {
            effect = part_spawn_gravity_fade(moby->position, &g_zero_vector_l00, PAL_FRAMES(g_explosion_burst2_flash_life), 0x388EF7, 0, 127, 0,
                inner, outer, 0.0f, 0);
            if (effect) effect->texture = g_particle_texture_table_l00.fire_colors[6];
        }
    }
    {
        int glow_index;
        for (glow_index = 0; glow_index < vars->count20; glow_index++) {
            /* Heading and perturbed angle have separate lifetimes. Speed is reused
             * for the later vertical component. */
            float heading, angle, size, speed;
            int phase, lifetime;
            Particle *effect;
            heading = fast_arc_tan(g_camera_l00.pos[0] - moby->position[0],
                g_camera_l00.pos[1] - moby->position[1]);
            phase = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
            lifetime = math_random_int_range(30, 50);
            position[0] = moby->position[0] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            position[1] = moby->position[1] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            position[2] = moby->position[2] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            size = math_random_float_range(0.6f, 1.0f) * vars->scale;
            speed = math_random_float_range(9.0f, 12.0f) * vars->scale;
            angle = FastAddRotations(heading, math_random_signed_float_range(0.0f, 1.3962636f));
            velocity[0] = FastCos(angle) * 0.020000001f * speed;
            velocity[1] = FastSin(angle) * 0.020000001f * speed;
            velocity[2] = 0.0f;
            speed = math_random_float_range(0.0f, 12.0f) * vars->scale;
            velocity[2] = speed * 0.020000001f;
            part_spawn_fading_drift(position, velocity, PAL_FRAMES(lifetime), 0x407FFF, phase, 127, 127, size * 210000.0f,
                vars->scale * 2100.0f, 0.00584f, 1);
            phase *= 2;
            effect = part_spawn_fading_drift(position, velocity, PAL_FRAMES(lifetime), 0x20FF, -phase, 48, 48, size * 1260000.0f,
                vars->scale * 4200.0f, 0.00584f, 0);
            if (effect) effect->texture = g_particle_texture_table_l00.spark_colors[0];
        }
    }
    {
        int glow_index;
        for (glow_index = 0; glow_index < vars->count24; glow_index++) {
            float heading, angle, size, speed;
            int phase, lifetime;
            heading = fast_arc_tan(g_camera_l00.pos[0] - moby->position[0],
                g_camera_l00.pos[1] - moby->position[1]);
            phase = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
            lifetime = math_random_int_range(30, 50);
            position[0] = moby->position[0] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            position[1] = moby->position[1] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            position[2] = moby->position[2] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            size = math_random_float_range(0.75f, 1.5f) * vars->scale;
            speed = math_random_float_range(9.0f, 12.0f) * vars->scale;
            angle = FastAddRotations(heading, math_random_signed_float_range(0.0f, 1.3962636f));
            velocity[0] = FastCos(angle) * 0.020000001f * speed;
            velocity[1] = FastSin(angle) * 0.020000001f * speed;
            velocity[2] = 0.0f;
            speed = math_random_float_range(0.0f, 12.0f) * vars->scale;
            velocity[2] = speed * 0.020000001f;
            part_spawn_fading_drift(position, velocity, PAL_FRAMES(lifetime), 0x8FFF, phase, 127, 127, size * 210000.0f,
                vars->scale * 2100.0f, 0.00584f, 5);
        }
    }
    {
        int glow_index;
        for (glow_index = 0; glow_index < vars->count28; glow_index++) {
            float heading, angle, size, speed;
            int phase, lifetime;
            heading = fast_arc_tan(g_camera_l00.pos[0] - moby->position[0],
                g_camera_l00.pos[1] - moby->position[1]);
            phase = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
            lifetime = math_random_int_range(30, 50);
            position[0] = moby->position[0] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            position[1] = moby->position[1] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            position[2] = moby->position[2] + math_random_signed_float_range(0.0f, 0.1f) * vars->scale;
            size = math_random_float_range(0.6f, 1.0f) * vars->scale;
            speed = math_random_float_range(9.0f, 12.0f) * vars->scale;
            angle = FastAddRotations(heading, math_random_signed_float_range(0.0f, 1.3962636f));
            velocity[0] = FastCos(angle) * 0.020000001f * speed;
            velocity[1] = FastSin(angle) * 0.020000001f * speed;
            velocity[2] = 0.0f;
            speed = math_random_float_range(0.0f, 12.0f) * vars->scale;
            velocity[2] = speed * 0.020000001f;
            part_spawn_fading_drift(position, velocity, PAL_FRAMES(lifetime), 0x3064FF, phase, 127, 127, size * 210000.0f,
                vars->scale * 2100.0f, 0.00584f, 3);
        }
    }
    {
        int glow_index;
        for (glow_index = 0; glow_index < vars->count30; glow_index++) {
            float speed, roll, turn;
            int lifetime;
            speed = math_random_float_range(15.0f, 20.0f) * vars->scale * 0.020000001f;
            FastVecScale(position, moby->rot_rows[0], speed);
            roll = math_random_signed_float_range(0.26179942f, 1.3962636f);
            turn = math_random_signed_float_range(0.26179942f, 1.3962636f);
            math_build_axis_angle_quat(rotation, (int)moby->rot_rows[1], roll);
            vec_rotate_by_quaternion(velocity, position, rotation);
            math_build_axis_angle_quat(rotation, (int)moby->rot_rows[0], turn);
            vec_rotate_by_quaternion(velocity, velocity, rotation);
            lifetime = math_random_int_range(20, 35);
            part_spawn_trail_2(moby->position, velocity, PAL_FRAMES(lifetime), 0.00584f);
        }
    }
    if (vars->enabled34) {
        *(VecQuad *)velocity = 0;
        velocity[2] = vars->scale * PAL_SPEED(PER_SEC(8));
        vec_copy(position, velocity);
        part_spawn_shockwave_ring(moby, moby->position, position, PAL_FRAMES(16), 255, 0, 0, 40, vars->scale * 3.5f);
    }
    SpawnExplosionEffects(moby, &g_zero_vector_l00, moby->position, 0.0f, 0.0f, 0, 0, 0, 0.0f, 0.0f, 9.0f, 0.0f, -1,
        vars->scale * 20.0f, 0, 0, -1, 0, 0x810001);
    {
        int spin_side = 1, glow_index;
        float angle;
        angle = fast_arc_tan(g_camera_l00.pos[0] - moby->position[0],
            g_camera_l00.pos[1] - moby->position[1]);
        for (glow_index = 0; glow_index < vars->count2C; glow_index++) {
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
