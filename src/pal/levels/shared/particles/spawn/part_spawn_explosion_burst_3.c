#include "names.h"
#include "globals/part_tex_by_type.h"
/* part_spawn_explosion_burst_l16_pal, the PAL copy of part_spawn_explosion_burst_l16: the same C, where the emitter count
 * g_explosion_flash_life_l16 and every math_random_int_range lifetime take the 50 Hz scale, the per-frame floats grow
 * by 6/5 (0.0040555 by 36/25), 16 becomes 13, and the two fire loops count up.
 */
#include "common.h"
#include "structs/particle.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "pvars/part_spawn_explosion_burst_l16.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/math.h"
#include "structs/camera.h"
#include "globals/part_tex_by_type_data.h"

typedef int Quad __attribute__((mode(TI)));
typedef float Vec4[4] __attribute__((aligned(16)));

extern float g_explosion_inner_scale_l16 __attribute__((sda));
extern float g_explosion_outer_scale_l16 __attribute__((sda));
extern int g_explosion_flash_life_l16 __attribute__((sda));
extern float g_zero_vector_l16[4] MACRO_ADDR;
extern CameraSystem g_camera_l16;
extern PartTexByType g_particle_texture_table_l16;

extern u8 *part_spawn_trail_2_pal(void *, void *, int, float);
extern char *part_spawn_shockwave_ring_pal(void *, void *, void *, int, int, int, int, int, float);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, int, int, int, int, int, float);
extern u8 *part_spawn_spinning_spark_pal(void *, float, float, int, void *, int, int, float, float);

