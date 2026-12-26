#include "common.h"
#include "structs/world_quad.h"
#include "pvars/joba_turret_enemy.h"
#include "pvars/shot.h"
#include "structs/moby.h"
#include "pvars/security_robot.h"
#include "pvars/smasher_robot.h"
#include "structs/vector.h"
#include "include_asm.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaSmasherRobotVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x8];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x21];
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ s16 unk_52;
    /* 0x54 */ u8 unk_54;
    /* 0x55 */ u8 unk_55;
    /* 0x56 */ u8 unk_56;
    /* 0x57 */ u8 pad_57[0x13];
    /* 0x6A */ u8 unk_6A;
    /* 0x6B */ u8 pad_6B[0x1D];
    /* 0x88 */ s16 unk_88;
    /* 0x8A */ u8 pad_8A[0x176];
    /* 0x200 */ s32 unk_200;
    /* 0x204 */ u8 pad_204[0x2C6];
    /* 0x4CA */ s16 unk_4CA;
    /* 0x4CC */ u8 pad_4CC[0x4];
    /* 0x4D0 */ s16 mode;
    /* 0x4D2 */ s16 active;
} JobaSmasherRobotVars;

extern float math_random_float_range(float a, float b);
extern float math_random_angle(void);
extern void *part_spawn_ground_effect(void *, unsigned int, int, unsigned int, int, char *, float, float, float, int);
extern char g_identity_l11_matrix[] __attribute__((sda));

extern void moby_set_controller_speed_limits(char *, float, float, float, float);
extern void anim_start_blended(char *, int, int, int);
extern void moby_set_state(char *, int, int);
extern void func_002A05A8(char *);
extern void set_moby_color(char *, int, int, int);
extern int part_spawn_damage_debris(char *, char *, char *);
extern int moby_spawn_linked(char *, int, float, float);

extern void get_moby_color(char *, int *, int *, int *);

extern void func_00282D30_2(char *dst, char *src, float scale);

extern void func_32C9E0();
extern void func_32C700();
extern void func_324560(char *a0);
extern void arena_add_waiting_fighter(s32 a0, int a1);
extern void func_323688(char *a0, char *a1);
extern void FastMemSet(char *a0, int a1, int a2);
extern void security_robot_destroy_held_item(char *self, VecQuad *pos);
extern char *func_3224B0(int a0);
extern void func_324F00(char *a0);
extern void func_3362A8(char *a0, s32 a1, int a2, int a3);
extern void func_300180(void *a0);
extern void gfx_draw_two_layer_glow_sprite(char *a0, char *a1, float a2, int a3, int a4, int a5);
extern void func_338398(char *a0, char *a1, float a2, int a3, int a4);
extern void func_32E480(char *a0, char *a1, float f12, float f13, float f14,
                        int a2, int a3, int a4, int a5);
extern void func_2FD7E8(void *a0, int a1, void *a2, void *a3, int a4, int a5,
                        int a6, int a7, float f12);
extern void func_32EB98(void *a0, void *a1);
extern s32 func_441868(s32 a0, s32 a1);
extern s32 func_33C800(char *a0, s32 a1, s32 a2, s32 a3, float f12, float f13);

/* func_L11_004465F8 is defined in L11_004465F8-g32.c. */

/* func_L11_00446C78 is defined in L11_00446C78-g16.c. */

/* func_L11_00446EB8 is defined in L11_004465F8-loop-g8.c. */

/* func_L11_004471A8 is defined in L11_004465F8-g8.c. */

/* func_L11_004475A0 is defined in L11_004475A0-g8.c. */

/* func_L11_004484A8 is defined in L11_004465F8-g8.c. */

