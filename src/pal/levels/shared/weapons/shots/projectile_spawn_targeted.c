/* func_PAL_L00_003AF190, the PAL copy of func_L00_003AB9C0: the same C, where expr 0.016666668f becomes 0.020000001f. */
#include "common.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/moby.h"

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

/* Spawns a targeted projectile: sets its direction basis from the owner or target, its spread, speed and lifetime, and a light slot. */
Moby *projectile_spawn_targeted_pal(Moby *owner, char *pos, Moby *target, char *arg,
                               float scale, float lo, float hi, float unused)
{
    float v[4] __attribute__((aligned(16)));
    float w[4] __attribute__((aligned(16)));
    float tmp[4] __attribute__((aligned(16)));
    Moby *obj = CreateMoby(0x5da);
    SpawnData *data;
    float *basis;
    float speed;
    unsigned char on = 1;

    if (obj) {
        obj->update_dist = 255;
        obj->in_view = on;
        obj->state = 0;
        obj->draw_dist = 255;
        obj->flags |= 0x100;
        data = obj->pvars;

        if ((unsigned)g_projectile_slot_index >= 9)
            g_projectile_slot_index = 0;
        {
            int index = g_projectile_slot_index;
            data->material = index;
            g_projectile_slot_index = (index + 1) % 8;
        }

        speed = (&g_weapon_l00_table[g_targeted_weapon_index])->shot_speed * (0.020000001f);
        qcopy(obj->position, pos);

        if (target) {
            FastVecScale(w, target->rot_rows[2], scale);
            FastVecAdd(v, target->position, w);
        } else {
            /* A plain quadword store, not qzero: reload loads its zero into a register,
             * which moves on the reload registers below, and $zero replaces it after reload. */
            *(VecQuad *)v = 0;
        }

        if (g_hero.item_near_wall == 1) {
            vec_scale_to_length(obj->rot_rows[0], owner->rot_rows[1], -1.0f);
            FastVecScale(obj->rot_rows[1], owner->rot_rows[0], -1.0f);
            qcopy(obj->rot_rows[2], owner->rot_rows[2]);
            basis = obj->rot_rows[0];
        } else if (target) {
            float *direction = obj->rot_rows[0];
            FastVecSub(direction, v, obj->position);
            vec_scale_to_length(direction, direction, 1.0f);
            FastVecCross(obj->rot_rows[1], direction, (((Moby *)g_hero.moby))->rot_rows[2]);
            vec_scale_to_length(obj->rot_rows[1], obj->rot_rows[1], 1.0f);
            FastVecCross(obj->rot_rows[2], obj->rot_rows[1], direction);
            basis = direction;
        } else {
            qcopy(obj->rot_rows[0], (g_hero.facing));
            basis = obj->rot_rows[0];
            if (g_hero.item_mode)
                math_compute_aim_direction(basis, pos, 1.0f, 75.0f, 0.52359885f);
            FastVecCross(obj->rot_rows[1], basis, (g_hero.basis[2]));
            vec_scale_to_length(obj->rot_rows[1], obj->rot_rows[1], 1.0f);
            FastVecCross(obj->rot_rows[2], obj->rot_rows[1], basis);
        }

        obj->rot_rows[0][3] = obj->rot_rows[1][3] = obj->rot_rows[2][3] = 0.0f;
        data->owner = owner;
        data->spread = math_random_float_range(lo, hi);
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
            gravity_get_up_direction(obj->position, w, 1);
            projection = FastVecDot(w, data->basis);
            FastVecScale(tmp, w, projection);
            FastVecSub(data->basis, data->basis, tmp);
        }

        if (target) {
            TargetState *state = moby_get_private_value_0(target);
            if (state) {
                state->flags |= 0x80;
                if (state->kind)
                    data->enabled = 0;
            }
        }

        data->life = FloatToInt(75.0f / speed);

        if (target) {
            FastVecScale(w, target->rot_rows[2], scale);
            FastVecAdd(w, target->position, w);
            data->position[0] = w[0];
            data->position[1] = w[1];
            data->position[2] = w[2];
            data->scale = scale;
        }

        *(VecQuad *)w = *(VecQuad *)(owner->position);
        w[2] = ((float *)pos)[2];

        if (CollLine(w, pos, 0, g_hero.moby, 0)) {
            obj->command = on;
            qcopy(obj->position, g_hero_l00_position);
        }

        moby_transform_offset_to_world(obj, g_projectile_offset_points + (data->material << 6));
        func_002A0F48(obj);
        AddMobyToIndexList(obj, g_homing_moby_index_list, 31);
        obj->scale *= 2.5f;
        data->sound = part_alloc_effect_slot(obj, 0, 1.0f, 1.0f, 1.0f);
    }
    return obj;
}
