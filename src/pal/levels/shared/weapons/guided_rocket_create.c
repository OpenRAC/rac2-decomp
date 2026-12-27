#include "common.h"
#include "structs/moby_blocks.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "structs/collision.h"
#include "structs/camera.h"

typedef struct {
    float vel[4];
    s16 life;
    s16 kind;
    char *target;
    s16 h18, h1A;
    float scale;
    float v20, v24, v28;
    s16 h2C, h2E;
    int slot;
    s16 h34, h36;
    int i38;
    int id;
    float aim[4];
    int owner;
    int i54;
    float yaw;
    float f5C, f60, f64;
    int flag;
    int handle;
    float start[4];
} Rocket;
extern int coll_process_hit(void *, int, char *, int, float);
extern void DeleteMoby(void *);
extern TargetInfo *moby_get_target_info(void *);
extern int moby_is_in_special_class_range(void *);
extern Moby *SelectBestTargetInCone(void *, void *, float, float, int *, int, int, int, float, float, float, int, void *);
extern void moby_init_child_from_parent(void *, void *, int);
extern int part_alloc_effect_slot(void *, float, float, float, void *);
extern void moby_trail_start(void *, void *);
extern void moby_trail_add_copy(void *, int, int, float);
extern int g_spherical_world_l00 MACRO_ADDR;
extern int g_turret_target_moby_l00 MACRO_ADDR;
extern unsigned int g_guided_rocket_slot MACRO_ADDR;
extern CameraSystem g_camera_l00;
extern CollisionHit g_collision_hit_l00;
/* Creates a guided rocket (class 2170) for the owner, places it at the muzzle, aims it and picks a target if there is one. Returns the new rocket, or 0 if it could not be set up (PAL: 50 Hz speed and shorter life). */
char *guided_rocket_create_pal(Moby *owner, void *pos, int mode, int id, char *hint, int flag)
{
    float a[4], b[4], c[4], d[4], e[4], f[4];
    float unused60[8]; /* retail'vars frame keeps these 0x20 bytes; nothing in the body reaches them */
    float n[4], t[4], u[4];
    int outv;
    Moby *rocket;
    TargetInfo *info;
    Rocket *vars;
    float speed, fr;
    char *base;
    int *table, *used;
    rocket = CreateMoby(MOBY_CLASS_GUIDED_ROCKET);
    if (rocket) {
    vars = rocket->pvars;
    vars->life = 0xFA;
    vars->kind = 0xA;
    vars->h2E = 2;
    vars->i38 = -1;
    vars->id = id;
    vars->h18 = 0;
    vars->v20 = 0;
    vars->v24 = 0;
    vars->v28 = 0;
    vars->h1A = 0;
    vars->h2C = 0;
    vars->h34 = 0;
    vars->owner = owner->oclass;
    vars->yaw = -DEG(70);
    vars->f5C = 0;
    vars->f60 = 0;
    vars->f64 = 0;
    vars->flag = flag;
    moby_init_child_from_parent(rocket, owner, -1);
    ((u8 *)rocket)[0x30] = 0xFF;
    if ((&g_weapon_table_l00[g_item_slot_to_record[ITEM_CHOPPER]])->level)
        rocket->glow_color = 0xFFFF0A0A;
    else
        rocket->glow_color = 0xFF0A0AFF;
    if (flag) {
        FastVecScale(a, g_hero.moby->rot_rows[2], 0.3f);
        FastVecAdd(rocket->position, rocket->position, a);
        FastVecScale(b, g_hero.moby->rot_rows[1], 0.3f);
        FastVecAdd(rocket->position, rocket->position, b);
        FastVecScale(c, g_hero.moby->rot_rows, 0.5f);
        FastVecAdd(rocket->position, rocket->position, c);
        FastVecAdd(d, g_hero.motion.pos, a);
        if (CollLine(d, rocket->position, 0x10, g_hero.moby, 0)) {
            FastVecSub(e, d, rocket->position);
            FastVecScale(e, e, 0.75f);
            FastVecAdd(rocket->position, rocket->position, e);
        }
    } else
        qcopy(rocket->position, pos);
    vec_clear_128(vars);
    speed = (&g_weapon_table_l00[g_item_slot_to_record[ITEM_CHOPPER]])->shot_speed * PAL_SPEED(PER_SEC(1));
    if (mode) {
        g_hero.aim_yaw = g_camera_l00.rot[2];
        g_hero.aim_pitch = FastAddRotations(-g_camera_l00.rot[1], DEG(7));
        vec_build_spherical_offset(vars, speed, g_hero.aim_yaw, g_hero.aim_pitch);
    } else
        cam_offset_point_by_side_direction(vars, vars, speed);
    vec_clear_128(a);
    euler_rotation_basis(b, a);
    if (mode) {
        a[0] = g_camera_l00.rot[0];
        a[1] = g_camera_l00.rot[1];
        a[2] = g_camera_l00.rot[2];
        euler_rotation_basis(f, a);
        multiply_matrix3x3(b, f, b);
    } else
        multiply_matrix3x3(b, g_hero.moby->rot_rows, b);
    copy_matrix_rotation(e, b);
    mat_get_euler_angles(e, rocket->rot);
    copy_matrix3x4(rocket->rot_rows, e);
    rocket->rot_rows[0][3] = rocket->rot_rows[1][3] = rocket->rot_rows[2][3] = 0.0f;
    rocket->flags |= MOBY_OWN_MATRIX;
    vars->scale = 1.0f;
    if (coll_process_hit(rocket->position, 1, g_hero.moby, 0, 1.0f) != 0
        && ((g_collision_hit_l00.moby != 0 && *(char **)(g_collision_hit_l00.moby + 0x24) != 0
             && *(s16 *)(*(char **)(g_collision_hit_l00.moby + 0x24) + 0x46) == 5)
            || moby_is_in_special_class_range(g_collision_hit_l00.moby) != 0)) {
        vars->target = g_collision_hit_l00.moby;
        info = moby_get_target_info(vars->target);
        if (info) {
            gravity_get_up_direction(rocket->position, n, 1);
            FastVecScale(t, n, info->aim_height);
            FastVecAdd(rocket->position, vars->target + 0x10, t);
        }
    } else if (flag == 0) {
        Moby *lock = g_hero.lock_target;
        if (lock != 0 && lock->state != MOBY_FREE && lock->state != MOBY_DELETED)
            vars->target = lock;
        else
            vars->target = SelectBestTargetInCone(rocket->position, e, DEG(10), DEG(20), &outv, 0, 0, 0, 30.0f, 0.0f, 0.0f, 0, 0);
    } else
        vars->target = hint;
    if (vars->target) {
        gravity_get_up_direction(rocket->position, n, 1);
        fr = fast_vec_dist(rocket->position, vars->target + 0x10) * PER_SEC(2);
        if (fr > 1.0f)
            fr = 1.0f;
        math_apply_axis_rotation_to_quat(vars, vars, n, -(fr * DEG(25)));
        vars->h36 = 0;
    } else {
        if (mode) {
            FastVecScale(vars->aim, g_camera_l00.matrix[0], 64.0f);
            FastVecAdd(vars->aim, vars->aim, g_camera_l00.pos);
        } else {
            FastVecScale(n, g_hero.moby->rot_rows, 64.0f);
            FastVecAdd(vars->aim, rocket->position, n);
        }
        if (g_spherical_world_l00 != 0)
            vars->h36 = 0;
        else {
            if ((g_hero.item_mode == 0 && g_hero.state.current != HERO_STATE_LOOK_WITH_WEAPON && g_hero.state.current != HERO_STATE_LOOK)
                || ((g_hero.moby->flags ^ 1) & 1)) {
                gravity_get_up_direction(rocket->position, n, 1);
                math_apply_axis_rotation_to_quat(vars, vars, n, -DEG(25));
            }
            vars->h36 = 1;
        }
    }
    if (g_guided_rocket_slot >= 0x19)
        g_guided_rocket_slot = 0;
    vars->slot = g_guided_rocket_slot;
    base = level_get_slot_body(vars->owner, vars->id);
    if (base == 0) {
        DeleteMoby(rocket);
        return 0;
    }
    table = level_get_slot_header(vars->owner, vars->id);
    used = (int *)(base + table[1]);
    if (used[vars->slot])
        vars->slot = -1;
    else {
        g_guided_rocket_slot = (int)(g_guided_rocket_slot + 1) % 25;
        used[vars->slot] = 1;
        vars->i54 = 0;
        base += table[0];
        moby_trail_start(rocket, base + vars->slot * 0x150);
        if (g_turret_target_moby_l00 != 0)
            moby_trail_add_copy(vars->slot * 0x150 + base, 0x30, 1, 0.0f);
        else {
            moby_trail_add_copy(vars->slot * 0x150 + base, 0x30, 2, 0.0f);
            moby_trail_add_copy(vars->slot * 0x150 + base, 0x17, 3, 0.0f);
        }
    }
    math_build_axis_angle_quat(n, rocket->rot_rows, vars->yaw);
    vec_rotate_by_quaternion(rocket->rot_rows[1], rocket->rot_rows[1], n);
    vec_rotate_by_quaternion(rocket->rot_rows[2], rocket->rot_rows[2], n);
    vars->handle = part_alloc_effect_slot(rocket, 1.0f, 1.0f, 1.0f, 0);
    qcopy(vars->start, rocket->position);
    if (g_spherical_world_l00 != 0) {
        gravity_get_up_direction(rocket->position, t, 1);
        fr = FastVecDot(t, vars);
        FastVecScale(u, t, fr);
        FastVecSub(vars, vars, u);
    }
    }
    return rocket;
}