/* Finishes the robot's frame: lets go of its held item, counts up the state timer and refreshes its shadow and light effects. */
void security_robot_finish_frame(Moby *object)
{
    SecurityRobotVars *state = object->pvars;

    func_300180(&state->timer_364);
    if (state->child != 0) {
        func_3362A8(object, state->child, 2, 0);
        *(u16 *)((char *)(long)state->child + 0x34) &= 0xFFFD;
    }
    if (object->state_time < 0xFFFF)
        object->state_time = object->state_time + 1;
    func_338398(object, &state->joint4_turn, 3.5f, 4, 1);
    func_32E480(object, object->position, 1.5f, 1.0f, 1.0f, 0x4000000, 0, 1, 0);
}

/* Makes the robot stand still, using the idle pose that matches whether it holds an item. */
void security_robot_play_idle(Moby *object)
{
    if (((SecurityRobotVars *)object->pvars)->child != 0) {
        func_32C9E0(object, 4, 2);
        if (object->next_seq != 0)
            func_32C700(object, 0, 0, 0xA);
    } else {
        func_32C9E0(object, 5, 2);
        if (object->next_seq != 1)
            func_32C700(object, 1, 0, 0xA);
    }
}

/* func_L11_00448AA8 is in L11_00448AA8.c. */

/* Tells whether the robot holds an item and is in one of its attack or throw states. */
s32 security_robot_is_holding_item_attacking(Moby *object)
{
    s32 result = 0;
    u8 state_byte;

    if (((SecurityRobotVars *)object->pvars)->child != 0) {
        state_byte = object->state;
        if (state_byte == 0xF || state_byte == 4 || object->behavior == 4 || state_byte == 0xE)
            result = 1;
    }
    return result;
}

/* The id lists: halfwords whose low 15 bits index the 256-byte records of D_L11_001B359C, the
   last one with its sign bit set; a walk stops when the object's group byte (+0x21) is 0xFF or
   above the limit at D_L11_001B35B8. The records' base is read bare (`lui`/`lw` in one register:
   `sda` in this -G0 unit), the limit is a $gp word. */
extern u16 *g_group_id_lists[];
extern u8 *g_moby_l11_table __attribute__((sda));
extern s32 g_tribe_group_limit[] __attribute__((sda));
extern f32 vec_distance_xy(u8 *, u8 *);
extern s32 arena_consume_waiting_fighter(u8 *, s32);
/* Runs what the id in its second argument names on the object and returns a value the caller
   keeps; the arguments are read in this order (object, id, two floats, two ints). */
extern s32 weapon_select_aim_target(u8 *, s32, f32, f32, s32, s32);

/* The pairing step of a kind-0xD98 object (state block at +0x68: partner +0x350, phase +0x366,
   the halfword at +0x36A). Below state 4 it forgets its partner and its phase. In phase 1 it
   runs func_002B3BA8 (result to +0x36A) and takes its partner from +0x220; from any other phase
   it enters phase 1 (and does the same) when func_L11_00441868 grants a counter of its kind from
   the owner at +0xB8. In phase 2 with a partner it stays paired (+0x36A of both set to 2) while
   the partner is alive (state byte not 0xFE or 0xFD, byte +0x95 above 1), is in the same phase
   and points back at it; otherwise it drops the partner and goes back to phase 0. Without a
   partner it walks the id list of its group for the nearest other kind-0xD98 object (state byte
   3 or more, not 0xFE or 0xFD, phase 0) closer than 1000.0 and pairs with it: partner pointers,
   phase 2 and +0x36A = 2 on both sides. The state block of the partner being checked and that
   of the object chosen are two variables (one per role), and the group byte goes through a
   halfword local so that each loop test loads it once. */
