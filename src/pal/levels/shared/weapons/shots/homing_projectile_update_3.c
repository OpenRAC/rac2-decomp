#include "common.h"
#include "globals/homing_fallback_target.h"

#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/audio.h"
#include "game/moby.h"

#define NO_TARGET_AIM_STATE 0x5B /* HeroState.state in which a shot without a target flies straight (assumed) */
#define AIMS_STRAIGHT ((HomingFallbackTarget *)1) /* ProjectileData.target */
#define SHOT_LIFE 150 /* frames */
#define BLUE_COLOR 0x890000
typedef struct ProjectileData ProjectileData;
struct ProjectileData {
    u8 pad0[0x10];
    HomingFallbackTarget *owner;
    s32 timer;
    HomingFallbackTarget *target;
    f32 turn;
    s32 age;
    s32 color;
    s32 mode;
    s32 player;
    VecQuad direction;
};
extern void SpawnExplosionEffects_pal(void *, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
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
void homing_projectile_update_pal(HomingFallbackTarget *obj)
{
    struct {
        VecQuad offset, velocity, matrix[3], rotation, turn, previous, position;
        union {
            struct { VecQuad step, extra; } vectors;
            struct {
                HomingFallbackTarget *owner;
                s32 flags;
                u8 kind, mode;
                u16 objectClass;
                f32 radius;
                s32 enabled;
            } hit;
        } collision;
    } local;
    ProjectileData *data = obj->unk_068;
    VecQuad *basis = obj->rot_rows;
    f32 scale, size;
    s32 color;
    obj->flags &= 0xffbe;
    gravity_get_up_direction(&obj->position, &local.offset, 0);
    ApproachValue(&data->turn, 2.8000002f, 0.080000006f);
    vec_scale_to_length(&local.velocity, basis, data->turn);
    vec_scale_to_length(&local.turn, &local.offset, 1.0f);
    FastVecCross(&local.rotation, &obj->rot_rows[2], &local.turn);
    FastVecScale(&local.rotation, &local.rotation, g_homing_projectile_quat_scale * 0.5f);
    scale = FastVecLength(&local.rotation);
    ((f32 *)&local.rotation)[3] = -square_root(1.0f - scale * scale);
    quaternion_to_rotation_basis(&local.rotation, local.matrix);
    multiply_matrix3x3(basis, local.matrix, basis);
    if (data->target) {
        if (data->mode) {
            FastVecScale(&local.collision.vectors.step, &data->target->rot_rows[2], g_homing_projectile_aim_offset_scale);
            FastVecAdd(&local.position, &data->target->position, &local.collision.vectors.step);
            vec_turn_toward_target(&obj->position, basis, &local.position, &data->age, &local.offset, &local.previous,
                g_homing_projectile_turn_param_a, g_homing_projectile_turn_param_b, 0.0f, g_homing_projectile_target_close_range);
            vec_scale_to_length(basis, basis, 1.0f);
            FastVecScale(&local.velocity, basis, data->turn);
        } else if (data->player) {
            if (data->timer < 121) {
                FastVecSub(&local.previous, &obj->position, &data->target->position);
                if (FastVecDot(&local.previous, &local.velocity) < 0.0f) {
                    FastVecScale(&local.collision.vectors.extra, &data->target->rot_rows[2], g_homing_projectile_aim_offset_scale);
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
    part_spawn_gravity_fade(&local.previous, g_homing_projectile_effect_params, 12, 0x808080, color, 32, 0,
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
        local.collision.hit.objectClass = *(u16 *)(&obj->unk_6_C[62]);
        if (!obj->unk_BC && CollLine(&local.previous, &obj->position, 0, data->owner, &local.position)) {
            if (g_homing_projectile_coll_result.object) {
                if (g_homing_projectile_coll_result.object != *(void **)(&obj->unk_6_C[76])) {
                    obj->unk_BC = 2;
                    qcopy(&obj->position, &g_homing_projectile_coll_result.position);
                }
            } else if (g_homing_projectile_coll_result.count > 0) {
                obj->unk_BC = 1;
                qcopy(&obj->position, &g_homing_projectile_coll_result.position);
            }
            PlayMobySound(0, 0, obj);
        } else if (fast_dec_word_timer(&data->timer)) {
            DeleteMoby(obj);
            return;
        }
    }
    if (obj->unk_BC) {
        SpawnExplosionEffects_pal(obj, g_homing_projectile_effect_params, 0, 2, 1, 4, -1, 0, 0, -1, 0, 0x810001,
            0.0f, 0.0f, 1.5f, 1.0f, 9.0f, 1.0f, 15.0f);
        coll_process_hit(&obj->position, 0, data->owner, &local.position, 2.0f);
        DeleteMoby(obj);
    }
}

extern f32 g_homing_projectile_scale __attribute__((sda));
extern f32 g_homing_dot_threshold __attribute__((sda));
extern HomingFallbackTarget *g_homing_fallback_target[] __attribute__((sda));
extern VecQuad g_homing_projectile_aim __attribute__((sda));

/* Spawns a class-0x100 moby at `position` with the owner's orientation and a 150-frame
   timer, picks its target (the argument, else the level's fallback), then drops the
   target when it is out of range or behind, and points the hero's aim at the shot. */
HomingFallbackTarget *homing_projectile_spawn_pal(HomingFallbackTarget *owner, VecQuad *position,
                                    HomingFallbackTarget *target, s32 mode, s32 is_player)
{
    VecQuad offset, target_ground, start, direction, facing;
    s32 is_too_steep;
    HomingFallbackTarget *shot;
    ProjectileData *data;
    f32 owner_height, target_height, distance, dot;

    shot = CreateMoby(0x100 /* moby class 256 */);
    if (shot) {
        data = shot->unk_068;
        moby_init_child_from_parent(shot, owner);
        shot->scale *= g_homing_projectile_scale;
        shot->flags |= 0x100;
        data->turn = 0.40000004f;
        shot->rot_rows[0] = owner->rot_rows[0];
        shot->rot_rows[1] = owner->rot_rows[1];
        shot->rot_rows[2] = owner->rot_rows[2];
        data->owner = owner;
        qcopy(&shot->position, position);
        {
            HomingFallbackTarget *fallback = g_homing_fallback_target[0];

            data->timer = 125;
            shot->scale += shot->scale;
            data->mode = mode;
            data->player = is_player;
            if (target) {
                data->target = target;
                data->color = BLUE_COLOR;
            } else if (fallback) {
                data->target = fallback;
                data->color = BLUE_COLOR;
            } else {
                data->target = 0;
                data->color = 0x890000;
                data->player = 0;
                data->mode = 0;
            }
        }
        if (owner == g_hero.moby)
            data->player = 1;
        if (!data->mode && data->target) {
            /* It flies to a point 5 above the target. */
            FastVecScale(&offset, &data->target->rot_rows[2], 5.0f);
            FastVecAdd(&offset, &data->target->position, &offset);
            qcopy(&target_ground, &data->target->position);
            arena_push_point_out(&target_ground, 0.0f);
            FastVecSub(&data->direction, &offset, &shot->position);
            qcopy(&start, &shot->position);
            arena_push_point_out(&start, 0.0f);
            is_too_steep = 0;
            FastVecSub(&direction, &target_ground, &start);
            vec_scale_to_length(&direction, &direction, 1.0f);
            vec_scale_to_length(&data->direction, &data->direction, 1.0f);
            owner_height = gravity_get_center_distance(&owner->position);
            target_height = gravity_get_center_distance(&data->target->position);
            distance = fast_vec_dist(&target_ground, &start);
            if (distance < 5.0f && math_fabs(owner_height - target_height) > 10.0f)
                is_too_steep = 1;
            qcopy(&facing, shot->rot_rows);
            dot = FastVecDot(&direction, &facing);
            if ((owner == g_hero.moby && !data->target->in_view)
                || dot < g_homing_dot_threshold || distance > 50.0f || is_too_steep)
                data->target = 0;
            if (owner == g_hero.moby) {
                if (data->target) {
                    g_hero.giant_clank_aim = &data->direction;
                } else if (g_hero.state.current == NO_TARGET_AIM_STATE) {
                    /* Straight down, seen from the owner. */
                    qcopy(&g_homing_projectile_aim, &owner->rot_rows[2]);
                    FastVecScale(&g_homing_projectile_aim, &g_homing_projectile_aim, -1.0f);
                    g_hero.giant_clank_aim = &g_homing_projectile_aim;
                    qcopy(&data->direction, &g_homing_projectile_aim);
                    data->mode = 0;
                    data->target = (HomingFallbackTarget *)1;
                    data->player = 0;
                }
            }
        }
        data->age = 0;
        PlayMobySound(1, 0, shot);
        shot->unk_BC = 0;
        shot->flags |= 0x41;
    }
    return shot;
}
