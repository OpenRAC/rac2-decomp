#include "common.h"
#include "structs/vector.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "pvars/extermibot.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/audio.h"

extern void *part_spawn_gravity_fade(void *, void *, int, unsigned int, int, int, int, float, float, float, int);

/* extermibot_fire_shot_at_target_pal, the PAL copy of extermibot_fire_shot_at_target: the same C, where the two particle
 * arguments 3 become 2, the integer argument 30 becomes 25, 0.0019444445f (both signs) becomes
 * 0.0028000001f (times 36/25) and the two 0.25f become 0.3f. That last edit makes them the same
 * value as the 0.3f before them, so all three share $f20 and z moves to $f21. */

extern Vec4 g_zero_vector_l18 __attribute__((sda));
extern u8 *g_part_tex_ground_effect_l18[];
extern u8 *fireball_spawn(void *, void *, void *, int, float, float);

/* Fires a shot: spawns two sparkles, then a projectile aimed toward a target point, with a sound. (PAL: 50 Hz values) */
void extermibot_fire_shot_at_target_pal(Moby *moby)
{
    float pos[4], delta[4], end[4], vel[4];
    ExtermibotVars *vars = moby->pvars;
    u8 *fireball;
    Particle *particle;
    int color_seed;
    float launch_z;

    if (vars->cable_state == 0)
        return;
    vars->cable_frames = 0;
    moby_transform_joint_to_world((s32)vars->child_7C8, 0, pos);
    color_seed = math_random_int_below(255);
    particle = part_spawn_gravity_fade(pos, &g_zero_vector_l18, 2, 0x808080, color_seed, 127, 16,
                            840000.0f, 840000.0f, 0.0f, 0);
    if (particle)
        particle->texture = g_part_tex_ground_effect_l18[0][0];
    particle = part_spawn_gravity_fade(pos, &g_zero_vector_l18, 2, 0x608080, (color_seed + 128) % 255,
                            127, 16, 840000.0f, 840000.0f, 0.0f, 0);
    if (particle)
        particle->texture = g_part_tex_ground_effect_l18[0][0];
    FastVecSub(delta, vars->cable_goal, pos);
    vec_scale_to_length(delta, delta, 0.3f);
    FastVecAdd(pos, pos, delta);
    vec_scale_to_length(delta, delta, 3.0f);
    FastVecSub(end, vars->cable_goal, delta);
    launch_z = weapon_compute_shot_launch_speed(pos, end, 0, 0.3f, -PAL_ACCEL(PER_SEC_SQ(7)));
    FastVecSub(vel, end, pos);
    vel[2] = 0.0f;
    vec_scale_to_length(vel, vel, PAL_SPEED(0.25f));
    vel[2] = launch_z;
    fireball = fireball_spawn(moby, pos, vel, 25, PAL_ACCEL(PER_SEC_SQ(7)),
                         (float)vars->info.attack_damage[0]);
    PlayMobySound(7, 0, moby);
    *(float *)(fireball + 0x2C) = 0.005f;
}