void security_robot_update_pairing(Moby *self)
{
    SecurityRobotVars *state = self->pvars;
    u16 *id_ptr;
    Moby *entry;
    Moby *best;
    Moby *partner;
    u8 *partner_state;
    u8 *best_state;
    f32 best_distance;
    u16 group;

    if (self->state < 4) {
        state->partner = 0;
    } else {
        if (state->alert_kind == 1) {
            state->shots_left =
                weapon_select_aim_target(self, state->aim_target, 100.0f, 100.0f, 0, 0);
            state->partner = (void *)state->aim.moby;
            return;
        } else if (arena_consume_waiting_fighter(self->parent, self->oclass)) {
            state->alert_kind = 1;
            state->shots_left =
                weapon_select_aim_target(self, state->aim_target, 100.0f, 100.0f, 0, 0);
            state->partner = (void *)state->aim.moby;
            return;
        }
        if (state->alert_kind == 2 && state->partner != 0) {
            partner = state->partner;
            partner_state = partner->pvars;
            if (partner->state != MOBY_FREE) {
                if (partner->state != MOBY_DELETED) {
                    if (partner->behavior != 0) {
                        if (partner->behavior != 1) {
                            if (*(s16 *)(partner_state + 0x366) == state->alert_kind) {
                                if (*(u8 **)(partner_state + 0x350) == self) {
                                    state->shots_left = 2;
                                    *(s16 *)(partner_state + 0x36A) = 2;
                                    return;
                                }
                            }
                        }
                    }
                }
            }
            state->partner = 0;
            state->alert_kind = 0;
            return;
        }
        best = 0;
        best_distance = 1000.0f;
        for (id_ptr = g_group_id_lists[self->group];
             (group = self->group) != 0xFF && group <= g_tribe_group_limit[0] && id_ptr != 0 &&
             ((id_ptr != 0 && (s16)id_ptr[-1] >= 0) || id_ptr == g_group_id_lists[group]);
             id_ptr++) {
            entry = g_moby_l11_table + ((*id_ptr & 0x7FFF) << 8);
            if (entry == 0)
                break;
            if (entry->state != MOBY_FREE) {
                if (entry->state != MOBY_DELETED) {
                    if (entry != self && entry->state >= 3 && entry->oclass == 0xD98 /* moby class 3480 */ &&
                        *(s16 *)(entry->pvars + 0x366) == 0) {
                        if (vec_distance_xy(self->position, entry->position) < best_distance) {
                            best = entry;
                            best_distance = vec_distance_xy(self->position, entry->position);
                        }
                    }
                }
            }
        }
        if (best != 0) {
            state->partner = best;
            state->alert_kind = 2;
            state->shots_left = 2;
            best_state = best->pvars;
            *(u8 **)(best_state + 0x350) = self;
            *(s16 *)(best_state + 0x366) = 2;
            *(s16 *)(best_state + 0x36A) = 2;
            return;
        }
    }
    state->alert_kind = 0;
}

