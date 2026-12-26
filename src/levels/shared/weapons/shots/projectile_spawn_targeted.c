#include "common.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* Spawns moby 0x5DA as a projectile fired by owner, aimed at target when there is one. */

typedef Moby SpawnObject;

typedef struct {
    float position[3];
    Moby *owner, *target;
    float scale, speed, spread, turn;
    unsigned short life;
    unsigned char enabled, active;
    float phase;
    int material;
    float basis[4], argument[4];
    int sound;
} SpawnData;


typedef struct {
    unsigned char pad[0xB], kind;
    unsigned char gap[0x12];
    unsigned short flags;
} TargetState;




extern Moby *CreateMoby(int);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern void math_compute_aim_direction(void *, void *, float, float, float);
extern float math_random_float_range(float, float), math_random_signed_float_range(float, float), math_random_angle(void);
extern void gravity_get_up_direction(void *, void *, int);
extern TargetState *moby_get_private_value_0(void *);
extern int FloatToInt(float);
extern int CollLine(void *, void *, int, void *, int);
extern void moby_transform_offset_to_world(void *, void *);
extern void func_002A0F48(void *), AddMobyToIndexList(void *, void *, int);
extern int part_alloc_effect_slot(void *, int, float, float, float);

extern WeaponRow g_weapon_l00_table[];
extern int g_projectile_slot_index __attribute__((sda));
extern unsigned char g_targeted_weapon_index NOT_SDA;
extern int g_hero_locked_flag[] __attribute__((sda));
extern char g_hero_l00_position[], g_projectile_offset_points[], g_homing_moby_index_list[] __attribute__((sda));

/* Spawns moby 0x5DA as a projectile fired by `owner` from `pos`. It heads for a point
   `aim_height` times the target's up vector above `target`, or along the hero's forward
   direction when there is no target. `spread_min` and `spread_max` bound a random spread, which
   is zeroed when there is a target. Returns the moby, or 0. */
Moby *projectile_spawn_targeted(Moby *owner, char *pos, Moby *target, char *arg,
                               float aim_height, float spread_min, float spread_max, float unused)
{
    float aim_point[4] __attribute__((aligned(16)));
    float w[4] __attribute__((aligned(16)));
    float tmp[4] __attribute__((aligned(16)));
    Moby *projectile = CreateMoby(0x5da);
    SpawnData *data;
    float *basis;
    float speed;
    unsigned char on = 1;

    if (projectile) {
        projectile->update_dist = 255;
        projectile->in_view = on;
        projectile->state = 0;
        projectile->draw_dist = 255;
        projectile->flags |= 0x100;
        data = projectile->pvars;

        if ((unsigned)g_projectile_slot_index >= 9)
            g_projectile_slot_index = 0;
        {
            int index = g_projectile_slot_index;
            data->material = index;
            g_projectile_slot_index = (index + 1) % 8;
        }

        speed = (&g_weapon_l00_table[g_targeted_weapon_index])->shot_speed * (1.0f / 60.0f);
        qcopy(projectile->position, pos);

        if (target) {
            FastVecScale(w, target->rot_rows[2], aim_height);
            FastVecAdd(aim_point, target->position, w);
        } else {
            /* A plain quadword store, not qzero: reload loads its zero into a register,
             * which moves on the reload registers below, and $zero replaces it after reload. */
            *(VecQuad *)aim_point = 0;
        }

        if (g_hero.item_near_wall == 1) {
            vec_scale_to_length(projectile->rot_rows[0], owner->rot_rows[1], -1.0f);
            FastVecScale(projectile->rot_rows[1], owner->rot_rows[0], -1.0f);
            qcopy(projectile->rot_rows[2], owner->rot_rows[2]);
            basis = projectile->rot_rows[0];
        } else if (target) {
            float *direction = projectile->rot_rows[0];
            FastVecSub(direction, aim_point, projectile->position);
            vec_scale_to_length(direction, direction, 1.0f);
            FastVecCross(projectile->rot_rows[1], direction, ((Moby *)g_hero.moby)->rot_rows[2]);
            vec_scale_to_length(projectile->rot_rows[1], projectile->rot_rows[1], 1.0f);
            FastVecCross(projectile->rot_rows[2], projectile->rot_rows[1], direction);
            basis = direction;
        } else {
            qcopy(projectile->rot_rows[0], g_hero.facing);
            basis = projectile->rot_rows[0];
            if (g_hero.item_mode)
                math_compute_aim_direction(basis, pos, 1.0f, 75.0f, 0.52359885f);
            FastVecCross(projectile->rot_rows[1], basis, g_hero.basis[2]);
            vec_scale_to_length(projectile->rot_rows[1], projectile->rot_rows[1], 1.0f);
            FastVecCross(projectile->rot_rows[2], projectile->rot_rows[1], basis);
        }

        projectile->rot_rows[0][3] = projectile->rot_rows[1][3] = projectile->rot_rows[2][3] = 0.0f;
        data->owner = owner;
        data->spread = math_random_float_range(spread_min, spread_max);
        if (target)
            data->spread = 0;
        data->turn = math_random_signed_float_range(6.0f, 10.0f);
        data->speed = speed;
        data->phase = math_random_angle();
        data->enabled = on;
        data->target = target;
        data->active = on;
        qcopy(data->basis, basis);
        qcopy(data->argument, arg);

        if (g_hero_locked_flag[0]) {
            float projection;
            gravity_get_up_direction(projectile->position, w, 1);
            projection = FastVecDot(w, data->basis);
            FastVecScale(tmp, w, projection);
            FastVecSub(data->basis, data->basis, tmp);
        }

        if (target) {
            TargetState *target_vars = moby_get_private_value_0(target);
            if (target_vars) {
                target_vars->flags |= 0x80;
                if (target_vars->kind)
                    data->enabled = 0;
            }
        }

        data->life = FloatToInt(75.0f / speed);

        if (target) {
            FastVecScale(w, target->rot_rows[2], aim_height);
            FastVecAdd(w, target->position, w);
            data->position[0] = w[0];
            data->position[1] = w[1];
            data->position[2] = w[2];
            data->scale = aim_height;
        }

        *(VecQuad *)w = *(VecQuad *)(owner->position);
        w[2] = ((float *)pos)[2];

        if (CollLine(w, pos, 0, g_hero.moby, 0)) {
            projectile->command = on;
            qcopy(projectile->position, g_hero_l00_position);
        }

        moby_transform_offset_to_world(projectile, g_projectile_offset_points + (data->material << 6));
        func_002A0F48(projectile);
        AddMobyToIndexList(projectile, g_homing_moby_index_list, 31);
        projectile->scale *= 2.5f;
        data->sound = part_alloc_effect_slot(projectile, 0, 1.0f, 1.0f, 1.0f);
    }
    return projectile;
}
