#include "common.h"
#include "pvars/path_enemy.h"
#include "structs/moby.h"
#include "pvars/hopping_enemy.h"
#include "pvars/robot_guard.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern void mat_get_euler_angles(void *, void *);
extern void SetDeathBits(void *, int, int);
extern int PlayMobySound(int, int, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void part_spawn_explosion_with_sparks(void *, void *, int, float, float);
extern void FastVecSub(void *, void *, void *);
extern void vec_transform_and_set_height(void *, void *, void *, int, float);
extern void vec_scale_to_length(void *, void *, float);
extern int math_random_int_below(int);
extern void part_spawn_masked_debris(void *, int, void *, int, float, float, float, float);
extern void DeleteMoby(void *);


typedef struct L12Settings {
    u8 pad[0x7C];
    s8 x, y, z, w;
} L12Settings;

/* Level data. */
extern s32 g_moby_list_start __attribute__((sda));
extern s32 g_hero_l12_lock_flag __attribute__((sda));
extern u8 g_path_shooter_state[];
extern u8 g_path_zone_table[];
extern s16 *g_moby_l12_group_lists[];

extern void func_331870();
extern void func_32F848();
extern void func_32F978(f32);

extern void func_L12_00322AF8(void *, void *);
extern void trigger_apply_settings_to_object();
extern void func_L12_0031E1D0(void *, s32, s32);
extern void func_L12_002F15C8(void *);
extern void func_L12_00326948(void *, void *, s32, f32, f32);
extern void func_L12_003296A8(void *, void *, s32, s32, f32);

extern float vec_distance_xy(void *, void *);
extern int CollLine(void *, void *, int, int, int);
extern float vec_distance_squared_xy(void *, void *);

/* Picks which path point the enemy should walk to next: the one it is on, the nearest one, or the nearest one it can see. */
void enemy_choose_nearest_visible_path_point(Moby *moby) {
    RobotGuardVars *state = moby->pvars;
    u8 *path = *(u8 **)(g_path_zone_table + (state->path << 2));
    s32 i;
    s32 bestIdx;
    f32 best;
    f32 dist;

    best = vec_distance_xy(moby->position, path + 0x10 + (state->path_point << 4));
    if (best < 0.5f) {
        state->returns_to_path = 0;
        return;
    }
    if (best < 5.0f) {
        if (CollLine(moby->position, path + 0x10 + (state->path_point << 4), 2, 0, 0) == 0) {
            state->returns_to_path = 1;
            return;
        }
    }
    bestIdx = -1;
    best = 1000.0f;
    for (i = 0; i < *(s32 *)path; i++) {
        dist = vec_distance_squared_xy(moby->position, path + 0x10 + i * 16);
        if (dist < best) {
            best = dist;
            bestIdx = i;
        }
    }
    if (best < 0.5f) {
        state->path_point = bestIdx;
        state->returns_to_path = 0;
        return;
    }
    if (CollLine(moby->position, path + 0x10 + i * 16, 2, 0, 0) == 0) {
        state->path_point = bestIdx;
        state->returns_to_path = 1;
        return;
    }
    bestIdx = -1;
    best = 1000.0f;
    for (i = 0; i < *(s32 *)path; i++) {
        if (CollLine(moby->position, path + 0x10 + i * 16, 2, 0, 0) != 0)
            continue;
        dist = vec_distance_squared_xy(moby->position, path + 0x10 + i * 16);
        if (dist < best) {
            best = dist;
            bestIdx = i;
        }
    }
    if (bestIdx == -1) {
        state->lost_count = state->lost_count + 1;
        state->returns_to_path = 0;
    } else {
        state->path_point = bestIdx;
        state->returns_to_path = 1;
    }
}

/* func_L12_003E1EE8 is defined in L12_003E1EE8-g8.c. */

/* func_L12_003E20F0 is defined in L12_003E20F0-g8.c. */

/* Tries to take the shared attack slot for this group so only one member attacks at a time. */
void group_try_claim_attack_slot(Moby *moby) {
    Moby *self = moby;
    RobotGuardVars *vars = self->pvars;
    s32 ownerIndex = *vars->attacker_slot;

    if (ownerIndex != -1) {
        s32 mobyBase = g_moby_list_start;
        Moby *owner = (Moby *)((u32)mobyBase + (ownerIndex << 8));

        if (owner != 0) {
            u8 ownerState = owner->state;

            if (ownerState != 0xFE) {
                if (ownerState != 0xFD) {
                    if (ownerIndex != (((s32)self - mobyBase) >> 8))
                        return;
                }
            }
        }
    }
    func_L12_0031E1D0(self, 0xF, 5);
    {
        s32 selfIndex = ((s32)self - g_moby_list_start) >> 8;

        *(u16 *)&vars->attack_turn_timer = 0x12C;
        *vars->attacker_slot = selfIndex;
    }
}

/* Gives the shared group attack slot back if this enemy is holding it. */
void group_release_attack_slot(Moby *moby) {
    s32 *slot = ((RobotGuardVars *)moby->pvars)->attacker_slot;

    if (*slot == (((s32)moby - g_moby_list_start) >> 8))
        *slot = -1;
}

/* func_L12_003E2460 is defined in L12_003E2460-g8.c. */

/* func_L12_003E3A88 is defined in L12_003E3A88-g8.c. */

/* Turns two of the object's flags on or off, and sets its colour/direction bytes, from the settings given by a trigger. */
void trigger_apply_settings_to_object(int index, L12Settings *settings, int enable) {
    Moby *obj = (u8 *)(g_moby_list_start + (index << 8));

    if (!obj)
        return;
    if (enable) {
        if (settings->x > 0)
            obj->flags &= ~MOBY_NO_UPDATE;
        else if (settings->x < 0)
            obj->flags |= MOBY_NO_UPDATE;
        if (settings->y > 0 && (!obj || !obj->pclass ||
            obj->pclass->type != 18)) {
            obj->in_view = 1;
            obj->flags &= ~MOBY_HIDDEN;
        } else if (settings->y < 0 && (!obj || !obj->pclass ||
                   obj->pclass->type != 18)) {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
        }
        if (settings->w > 0 && obj->pclass)
            obj->collision = obj->pclass->collision;
        else if (settings->w < 0 && obj->pclass)
            obj->collision = 0;
    } else {
        if (settings->x > 0 && (!obj->pclass ||
            obj->pclass->type != 18))
            obj->flags |= MOBY_NO_UPDATE;
        else if (settings->x < 0 && (!obj || !obj->pclass ||
                 obj->pclass->type != 18))
            obj->flags &= ~MOBY_NO_UPDATE;
        if (settings->y > 0 && (!obj || !obj->pclass ||
            obj->pclass->type != 18)) {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
        } else if (settings->y < 0 && (!obj || !obj->pclass ||
                   obj->pclass->type != 18)) {
            obj->in_view = 1;
            obj->flags &= ~MOBY_HIDDEN;
        }
        if (settings->w > 0)
            obj->collision = 0;
        else if (settings->w < 0)
            obj->collision = obj->pclass->collision;
    }
}

/* Applies a trigger's settings to every object in one group list. */
void trigger_apply_settings_to_group(s32 a0, s32 settings, s32 groupId, s32 enable) {
    s16 *ids = g_moby_l12_group_lists[groupId];

    if (ids != 0) {
        do {
            trigger_apply_settings_to_object(*(u16 *)ids & 0x7FFF, settings, enable);
        } while (*ids++ >= 0);
    }
}

/* func_L12_00407DE8 is defined in L12_00407DE8-qcopy.c. */

/* func_L12_00408050 is defined in L12_00408050-g8.c. */



/* func_L12_00419E40 is defined in L12_00419E40.c. */

/* func_L12_0041A2B8 is defined in L12_0041A2B8-g8.c. */

/* func_L12_0041A460 is defined in L12_0041A460.c. */

/* Updates the enemy's timers and counts up its age, stopping at the maximum. */
void enemy_tick_timers_age(Moby *moby) {
    func_L12_00322AF8(moby, ((u8 *)((PathEnemyVars *)moby->pvars) + 0x50));
    if (moby->state_time <= 0xFFFE)
        moby->state_time = moby->state_time + 1;
}

/* Near miss: nonmatching/levels/func_L12_0041A578.c - the scan and the returns are right,
   the index lives in $a2 here against retail's in-place `addiu $a1,$a1,1`, and this cc1
   folds the loop back into the float test (`bc1fl`) where retail keeps `bc1t` + `b`. */


/* Adds one to a counter on every Space Tourist in the group. */
void tourist_increment_counters(s32 groupId) {
    s16 *ids = g_moby_l12_group_lists[groupId];
    s32 mobyBase;

    if (ids == 0)
        return;
    mobyBase = g_moby_list_start;
    do {
        u32 offset = (*(u16 *)ids & 0x7FFF) << 8;

        if (*(s16 *)(mobyBase + offset + 0xAA) == MOBY_CLASS_SPACE_TOURIST) {
            u8 *vars = (u8 *)*(u32 *)(mobyBase + offset + 0x68);

            *(u32 *)(vars + 0x798) = *(u32 *)(vars + 0x798) + 1;
        }
    } while (*ids++ >= 0);
}

/* func_L12_00424078 is defined in L12_00424078-g8.c. */

/* func_L12_00426C08 is defined in L12_00426C08-g8.c. */

/* func_L12_004277F0 is defined in L12_004277F0-g8.c. */


/* Counts down the enemy's timers, ages it, and updates its glow effects. */
void hopping_enemy_tick_timers(Moby *moby) {
    Moby *self = moby;
    HoppingEnemyVars *vars = self->pvars;

    func_L12_002F15C8(&vars->alert_timer);
    func_L12_002F15C8(&vars->idle_timer);
    if (self->state_time <= 0xFFFE)
        self->state_time = self->state_time + 1;
    func_L12_00326948(self, &vars->head_turn, 0, 0.03f, 0.3f);
    func_L12_003296A8(self, &vars->head_turn, 0, 1, 1.8f);
}

/* Wakes up every hopping enemy in the object's group by setting its alert flag. */
void hopping_enemy_alert_group(Moby *moby) {
    s32 mobyBase;
    s16 *ids;
    s16 *idList;

    if (moby->group == 0xFF)
        return;
    idList = g_moby_l12_group_lists[moby->group];
    if (idList == 0)
        return;
    ids = idList;
    mobyBase = g_moby_list_start;
    do {
        u32 offset = (*(u16 *)ids & 0x7FFF) << 8;

        if (*(s8 *)(mobyBase + offset + 0x20) >= 0) {
            if (*(s16 *)(mobyBase + offset + 0xAA) == 0x11EB /* moby class 4587 */)
                *(u16 *)(*(u32 *)(mobyBase + offset + 0x68) + 0x336) = 1;
        }
    } while (*ids++ >= 0);
}

/* Plays the death blast of the hopping enemy: sound, sparks and a puff of smoke, then removes it. */
void hopping_enemy_play_death_blast(Moby *obj) {
    char pos[16];
    union { VecQuad q; float f[4]; } offset;
    char dir[16];
    int color;
    if (((HoppingEnemyVars *)obj->pvars)->on_sphere)
        mat_get_euler_angles(obj->rot_rows, obj->rot);
    SetDeathBits(obj, 0, 3);
    PlayMobySound(1, 0, obj);
    offset.q = 0;
    offset.f[2] = 0.75f;
    matrix_mul_vec3(pos, &offset, obj->rot_rows);
    FastVecAdd(pos, pos, obj->position);
    part_spawn_explosion_with_sparks(obj, pos, -1, 0.3330000042915344f, 0.0f);
    FastVecSub(dir, obj->position, g_hero.motion.pos);
    vec_transform_and_set_height(obj, dir, dir, 0, 0.0f);
    vec_scale_to_length(dir, dir, 0.10000000894069672f);
    color = g_hero_l12_lock_flag ? math_random_int_below(0xFF) : 0xFF;
    part_spawn_masked_debris(obj, color & 0x1F, dir, 0xFF, 3.0f, 6.0f, 3.0f, 6.0f);
    DeleteMoby(obj);
}

/* func_L12_00428040 is defined in L12_003E1CB0-g8.c (it reads the group count through $gp). */

/* func_L12_004281D8 is defined in L12_003E1CB0-g8.c (it reads the colour pair through $gp). */

/* func_L12_00429A50 is defined in L12_00429A50-g8.c. */

/* func_L12_00429D60 is defined in L12_003E1CB0-g8.c. */