extern float moby_get_anim_value(char *);
extern f32 coll_project_point_on_segment(void *, void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float FastVecLength(void *);
extern int coll_sweep_from_object(char *, void *, int, float, float, float, int, int, int);
extern int PlayMobySound(int, int, char *);

/* While the robot swings its arm, hurts the hero if the arm sweeps through the hero's position. */
void security_robot_damage_along_arm_swing(Moby *object)
{
    float start[4], end[4], closest[4], remaining[4], span[4];
    SecurityRobotVars *state;
    float time, fraction;

    time = moby_get_anim_value(object);
    state = object->pvars;
    if (19.0f <= time && time <= 31.0f) {
        moby_transform_joint_to_world(object, 0, start);
        moby_transform_joint_to_world(object, 1, end);
        coll_project_point_on_segment(closest, start, end,
                         ((char *)state->partner) + 0x10);
        FastVecSub(remaining, closest, end);
        FastVecSub(span, start, end);
        fraction = FastVecLength(remaining);
        fraction /= FastVecLength(span);
        if (fraction < 0.0f)
            fraction = 0.0f;
        if (fraction > 1.0f)
            fraction = 1.0f;
        if (coll_sweep_from_object(object, closest, 0x10001,
                         fraction * 0.35f + 0.15f,
                         (float)state->info.damage, 1.0f, 0, 1, 0)
            && state->has_fired == 0) {
            PlayMobySound(5, 0, object);
            state->has_fired = 1;
        }
        coll_sweep_from_object(object, end, 0x10001, 0.5f,
                      (float)state->info.damage, 1.0f, 0, 1, 0);
    }
}

/* Creates the item the robot holds and attaches it to the robot. */
void security_robot_spawn_held_item(Moby *object)
{
    SecurityRobotVars *state = object->pvars;
    s32 child = (s32)(long)func_3224B0(0x9D8 /* moby class 2520 */);

    state->child = child;
    if (child == 0)
        return;
    *(u8 *)((char *)(long)child + 0x30) = object->update_dist;
    *(u16 *)((char *)(long)state->child + 0x32) = (u16)object->draw_dist;
    *(u8 *)((char *)(long)state->child + 0x31) = 1;
    *(u64 *)((char *)(long)state->child + 0x38) = object->light;
    func_324F00((char *)(long)state->child);
    *(s32 *)((char *)(long)state->child + 0x98) = 0;
    *(s32 *)(*(char **)((char *)(long)state->child + 0x68) + 0x3C) = 1;
}

/* func_L11_00449330 is in L11_00449330.c: PAL's level 11 has other code at its place,
   so the calls to it from this unit go through its symbol. */

/* Sets the security robot up when it appears: its turn speeds, starting pose, flags and held item. */
void security_robot_init(Moby *object, int mode, int active) {
    SecurityRobotVars *state = object->pvars;
    int colors[3];
    int green, blue;

    state->reaction.flags = 0;
    state->alert_kind = 0;
    state->info.health = state->info.max_health;
    state->active = active;
    moby_set_controller_speed_limits(object, 0.0055555556900799274f, 0.10333333909511566f,
                  0.0034906589426100254f, 0.41887909173965454f);
    state->reaction.phase = 0;
    state->info.morph = 1;
    object->unk_7F = 0;
    object->flags = (object->flags | 0x1000) & 0xFFB9;
    object->collision = object->pclass->collision;
    if (state->active != 0) {
        moby_set_state(object, 4, 2);
        object->flags |= 0x100;
        anim_start_blended(object, 0, 0, 0);
        func_002A05A8(object);
        moby_spawn_linked(object, 0, 2.0f, 2.0f);
    } else {
        if (object->next_seq != 0)
            anim_start_blended(object, 0, 0, 10);
        moby_set_state(object, 3, 1);
        object->in_view = 1;
        object->flags &= 0xFEFE;
    }
    security_robot_spawn_held_item(object);
    state->mode = mode;
    *(s32 *)&state->parts.last_health = 0;
    part_spawn_damage_debris(object, state->parts.thresholds, &state->info.health);
    if (state->reaction.fade.timer != 0) {
        state->reaction.fade.timer = 0;
        set_moby_color(object, state->reaction.fade.normal[0], state->reaction.fade.normal[1],
                      state->reaction.fade.normal[2]);
        state->reaction.fade.goes_back = 1;
    }
    if ((char *)state->child != 0) {
        get_moby_color(object, colors, &colors[1], &colors[2]);
        green = colors[1];
        blue = colors[2];
        set_moby_color((char *)state->child, colors[0], green, blue);
    }
}

/* Puts the security robot to rest: hides it, lets go of its partner and held item, and resets its effects. */
void security_robot_deactivate(char *object_arg)
{
    Moby *object = object_arg;
    SecurityRobotVars *state;
    VecQuad item_pos;

    func_32C9E0(object_arg, 1, 0);
    func_32C700(object_arg, 0, 0, 3);
    func_324560(object_arg);
    object->flags = (object->flags & 0xEFFF) | 0x47;
    object->in_view = 0;
    object->collision = 0;
    state = object->pvars;
    if (state->alert_kind == 1)
        arena_add_waiting_fighter((s32)object->parent, 0xD98);
    state->alert_kind = 0;
    *(s32 *)&state->partner = 0;
    if (state->child != 0) {
        item_pos = *(VecQuad *)((char *)(long)state->child + 0x10);
        security_robot_destroy_held_item(object, &item_pos);
    }
    if (state->part_2B0.attached != 0) {
        f32 unit = 1.0f;

        state->part_2B0.scale_on = 0;
        state->part_2B0.scale[2] = unit;
        state->part_2B0.scale[1] = unit;
        state->part_2B0.scale[0] = unit;
        func_323688(object, &state->part_2B0);
        FastMemSet(&state->part_2B0, 0, 0x40);
    }
}

extern void AttachManipulator(char *a0, int a1, char *a2);
extern void vec_random_direction(void *a0, float f12, float f13);
extern void part_spawn_masked_debris(char *a0, int a1, void *a2, float f12, float f13, float f14,
                        float f15, int a3);
extern void moby_set_anim_type_three(char *a0, int a1, int a2);
extern void part_queue_moby_for_glow(char *a0, int a1, char *a2);

/* The moby's death path: clears the spawn flags, hands the last position to the scene
   manager, resets the 0x2B0 rig and leaves the object in its dead state. */
/* Kills the security robot, then either resets it right away or schedules the reset. */
void security_robot_kill(Moby *object, int skip_fade, int reset_now)
{
    SecurityRobotVars *state = object->pvars;
    char *rig;
    VecQuad burst_dir;
    float tiny;

    *(s32 *)&state->info.health = 0;
    if (state->alert_kind == 1)
        arena_add_waiting_fighter((s32)object->parent, 0xD98);
    state->alert_kind = 0;
    *(s32 *)&state->partner = 0;
    if (state->child != 0) {
        burst_dir = *(VecQuad *)((char *)(long)state->child + 0x10);
        security_robot_destroy_held_item(object, &burst_dir);
    }
    if (state->part_2B0.attached == 0) {
        rig = &state->part_2B0;
        FastMemSet(rig, 0, 0x40);
        AttachManipulator(object, 3, rig);
        tiny = 1.0e-4f;
        state->part_2B0.scale_on = 1;
        state->part_2B0.scale[2] = tiny;
        state->part_2B0.scale[1] = tiny;
        state->part_2B0.scale[0] = tiny;
        vec_random_direction((char *)&burst_dir, 1.0f / 60.0f, 0.0500000045f);
        part_spawn_masked_debris(object, 0x20, (char *)&burst_dir, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    }
    object->collision = 0;
    if (skip_fade == 0)
        moby_set_anim_type_three(object, 0, -1);
    if (reset_now == 0)
        part_queue_moby_for_glow(object, 0, (char *)security_robot_deactivate);
    else
        security_robot_deactivate(object);
}

/* func_L11_00449AD8 is defined in L11_00449AD8-helpers.c. */

/* func_L11_00449C70 is defined in L11_004465F8-aim-g8.c. */

/* func_L11_0044AFC8 is defined in L11_0044AFC8-g8.c. */

/* func_L11_0044BD68 is in L11_0044BD68-g8.c. */

/* Finishes the smasher robot's frame: counts up the state timer and refreshes its shadow and light effects. */
void smasher_robot_finish_frame(Moby *object)
{
    SmasherRobotVars *state = object->pvars;

    if (object->state_time < 0xFFFF)
        object->state_time = object->state_time + 1;
    func_338398(object, &state->joint7_turn, 4.0f, 7, 1);
    func_32E480(object, object->position, 1.3f, 1.0f, 1.0f, 0x4000000, 0, 1, 0);
}

/* advances the sub-object's ring cursor, hands the new slot of the 0x370 table to the scene
   manager, and refreshes the matching slot of the 0x270 table from the live 0x4A4 record */
/* func_L11_0044C180 is defined in L11_0044C180-helpers.c. */

/* func_L11_0044C220 is defined in L11_004465F8-g8.c (its globals are reached through $gp). */

/* state handler: clears the 0x490 word while the frame byte is out of the 0..3 window, otherwise
   arms the 0x4CA gate through the 0xB8 handle and runs the 100-unit smash into it */
/*W23B*/
/* Same body as func_L02_003F16F0, with this function's own callees. */
void smasher_robot_update_pairing(Moby *object) {
    SmasherRobotVars *state = object->pvars;

    if (object->state < 4) {
        state->target_moby = 0;
        goto done;
    }

    if (state->alert_kind == 1) {
        state->hits_left =
            weapon_select_aim_target(object, state->aim_target, 100.0f, 100.0f, 0, 0);
        state->target_moby = (s32)state->aim.moby;
    } else {
        if (arena_consume_waiting_fighter((int)object->parent, object->oclass) == 0)
            goto done;
        state->alert_kind = 1;
        state->hits_left =
            weapon_select_aim_target(object, state->aim_target, 100.0f, 100.0f, 0, 0);
        state->target_moby = (s32)state->aim.moby;
    }
    return;

done:
    state->alert_kind = 0;
}
/*W23E*/

/* Sets the smasher robot up when it appears: its turn speeds, starting pose and flags. */
void smasher_robot_init(Moby *object, int mode, int active) {
    JobaSmasherRobotVars *state = object->pvars;
    char **slot;
    char *collision, *health;
    int i;

    state->unk_4CA = 0;
    state->unk_88 = 0;
    state->unk_2E = 1;
    state->unk_20 = state->unk_24;
    state->active = active;
    moby_set_controller_speed_limits(object, 0.004444444552063942f, 0.13333334028720856f,
                  0.0011635529808700085f, 0.10471977293491364f);
    object->unk_7F = 0;
    object->flags = (object->flags | 0x1000) & 0xFFB9;
    object->collision = object->pclass->collision;
    if (state->active != 0) {
        moby_set_state(object, 4, 2);
        object->flags |= 0x100;
        anim_start_blended(object, 2, 0, 0);
        func_002A05A8(object);
        moby_spawn_linked(object, 0, 2.0f, 2.0f);
    } else {
        moby_set_state(object, 3, 0);
        object->in_view = 1;
        object->flags &= 0xFEFE;
    }
    state->unk_6A = 0;
    collision = (char *)state + 0x1F0;
    health = &state->unk_20;
    for (i = 0; i < 2; i++) {
        slot = (char **)((char *)state + 0x4A0 + i * 4);
        if (*slot != 0) {
            *(u16 *)(*slot + 0x34) &= 0xFFFE;
            *(u8 *)(*slot + 0x31) = 1;
            *(int *)(*slot + 0x98) = *(int *)(*(char **)(*slot + 0x24) + 0x10);
        }
    }
    state->mode = mode;
    state->unk_200 = 0;
    part_spawn_damage_debris(object, collision, health);
    if (state->unk_50 != 0) {
        state->unk_50 = 0;
        set_moby_color(object, state->unk_54, state->unk_55,
                      state->unk_56);
        state->unk_52 = 1;
    }
}

extern void arena_add_waiting_fighter(int, int);
extern char *SpawnExplosion(char *, int, int, int, int, int, int, int,
                         float, float, int, int, int, int);
extern int snd_play_from_class_bank(int, int, char *, int);
extern void vec_random_direction(void *, float, float);
extern void FastVecAdd(void *, void *, void *);
extern void part_spawn_masked_debris(char *, int, void *, float, float, float, float, int);

/* Puts the smasher robot to rest: lets go of its pairing, shows a burst of effects and hides it. */
void smasher_robot_deactivate(Moby *object) {
    SmasherRobotVars *state = object->pvars;
    float direction[4];
    char **slot;
    int i;

    if (state->alert_kind == 1)
        arena_add_waiting_fighter((int)object->parent, 0xDCF /* moby class 3535 */);
    state->alert_kind = 0;
    state->target_moby = 0;
    if (object->in_view != 0) {
        SpawnExplosion(object->position, 0, 0x1E, 5, 5, 5, 0x2D, 1,
                     0.5f, 0.0f, 1, 0, 0, 0);
        snd_play_from_class_bank(0, 0, object, 0xDF7);
        vec_random_direction(direction, 0.033333335071802139f, 0.083333335816860199f);
        FastVecAdd(direction, direction, state->reaction.velocity);
        part_spawn_masked_debris(object, 0x7F0, direction, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    }
    slot = (char **)(state->child_parts);
    for (i = 1; i >= 0; i--) {
        if (*slot != 0) {
            *(u16 *)(*slot + 0x34) |= 1;
            *(u8 *)(*slot + 0x31) = 0;
            *(int *)(*slot + 0x98) = 0;
        }
        slot++;
    }
    anim_start_blended(object, 0, 0, 3);
    func_002A05A8(object);
    moby_set_state(object, 1, 0);
    object->in_view = 0;
    object->collision = 0;
    object->flags = (object->flags & 0xEFFF) | 0x47;
}

/* func_L11_0044C688 is defined in L11_0044C688-helpers.c. */

/* Remembers what the smasher robot was doing and makes it turn around. */
void smasher_robot_start_turn_around(Moby *object)
{
    SmasherRobotVars *state = object->pvars;

    state->last_state = object->state;
    state->sub_state = object->behavior;
    func_32C9E0(object, 6, 4);
}

/* func_L11_0044C850 is defined in L11_004465F8-aim-0044C850-g8.c. */

/* Spawns a small flying bit from the robot with the given speed, spin and position. */
char *robot_spawn_debris(Moby *owner, VecQuad *velocity, VecQuad *position, float life_scale)
{
    Moby *projectile = CreateMoby(0xDD9 /* moby class 3545 */);

    if (projectile != 0) {
        ShotVars *vars;
        float size;

        projectile->update_dist = 0xFF;
        projectile->draw_dist = 0xFF;
        projectile->in_view = 1;
        projectile->state = 0;
        *(long long *)&projectile->light = (long long)owner->light;
        qcopy(projectile->position, position);
        vars = projectile->pvars;
        qcopy(vars, velocity);
        vars->life_scale = life_scale;
        vars->owner = owner;
        vars->angle = math_random_angle();
        vars->spin_speed = math_random_float_range(0.20943954586982727f, 0.6283186078071594f);
        vars->unk_20 = 0.15f;
        projectile->alpha = 0x80;
        projectile->flags |= MOBY_OWN_MATRIX;
        projectile->scale = math_random_float_range(0.005f, 0.00625f);
        vars->frames = 0;
        projectile->flags |= 0x200;
        size = math_random_float_range(2.0f, 4.0f);
        projectile->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        part_spawn_ground_effect(projectile->position, 4, 0x801060E0, 0, 10, g_identity_l11_matrix, size * 0.3f, size, 0.0f, 0);
        part_spawn_ground_effect(projectile->position, 4, -1, 1, -10, g_identity_l11_matrix, size * 0.04f, size * 0.4f, 0.0f, 0);
    }
    return projectile;
}

/* Scales four consecutive 16-byte XYZ vectors in place by one scalar through a vector helper. */
void vec_l11_scale_four(WorldQuad *vectors, float scale)
{
    func_00282D30_2(vectors, vectors, scale);
    func_00282D30_2(vectors->corners[1], vectors->corners[1], scale);
    func_00282D30_2(vectors->corners[2], vectors->corners[2], scale);
    func_00282D30_2(vectors->corners[3], vectors->corners[3], scale);
}

/* func_L11_00451178 is in L11_00451178-gu-g8.c. */

/* func_L11_00452450 is defined in L11_004465F8-g8.c. */

/* Finishes the flamethrower robot's frame: counts up the state timer and refreshes its shadow and light effects. */
void flamethrower_robot_finish_frame(Moby *object)
{
    JobaTurretEnemyVars *state = object->pvars;

    if (object->state_time < 0xFFFF)
        object->state_time = object->state_time + 1;
    func_338398(object, &state->joint5_turn, 4.0f, 5, 1);
    func_32E480(object, object->position, 1.3f, 1.0f, 1.0f, 0x4000000, 0, 1, 0);
}

/* Adds three small light effects on the flamethrower robot while it is active. */
void flamethrower_robot_add_lights(Moby *object)
{
    char *state = object->pvars;
    float size;

    if (object->behavior != 0) {
        gfx_draw_two_layer_glow_sprite(object, state + 0x270, 0.125f, 0x36F6, 0x20000000, 0x20000000);
        size = 0.15f;
        gfx_draw_two_layer_glow_sprite(object, state + 0x280, size, 0x1050B0, 0x30000000, 0x20000000);
        gfx_draw_two_layer_glow_sprite(object, state + 0x290, size, 0x1050B0, 0x10000000, 0x30000000);
    }
}

/* Sets the flamethrower robot up when it appears: its turn speeds, starting pose and flags. */
void flamethrower_robot_init(Moby *object, int mode, int active) {
    JobaTurretEnemyVars *state = object->pvars;

    state->info.morph = 1;
    state->reaction.flags = 0;
    state->was_hit = 1;
    state->info.health = state->info.max_health;
    state->active = active;
    moby_set_controller_speed_limits(object, 0.004444444552063942f, 0.13333334028720856f,
                  0.0011635529808700085f, 0.10471977293491364f);
    if (object->next_seq != 2)
        anim_start_blended(object, 2, 0, 0);
    object->unk_7F = 0;
    object->flags = (object->flags | 0x1000) & 0xFFB9;
    object->collision = object->pclass->collision;
    if (state->active != 0) {
        moby_set_state(object, 4, 2);
        object->flags |= 0x100;
        anim_start_blended(object, 2, 0, 0);
        func_002A05A8(object);
        moby_spawn_linked(object, 0, 2.0f, 2.0f);
    } else {
        moby_set_state(object, 3, 0);
        object->in_view = 1;
        object->flags &= 0xFEFE;
    }
    state->mode = mode;
    state->reaction.phase = 0;
    *(s32 *)&state->parts.last_health = 0;
    part_spawn_damage_debris(object, state->parts.thresholds, &state->info.health);
    if (state->reaction.fade.timer != 0) {
        state->reaction.fade.timer = 0;
        set_moby_color(object, state->reaction.fade.normal[0], state->reaction.fade.normal[1],
                      state->reaction.fade.normal[2]);
        state->reaction.fade.goes_back = 1;
    }
}

/* Puts the flamethrower robot to rest: shows a burst of effects and hides it. */
void flamethrower_robot_deactivate(Moby *object) {
    JobaTurretEnemyVars *state = object->pvars;
    float direction[4];

    state->was_hit = 0;
    *(int *)&state->target = 0;
    if (object->in_view != 0) {
        SpawnExplosion(object->position, 0, 5, 5, 25, 20, 10, 1,
                     0.5f, 0.0f, 1, 0, 0, 0);
        snd_play_from_class_bank(0, 0, object, 0xDF7);
        vec_random_direction(direction, 0.083333335816860199f, 0.11666667461395264f);
        FastVecAdd(direction, direction, state->reaction.velocity);
        part_spawn_masked_debris(object, 0xFF0, direction, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    }
    anim_start_blended(object, 0, 0, 3);
    func_002A05A8(object);
    moby_set_state(object, 1, 0);
    object->in_view = 0;
    object->collision = 0;
    object->flags = (object->flags & 0xEFFF) | 0x47;
}

/* func_L11_00452F30 is defined in L11_00452F30-helpers.c. */

/* Makes the flamethrower robot turn around. */
void flamethrower_robot_start_turn_around(char *object)
{
    func_32C9E0(object, 6, 3);
}

/* func_L11_004530E0 is defined in L11_004465F8-aim-004530E0-g8.c. */