/* Spawns the explosion burst of a Snivelak flash: fire glows, sparks, trails and shockwave rings (PAL: 50 Hz timings). */
void part_spawn_explosion_burst_l16_pal(Moby *moby, void *unused)
{
    Vec4 position;
    Vec4 velocity;
    Vec4 rotation;
    PartL16SpawnExplosionBurstVars *vars = moby->pvars;
    float inner, outer, angle, speed;
    Particle *effect;
    int na, nb, puff_index, puff_index_2, puff_index_3, trail_index, glow_index, spin_side;

    inner = g_explosion_inner_scale_l16 * vars->spread * 210000.0f;
    outer = g_explosion_outer_scale_l16 * vars->spread * 210000.0f;
    effect = part_spawn_gravity_fade(moby->position, g_zero_vector_l16, PAL_FRAMES(g_explosion_flash_life_l16), 0x388EF7, 0, 100, 0, inner, outer, 0.0f, 0);
    if (effect)
        effect->texture = g_particle_texture_table_l16.fire_colors[0];
    effect = part_spawn_gravity_fade(moby->position, g_zero_vector_l16, PAL_FRAMES(g_explosion_flash_life_l16), 0x14F700, 0, 100, 0, inner, outer, 0.0f, 0);
    if (effect)
        effect->texture = g_particle_texture_table_l16.fire_colors[0];
    for (na = 0; na < 2; na++) {
        effect = part_spawn_gravity_fade(moby->position, g_zero_vector_l16, PAL_FRAMES(g_explosion_flash_life_l16), 0x38F738, 0, 127, 0, inner, outer, 0.0f, 0);
        if (effect)
            effect->texture = g_particle_texture_table_l16.fire_colors[5];
    }
    for (nb = 0; nb < 2; nb++) {
        effect = part_spawn_gravity_fade(moby->position, g_zero_vector_l16, PAL_FRAMES(g_explosion_flash_life_l16), 0x38F738, 0, 127, 0, inner, outer, 0.0f, 0);
        if (effect)
            effect->texture = g_particle_texture_table_l16.fire_colors[6];
    }
    for (puff_index = 0; puff_index < vars->ring_count; puff_index++) {
        float heading, angle, size, speed;
        int life, spin_speed;

        heading = fast_arc_tan(g_camera_l16.pos[0] - moby->position[0],
                                    g_camera_l16.pos[1] - moby->position[1]);
        spin_speed = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
        life = math_random_int_range(30, 50);
        position[0] = moby->position[0] + math_random_signed_float_range(0.0f, 0.1f) * vars->spread;
        position[1] = moby->position[1] + math_random_signed_float_range(0.0f, 0.1f) * vars->spread;
        position[2] = moby->position[2] + math_random_signed_float_range(0.0f, 0.1f) * vars->spread;
        size = math_random_float_range(0.6f, 1.0f) * vars->spread;
        speed = math_random_float_range(9.0f, 12.0f) * vars->spread;
        angle = FastAddRotations(heading, math_random_signed_float_range(0.0f, 1.3962636f));
        velocity[0] = FastCos(angle) * 0.020000001f * speed;
        velocity[1] = FastSin(angle) * 0.020000001f * speed;
        velocity[2] = 0.0f;
        speed = math_random_float_range(0.0f, 12.0f) * vars->spread;
        velocity[2] = speed * 0.020000001f;
        part_spawn_fading_drift(position, velocity, PAL_FRAMES(life), 0xFF7F40, spin_speed, 127, 127, size * 210000.0f, vars->spread * 2100.0f, 0.00584f, 1);
        {
            Particle *effect = part_spawn_fading_drift(position, velocity, PAL_FRAMES(life), 0x20FF00, -(spin_speed * 2), 48, 48, size * 1260000.0f, vars->spread * 4200.0f, 0.00584f, 0);
            if (effect)
                effect->texture = g_particle_texture_table_l16.spark_colors[0];
        }
    }
    for (puff_index_2 = 0; puff_index_2 < vars->ring_size; puff_index_2++) {
        float heading, angle, size, speed;
        int life, spin_speed;

        heading = fast_arc_tan(g_camera_l16.pos[0] - moby->position[0],
                                    g_camera_l16.pos[1] - moby->position[1]);
        spin_speed = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
        life = math_random_int_range(30, 50);
        position[0] = moby->position[0] + math_random_signed_float_range(0.0f, 0.1f) * vars->spread;
        position[1] = moby->position[1] + math_random_signed_float_range(0.0f, 0.1f) * vars->spread;
        position[2] = moby->position[2] + math_random_signed_float_range(0.0f, 0.1f) * vars->spread;
        size = math_random_float_range(0.75f, 1.5f) * vars->spread;
        speed = math_random_float_range(9.0f, 12.0f) * vars->spread;
        angle = FastAddRotations(heading, math_random_signed_float_range(0.0f, 1.3962636f));
        velocity[0] = FastCos(angle) * 0.020000001f * speed;
        velocity[1] = FastSin(angle) * 0.020000001f * speed;
        velocity[2] = 0.0f;
        speed = math_random_float_range(0.0f, 12.0f) * vars->spread;
        velocity[2] = speed * 0.020000001f;
        part_spawn_fading_drift(position, velocity, PAL_FRAMES(life), 0x20FF00, spin_speed, 127, 127, size * 210000.0f, vars->spread * 2100.0f, 0.00584f, 5);
    }
    for (puff_index_3 = 0; puff_index_3 < vars->unk_28; puff_index_3++) {
        float heading, angle, size, speed;
        int life, spin_speed;

        heading = fast_arc_tan(g_camera_l16.pos[0] - moby->position[0],
                                    g_camera_l16.pos[1] - moby->position[1]);
        spin_speed = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
        life = math_random_int_range(30, 50);
        position[0] = moby->position[0] + math_random_signed_float_range(0.0f, 0.1f) * vars->spread;
        position[1] = moby->position[1] + math_random_signed_float_range(0.0f, 0.1f) * vars->spread;
        position[2] = moby->position[2] + math_random_signed_float_range(0.0f, 0.1f) * vars->spread;
        size = math_random_float_range(0.6f, 1.0f) * vars->spread;
        speed = math_random_float_range(9.0f, 12.0f) * vars->spread;
        angle = FastAddRotations(heading, math_random_signed_float_range(0.0f, 1.3962636f));
        velocity[0] = FastCos(angle) * 0.020000001f * speed;
        velocity[1] = FastSin(angle) * 0.020000001f * speed;
        velocity[2] = 0.0f;
        speed = math_random_float_range(0.0f, 12.0f) * vars->spread;
        velocity[2] = speed * 0.020000001f;
        part_spawn_fading_drift(position, velocity, PAL_FRAMES(life), 0x64FF30, spin_speed, 127, 127, size * 210000.0f, vars->spread * 2100.0f, 0.00584f, 3);
    }
    for (trail_index = 0; trail_index < vars->unk_30; trail_index++) {
        float roll, turn;
        speed = math_random_float_range(15.0f, 20.0f) * vars->spread * 0.020000001f;
        FastVecScale(position, moby->rot_rows, speed);
        roll = math_random_signed_float_range(0.26179942f, 1.3962636f);
        turn = math_random_signed_float_range(0.26179942f, 1.3962636f);
        math_build_axis_angle_quat(rotation, moby->rot_rows[1], roll);
        vec_rotate_by_quaternion(velocity, position, rotation);
        math_build_axis_angle_quat(rotation, moby->rot_rows[0], turn);
        vec_rotate_by_quaternion(velocity, velocity, rotation);
        part_spawn_trail_2_pal(moby->position, velocity, PAL_FRAMES(math_random_int_range(20, 35)), 0.00584f);
    }
    if (vars->unk_34) {
        *(Quad *)velocity = 0;
        velocity[2] = vars->spread * PAL_SPEED(PER_SEC(8));
        *(Quad *)position = *(Quad *)velocity;
        part_spawn_shockwave_ring_pal(moby, moby->position, position, 13, 0, 0, 255, 40, vars->spread * 3.5f);
    }
    SpawnExplosionEffects_pal(moby, g_zero_vector_l16, moby->position, 0.0f, 0.0f, 0, 0, 0, 0.0f, 0.0f, 9.0f, 0.0f, -1, 0, 0, -1, 0, 0x810001, vars->spread * 20.0f);
    spin_side = 1;
    angle = fast_arc_tan(g_camera_l16.pos[0] - moby->position[0], g_camera_l16.pos[1] - moby->position[1]);
    for (glow_index = 0; glow_index < vars->c2c; glow_index++) {
        float radius, roll, turn;
        position[0] = moby->position[0] + math_random_signed_float_range(0.0f, 1.0f) * vars->spread;
        spin_side = -spin_side;
        position[1] = moby->position[1] + math_random_signed_float_range(0.0f, 1.0f) * vars->spread;
        position[2] = moby->position[2] + math_random_signed_float_range(0.0f, 1.0f) * vars->spread;
        radius = math_random_float_range(0.020000001f, 0.040000003f) * vars->spread;
        roll = math_random_signed_float_range(0.0f, 1.3962636f);
        turn = FastAddRotations(angle, math_random_signed_float_range(0.0f, 1.5707965f));
        vec_build_spherical_offset(velocity, radius, turn, roll);
        {
            u8 *effect = part_spawn_spinning_spark_pal(position, 0.0f, 1.0f, spin_side, velocity, 0x7F20FF60, 0, 1.01f, vars->spread * 315000.0f);
            if (effect) {
                u8 *puff = effect + 0x20;
                *(u16 *)(effect + 0xA) = ((s32)(math_random_int_range(40, 70)) * 5 + 2) / 6;
                effect[9] = FloatToInt(4.0f) + 64;
                *(int *)((u8 *)puff + 0x4) = 3;
                *(float *)((u8 *)puff + 0x1C) = IntToFloat(((s32)(math_random_int_range(1, 10)) * 5 + 2) / 6);
                puff[0xA] = 64;
                puff[0xB] = effect[0xA];
            }
        }
    }
}
