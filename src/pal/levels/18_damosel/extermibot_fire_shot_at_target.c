#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ExtermibotPalVars {
    /* 0x00 */ u8 pad_00[0x760];
    /* 0x760 */ f32 unk_760[4];
    /* 0x770 */ u8 pad_770[0x58];
    /* 0x7C8 */ s32 unk_7C8;
    /* 0x7CC */ u8 pad_7CC[0x30];
    /* 0x7FC */ s16 unk_7FC;
    /* 0x7FE */ u8 pad_7FE[0x6];
    /* 0x804 */ s16 unk_804;
} ExtermibotPalVars;

/* func_PAL_L18_00438248, the PAL copy of func_L18_004331D0: the same C, where the two particle
 * arguments 3 become 2, the integer argument 30 becomes 25, 0.0019444445f (both signs) becomes
 * 0.0028000001f (times 36/25) and the two 0.25f become 0.3f. That last edit makes them the same
 * value as the 0.3f before them, so all three share $f20 and z moves to $f21. */


extern int math_random_int_below(int);
extern u8 *part_spawn_gravity_fade(void *, void *, int, unsigned, int, int, int,
                          float, float, float, int);
extern u8 g_explosion_effect_desc[] __attribute__((sda));
extern u8 *g_particle_template_table[];
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float weapon_compute_shot_launch_speed(void *, void *, int, float, float);
extern u8 *fireball_spawn(void *, void *, void *, int, float, float);
extern int PlayMobySound(s32 arg0, s32 arg1, u8 *arg2);

/* Fires a shot: spawns two sparkles, then a projectile aimed toward a target point, with a sound. (PAL: 50 Hz values) */
void extermibot_fire_shot_at_target_pal(Moby *moby)
{
    float pos[4], delta[4], end[4], vel[4];
    ExtermibotPalVars *vars = moby->pvars;
    u8 *fireball, *particle;
    int color_seed;
    float launch_z;

    if (vars->unk_7FC == 0)
        return;
    vars->unk_804 = 0;
    moby_transform_joint_to_world(vars->unk_7C8, 0, pos);
    color_seed = math_random_int_below(255);
    particle = part_spawn_gravity_fade(pos, g_explosion_effect_desc, 2, 0x808080, color_seed, 127, 16,
                            840000.0f, 840000.0f, 0.0f, 0);
    if (particle)
        particle[2] = g_particle_template_table[0][0];
    particle = part_spawn_gravity_fade(pos, g_explosion_effect_desc, 2, 0x608080, (color_seed + 128) % 255,
                            127, 16, 840000.0f, 840000.0f, 0.0f, 0);
    if (particle)
        particle[2] = g_particle_template_table[0][0];
    FastVecSub(delta, vars->unk_760, pos);
    vec_scale_to_length(delta, delta, 0.3f);
    FastVecAdd(pos, pos, delta);
    vec_scale_to_length(delta, delta, 3.0f);
    FastVecSub(end, vars->unk_760, delta);
    launch_z = weapon_compute_shot_launch_speed(pos, end, 0, 0.3f, -0.0028000001f);
    FastVecSub(vel, end, pos);
    vel[2] = 0.0f;
    vec_scale_to_length(vel, vel, 0.3f);
    vel[2] = launch_z;
    fireball = fireball_spawn(moby, pos, vel, 25, 0.0028000001f,
                         (float)((u8 *)vars)[0x35]);
    PlayMobySound(7, 0, moby);
    *(float *)(fireball + 0x2C) = 0.005f;
}
