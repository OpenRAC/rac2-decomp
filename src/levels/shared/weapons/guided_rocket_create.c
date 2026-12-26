#include "common.h"
#include "structs/moby.h"
typedef union { u8 b[0x2600]; s16 h[0x1300]; s32 i[0x980]; float f[0x980]; char *p[0x980]; } Hero;
extern char g_hero_state[];
typedef struct {
    char pad0[4];
    u8 upgraded;
    char pad5[0x4B];
    float speed;
    char pad54[224 - 0x54];
} Kind;
typedef struct { char pad0[0x18]; char *moby; } Hit;
typedef struct {
    float vel[4];
    s16 life;
    s16 steer_frames;
    char *target;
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
extern int CollLine(void *, void *, int, char *, int);
extern int coll_process_hit(void *, int, char *, int, float);
extern void vec_clear_128(void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern float FastVecDot(void *, void *);
extern float fast_vec_dist(void *, void *);
extern void euler_rotation_basis(void *, void *);
extern void copy_matrix_rotation(void *, void *);
extern void copy_matrix3x4(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern float FastAddRotations(float, float);
extern void DeleteMoby(void *);
extern char *moby_get_private_value_0(void *);
extern void math_build_axis_angle_quat(void *, void *, float);
extern void mat_get_euler_angles(void *, void *);
extern int moby_is_in_special_class_range(void *);
extern void vec_rotate_by_quaternion(void *, void *, void *);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern void vec_build_spherical_offset(void *, float, float, float);
extern char *SelectBestTargetInCone(void *, void *, float, float, int *, int, int, int, float, float, float, int, void *);
extern void gravity_get_up_direction(void *, void *, int);
extern void moby_init_child_from_parent(void *, void *, int);
extern int part_alloc_effect_slot(void *, float, float, float, void *);
extern void cam_offset_point_by_side_direction(void *, void *, float);
extern void level_init_pending_slot(void *, void *);
extern void level_append_record_to_table(void *, int, int, float);
extern char *level_get_slot_body(int, int);
extern int *level_get_slot_header(int, int);
typedef struct { char pad[0x16]; u8 x16; char pad2[0x100]; } Gs;
extern Gs g_item_slot_to_record;
extern int g_hero_locked_flag MACRO_ADDR;
extern int g_active_tether_object MACRO_ADDR;
extern unsigned int g_guided_rocket_slot MACRO_ADDR;
extern char g_camera_l00_state[];
extern char g_cam_follow_matrix[];
extern Hit g_collision_result;
extern Kind g_weapon_l00_table[];
#define HERO ((Hero *)D_00189E20)
typedef struct { char pad[0x150]; float v[4]; } View;
#define VIEW (((View *)D_L00_001B8C80)->v)
/* Creates a guided rocket (class 2170) for the owner, places it at the muzzle, aims it and picks a target if there is one. Returns the new rocket, or 0 if it could not be set up. */
char *guided_rocket_create(Moby *owner, void *position, int aim_from_view, int slot_id, char *fallback_target, int from_hero)
{
    float a[4], b[4], c[4], d[4], e[4], f[4];
    float unused60[8]; /* retail'vars frame keeps these 0x20 bytes; nothing in the body reaches them */
    float direction[4], offset[4], along_view[4];
    int found;
    Moby *rocket;
    char *target_vars;
    Rocket *vars;
    float launch_speed, fraction;
    char *slot_data;
    int *slot_offsets, *used_flags;
    rocket = CreateMoby(0x87A /* moby class 2170 */);
    if (rocket) {
    vars = rocket->pvars;
    vars->life = 0x12C;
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
    vars->roll = -1.2217306f;
    vars->f5C = 0;
    vars->f60 = 0;
    vars->glow_angle = 0;
    vars->from_hero = from_hero;
    moby_init_child_from_parent(rocket, owner, -1);
    ((u8 *)rocket)[0x30] = 0xFF;
    if ((g_weapon_l00_table + g_item_slot_to_record.x16)->upgraded)
        rocket->glow_color = 0xFFFF0A0A;
    else
        rocket->glow_color = 0xFF0A0AFF;
    if (from_hero) {
        FastVecScale(a, HERO->p[0x2290 / 4] + 0xE0, 0.3f);
        FastVecAdd(rocket->position, rocket->position, a);
        FastVecScale(b, HERO->p[0x2290 / 4] + 0xD0, 0.3f);
        FastVecAdd(rocket->position, rocket->position, b);
        FastVecScale(c, HERO->p[0x2290 / 4] + 0xC0, 0.5f);
        FastVecAdd(rocket->position, rocket->position, c);
        FastVecAdd(d, g_hero_state + 0x80, a);
        if (CollLine(d, rocket->position, 0x10, HERO->p[0x2290 / 4], 0)) {
            FastVecSub(e, d, rocket->position);
            FastVecScale(e, e, 0.75f);
            FastVecAdd(rocket->position, rocket->position, e);
        }
    } else
        qcopy(rocket->position, position);
    vec_clear_128(vars);
    launch_speed = (g_weapon_l00_table + g_item_slot_to_record.x16)->speed * 0.016666668f;
    if (aim_from_view) {
        HERO->f[0xC04 / 4] = VIEW[2];
        HERO->f[0xC08 / 4] = FastAddRotations(-VIEW[1], 0.12217305600643158f);
        vec_build_spherical_offset(vars, launch_speed, HERO->f[0xC04 / 4], HERO->f[0xC08 / 4]);
    } else
        cam_offset_point_by_side_direction(vars, vars, launch_speed);
    vec_clear_128(a);
    euler_rotation_basis(b, a);
    if (aim_from_view) {
        a[0] = VIEW[0];
        a[1] = VIEW[1];
        a[2] = VIEW[2];
        euler_rotation_basis(f, a);
        multiply_matrix3x3(b, f, b);
    } else
        multiply_matrix3x3(b, HERO->p[0x2290 / 4] + 0xC0, b);
    copy_matrix_rotation(e, b);
    mat_get_euler_angles(e, rocket->rot);
    copy_matrix3x4(rocket->rot_rows, e);
    rocket->rot_rows[0][3] = rocket->rot_rows[1][3] = rocket->rot_rows[2][3] = 0.0f;
    rocket->flags |= 0x100;
    vars->scale = 1.0f;
    if (coll_process_hit(rocket->position, 1, HERO->p[0x2290 / 4], 0, 1.0f) != 0
        && ((g_collision_result.moby != 0 && *(char **)(g_collision_result.moby + 0x24) != 0
             && *(s16 *)(*(char **)(g_collision_result.moby + 0x24) + 0x46) == 5)
            || moby_is_in_special_class_range(g_collision_result.moby) != 0)) {
        vars->target = g_collision_result.moby;
        target_vars = moby_get_private_value_0(vars->target);
        if (target_vars) {
            gravity_get_up_direction(rocket->position, direction, 1);
            FastVecScale(offset, direction, *(float *)(target_vars + 0x10));
            FastVecAdd(rocket->position, vars->target + 0x10, offset);
        }
    } else if (from_hero == 0) {
        char *lock = HERO->p[0x1450 / 4];
        if (lock != 0 && ((u8 *)lock)[0x20] != 0xFE && ((u8 *)lock)[0x20] != 0xFD)
            vars->target = lock;
        else
            vars->target = SelectBestTargetInCone(rocket->position, e, 0.174532949924469f, 0.349065899848938f, &found, 0, 0, 0, 30.0f, 0.0f, 0.0f, 0, 0);
    } else
        vars->target = fallback_target;
    if (vars->target) {
        gravity_get_up_direction(rocket->position, direction, 1);
        fraction = fast_vec_dist(rocket->position, vars->target + 0x10) * 0.033333335f;
        if (fraction > 1.0f)
            fraction = 1.0f;
        math_apply_axis_rotation_to_quat(vars, vars, direction, -(fraction * 0.43633235f));
        vars->steer_to_aim = 0;
    } else {
        if (aim_from_view) {
            FastVecScale(vars->aim_point, g_cam_follow_matrix, 64.0f);
            FastVecAdd(vars->aim_point, vars->aim_point, g_cam_follow_matrix - 0x230);
        } else {
            FastVecScale(direction, HERO->p[0x2290 / 4] + 0xC0, 64.0f);
            FastVecAdd(vars->aim_point, rocket->position, direction);
        }
        if (g_hero_locked_flag != 0)
            vars->steer_to_aim = 0;
        else {
            if ((HERO->i[0x1500 / 4] == 0 && HERO->i[0x2294 / 4] != 0x1D && HERO->i[0x2294 / 4] != 1)
                || ((*(u16 *)(HERO->p[0x2290 / 4] + 0x34) ^ 1) & 1)) {
                gravity_get_up_direction(rocket->position, direction, 1);
                math_apply_axis_rotation_to_quat(vars, vars, direction, -0.43633235f);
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
        level_init_pending_slot(rocket, slot_data + vars->trail_slot * 0x150);
        if (g_active_tether_object != 0)
            level_append_record_to_table(vars->trail_slot * 0x150 + slot_data, 0x30, 1, 0.0f);
        else {
            level_append_record_to_table(vars->trail_slot * 0x150 + slot_data, 0x30, 2, 0.0f);
            level_append_record_to_table(vars->trail_slot * 0x150 + slot_data, 0x17, 3, 0.0f);
        }
    }
    math_build_axis_angle_quat(direction, rocket->rot_rows, vars->roll);
    vec_rotate_by_quaternion(rocket->rot_rows[1], rocket->rot_rows[1], direction);
    vec_rotate_by_quaternion(rocket->rot_rows[2], rocket->rot_rows[2], direction);
    vars->effect_slot = part_alloc_effect_slot(rocket, 1.0f, 1.0f, 1.0f, 0);
    qcopy(vars->start_position, rocket->position);
    if (g_hero_locked_flag != 0) {
        gravity_get_up_direction(rocket->position, offset, 1);
        fraction = FastVecDot(offset, vars);
        FastVecScale(along_view, offset, fraction);
        FastVecSub(vars, vars, along_view);
    }
    }
    return rocket;
}
