#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SceneEffectVars {
    /* 0x00 */ u8 pad_00[0x4B0];
    /* 0x4B0 */ s32 unk_4B0;
    /* 0x4B4 */ s32 unk_4B4;
    /* 0x4B8 */ f32 unk_4B8;
} SceneEffectVars;

/* The private data of the object, as far as this file uses it. */
typedef struct JobaTurretEnemyVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 pad_29[0x5];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x19];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 pad_49[0x1];
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 pad_4B[0x15];
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 pad_61[0x1F];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ u8 pad_88[0x4];
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ u8 pad_90[0x8];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0x44];
    /* 0xE0 */ s32 unk_E0;
    /* 0xE4 */ f32 unk_E4;
    /* 0xE8 */ u8 pad_E8[0x18];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ f32 unk_108;
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ u8 pad_114[0x18];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ u8 pad_138[0xE8];
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ u8 pad_224[0x6C];
    /* 0x290 */ f32 unk_290;
    /* 0x294 */ u8 pad_294[0x4];
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ u8 pad_29C[0x28];
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ f32 unk_2C8;
    /* 0x2CC */ s32 unk_2CC;
    /* 0x2D0 */ s16 unk_2D0;
    /* 0x2D2 */ u8 pad_2D2[0x6];
    /* 0x2D8 */ s16 unk_2D8;
} JobaTurretEnemyVars;

/* Bodies of L11_004465F8.c whose globals the compiler reaches through $gp (-G8). */

typedef int TI128 __attribute__((mode(TI)));

