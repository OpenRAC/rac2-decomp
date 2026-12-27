#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/impact.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/animation.h"
/* barlow_enemy_update_common: a -G8 unit (g_moby_pool_start_l04, g_barlow_enemy_move_time and g_barlow_enemy_data_block are
 * read through $gp). The same set-up as grulch_init_state_check_hits in
 * effect_spawner_update.c, whose field-order tuning block it follows. */
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/hero.h"

extern Moby *g_moby_pool_start_l04 __attribute__((sda));
extern float g_barlow_enemy_move_time __attribute__((sda));
extern u8 g_barlow_enemy_data_block[8] __attribute__((sda));
extern CameraSystem g_camera_l04;
extern void gadgetron_hound_flag_group(void *);
extern int weapon_select_aim_target(void *, int, float, float, void *, int);

/* The 0x30-byte record MoveCtl_Init fills with its defaults. */
typedef struct {
    s32 i00;
    f32 f04;
    f32 f08;
    f32 f0C;
    u8 pad10[0x14];
    f32 f24;
    u8 pad28[8];
} D0C0Timer;

/* The object's state record, as far as barlow_enemy_update_common uses it. */
typedef struct {
    u8 pad000[0x28];
    u8 b28;
    u8 b29;
    u8 pad02A[6];
    f32 f30;
    u8 b34;
    u8 pad035[0x13];
    u8 b48;
    u8 pad049;
    u8 b4A;
    u8 pad04B[0x15];
    u8 ai[0x10];
    u8 b70;
    u8 b71;
    u8 b72;
    u8 pad073[3];
    u8 b76;
    u8 b77;
    u8 pad078[4];
    f32 f7C;
    f32 f80;
    f32 f84;
    f32 f88;
    f32 f8C;
    f32 f90;
    f32 f94;
    u8 pad098[4];
    f32 f9C;
    u8 pad0A0[8];
    s32 iA8;
    u8 pad0AC[0x20];
    u8 bCC;
    u8 bCD;
    u8 bCE;
    u8 bCF;
    u8 pad0D0[2];
    u8 bD2;
    u8 bD3;
    u8 pad0D4[0x1C];
    s32 iF0;
    f32 fF4;
    u8 pad0F8[0x18];
    VecQuad v110;
    f32 f120;
    u8 pad124[0x1C];
    D0C0Timer t140;
    u8 pad170[0x90];
    u8 *p200;
    u8 pad204[0x1C];
    f32 f220;
    u8 pad224[0xC];
    f32 f230;
    u8 pad234[0xAC];
    union { VecQuad q; f32 f[4]; } v2E0;
    u8 pad2F0[4];
    f32 f2F4;
    u8 pad2F8[8];
    s16 h300;
    u8 pad302[0xA];
    f32 f30C;
    u8 pad310[8];
    s32 i318;
    s32 i31C;
    s32 i320;
    s32 i324;
    s32 i328;
    u8 pad32C[4];
    f32 f330;
} D0C0Vars;

/* Sets the state record up on the first update (ground height, spawn-point height,
   tuning block, timer, home position), then runs its distance, collision and
   moby_apply_damage_to_object checks on every update. */
void barlow_enemy_update_common(Moby *obj)
{
    D0C0Vars *vars = obj->pvars;
    Impact *hit;
    int result;

    obj->alpha = 128;
    if (obj->state == 0) {
        obj->position[2] = coll_probe_ground_height_below(obj->position, 0, 0.5f);
        qzero_nc(obj->rot);
        if (vars->i328 != -1) {
            obj->position[2] = g_moby_pool_start_l04[vars->i328].position[2] + 1.4f;
            obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            obj->collision = 0;
        }
        vars->i320 = 0;
        vars->i324 = 0;
        vars->b48 = FloatToInt(15.0f);
        vars->b4A = FloatToInt(4.0f);
        vars->b29 = 1;
        vars->b70 = 6;
        vars->iA8 = 3;
        vars->b71 = 9;
        vars->b72 = 9;
        vars->b76 = 10;
        vars->b77 = 11;
        vars->f7C = PER_SEC(6);
        vars->f80 = PER_SEC(3);
        vars->f84 = PER_SEC_SQ(11);
        vars->f88 = PER_SEC_SQ(11);
        vars->f8C = PER_SEC_SQ(2);
        vars->f90 = 0.35f;
        vars->f94 = 0.35f;
        vars->f9C = 0.4f;
        vars->bCC = 6;
        vars->bCD = 11;
        vars->bCE = 6;
        vars->bCF = 11;
        vars->bD2 = 6;
        vars->bD3 = 11;
        MoveCtl_Init(&vars->t140);
        vars->t140.f0C = 2.5f;
        vars->t140.f08 = 2.0f;
        vars->t140.i00 = FloatToInt(g_barlow_enemy_move_time * 1024.0f);
        vars->t140.f04 = g_barlow_enemy_move_time;
        vars->t140.f24 = vars->f30C * (1.0f / 60.0f);
        if (vars->v2E0.f[3] != 12439.4f) {
            vars->v2E0.q = *(VecQuad *)obj->position;
            vars->v2E0.f[3] = 12439.4f;
        }
        qcopy(&vars->v110, &vars->v2E0);
        vars->f120 = 0.5f;
        vars->h300 = math_random_int_range(120, 700);
        vars->i31C = 0;
        moby_copy_hero_light(obj);
        vars->f230 = obj->scale;
        vars->f220 = vars->f30;
        vars->b28 = 0;
        vars->i318 = 0;
        vars->p200 = g_barlow_enemy_data_block;
        vars->f330 = (float)vars->b34;
        moby_set_state(obj, 1, 0);
        if (obj->next_seq)
            anim_start_blended(obj, 0, 0, 0);
    }
    if (obj->in_view && fast_vec_dist(obj->position, g_camera_l04.pos) < 24.0f) {
        moby_update_ground_check(obj);
        obj->shadow_range = 22;
    }
    hit = (u8 *)moby_get_hit(obj, 0x230000, 0);
    if (hit && hit->kind == 8) {
        obj->state = 8;
        obj->command = 4;
    }
    result = moby_apply_damage_to_object(obj, vars->ai, 0);
    if (result) {
        if (result == 5) {
            vars->iF0 = 0;
            vars->fF4 = PER_SEC(DEG(2880));
        }
        gadgetron_hound_flag_group(obj);
    }
    weapon_select_aim_target(obj, -1, vars->f2F4, 10.0f, &vars->v2E0, 0);
}
