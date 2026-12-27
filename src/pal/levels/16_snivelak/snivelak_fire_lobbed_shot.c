#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/hero.h"

#include "pvars/snivelak.h"
#include "structs/moby.h"

typedef float V4_F411d00[4] __attribute__((aligned(16)));
extern float g_snivelak_lobbed_shot_offset __attribute__((sda));
extern float g_snivelak_lobbed_launch_rate __attribute__((sda));
extern float g_snivelak_lobbed_angle_min __attribute__((sda));
extern float g_snivelak_lobbed_angle_max[];
extern char *SpawnExplosion_pal(void *, s32, s32, s32, float, float, s32, s32, s32, s32, s32, s32, s32, s32);
extern char *part_spawn_spinning_fragment(s32, void *, void *, s32, float, float);

/* Fires the object's spark: builds a short ray from its frame, tilts it by the resident angle and hands it to the effect spawner. */
void snivelak_fire_lobbed_shot_pal(Moby *moby)
{
    V4_F411d00 offset, start, goal, velocity;
    SnivelakVars *vars = moby->pvars;
    float rate, angle;

    vec_random_direction(offset, 0.0f, 1.0f);
    matrix_mul_vec3(start, &g_snivelak_lobbed_shot_offset, moby->rot_rows);
    FastVecAdd(start, start, moby->position);
    FastVecAdd(start, start, offset);
    FastVecScale(goal, offset, 3.0f);
    goal[2] = 0.0f;
    FastVecAdd(goal, goal, vars->target->position);
    rate = g_snivelak_lobbed_launch_rate * PAL_SPEED(PER_SEC(1));
    angle = math_random_float_range(g_snivelak_lobbed_angle_min, g_snivelak_lobbed_angle_max[0]) * PAL_ACCEL(PER_SEC_SQ(1));
    FastVecSub(velocity, goal, start);
    velocity[2] = 0.0f;
    vec_scale_to_length(velocity, velocity, rate);
    velocity[2] = weapon_compute_shot_launch_speed(start, goal, 0, g_snivelak_lobbed_launch_rate * PAL_SPEED(PER_SEC(1)), -angle);
    SpawnExplosion_pal(start, 0, 0x19, 0x14, 1.0f, 20.0f, 0x14, 0x14, 0x2D, 1, 1, 0, 0, 0);
    part_spawn_spinning_fragment((s32)vars->body, start, velocity, 0, angle, (float)vars->info.attack_damage[1]);
}
