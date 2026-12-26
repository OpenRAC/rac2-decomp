#include "common.h"
#include "globals/homing_fallback_target.h"

#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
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
extern void ref_L22_0039D198_31(void *, void *, void *);
extern void ref_L22_0039D198_0(void *, void *, s32);
extern void ref_L22_0039D198_1(void *, f32, f32);
extern void ref_L22_0039D198_2(void *, void *, f32);
extern void ref_L22_0039D198_3(void *, void *, void *);
extern void ref_L22_0039D198_4(void *, void *, f32);
extern f32 ref_L22_0039D198_5(void *);
extern f32 ref_L22_0039D198_6(f32);
extern void ref_L22_0039D198_7(void *, void *);
extern void ref_L22_0039D198_8(void *, void *, void *);
extern void ref_L22_0039D198_9(void *, void *, void *);
extern f32 ref_L22_0039D198_10(void *, void *);
extern void ref_L22_0039D198_11(void *, void *, void *, void *, void *, void *, f32, f32, f32, f32);
extern f32 ref_L22_0039D198_12(f32, f32);
extern s32 ref_L22_0039D198_13(s32);
extern void ref_L22_0039D198_14(void *, f32, f32);
extern void *ref_L22_0039D198_15(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 ref_L22_0039D198_16(void *, void *, s32, void *, void *);
extern s32 ref_L22_0039D198_17(s32, s32, void *);
extern s32 ref_L22_0039D198_18(void *);
extern void ref_L22_0039D198_19(void *);
extern void ref_L22_0039D198_20(void *, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void ref_L22_0039D198_21(void *, s32, void *, void *, f32);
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
    ref_L22_0039D198_0(&obj->position, &local.offset, 0);
    ref_L22_0039D198_1(&data->turn, 2.8000002f, 0.080000006f);
    ref_L22_0039D198_2(&local.velocity, basis, data->turn);
    ref_L22_0039D198_2(&local.turn, &local.offset, 1.0f);
    ref_L22_0039D198_3(&local.rotation, &obj->rot_rows[2], &local.turn);
    ref_L22_0039D198_4(&local.rotation, &local.rotation, g_homing_projectile_quat_scale * 0.5f);
    scale = ref_L22_0039D198_5(&local.rotation);
    ((f32 *)&local.rotation)[3] = -ref_L22_0039D198_6(1.0f - scale * scale);
    ref_L22_0039D198_7(&local.rotation, local.matrix);
    ref_L22_0039D198_8(basis, local.matrix, basis);
    if (data->target) {
        if (data->mode) {
            ref_L22_0039D198_4(&local.collision.vectors.step, &data->target->rot_rows[2], g_homing_projectile_aim_offset_scale);
            ref_L22_0039D198_9(&local.position, &data->target->position, &local.collision.vectors.step);
            ref_L22_0039D198_11(&obj->position, basis, &local.position, &data->age, &local.offset, &local.previous,
                g_homing_projectile_turn_param_a, g_homing_projectile_turn_param_b, 0.0f, g_homing_projectile_target_close_range);
            ref_L22_0039D198_2(basis, basis, 1.0f);
            ref_L22_0039D198_4(&local.velocity, basis, data->turn);
        } else if (data->player) {
            if (data->timer < 121) {
                ref_L22_0039D198_31(&local.previous, &obj->position, &data->target->position);
                if (ref_L22_0039D198_10(&local.previous, &local.velocity) < 0.0f) {
                    ref_L22_0039D198_4(&local.collision.vectors.extra, &data->target->rot_rows[2], g_homing_projectile_aim_offset_scale);
                    ref_L22_0039D198_9(&local.collision.vectors.step, &data->target->position, &local.collision.vectors.extra);
                    ref_L22_0039D198_11(&obj->position, basis, &local.collision.vectors.step, &data->age, &local.offset, &local.position,
                        g_homing_projectile_turn_param_a, g_homing_projectile_turn_param_b, 0.0f, g_homing_projectile_player_close_range);
                    ref_L22_0039D198_2(basis, basis, 1.0f);
                    ref_L22_0039D198_4(&local.velocity, basis, data->turn);
                }
            }
        } else {
            ref_L22_0039D198_4(&local.velocity, &data->direction, data->turn);
            ref_L22_0039D198_2(&local.previous, &local.velocity, 1.0f);
            qcopy(basis, &local.previous);
        }
    }
    qcopy(&local.position, &obj->position);
    ref_L22_0039D198_4(&local.collision.vectors.step, &local.velocity, 0.7f);
    size = ref_L22_0039D198_12(0.1f, 0.3f);
    color = ref_L22_0039D198_13(255);
    ref_L22_0039D198_14(&local.previous, 0.0f, 0.1f);
    ref_L22_0039D198_9(&local.previous, &local.previous, &local.position);
    ref_L22_0039D198_15(&local.previous, g_homing_projectile_effect_params, 12, 0x808080, color, 32, 0,
        size * 210000.0f, size * 42000.0f, 0.0f, 0);
    ref_L22_0039D198_9(&local.position, &local.position, &local.collision.vectors.step);
    qcopy(&local.previous, &obj->position);
    ref_L22_0039D198_9(&obj->position, &obj->position, &local.velocity);
    if (((f32 *)&obj->position)[0] < 0.0f || ((f32 *)&obj->position)[1] < 0.0f
        || ((f32 *)&obj->position)[2] < 0.0f) {
        ref_L22_0039D198_19(obj);
        return;
    }
    {
        local.collision.hit.owner = obj;
        local.collision.hit.flags = 0x8b0003;
        local.collision.hit.radius = g_homing_projectile_damage;
        local.collision.hit.enabled = 1;
        qcopy(&local.position, &local.velocity);
        ref_L22_0039D198_2(&local.position, &local.position, 1.0f);
        ((f32 *)&local.position)[3] = HIT_PUSH_MARK;
        local.collision.hit.kind = 3;
        local.collision.hit.mode = 3;
        local.collision.hit.objectClass = *(u16 *)((u8 *)obj + 0xaa);
        if (!obj->unk_BC && ref_L22_0039D198_16(&local.previous, &obj->position, 0, data->owner, &local.position)) {
            if (g_homing_projectile_coll_result.object) {
                if (g_homing_projectile_coll_result.object != *(void **)((u8 *)obj + 0xb8)) {
                    obj->unk_BC = 2;
                    qcopy(&obj->position, &g_homing_projectile_coll_result.position);
                }
            } else if (g_homing_projectile_coll_result.count > 0) {
                obj->unk_BC = 1;
                qcopy(&obj->position, &g_homing_projectile_coll_result.position);
            }
            ref_L22_0039D198_17(0, 0, obj);
        } else if (ref_L22_0039D198_18(&data->timer)) {
            ref_L22_0039D198_19(obj);
            return;
        }
    }
    if (obj->unk_BC) {
        ref_L22_0039D198_20(obj, g_homing_projectile_effect_params, 0, 2, 1, 4, -1, 0, 0, -1, 0, 0x810001,
            0.0f, 0.0f, 1.5f, 1.0f, 9.0f, 1.0f, 15.0f);
        ref_L22_0039D198_21(&obj->position, 0, data->owner, &local.position, 2.0f);
        ref_L22_0039D198_19(obj);
    }
}

extern u16 g_homing_trail_value __attribute__((sda));
extern HomingFallbackTarget *ref_L22_0039CDC0_0(s32);
extern void ref_L22_0039CDC0_1(void *, void *);
extern void ref_L22_0039CDC0_2(void *, void *, f32);
extern void ref_L22_0039CDC0_3(void *, void *, void *);
extern void ref_L22_0039CDC0_4(void *, void *, void *);
extern void ref_L22_0039CDC0_5(void *, f32);
extern void ref_L22_0039CDC0_6(void *, void *, f32);
extern f32 ref_L22_0039CDC0_7(void *);
extern f32 ref_L22_0039CDC0_8(void *, void *);
extern f32 ref_L22_0039CDC0_9(f32);
extern f32 ref_L22_0039CDC0_10(void *, void *);
extern s32 ref_L22_0039CDC0_11(s32, s32, void *);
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
    VecQuad offset, target_pos, start, direction, facing;
    s32 reject;
    HomingFallbackTarget *obj;
    ProjectileData *data;
    f32 owner_angle, target_angle, distance, dot;

    obj = ref_L22_0039CDC0_0(0x100);
    if (obj) {
        data = obj->unk_068;
        ref_L22_0039CDC0_1(obj, owner);
        obj->scale *= g_homing_projectile_scale;
        obj->flags |= 0x100;
        data->turn = 0.40000004f;
        obj->rot_rows[0] = owner->rot_rows[0];
        obj->rot_rows[1] = owner->rot_rows[1];
        obj->rot_rows[2] = owner->rot_rows[2];
        data->owner = owner;
        qcopy(&obj->position, position);
        {
            HomingFallbackTarget *fallback = g_homing_fallback_target[0];

            data->timer = 125;
            obj->scale += obj->scale;
            data->mode = mode;
            data->player = is_player;
            if (target) {
                data->target = target;
                data->color = 0x890000;
            } else if (fallback) {
                data->target = fallback;
                data->color = 0x890000;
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
            ref_L22_0039CDC0_2(&offset, &data->target->rot_rows[2], 5.0f);
            ref_L22_0039CDC0_3(&offset, &data->target->position, &offset);
            qcopy(&target_pos, &data->target->position);
            ref_L22_0039CDC0_5(&target_pos, 0.0f);
            ref_L22_0039CDC0_4(&data->direction, &offset, &obj->position);
            qcopy(&start, &obj->position);
            ref_L22_0039CDC0_5(&start, 0.0f);
            reject = 0;
            ref_L22_0039CDC0_4(&direction, &target_pos, &start);
            ref_L22_0039CDC0_6(&direction, &direction, 1.0f);
            ref_L22_0039CDC0_6(&data->direction, &data->direction, 1.0f);
            owner_angle = ref_L22_0039CDC0_7(&owner->position);
            target_angle = ref_L22_0039CDC0_7(&data->target->position);
            distance = ref_L22_0039CDC0_8(&target_pos, &start);
            if (distance < 5.0f && ref_L22_0039CDC0_9(owner_angle - target_angle) > 10.0f)
                reject = 1;
            qcopy(&facing, obj->rot_rows);
            dot = ref_L22_0039CDC0_10(&direction, &facing);
            if ((owner == g_hero.moby && !data->target->in_view)
                || dot < g_homing_dot_threshold || distance > 50.0f || reject)
                data->target = 0;
            if (owner == g_hero.moby) {
                if (data->target) {
                    g_hero.giant_clank_aim = &data->direction;
                } else if (g_hero.state.current == HERO_STATE_GIANT_CLANK_JUMP) {
                    qcopy(&g_homing_projectile_aim, &owner->rot_rows[2]);
                    ref_L22_0039CDC0_2(&g_homing_projectile_aim, &g_homing_projectile_aim, -1.0f);
                    g_hero.giant_clank_aim = &g_homing_projectile_aim;
                    qcopy(&data->direction, &g_homing_projectile_aim);
                    data->mode = 0;
                    data->target = (HomingFallbackTarget *)1;
                    data->player = 0;
                }
            }
        }
        data->age = 0;
        ref_L22_0039CDC0_11(1, 0, obj);
        obj->unk_BC = 0;
        obj->flags |= 0x41;
    }
    return obj;
}
