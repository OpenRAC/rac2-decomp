#include "names.h"
/* func_PAL_L18_0042D088, the PAL copy of func_L18_00428428: the same C, where rename-macro func_002ABBB8 becomes func_PAL_002AC718; rename func_002C27F0 becomes func_0026FEB8; rename func_0032C5E0 becomes func_0029FCC0; rename func_00336F00 becomes func_002A8C28; rename func_0033A400 becomes func_PAL_002AC718; rename func_002FB998 becomes func_00277F48; rename func_00308BD8 becomes func_00282F20; rename func_00308AD0 becomes func_00282E80. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hit_info.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ShooterFireVars {
    /* 0x00 */ u8 pad_00[0x228];
    /* 0x228 */ f32 unk_228;
} ShooterFireVars;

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
extern int enemy_get_kind_index(void *);
/* Argument layout of RAC1's spawn_explosion, with one more integer. */
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int, float, float, float, float,
                          int, float, int, int, int, int, int);
extern int coll_process_hit(void *, int, void *, void *, float);
extern void vec_scale_to_length(void *, void *, float);
extern float vec_distance_xy(void *, void *);
extern char *receiver_bot_spawn_streak_projectile(void *, void *, void *, int, int, float, float, float);

/* Fires from joint side + 2. When the sphere test at that point reports contact, it
   spawns an explosion there and sends a hit record to nearby objects; otherwise it
   launches a projectile along the facing, aimed at the target's height unless the
   byte at 0xBC is set (PAL: 50 Hz shot rates). */
u8 *shooter_fire_shot_pal(Moby *moby, int side) {
    ShooterFireVars *vars = moby->pvars;
    float range = g_shot_range_default;
    float speed = g_shot_speed_default;
    int mask;
    float pos[4] __attribute__((aligned(16)));
    HitInfo hit __attribute__((aligned(16)));

    switch (moby->oclass) {
    case 0xEC0 /* moby class 3776 */: STUB_printf(g_shooter_class_data, 0xEC0); break;
    case MOBY_CLASS_RECEIVER_BOT: range = g_shot_range_receiver; speed = g_shot_speed_receiver; break;
    case 0xED4 /* moby class 3796 */:
    default: range = g_shot_range_default; speed = g_shot_speed_default; break;
    }
    moby_transform_joint_to_world(moby, side + 2, pos);
    mask = 1;
    if (!moby->unk_BC)
        mask = 0x10000;
    if (coll_sweep_from_object(moby, pos, mask, 1, 3, 0, 0.35f, (float)((unsigned char *)vars)[0x34], g_shot_hit_height)) {
        hit.source = moby;
        hit.flags = 0x810001;
        hit.damage = (float)((unsigned char *)vars)[0x34];
        hit.has_push = 1;
        qzero_nc(hit.push.f);
        hit.push.f[2] = g_shot_hit_height;
        hit.push.f[3] = HIT_PUSH_MARK;
        hit.kind = 2;
        hit.strength = 3;
        hit.source_class = (u16)moby->oclass;
        SpawnExplosionEffects_pal(moby, g_shooter_explosion_table, pos, 0.0f, 0.0f, 5, 2, 9, 0.0f, 0.0f, 9.0f, 1.1f, enemy_get_kind_index(moby), 0.0f, 0, 1, -2, 0, 0x810001);
        coll_process_hit(pos, 16, moby, &hit, 1.0f);
    } else {
        speed *= 0.020000001f;
        vec_scale_to_length(hit.push.f, moby->rot_rows, speed);
        if (!moby->unk_BC) {
            float t = vec_distance_xy(pos, (unsigned char *)vars + 0x220) / speed;
            hit.push.f[2] = (vars->unk_228 - pos[2]) / t;
        }
        return receiver_bot_spawn_streak_projectile(pos, moby, hit.push.f, 1, 3, (float)((unsigned char *)vars)[0x34], range, g_shot_hit_height);
    }
    return 0;
}