extern float math_random_float_range(float, float);
extern s32 math_random_int_below(s32);
extern s32 FastDecTimer(void *);
extern float *arena_get_center_point(void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float FastCos(float);
extern float FastSin(float);
extern char *joba_swirl_effect_create(void *, void *, void *, float, float, float, float);
extern u16 g_timed_effect_duration __attribute__((sda));
extern s32 g_timed_effect_chance __attribute__((sda));
extern float g_timed_effect_gravity __attribute__((sda));
extern float g_timed_effect_radius __attribute__((sda));

extern s32 g_level_global_word __attribute__((sda));

extern float func_32CB48(float f12, float f13);
extern s32 func_32CAB0(s32 a0);
extern s32 func_301700(float f12);
extern s32 func_3006B8(char *a0, s32 a1);
extern void func_32ED70(char *a0);
extern float func_3015A8(float f12, float f13);
extern void func_44F978(char *a0, char *a1, s32 a2, s32 a3);
extern void func_44FA58(char *a0, char *a1, s32 a2, s32 a3, float f12);
extern void func_44FBA8(char *a0, char *a1);
extern char *func_32F000(char *a0, s32 a1, s32 a2);
extern s32 func_338F10(char *a0, char *a1, s32 a2);
extern void func_301020(char *a0, char *a1);
extern void func_337410(char *a0, char *a1, s32 a2);
extern s32 func_4461C0(s32 a0, char *a1);
extern void func_32C9E0(char *a0, s32 a1, s32 a2);
extern void func_44C268(char *a0);
extern void func_44C4F0(char *a0);

/* turret entry of the 0x4A0 rig: arms the sub-object, seeds its parameter block and the
   0.4/0.6/0.8 constant set, then runs the per-frame aim and fire path */
extern s32 func_448CE0(char *a0);
extern void func_4493F8(char *a0, s32 a1);
extern void func_449970(char *a0, s32 a1, s32 a2);
extern void func_448DF8(char *a0);
extern void func_449878(char *a0);

/* The id-list walk of the 0x7FFF family (worker 02's matched skeleton): the entry's
   two-byte ids are addresses divided by 256 into the resident object bank, and bit 15
   of the last id ends the walk.  Returns 1 only from the third live 0xD98 object. */
extern u8 *g_group_id_lists[];
extern u8 *g_moby_l11_table __attribute__((sda));

/* Returns 1 when the object's group (byte 0x21) holds at least three live Joba security robots
   whose byte at 0x95 is 6 and whose attack mark (pvars + 0x366) is set. */
s32 joba_group_has_three_live_objects(Moby *moby)
{
    u8 *moby_table;
    u8 *id_list;
    u16 *id_ptr;
    Moby *member;
    s32 count;

    if (moby->group == MOBY_NO_GROUP)
        return 0;
    id_list = g_group_id_lists[moby->group];
    if (id_list == 0)
        return 0;
    id_ptr = (u16 *)id_list;
    moby_table = g_moby_l11_table;
    count = 0;
    for (;;) {
        member = moby_table + (*id_ptr & 0x7FFF) * 256;
        if (member != 0 && member->state != MOBY_FREE && member->state != MOBY_DELETED && member->oclass == 0xD98 /* moby class 3480 */
            && member->behavior == 6 && *(s16 *)(member->pvars + 0x366) == 1) {
            count++;
            if (count >= 3)
                return 1;
        }
        if ((s16)*id_ptr < 0)
            break;
        id_ptr++;
    }
    return 0;
}

extern void func_2FD7E8(void *a0, int a1, void *a2, void *a3, int a4, int a5,
                        int a6, int a7, float f12);

extern s32 g_scene_effect_param_a __attribute__((sda));

extern u8 g_scene_effect_param_bytes __attribute__((sda));

extern s32 g_scene_effect_param_b;

/* hands the object's 0x270 and 0x370 tables, its 0x4B0/0x4B4/0x4B8 words and the level's
   own 0x1B1C50/0x1B1C54 state to the scene manager */
void joba_submit_scene_effect_params(Moby *moby)
{
    SceneEffectVars *vars = moby->pvars;

    func_2FD7E8(&g_scene_effect_param_bytes, 4, (char *)vars + 0x270, (char *)vars + 0x370,
                vars->unk_4B4, vars->unk_4B0,
                g_scene_effect_param_a, g_scene_effect_param_b,
                vars->unk_4B8);
}

typedef struct JobObject JobObject;

/* The record behind an object's +0x68 pointer for the kind handled by the two functions below. */
typedef struct {
    u8 pad00[0x18];
    float *params;          /* +0x18, points at paramBlock */
    u8 pad1C[4];
    float health;           /* +0x20 */
    u8 pad24[4];
    u8 f28;
    u8 f29;
    u8 pad2A[4];
    u8 f2E;
    u8 pad2F;
    float f30;
    u8 f34;
    u8 pad35[0x48 - 0x35];
    u8 f48;
    u8 pad49;
    u8 f4A;
    u8 pad4B[5];
    u8 hitInfo[0x10];       /* +0x50 */
    u8 f60;
    u8 pad61[8];
    u8 f69;
    u8 pad6A[0x80 - 0x6A];
    float f80;
    float f84;
    u8 pad88[4];
    float f8C;
    u8 pad90[8];
    s32 f98;
    u8 pad9C[0xFC - 0x9C];
    float fFC;
    float paramBlock[5];    /* +0x100 */
    u8 pad114[0x12C - 0x114];
    float f12C;
    float f130;
    float f134;
    u8 pad138[0x1D4 - 0x138];
    float f1D4;
    u8 pad1D8[0x1E6 - 0x1D8];
    u8 f1E6;
    u8 pad1E7;
    u8 f1E8;
    u8 f1E9;
    u8 pad1EA[0x1FC - 0x1EA];
    u16 spawnTimer;         /* +0x1FC */
    u8 pad1FE[0x2F0 - 0x1FE];
    float basis[12];        /* +0x2F0 */
    float anchor[4];        /* +0x320 */
    u8 pad330[0x354 - 0x330];
    JobObject *turret;      /* +0x354 */
    float turnRate;         /* +0x358 */
    u8 pad35C[0x364 - 0x35C];
    s16 fireTimer;          /* +0x364 */
    u8 pad366[0x36E - 0x366];
    s16 f36E;
} JobState;

struct JobObject {
    u8 pad00[0x10];
    float position[4];      /* +0x10 */
    u8 stage;               /* +0x20 */
    u8 pad21[0x31 - 0x21];
    u8 f31;
    u8 pad32[2];
    u16 flags;              /* +0x34 */
    u8 pad36[0x68 - 0x36];
    JobState *state;        /* +0x68 */
    u8 pad6C[3];
    u8 f6F;
    u8 pad70[0x95 - 0x70];
    u8 f95;
    u8 pad96[0xB8 - 0x96];
    s32 fB8;
    u8 padBC[4];
    float rotation[12];     /* +0xC0 */
};

/* Spawns the effect at a random point around the object's anchor when its timer runs out. */
void part_spawn_timed_effect_near_anchor(JobObject *object)
{
    float position[4], velocity[4], acceleration[4];
    JobState *state = object->state;
    float angle;
    float *base;
    int chance;
    u16 timer;

    if (FastDecTimer(&state->spawnTimer)) {
        timer = g_timed_effect_duration;
        chance = g_timed_effect_chance;
        state->spawnTimer = timer;
        if (!math_random_int_below(chance)) {
            qcopy(position, ((TI128 *)&g_hero.motion));
            FastVecSub(velocity, position, arena_get_center_point(object));
            velocity[2] = 0;
            vec_scale_to_length(velocity, velocity, g_timed_effect_radius);
            FastVecAdd(position, velocity, arena_get_center_point(object));
            position[2] += 5.0f;
        } else {
            angle = math_random_float_range(-3.1415927410125732f, 3.1415927410125732f);
            base = arena_get_center_point(object);
            position[0] = base[0] + g_timed_effect_radius * FastCos(angle);
            base = arena_get_center_point(object);
            position[1] = base[1] + g_timed_effect_radius * FastSin(angle);
            position[2] = arena_get_center_point(object)[2] + 5.0f;
        }
        *(TI128 *)acceleration = 0;
        acceleration[2] = g_timed_effect_gravity * (1.0f / 60.0f);
        *(TI128 *)velocity = *(TI128 *)acceleration;
        joba_swirl_effect_create(object, velocity, position, state->health, (float)state->f34, 1.0f,
                          550.0f);
    }
}

extern s32 FloatToInt(float);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);
extern void *moby_get_hit(void *, s32, s32);
extern s32 moby_apply_damage_to_object(void *, void *, s32);
extern void matrix_from_basis_rows(void *, void *);
extern void gravity_get_up_direction(void *, void *, s32);
extern s32 arena_is_point_in_inner_zone(s32, void *);
extern void moby_set_state(void *, s32, s32);
extern char g_camera_l11_position[];
extern s32 g_enemy_ai_frozen;
extern void security_robot_deactivate(void *);
extern void security_robot_update_pairing(void *);
/* Two arguments: retail sets $a1 to the object func_002A9640 returned just before the call;
   the callee reads only $a0. */
