#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/gameplay.h"
/* shooter_fire_shot_pal, the PAL copy of shooter_fire_shot: the same C, where rename-macro SpawnExplosionEffects becomes SpawnExplosionEffects_pal; rename func_002C27F0 becomes STUB_printf; rename func_0032C5E0 becomes moby_transform_joint_to_world; rename func_00336F00 becomes coll_sweep_from_object; rename func_0033A400 becomes SpawnExplosionEffects_pal; rename func_002FB998 becomes coll_process_hit; rename func_00308BD8 becomes vec_scale_to_length; rename func_00308AD0 becomes vec_distance_xy. */
#include "moby_classes.h"
#include "pvars/receiver_bot.h"
#include "structs/moby.h"
#include "structs/hit_info.h"
#include "game/enemies.h"

/* Built with -frac2-keep-block-order (config/cflags.txt): the shared `return 0`
   block stays behind the projectile arm, as in retail. */

extern float g_shot_range_default __attribute__((sda));
extern float g_shot_range_receiver __attribute__((sda));
extern float g_shot_speed_default __attribute__((sda));
extern float g_shot_speed_receiver __attribute__((sda));
extern float g_shot_hit_height __attribute__((sda));
extern unsigned char g_shooter_class_data[];
/* The explosion table sits at another address in level 18; MACRO_ADDR keeps
   retail's adjacent lui/addiu pair. */
extern unsigned char g_shooter_explosion_table[] MACRO_ADDR;
extern void STUB_printf(void *, int);
extern int coll_sweep_from_object(void *, void *, int, int, int, int, float, float, float);
/* Argument layout of RAC1's spawn_explosion, with one more integer. */
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int, float, float, float, float,
                          int, float, int, int, int, int, int);
extern int coll_process_hit(void *, int, void *, void *, float);

/* Fires from joint side + 2. When the sphere test at that point reports contact, it
   spawns an explosion there and sends a hit record to nearby objects; otherwise it
   launches a projectile along the facing, aimed at the target's height unless the
   byte at 0xBC is set (PAL: 50 Hz shot rates). */
u8 *shooter_fire_shot_pal(Moby *moby, int side) {
    ReceiverBotVars *vars = moby->pvars;
    float range = g_shot_range_default;
    float speed = g_shot_speed_default;
    int mask;
    float muzzle_pos[4] __attribute__((aligned(16)));
    HitInfo hit __attribute__((aligned(16)));

    switch (moby->oclass) {
    case MOBY_CLASS_RECEIVER_BOT_2: STUB_printf(g_shooter_class_data, MOBY_CLASS_RECEIVER_BOT_2); break;
    case MOBY_CLASS_RECEIVER_BOT: range = g_shot_range_receiver; speed = g_shot_speed_receiver; break;
    case 0xED4 /* moby class 3796 */:
    default: range = g_shot_range_default; speed = g_shot_speed_default; break;
    }
    moby_transform_joint_to_world(moby, side + 2, muzzle_pos);
    mask = 1;
    if (!moby->command)
        mask = 0x10000;
    if (coll_sweep_from_object(moby, muzzle_pos, mask, 1, 3, 0, 0.35f, (float)vars->info.damage, g_shot_hit_height)) {
        hit.source = moby;
        hit.flags = 0x810001;
        hit.damage = (float)vars->info.damage;
        hit.has_push = 1;
        qzero_nc(hit.push.f);
        hit.push.f[2] = g_shot_hit_height;
        hit.push.f[3] = HIT_PUSH_MARK;
        hit.kind = 2;
        hit.strength = 3;
        hit.source_class = (u16)moby->oclass;
        SpawnExplosionEffects_pal(moby, g_shooter_explosion_table, muzzle_pos, 0.0f, 0.0f, 5, 2, 9, 0.0f, 0.0f, 9.0f, 1.1f, enemy_get_kind_index(moby), 0.0f, 0, 1, -2, 0, 0x810001);
        coll_process_hit(muzzle_pos, 16, moby, &hit, 1.0f);
    } else {
        speed *= PAL_SPEED(PER_SEC(1));
        vec_scale_to_length(hit.push.f, moby->rot_rows, speed);
        if (!moby->command) {
            float flight_frames = vec_distance_xy(muzzle_pos, vars->aim.position) / speed;
            hit.push.f[2] = (vars->aim.position[2] - muzzle_pos[2]) / flight_frames;
        }
        return receiver_bot_spawn_streak_projectile(muzzle_pos, moby, hit.push.f, 1, 3, (float)vars->info.damage, range, g_shot_hit_height);
    }
    return 0;
}
