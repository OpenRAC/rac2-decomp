#include "common.h"
#include "units.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/audio.h"

/* The steering and collision constants are read through $gp. */

typedef struct ProjectileData ProjectileData;

typedef struct ProjectileObject {
    u8 pad0[0x10];
    VecQuad position;
    u8 pad20[0xc];
    f32 scale;
    u8 pad30;
    u8 targetable;
    u16 pad32;
    u16 flags;
    u8 pad36[0x32];
    ProjectileData *data;
    u8 pad6c[0x50];
    u8 draw;
    u8 padbd[3];
    VecQuad basis[3];
} ProjectileObject;

struct ProjectileData {
    u8 pad0[0x10];
    ProjectileObject *owner;
    s32 timer;
    ProjectileObject *target;
    f32 turn;
    s32 age;
    s32 color;
    s32 mode;
    s32 player;
    VecQuad direction;
};

extern void DeleteMoby(void *);
extern void SpawnExplosionEffects(void *, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern int coll_process_hit(void *, s32, void *, void *, f32);
extern f32 g_homing_projectile_quat_scale __attribute__((sda));
extern f32 g_homing_projectile_aim_offset_scale __attribute__((sda));
extern f32 g_homing_projectile_turn_param_a __attribute__((sda));
extern f32 g_homing_projectile_turn_param_b __attribute__((sda));
extern f32 g_homing_projectile_target_close_range __attribute__((sda));
extern f32 g_homing_projectile_player_close_range __attribute__((sda));
extern f32 g_homing_projectile_damage __attribute__((sda));
extern u8 g_homing_projectile_effect_params[] __attribute__((sda));
extern struct { u8 pad[0x18]; void *object; s32 count; VecQuad position; } g_homing_projectile_coll_result;

/* Steers a projectile toward its target, emits its trail, moves it and tests the
 * swept path. A collision starts its impact effects; expiry or negative world
 * coordinates remove the projectile.
 */
void homing_projectile_update_l22(ProjectileObject *obj)
{
    struct {
        VecQuad offset, velocity, matrix[3], rotation, turn, previous, position;
        union {
            struct { VecQuad step, extra; } vectors;
            struct {
                ProjectileObject *owner;
                s32 flags;
                u8 kind, mode;
                u16 objectClass;
                f32 radius;
                s32 enabled;
            } hit;
        } collision;
    } local;
    ProjectileData *data = obj->data;
    VecQuad *basis = obj->basis;
    f32 scale, size;
    s32 color;
    obj->flags &= 0xffbe;
    gravity_get_up_direction(&obj->position, &local.offset, 0);
    ApproachValue(&data->turn, PER_SEC(140), PER_SEC_SQ(200));
    vec_scale_to_length(&local.velocity, basis, data->turn);
    vec_scale_to_length(&local.turn, &local.offset, 1.0f);
    FastVecCross(&local.rotation, &obj->basis[2], &local.turn);
    FastVecScale(&local.rotation, &local.rotation, g_homing_projectile_quat_scale * 0.5f);
    scale = FastVecLength(&local.rotation);
    ((f32 *)&local.rotation)[3] = -square_root(1.0f - scale * scale);
    quaternion_to_rotation_basis(&local.rotation, local.matrix);
    multiply_matrix3x3(basis, local.matrix, basis);
    if (data->target) {
        if (data->mode) {
            FastVecScale(&local.collision.vectors.step, &data->target->basis[2], g_homing_projectile_aim_offset_scale);
            FastVecAdd(&local.position, &data->target->position, &local.collision.vectors.step);
            vec_turn_toward_target(&obj->position, basis, &local.position, &data->age, &local.offset, &local.previous,
                g_homing_projectile_turn_param_a, g_homing_projectile_turn_param_b, 0.0f, g_homing_projectile_target_close_range);
            vec_scale_to_length(basis, basis, 1.0f);
            FastVecScale(&local.velocity, basis, data->turn);
        } else if (data->player) {
            if (data->timer < 145) {
                FastVecSub(&local.previous, &obj->position, &data->target->position);
                if (FastVecDot(&local.previous, &local.velocity) < 0.0f) {
                    FastVecScale(&local.collision.vectors.extra, &data->target->basis[2], g_homing_projectile_aim_offset_scale);
                    FastVecAdd(&local.collision.vectors.step, &data->target->position, &local.collision.vectors.extra);
                    vec_turn_toward_target(&obj->position, basis, &local.collision.vectors.step, &data->age, &local.offset, &local.position,
                        g_homing_projectile_turn_param_a, g_homing_projectile_turn_param_b, 0.0f, g_homing_projectile_player_close_range);
                    vec_scale_to_length(basis, basis, 1.0f);
                    FastVecScale(&local.velocity, basis, data->turn);
                }
            }
        } else {
            FastVecScale(&local.velocity, &data->direction, data->turn);
            vec_scale_to_length(&local.previous, &local.velocity, 1.0f);
            qcopy(basis, &local.previous);
        }
    }
    qcopy(&local.position, &obj->position);
    FastVecScale(&local.collision.vectors.step, &local.velocity, 0.7f);
    size = math_random_float_range(0.1f, 0.3f);
    color = math_random_int_below(255);
    vec_random_direction(&local.previous, 0.0f, 0.1f);
    FastVecAdd(&local.previous, &local.previous, &local.position);
    part_spawn_gravity_fade(&local.previous, g_homing_projectile_effect_params, 15, 0x808080, color, 32, 0,
        size * 210000.0f, size * 42000.0f, 0.0f, 0);
    FastVecAdd(&local.position, &local.position, &local.collision.vectors.step);
    qcopy(&local.previous, &obj->position);
    FastVecAdd(&obj->position, &obj->position, &local.velocity);
    if (((f32 *)&obj->position)[0] < 0.0f || ((f32 *)&obj->position)[1] < 0.0f
        || ((f32 *)&obj->position)[2] < 0.0f) {
        DeleteMoby(obj);
        return;
    }
    {
        local.collision.hit.owner = obj;
        local.collision.hit.flags = 0x8b0003;
        local.collision.hit.radius = g_homing_projectile_damage;
        local.collision.hit.enabled = 1;
        qcopy(&local.position, &local.velocity);
        vec_scale_to_length(&local.position, &local.position, 1.0f);
        ((f32 *)&local.position)[3] = HIT_PUSH_MARK;
        local.collision.hit.kind = 3;
        local.collision.hit.mode = 3;
        local.collision.hit.objectClass = *(u16 *)((u8 *)obj + 0xaa);
        if (!obj->draw && CollLine(&local.previous, &obj->position, 0, data->owner, &local.position)) {
            if (g_homing_projectile_coll_result.object) {
                if (g_homing_projectile_coll_result.object != *(void **)((u8 *)obj + 0xb8)) {
                    obj->draw = 2;
                    qcopy(&obj->position, &g_homing_projectile_coll_result.position);
                }
            } else if (g_homing_projectile_coll_result.count > 0) {
                obj->draw = 1;
                qcopy(&obj->position, &g_homing_projectile_coll_result.position);
            }
            PlayMobySound(0, 0, obj);
        } else if (fast_dec_word_timer(&data->timer)) {
            DeleteMoby(obj);
            return;
        }
    }
    if (obj->draw) {
        SpawnExplosionEffects(obj, g_homing_projectile_effect_params, 0, 2, 1, 4, -1, 0, 0, -1, 0, 0x810001,
            0.0f, 0.0f, 1.5f, 1.0f, 9.0f, 1.0f, 15.0f);
        coll_process_hit(&obj->position, 0, data->owner, &local.position, 2.0f);
        DeleteMoby(obj);
    }
}
