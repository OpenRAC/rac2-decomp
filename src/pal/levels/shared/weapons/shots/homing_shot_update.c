#include "names.h"
/* func_PAL_L00_003AF690, the PAL copy of func_L00_003ABEC0: the same C, where rename func_L00_003ACA60 becomes func_PAL_L00_003B0230; rename func_0032D758 becomes func_PAL_0032F0B8; rename func_0032DA58 becomes func_PAL_0032F3B8; rename func_L00_003AC8E8 becomes func_PAL_L00_003B00B8. */
/* func_PAL_L00_003AF690 (retail begins at 0x003ABEC8 in level 00; the catalogue keeps the old name).
   Own unit, `-O2 -G0 -ffunction-sections -g`: -g gives the nop pair before each div.s, and
   D_L00_001B1FB0 uses the `.sdata` macro form so its `la` stays out of the bounds checks' slots.
   The out-of-arena test carries its own copy of the explosion code; jump2's cross-jumping
   later points those branches at the copy after the bounce block, so at sched2 the bounce
   join and the explosion are one block (retail's mov.s-first join and beqz slot). */

#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/collision.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"

/* The private data of the object, as far as this file uses it. */
typedef struct HomingShot2Vars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ void *unk_0C;
    /* 0x10 */ void *target;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x8];
    /* 0x24 */ s16 timer;
    /* 0x26 */ u8 unk_26;
    /* 0x27 */ u8 unk_27;
    /* 0x28 */ u8 pad_28[0x4];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ f32 unk_40[4];
    /* 0x50 */ s32 unk_50;
} HomingShot2Vars;

typedef float Vector[4] __attribute__((aligned(16)));
/* What the shot hands the collision test and its target: direction, owner and damage. */
typedef struct {
    Vector direction;
    char *owner;
    int flags;
    unsigned char kind;
    unsigned char one;
    unsigned short id;
    float damage;
    int count;
    int pad[3];
} ShotInfo;
typedef struct { char pad[4]; unsigned char piercing; char pad5[0x6B]; float damage; char tail[0x6C]; } Material;

