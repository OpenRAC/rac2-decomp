#include "common.h"
#include "structs/hero.h"
#include "units.h"
#include "pvars/snivelak.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"

extern float g_snivelak_muzzle_offset[4] __attribute__((sda));
extern float g_snivelak_shot_speed __attribute__((sda));

/* Fires two shots from the boss's body toward the player, one straight and one with a small random offset. */
void snivelak_fire_body_shots(Moby *moby)
{
    float matrix[16];
    float origin[4];
    float direction[4];
    float offset[4];
    SnivelakVars *state;
    float angle;
    float radius;
    float scale = PER_SEC(1);
    state = moby->pvars;
    moby_transform_joint_point(state->body, 2, matrix);
    transform_vector(origin, g_snivelak_muzzle_offset, matrix);
    FastVecSub(direction, (unsigned char *)g_hero.motion.near_ground_point, origin);
    vec_scale_to_length(direction, direction, g_snivelak_shot_speed * scale);
    SpawnEA7Moby(moby, direction, origin, 0, (float)state->info.damage);
    angle = math_random_angle();
    radius = math_random_float_range(0.0f, 4.0f);
    FastVecSub(direction, (unsigned char *)g_hero.motion.near_ground_point, moby->position);
    vec_scale_to_length(direction, direction, -4.0f);
    FastVecAdd(direction, direction, (unsigned char *)g_hero.motion.near_ground_point);
    offset[0] = FastCos(angle) * radius;
    offset[1] = FastSin(angle) * radius;
    offset[2] = 0.0f;
    FastVecAdd(direction, direction, offset);
    FastVecSub(direction, direction, origin);
    vec_scale_to_length(direction, direction, g_snivelak_shot_speed * scale);
    SpawnEA7Moby(moby, direction, origin, 0, (float)state->info.damage);
}