extern s32 security_robot_is_holding_item_attacking(void *, void *);
extern void func_L11_004493F8(void *, s32);
extern void security_robot_kill(void *, s32, s32);

/* Per-frame update of a turret-like enemy: on its first frame it seeds its parameter block
   (including a random-sign turn rate of 10 to 30 degrees), then handles hits, firing, damage
   and the death sequence. The turn rate's sign is chosen in the store's own expression so the
   stored value does not cross the coin-flip call. */
void turret_enemy_update(JobObject *object)
{
    JobState *state = object->state;
    void *hit;
    float speed;

    if (object->stage == 0) {
        state->params = state->paramBlock;
        state->f48 = FloatToInt(15.0f);
        state->f4A = FloatToInt(16.0f);
        speed = math_random_float_range(10.0f, 30.0f) * 0.01745329424738884f;
        state->turnRate = math_random_int_below(2) ? -speed : speed;
        state->f80 = 1.3f;
        state->f84 = 1.3f;
        state->f69 = 2;
        state->f1E9 = 3;
        state->f1D4 = 0.5f;
        state->paramBlock[1] = 0.5f;
        state->paramBlock[2] = 0.5f;
        state->f60 = 16;
        state->f98 = 7;
        state->f8C = 0.4f;
        state->f1E6 = 5;
        state->f1E8 = 2;
        state->paramBlock[0] = 1.3f;
        state->paramBlock[3] = 0.5f;
        state->paramBlock[4] = 1.5707964897155762f;
        state->f130 = 0.523598849773407f;
        state->f134 = 0.01f;
        state->f12C = 0.0055555556900799274f;
        state->f28 = 3;
        state->f29 = 1;
        state->f30 = 0.75f;
        state->fireTimer = 0;
        if (!math_random_int_below(2))
            object->flags |= 0x8000;
        state->turret = 0;
        security_robot_deactivate(object);
    }
    if (state->f36E == 0 && object->stage != 18 && !g_enemy_ai_frozen) {
        object->flags |= 0x400;
        if (object->f31 && fast_vec_dist(object->position, g_camera_l11_position) < 24.0f) {
            moby_update_ground_check(object);
            object->f6F = 22;
        }
    } else {
        object->flags &= 0xFBFF;
    }
    if (object->stage >= 3) {
        state->fFC = 1.0f;
        hit = moby_get_hit(object, 0x10000, 1);
        if (hit) {
            state->fFC = 1.0f;
            if (security_robot_is_holding_item_attacking(object, hit)) {
                state->f60 = 15;
                moby_apply_damage_to_object(object, state->hitInfo, 1);
                state->f60 = 16;
                if (state->turret && state->fireTimer == 0 && object->f31) {
                    func_L11_004493F8(state->turret->position, 2);
                    state->fireTimer = 60;
                }
            } else {
                moby_apply_damage_to_object(object, state->hitInfo, 0);
            }
        } else {
            moby_apply_damage_to_object(object, state->hitInfo, 0);
        }
        if (state->health <= 0.0f && object->f95 != 7 && object->f95 != 8)
            security_robot_kill(object, 1, 0);
        if (state->f36E) {
            matrix_from_basis_rows(state->basis, object->rotation);
            gravity_get_up_direction(object->position, state->anchor, 0);
            if (!arena_is_point_in_inner_zone(object->fB8, object->position) && object->f95 != 8) {
                state->health = 0;
                moby_set_state(object, 18, 8);
            }
        }
        if (object->stage >= 2 && state->f2E == 2)
            security_robot_kill(object, 1, 1);
        security_robot_update_pairing(object);
    }
}