extern CollisionHit g_collision_result;
extern Vector g_projectile_offset_points[][4];
extern WeaponRow g_weapon_l00_table[];
extern unsigned short g_homing_moby_index_list[] MACRO_ADDR;
extern char g_camera_l00_position[];
extern u8 g_item_slot_to_record[];
extern int CollLine(void *, void *, int, void *, void *);
/* func_L00_002E6EF8 in most levels; the callee differs in levels 08, 09, 19 and 30. */
extern void ref_L00_003ABEC0_00(void *, void *);
extern int FastDecTimer(void *);
extern float math_fabs(float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern float FastVecDot(void *, void *);
extern void FastVecCross(void *, void *, void *);
extern float FastVecLength(void *);
extern float fast_vec_dist(void *, void *);
extern float vec_distance_xy(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float FastSin(float);
extern float FastArcSin(float);
extern void DeleteMoby(void *);
extern float coll_probe_ground_height_below(void *, int, float);
extern void QueueMobyImpact(void *, void *);
extern char *moby_get_private_value_0(char *);
extern void math_build_axis_angle_quat(void *, void *, float);
extern void RemoveMobyFromIndexList(void *, unsigned short *);
extern void vec_rotate_by_quaternion(void *, void *, void *);
extern void gravity_get_up_direction(void *, void *, int);
extern int PlayMobySound(int, int, void *);
extern void table_clear_entry_flag(int);
extern void part_steer_effect_direction(int, void *, int);
extern void vec_transform_or_copy(void *, void *);
extern void homing_shot_spawn_explosion_pal(char *, void *, char *);
extern void part_emit_shot_trail_pal(char *, void *);
extern void moby_transform_offset_to_world(char *, void *);
extern void shot_save_trail_transform(void);
extern int StartAttachedEffect_pal(void *, int, int);
extern char *part_spawn_blast_effect_moby_pal(char *, char *, void *, float);

/* A homing shot: follows its target (turning at most as far as its speed allows), records
   its path, tests the step for a hit and explodes on contact, out of the arena or too far
   from the hero. */
void homing_l00_shot_update_pal(Moby *object)
{
    Vector start;
    Vector forward;
    Vector aim;
    Vector step;
    Vector delta;
    Vector lead;
    Vector offset;
    union {
        struct { Vector axis; Vector side; Vector turn; } t;
        ShotInfo shot;
    } u;
    Vector up;
    Vector normal;
    HomingShot2Vars *state;
    Moby *target;
    char *info;
    char *owner;
    int locked;
    float distance, length, angle;
    unsigned char kind;
    CollisionHit *hit;
    int bounce;

    owner = 0;
    state = object->pvars;
    target = state->target;
    qcopy(start, object->position);
    gravity_get_up_direction(object->position, forward, 1);
    if (target != 0) {
        info = moby_get_private_value_0(target);
        kind = target->state;
        if (kind == 0xFE || (kind == 0xFD || (info != 0 && *(float *)info <= 0.0f))) {
            state->target = 0;
            target = 0;
        } else {
            qcopy(aim, target->position);
            if (info != 0) {
                FastVecScale(step, target->rot_rows[2], *(float *)(info + 0x10));
                FastVecAdd(aim, aim, step);
            }
        }
    }
    locked = 0;
    if (target != 0 && state->timer < 0x128 && (signed char)target->state >= 0
        && state->unk_26 != 0) {
        step[0] = state->unk_00;
        step[1] = state->unk_04;
        step[2] = state->unk_08;
        step[3] = 0.0f;
        FastVecSub(delta, aim, step);
        distance = FastVecLength(delta);
        FastVecAdd(lead, aim, state->unk_40);
        FastVecSub(offset, object->position, lead);
        length = FastVecLength(offset);
        if (length != 0.0f && distance != 0.0f) {
            angle = FastVecDot(offset, delta);
            angle = 1.5707964f - FastArcSin(angle / (length * distance));
            FastVecCross(u.t.axis, delta, offset);
            FastVecCross(u.t.side, delta, u.t.axis);
            if (FastVecDot(offset, u.t.side) < 0.0f) {
                angle = -angle;
            }
            length = distance / state->unk_18;
            angle = length * FastSin(angle);
            if (math_fabs(angle) > 100.0f) {
                angle = 0.0f;
            }
            while (angle > 1.0f) {
                angle -= 1.0f;
            }
            while (angle < -1.0f) {
                angle += 1.0f;
            }
            angle = FastArcSin(angle);
            FastVecScale(offset, offset, -1.0f);
            vec_scale_to_length(offset, offset, 1.0f);
            if (math_fabs(angle) > 1e-05f) {
                vec_scale_to_length(u.t.turn, u.t.axis, 1.0f);
                math_build_axis_angle_quat(u.t.turn, u.t.turn, angle);
                vec_rotate_by_quaternion(object->rot_rows, offset, u.t.turn);
                FastVecCross(object->rot_rows[1], object->rot_rows, forward);
                vec_scale_to_length(object->rot_rows[1], object->rot_rows[1], 1.0f);
                FastVecCross(object->rot_rows[2], object->rot_rows[1], object->rot_rows);
                qcopy(state->unk_30, object->rot_rows);
            }
            if (fast_vec_dist(aim, object->position) <= state->unk_18
                && CollLine(object->position, aim, 0x12, g_hero.moby, 0) == 0) {
                locked = 1;
                qcopy(g_collision_result.point.f, aim);
                g_collision_result.surface = -1;
                *(char **)&g_collision_result.moby = target;
            }
        }
    } else {
        part_steer_effect_direction(state->unk_50, state->unk_30, 0);
        qcopy(object->rot_rows, state->unk_30);
        FastVecCross(object->rot_rows[1], object->rot_rows, forward);
        vec_scale_to_length(object->rot_rows[1], object->rot_rows[1], 1.0f);
        FastVecCross(object->rot_rows[2], object->rot_rows[1], object->rot_rows);
    }

    if (target != 0) {
        state->unk_00 = aim[0];
        state->unk_04 = aim[1];
        state->unk_08 = aim[2];
    }
    object->rot_rows[0][3] = object->rot_rows[1][3] = object->rot_rows[2][3] = 0.0f;
    FastVecScale(step, object->rot_rows, state->unk_18);
    FastVecAdd(object->position, object->position, step);
    vec_transform_or_copy(object->position, object->position);
    if (target != 0 && target->oclass == 0xCEA) {
        FastVecSub(delta, aim, object->position);
        if (FastVecDot(delta, object->rot_rows) < 0.0f) {
            state->target = 0;
            target = 0;
            locked = 0;
        }
    }
    if (object->position[0] < 2.0f || object->position[0] > 1021.0f
        || object->position[1] < 2.0f || object->position[1] > 1021.0f
        || object->position[2] < 2.0f || object->position[2] > 1021.0f) {
        RemoveMobyFromIndexList(object, g_homing_moby_index_list);
        table_clear_entry_flag(state->unk_50);
        DeleteMoby(object);
        return;
    }
    moby_transform_offset_to_world(object, delta);
    {
        Vector *trail = g_projectile_offset_points[state->unk_2C];
        int k;

        for (k = 3; k > 0; k--) {
            qcopy(trail[k], trail[k - 1]);
        }
        qcopy(trail[0], delta);
    }
    if (++state->unk_27 >= 4) {
        ref_L00_003ABEC0_00(shot_save_trail_transform, object);
    }
    part_emit_shot_trail_pal(object, start);
    qcopy(lead, object->position);
    FastVecScale(offset, forward, -0.25f);
    FastVecAdd(offset, object->position, offset);
    if (CollLine(lead, offset, 2, 0, 0) != 0) {
        FastVecScale(lead, forward, 0.25f);
        FastVecAdd(object->position, g_collision_result.point.f, lead);
    }
    u.shot.owner = object;
    u.shot.count = 1;
    u.shot.flags = 0x830000;
    {
        Material *material = (Material *)&g_weapon_l00_table[g_item_slot_to_record[ITEM_MINIROCKET_TUBE]].is_weapon;

        u.shot.damage = material->damage;
    }
    qcopy_nc(u.shot.direction, step);
    vec_scale_to_length(u.shot.direction, u.shot.direction, 1.5f);
    u.shot.direction[3] = HIT_PUSH_MARK;
    u.shot.kind = 3;
    u.shot.one = 1;
    u.shot.id = (u16)object->oclass;
    if (locked == 0) {
        if (CollLine(start, object->position, 0, g_hero.moby, &u.shot) == 0) {
            goto checked;
        }
    } else if (target != 0) {
        QueueMobyImpact(target, &u.shot);
    }
    hit = &g_collision_result;
    if ((char *)hit->moby != 0) {
        if ((char *)hit->moby != g_hero.moby) {
            if ((char *)hit->moby != state->unk_0C) {
                object->unk_BC = 2;
                qcopy(object->position, hit->point.f);
                owner = object;
                if (g_weapon_l00_table[g_item_slot_to_record[ITEM_MINIROCKET_TUBE]].level != 0) {
                    StartAttachedEffect_pal((char *)hit->moby, 0x45, (int)object->parent);
                } else {
                    StartAttachedEffect_pal((char *)hit->moby, 0x1B, (int)object->parent);
                }
            }
        }
    } else if (hit->surface > 0) {
        object->unk_BC = 1;
        qcopy(object->position, hit->point.f);
    }
checked:
    if (object->unk_BC == 0) {
        goto far;
    }
    {
        float spin;

        PlayMobySound(0, 0, object);
        bounce = 1;
        gravity_get_up_direction(object->position, up, 1);
        if ((char *)g_collision_result.moby != 0 && g_collision_result.surface <= 0) {
            FastVecSub(normal, g_camera_l00_position, object->position);
            vec_scale_to_length(normal, normal, 1.0f);
        } else {
            vec_scale_to_length(normal, g_collision_result.normal.f, 1.0f);
            if (math_fabs(FastVecDot(normal, up)) >= 0.1f) {
                bounce = 0;
            }
        }
        spin = 0.0f;
        if (bounce) {
            spin = coll_probe_ground_height_below(object->position, 0, 0.5f);
        }
        part_spawn_blast_effect_moby_pal(object, object->position, normal, spin);
        homing_shot_spawn_explosion_pal(object, up, owner);
    }
    RemoveMobyFromIndexList(object, g_homing_moby_index_list);
    table_clear_entry_flag(state->unk_50);
    DeleteMoby(object);
    return;
far:
    if (FastDecTimer((char *)state + 0x24) != 0 || vec_distance_xy(object->position, g_hero.motion.pos) > 75.0f) {
        RemoveMobyFromIndexList(object, g_homing_moby_index_list);
        table_clear_entry_flag(state->unk_50);
        DeleteMoby(object);
    }
}
