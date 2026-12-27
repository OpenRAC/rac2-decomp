#include "names.h"
/* part_spawn_explosion_burst_with_drift_pal, the PAL copy of part_spawn_explosion_burst_with_drift: the same C, where the per-frame steps 1/60
 * become 1/50, frame counts pass through the 50 Hz scale ((x) * 5 + 2) / 6, and the two fixed-count
 * loops count up. */
#include "common.h"
#include "structs/particle.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "pvars/parented_explosion.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "structs/camera.h"
#include "globals/part_tex_by_type.h"

typedef int Quad __attribute__((mode(TI)));
typedef float Vec4[4] __attribute__((aligned(16)));

extern float g_explosion_burst_inner_scale __attribute__((sda));
extern float g_explosion_burst_outer_scale __attribute__((sda));
extern int g_explosion_burst_flash_life __attribute__((sda));
extern float g_zero_vector_l00[4] MACRO_ADDR;
extern CameraSystem g_camera_l00;
extern PartTexByType g_particle_texture_table_l00;

extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, int, int, int, int, int, float);
extern Particle *SpawnSpinningSparkParticle(void *, float, float, int, void *, int, int, float, float);

/* Sets off an explosion with fire, sparks, smoke and a shockwave. All the pieces also drift with the given speed (PAL: 50 Hz speeds and lifetimes). */
void part_spawn_explosion_burst_with_drift_pal(Moby *moby, void *unused, float *drift)
{
    Vec4 position;
    Vec4 velocity;
    Vec4 rotation;
    ParentedExplosionVars *vars = moby->pvars;
    float inner, outer, angle, speed;
    Particle *effect;
    int core_idx, glow_idx, bright_idx, large_idx, puff_index_3, trail_index, smoke_idx, spin_side;

    inner = g_explosion_burst_inner_scale * vars->scale * 210000.0f;
    outer = g_explosion_burst_outer_scale * vars->scale * 210000.0f;
    {
        effect = part_spawn_gravity_fade(moby->position, drift, PAL_FRAMES(g_explosion_burst_flash_life), 0xF78E38, 0, 100, 0, inner, outer, 0.0f, 0);
        if (effect)
            effect->texture = g_particle_texture_table_l00.fire_colors[0];
    }
    {
        effect = part_spawn_gravity_fade(moby->position, drift, PAL_FRAMES(g_explosion_burst_flash_life), 0xF76300, 0, 100, 0, inner, outer, 0.0f, 0);
        if (effect)
            effect->texture = g_particle_texture_table_l00.fire_colors[0];
    }
    for (core_idx = 0; core_idx < 2; core_idx++) {
        {
            effect = part_spawn_gravity_fade(moby->position, drift, PAL_FRAMES(g_explosion_burst_flash_life), 0xF78E38, 0, 127, 0, inner, outer, 0.0f, 0);
            if (effect)
                effect->texture = g_particle_texture_table_l00.fire_colors[5];
        }
    }
    for (glow_idx = 0; glow_idx < 2; glow_idx++) {
        {
            effect = part_spawn_gravity_fade(moby->position, drift, PAL_FRAMES(g_explosion_burst_flash_life), 0xF78E38, 0, 127, 0, inner, outer, 0.0f, 0);
            if (effect)
                effect->texture = g_particle_texture_table_l00.fire_colors[6];
        }
    }
    for (bright_idx = 0; bright_idx < vars->moon_rocks; bright_idx++) {
        float heading, angle, size, speed;
        int life, spin_speed;

        heading = fast_arc_tan(g_camera_l00.pos[0] - moby->position[0],
                                    g_camera_l00.pos[1] - moby->position[1]);
        spin_speed = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
        life = math_random_int_range(30, 50);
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
        FastVecAdd(velocity, velocity, drift);
        part_spawn_fading_drift(position, velocity, PAL_FRAMES(life), 0xFF7F40, spin_speed, 127, 127, size * 210000.0f, vars->scale * 2100.0f, 0.00584f, 1);
        {
            Particle *effect = part_spawn_fading_drift(position, velocity, PAL_FRAMES(life), 0xFF2000, -(spin_speed * 2), 48, 48, size * 1260000.0f, vars->scale * 4200.0f, 0.00584f, 0);
            if (effect)
                effect->texture = g_particle_texture_table_l00.spark_colors[0];
        }
    }
    for (large_idx = 0; large_idx < vars->silvers; large_idx++) {
        float heading, angle, size, speed;
        int life, spin_speed;

        heading = fast_arc_tan(g_camera_l00.pos[0] - moby->position[0],
                                    g_camera_l00.pos[1] - moby->position[1]);
        spin_speed = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
        life = math_random_int_range(30, 50);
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
        FastVecAdd(velocity, velocity, drift);
        part_spawn_fading_drift(position, velocity, PAL_FRAMES(life), 0xFF8F00, spin_speed, 127, 127, size * 210000.0f, vars->scale * 2100.0f, 0.00584f, 5);
    }

    for (puff_index_3 = 0; puff_index_3 < vars->molten_rocks; puff_index_3++) {
        float heading, angle, size, speed;
        int life, spin_speed;

        heading = fast_arc_tan(g_camera_l00.pos[0] - moby->position[0],
                                    g_camera_l00.pos[1] - moby->position[1]);
        spin_speed = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
        life = math_random_int_range(30, 50);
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
        FastVecAdd(velocity, velocity, drift);
        part_spawn_fading_drift(position, velocity, PAL_FRAMES(life), 0xFF6430, spin_speed, 127, 127, size * 210000.0f, vars->scale * 2100.0f, 0.00584f, 3);
    }

    /* Trails that fly off in a cone around the front of the moby. */
    for (trail_index = 0; trail_index < vars->lines; trail_index++) {
        float roll, turn;
        speed = math_random_float_range(15.0f, 20.0f) * vars->scale * 0.020000001f;
        FastVecScale(position, moby->rot_rows, speed);
        roll = math_random_signed_float_range(0.26179942f, 1.3962636f);
        turn = math_random_signed_float_range(0.26179942f, 1.3962636f);
        math_build_axis_angle_quat(rotation, moby->rot_rows[1], roll);
        vec_rotate_by_quaternion(velocity, position, rotation);
        math_build_axis_angle_quat(rotation, moby->rot_rows[0], turn);
        vec_rotate_by_quaternion(velocity, velocity, rotation);
        FastVecAdd(velocity, velocity, drift);
        part_spawn_trail_2(moby->position, velocity, PAL_FRAMES(math_random_int_range(20, 35)), 0.00584f);
    }
    if (vars->has_shell && !vars->attached_effect) {
        *(Quad *)velocity = 0;
        velocity[2] = vars->scale * PAL_SPEED(PER_SEC(8));
        *(Quad *)position = *(Quad *)velocity;
        FastVecAdd(position, position, drift);
        part_spawn_shockwave_ring(moby, moby->position, position, PAL_FRAMES(16), 255, 0, 0, 40, vars->scale * 3.5f);
    }
    if (vars->unk_38)
        SpawnExplosionEffects(moby, g_zero_vector_l00, moby->position, 0.0f, 0.0f, 0, 0, 0, 0.0f, 0.0f, 9.0f, 0.0f, -1, 0, 0, -1, 0, 0x810001, vars->scale * 20.0f);
    spin_side = 1;
    angle = fast_arc_tan(g_camera_l00.pos[0] - moby->position[0], g_camera_l00.pos[1] - moby->position[1]);
    for (smoke_idx = 0; smoke_idx < vars->clouds; smoke_idx++) {
        float radius, roll, turn;

        position[0] = moby->position[0] + math_random_signed_float_range(0.0f, 1.0f) * vars->scale;
        spin_side = -spin_side;
        position[1] = moby->position[1] + math_random_signed_float_range(0.0f, 1.0f) * vars->scale;
        position[2] = moby->position[2] + math_random_signed_float_range(0.0f, 1.0f) * vars->scale;
        radius = math_random_float_range(0.020000001f, 0.040000003f) * vars->scale;
        roll = math_random_signed_float_range(0.0f, 1.3962636f);
        turn = FastAddRotations(angle, math_random_signed_float_range(0.0f, 1.5707965f));
        vec_build_spherical_offset(velocity, radius, turn, roll);
        FastVecAdd(velocity, velocity, drift);
        {
            Particle *effect = SpawnSpinningSparkParticle(position, 0.0f, 1.0f, spin_side, velocity, 0x7F60A0FF, 0, 1.01f, vars->scale * 315000.0f);
            if (effect) {
                u8 *extra = effect->data;
                effect->timer = (math_random_int_range(40, 70) * 5 + 2) / 6;
                effect->draw_range = FloatToInt(4.0f) + 64;
                *(int *)((u8 *)extra + 0x4) = 3;
                *(float *)((u8 *)extra + 0x1C) = IntToFloat((math_random_int_range(1, 10) * 5 + 2) / 6);
                extra[0xA] = 64;
                extra[0xB] = effect->timer;
            }
        }
    }
}