extern void moby_set_controller_speed_limits(char *, float, float, float, float);
extern void flamethrower_robot_deactivate(void *);
extern void moby_transform_joint_point(void *, int, void *);
extern void vec_clear_128(void *);
extern void transform_vector(void *, void *, void *);
extern s32 weapon_select_aim_target(void *, s32, s32, s32, float, float);

/* Per-frame update of an L11 object: on its first frame it seeds its state block (a random-sign
   turn rate of 15 to 40 degrees, the 0.5/0.4 constant set) and runs its setup; then it sets the
   proximity flag, rebuilds the frame at state + 0x290 and, from stage 3 on, runs its hit, death
   and tracking checks. */
void turret_enemy_update_b(Moby *object)
{
    JobaTurretEnemyVars *state = object->pvars;
    char *aim;
    char *hit;
    Moby *source;
    float matrix[16];
    float turnRate;
    s16 kind;

    if (object->state == 0) {
        state->unk_18 = &state->unk_100;
        turnRate = math_random_float_range(15.0f, 40.0f) * 0.017453294f;
        if (math_random_int_below(2) != 0)
            turnRate = -turnRate;
        state->unk_2C8 = turnRate;
        if (math_random_int_below(2) == 1)
            object->flags |= 0x8000;
        state->unk_48 = FloatToInt(15.0f);
        state->unk_4A = FloatToInt(12.0f);
        state->unk_60 = 0xB;
        state->unk_98 = 4;
        state->unk_100 = 0.8f;
        state->unk_104 = state->unk_84 = state->unk_80 = 0.5f;
        state->unk_10C = state->unk_108 = state->unk_8C = 0.4f;
        state->unk_110 = 1.5707965f;
        state->unk_130 = 0.52359885f;
        state->unk_12C = 0.0055555557f;
        state->unk_134 = 2.8f;
        moby_set_controller_speed_limits(object, 0.004444444552063942f, 0.13333334028720856f,
                      0.0011635529808700085f, 0.10471977293491364f);
        state->unk_28 = 3;
        flamethrower_robot_deactivate(object);
    }
    if (state->unk_2D8 == 0 && object->state != 0xC && g_enemy_ai_frozen == 0) {
        object->flags |= 0x400;
        if (object->in_view != 0 && fast_vec_dist(object->position, g_camera_l11_position) < 24.0f) {
            moby_update_ground_check(object);
            object->shadow_range = 0x16;
        }
    } else {
        object->flags &= 0xFBFF;
    }
    aim = &state->unk_290;
    moby_transform_joint_to_world(object, 1, (char *)state + 0x270);
    moby_transform_joint_to_world(object, 2, (char *)state + 0x280);
    moby_transform_joint_point(object, 3, matrix);
    vec_clear_128(aim);
    state->unk_298 = 0;
    state->unk_290 = 0.25f;
    transform_vector(aim, aim, matrix);
    FastVecAdd(aim, aim, matrix + 12);
    if (object->state >= 3) {
        hit = (char *)moby_get_hit(object, 0x10000, 1);
        if (hit != 0) {
            source = *(char **)(hit + 0x20);
            if (source != 0 && object->in_view == 0) {
                kind = source->oclass;
                if (kind == 0xA03 /* moby class 2563 */ || kind == 0xB89 /* moby class 2953 */)
                    *(s32 *)(hit + 0x2C) = 0;
            }
        }
        if (moby_apply_damage_to_object(object, (char *)state + 0x50, 0) == 5) {
            state->unk_E0 = 0;
            state->unk_E4 = 0.8377582f;
        }
        if (state->unk_2D8 != 0) {
            char *pos;
            matrix_from_basis_rows((char *)state + 0x230, object->rot_rows);
            pos = object->position;
            gravity_get_up_direction(pos, (char *)state + 0x260, 0);
            if (arena_is_point_in_inner_zone((s32)object->parent, pos) == 0) {
                state->unk_20 = 0;
                moby_set_state(object, 0xC, 4);
            }
        }
        if (object->state >= 2 && state->unk_2E == 2)
            flamethrower_robot_deactivate(object);
        state->unk_2D0 = weapon_select_aim_target(object, state->unk_2CC, 0, 0, 100.0f, 100.0f);
        state->unk_2C4 = state->unk_220;
    }
}
