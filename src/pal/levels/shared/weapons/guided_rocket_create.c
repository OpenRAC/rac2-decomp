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
#include "game/particles.h"

typedef struct {
    float vel[4];
    s16 life;
    s16 steer_frames;
    Moby *target;
    s16 h18, h1A;
    float scale;
    float v20, v24, v28;
    s16 bounce_count, h2E;
    int trail_slot;
    s16 retarget, steer_to_aim;
    int i38;
    int id;
    float aim_point[4];
    int owner_class;
    int history_count;
    float roll;
    float f5C, f60, glow_angle;
    int from_hero;
    int effect_slot;
    float start_position[4];
} Rocket;

extern int coll_process_hit(void *, int, char *, int, float);
extern void DeleteMoby(void *);
extern TargetInfo *moby_get_target_info(void *);
extern int moby_is_in_special_class_range(void *);
extern Moby *SelectBestTargetInCone(void *, void *, float, float, int *, int, int, int, float, float, float, int, void *);
extern void moby_init_child_from_parent(void *, void *, int);
extern void moby_trail_start(void *, void *);
extern void moby_trail_add_copy(void *, int, int, float);
extern int g_spherical_world_l00 MACRO_ADDR;
extern int g_turret_target_moby_l00 MACRO_ADDR;
extern unsigned int g_guided_rocket_slot MACRO_ADDR;
extern CameraSystem g_camera_l00;
extern CollisionHit g_collision_hit_l00;
/* Creates a guided rocket (class 2170) for the owner, places it at the muzzle, aims it and picks a target if there is one. Returns the new rocket, or 0 if it could not be set up (PAL: 50 Hz speed and shorter life). */
char *guided_rocket_create_pal(Moby *owner, void *position, int aim_from_view, int slot_id, char *fallback_target, int from_hero)
{
    float a[4], b[4], c[4], d[4], e[4], f[4];
    float unused60[8]; /* retail'vars frame keeps these 0x20 bytes; nothing in the body reaches them */
    float direction[4], offset[4], along_view[4];
    int found;
    Moby *rocket;
    TargetInfo *target_vars;
    Rocket *vars;
    float launch_speed, fraction;
    char *slot_data;
    int *slot_offsets, *used_flags;
    rocket = CreateMoby(MOBY_CLASS_GUIDED_ROCKET);
    if (rocket) {
    vars = rocket->pvars;
    vars->life = 0xFA;
    vars->steer_frames = 0xA;
    vars->h2E = 2;
    vars->i38 = -1;
    vars->id = slot_id;
    vars->h18 = 0;
    vars->v20 = 0;
    vars->v24 = 0;
    vars->v28 = 0;
    vars->h1A = 0;
    vars->bounce_count = 0;
    vars->retarget = 0;
    vars->owner_class = owner->oclass;
    vars->roll = -DEG(70);
    vars->f5C = 0;
    vars->f60 = 0;
    vars->glow_angle = 0;
    vars->from_hero = from_hero;
    moby_init_child_from_parent(rocket, owner, -1);
    rocket->update_dist = 0xFF;
    if ((&g_weapon_table_l00[g_item_slot_to_record[ITEM_CHOPPER]])->level)
        rocket->glow_color = 0xFFFF0A0A;
    else
        rocket->glow_color = 0xFF0A0AFF;
    if (from_hero) {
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
        qcopy(rocket->position, position);
    vec_clear_128(vars);
    launch_speed = (&g_weapon_table_l00[g_item_slot_to_record[ITEM_CHOPPER]])->shot_speed * PAL_SPEED(PER_SEC(1));
    if (aim_from_view) {
        g_hero.aim_yaw = g_camera_l00.rot[2];
        g_hero.aim_pitch = FastAddRotations(-g_camera_l00.rot[1], DEG(7));
        vec_build_spherical_offset(vars, launch_speed, g_hero.aim_yaw, g_hero.aim_pitch);
    } else
        cam_offset_point_by_side_direction(vars, vars, launch_speed);
    vec_clear_128(a);
    euler_rotation_basis(b, a);
    if (aim_from_view) {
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
        && ((g_collision_hit_l00.moby != 0 && g_collision_hit_l00.moby->pclass != 0
             && *(s16 *)(*(char **)((int)g_collision_hit_l00.moby + 0x24) + 0x46) == 5)
            || moby_is_in_special_class_range(g_collision_hit_l00.moby) != 0)) {
        vars->target = g_collision_hit_l00.moby;
        target_vars = moby_get_target_info(vars->target);
        if (target_vars) {
            gravity_get_up_direction(rocket->position, direction, 1);
            FastVecScale(offset, direction, target_vars->aim_height);
            FastVecAdd(rocket->position, vars->target->position, offset);
        }
    } else if (from_hero == 0) {
        Moby *lock = g_hero.lock_target;
        if (lock != 0 && lock->state != MOBY_FREE && lock->state != MOBY_DELETED)
            vars->target = lock;
        else
            vars->target = SelectBestTargetInCone(rocket->position, e, DEG(10), DEG(20), &found, 0, 0, 0, 30.0f, 0.0f, 0.0f, 0, 0);
    } else
        vars->target = fallback_target;
    if (vars->target) {
        gravity_get_up_direction(rocket->position, direction, 1);
        fraction = fast_vec_dist(rocket->position, vars->target->position) * PER_SEC(2);
        if (fraction > 1.0f)
            fraction = 1.0f;
        math_apply_axis_rotation_to_quat(vars, vars, direction, -(fraction * DEG(25)));
        vars->steer_to_aim = 0;
    } else {
        if (aim_from_view) {
            FastVecScale(vars->aim_point, g_camera_l00.matrix[0], 64.0f);
            FastVecAdd(vars->aim_point, vars->aim_point, g_camera_l00.pos);
        } else {
            FastVecScale(direction, g_hero.moby->rot_rows, 64.0f);
            FastVecAdd(vars->aim_point, rocket->position, direction);
        }
        if (g_spherical_world_l00 != 0)
            vars->steer_to_aim = 0;
        else {
            if ((g_hero.item_mode == 0 && g_hero.state.current != HERO_STATE_LOOK_WITH_WEAPON && g_hero.state.current != HERO_STATE_LOOK)
                || ((g_hero.moby->flags ^ 1) & 1)) {
                gravity_get_up_direction(rocket->position, direction, 1);
                math_apply_axis_rotation_to_quat(vars, vars, direction, -DEG(25));
            }
            vars->steer_to_aim = 1;
        }
    }
    if (g_guided_rocket_slot >= 0x19)
        g_guided_rocket_slot = 0;
    vars->trail_slot = g_guided_rocket_slot;
    slot_data = level_get_slot_body(vars->owner_class, vars->id);
    if (slot_data == 0) {
        DeleteMoby(rocket);
        return 0;
    }
    slot_offsets = level_get_slot_header(vars->owner_class, vars->id);
    used_flags = (int *)(slot_data + slot_offsets[1]);
    if (used_flags[vars->trail_slot])
        vars->trail_slot = -1;
    else {
        g_guided_rocket_slot = (int)(g_guided_rocket_slot + 1) % 25;
        used_flags[vars->trail_slot] = 1;
        vars->history_count = 0;
        slot_data += slot_offsets[0];
        moby_trail_start(rocket, slot_data + vars->trail_slot * 0x150);
        if (g_turret_target_moby_l00 != 0)
            moby_trail_add_copy(vars->trail_slot * 0x150 + slot_data, 0x30, 1, 0.0f);
        else {
            moby_trail_add_copy(vars->trail_slot * 0x150 + slot_data, 0x30, 2, 0.0f);
            moby_trail_add_copy(vars->trail_slot * 0x150 + slot_data, 0x17, 3, 0.0f);
        }
    }
    math_build_axis_angle_quat(direction, rocket->rot_rows, vars->roll);
    vec_rotate_by_quaternion(rocket->rot_rows[1], rocket->rot_rows[1], direction);
    vec_rotate_by_quaternion(rocket->rot_rows[2], rocket->rot_rows[2], direction);
    vars->effect_slot = part_alloc_effect_slot(rocket, 0, 1.0f, 1.0f, 1.0f);
    qcopy(vars->start_position, rocket->position);
    if (g_spherical_world_l00 != 0) {
        gravity_get_up_direction(rocket->position, offset, 1);
        fraction = FastVecDot(offset, vars);
        FastVecScale(along_view, offset, fraction);
        FastVecSub(vars, vars, along_view);
    }
    }
    return rocket;
}
