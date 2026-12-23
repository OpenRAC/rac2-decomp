#include "common.h"

/* Spawns moby 0x5DA as a projectile fired by owner, aimed at target when there is one. */

typedef struct SpawnObject SpawnObject;

typedef struct {
    float position[3];
    SpawnObject *owner, *target;
    float scale, speed, spread, turn;
    unsigned short life;
    unsigned char enabled, active;
    float phase;
    int material;
    float basis[4], argument[4];
    int sound;
} SpawnData;

struct SpawnObject {
    char pad0[0x10];
    float position[4];
    unsigned char state;
    char pad21[0xB];
    float radius;
    unsigned char alpha, mode;
    unsigned short group, flags;
    char pad36[0x32];
    SpawnData *data;
    char pad6c[0x50];
    unsigned char blocked;
    char padbd[3];
    float forward[4], right[4], up[4];
};

typedef struct {
    unsigned char pad[0xB], kind;
    unsigned char gap[0x12];
    unsigned short flags;
} TargetState;

typedef struct {
    char pad[0x50];
    float speed;
    char tail[0x8C];
} Material;

typedef struct {
    char pad0[0x750];
    float up[4], forward[4];
    char pad770[0xD90];
    int aiming;
    char pad1504[0xD8C];
    SpawnObject *target;
    char pad2294[0x258];
    short mode;
} HeroState;

typedef int Quad __attribute__((mode(TI)));

extern SpawnObject *CreateMoby(int);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern void math_compute_aim_direction(void *, void *, float, float, float);
extern float math_random_float_range(float, float), math_random_signed_float_range(float, float), math_random_angle(void);
extern void cam_compute_view_direction(void *, void *, int);
extern TargetState *moby_get_private_value_0(void *);
extern int FloatToInt(float);
extern int CollLine(void *, void *, int, void *, int);
extern void moby_transform_offset_to_world(void *, void *);
extern void func_002A0F48(void *), AddMobyToIndexList(void *, void *, int);
extern int part_alloc_effect_slot(void *, int, float, float, float);

extern Material g_weapon_l00_table[];
extern int g_projectile_slot_index __attribute__((sda));
extern unsigned char g_targeted_weapon_index NOT_SDA;
extern int g_hero_locked_flag[] __attribute__((sda));
extern char g_hero_l00_position[], g_projectile_offset_points[], g_homing_moby_index_list[] __attribute__((sda));
extern HeroState g_hero_state;

/* Spawns moby 0x5DA as a projectile fired by `owner` from `pos`. It heads for a point
   `aim_height` times the target's up vector above `target`, or along the hero's forward
   direction when there is no target. `spread_min` and `spread_max` bound a random spread, which
   is zeroed when there is a target. Returns the moby, or 0. */
SpawnObject *projectile_spawn_targeted(SpawnObject *owner, char *pos, SpawnObject *target, char *arg,
                               float aim_height, float spread_min, float spread_max, float unused)
{
    float aim_point[4] __attribute__((aligned(16)));
    float w[4] __attribute__((aligned(16)));
    float tmp[4] __attribute__((aligned(16)));
    SpawnObject *projectile = CreateMoby(0x5da);
    SpawnData *data;
    float *basis;
    float speed;
    unsigned char on = 1;

    if (projectile) {
        projectile->alpha = 255;
        projectile->mode = on;
        projectile->state = 0;
        projectile->group = 255;
        projectile->flags |= 0x100;
        data = projectile->data;

        if ((unsigned)g_projectile_slot_index >= 9)
            g_projectile_slot_index = 0;
        {
            int index = g_projectile_slot_index;
            data->material = index;
            g_projectile_slot_index = (index + 1) % 8;
        }

        speed = ((Material *)(g_targeted_weapon_index * 0xE0 + (char *)g_weapon_l00_table))->speed * (1.0f / 60.0f);
        qcopy(projectile->position, pos);

        if (target) {
            FastVecScale(w, target->up, aim_height);
            FastVecAdd(aim_point, target->position, w);
        } else {
            /* A plain quadword store, not qzero: reload loads its zero into a register,
             * which moves on the reload registers below, and $zero replaces it after reload. */
            *(Quad *)aim_point = 0;
        }

        if (g_hero_state.mode == 1) {
            vec_scale_to_length(projectile->forward, owner->right, -1.0f);
            FastVecScale(projectile->right, owner->forward, -1.0f);
            qcopy(projectile->up, owner->up);
            basis = projectile->forward;
        } else if (target) {
            float *direction = projectile->forward;
            FastVecSub(direction, aim_point, projectile->position);
            vec_scale_to_length(direction, direction, 1.0f);
            FastVecCross(projectile->right, direction, g_hero_state.target->up);
            vec_scale_to_length(projectile->right, projectile->right, 1.0f);
            FastVecCross(projectile->up, projectile->right, direction);
            basis = direction;
        } else {
            qcopy(projectile->forward, g_hero_state.forward);
            basis = projectile->forward;
            if (g_hero_state.aiming)
                math_compute_aim_direction(basis, pos, 1.0f, 75.0f, 0.52359885f);
            FastVecCross(projectile->right, basis, g_hero_state.up);
            vec_scale_to_length(projectile->right, projectile->right, 1.0f);
            FastVecCross(projectile->up, projectile->right, basis);
        }

        projectile->forward[3] = projectile->right[3] = projectile->up[3] = 0.0f;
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
            cam_compute_view_direction(projectile->position, w, 1);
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
            FastVecScale(w, target->up, aim_height);
            FastVecAdd(w, target->position, w);
            data->position[0] = w[0];
            data->position[1] = w[1];
            data->position[2] = w[2];
            data->scale = aim_height;
        }

        *(Quad *)w = *(Quad *)(owner->position);
        w[2] = ((float *)pos)[2];

        if (CollLine(w, pos, 0, g_hero_state.target, 0)) {
            projectile->blocked = on;
            qcopy(projectile->position, g_hero_l00_position);
        }

        moby_transform_offset_to_world(projectile, g_projectile_offset_points + (data->material << 6));
        func_002A0F48(projectile);
        AddMobyToIndexList(projectile, g_homing_moby_index_list, 31);
        projectile->radius *= 2.5f;
        data->sound = part_alloc_effect_slot(projectile, 0, 1.0f, 1.0f, 1.0f);
    }
    return projectile;
}
