#include "common.h"
#include "structs/music.h"
#include "units.h"
#include "pvars/path_enemy.h"
#include "structs/moby.h"
#include "pvars/hopping_enemy.h"
#include "pvars/robot_guard.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/animation.h"
#include "game/collision.h"
#include "pvars/spatial_trigger.h"

extern void part_spawn_masked_debris(void *, int, void *, float, float, float, float, int);


typedef struct L12Settings {
    u8 pad[0x7C];
    s8 x, y, z, w;
} L12Settings;

/* Level data. */
extern s32 g_moby_pool_start_l12 __attribute__((sda));
extern s32 g_spherical_world_l12 __attribute__((sda));
extern u8 g_paths_l12[];
extern s16 *g_moby_group_lists_l12[];


extern void trigger_apply_settings_to_object();


/* Picks which path point the enemy should walk to next: the one it is on, the nearest one, or the nearest one it can see. */
void enemy_choose_nearest_visible_path_point(Moby *moby) {
    RobotGuardVars *state = moby->pvars;
    u8 *path = *(u8 **)(g_paths_l12 + (state->path << 2));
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

/* Tries to take the shared attack slot for this group so only one member attacks at a time. */
void group_try_claim_attack_slot(Moby *moby) {
    Moby *self = moby;
    RobotGuardVars *vars = self->pvars;
    s32 ownerIndex = *vars->attacker_slot;

    if (ownerIndex != -1) {
        s32 mobyBase = g_moby_pool_start_l12;
        Moby *owner = (Moby *)((u32)mobyBase + (ownerIndex << 8));

        if (owner != 0) {
            u8 ownerState = owner->state;

            if (ownerState != MOBY_FREE) {
                if (ownerState != MOBY_DELETED) {
                    if (ownerIndex != (((s32)self - mobyBase) >> 8))
                        return;
                }
            }
        }
    }
    moby_set_state(self, 0xF, 5);
    {
        s32 selfIndex = ((s32)self - g_moby_pool_start_l12) >> 8;

        vars->attack_turn_timer = 0x12C;
        *vars->attacker_slot = selfIndex;
    }
}

/* Gives the shared group attack slot back if this enemy is holding it. */
void group_release_attack_slot(Moby *moby) {
    s32 *slot = ((RobotGuardVars *)moby->pvars)->attacker_slot;

    if (*slot == (((s32)moby - g_moby_pool_start_l12) >> 8))
        *slot = -1;
}

/* Turns two of the object's flags on or off, and sets its colour/direction bytes, from the settings given by a trigger. */
void trigger_apply_settings_to_object(int index, L12Settings *settings, int enable) {
    Moby *obj = (u8 *)(g_moby_pool_start_l12 + (index << 8));

    if (!obj)
        return;
    if (enable) {
        if (settings->x > 0)
            obj->flags &= ~MOBY_NO_UPDATE;
        else if (settings->x < 0)
            obj->flags |= MOBY_NO_UPDATE;
        if (settings->y > 0 && (!obj || !obj->pclass ||
            obj->pclass->type != MOBY_TYPE_WATER)) {
            obj->in_view = 1;
            obj->flags &= ~MOBY_HIDDEN;
        } else if (settings->y < 0 && (!obj || !obj->pclass ||
                   obj->pclass->type != MOBY_TYPE_WATER)) {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
        }
        if (settings->w > 0 && obj->pclass)
            obj->collision = obj->pclass->collision;
        else if (settings->w < 0 && obj->pclass)
            obj->collision = 0;
    } else {
        if (settings->x > 0 && (!obj->pclass ||
            obj->pclass->type != MOBY_TYPE_WATER))
            obj->flags |= MOBY_NO_UPDATE;
        else if (settings->x < 0 && (!obj || !obj->pclass ||
                 obj->pclass->type != MOBY_TYPE_WATER))
            obj->flags &= ~MOBY_NO_UPDATE;
        if (settings->y > 0 && (!obj || !obj->pclass ||
            obj->pclass->type != MOBY_TYPE_WATER)) {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
        } else if (settings->y < 0 && (!obj || !obj->pclass ||
                   obj->pclass->type != MOBY_TYPE_WATER)) {
            obj->in_view = 1;
            obj->flags &= ~MOBY_HIDDEN;
        }
        if (settings->w > 0)
            obj->collision = 0;
        else if (settings->w < 0)
            obj->collision = obj->pclass->collision;
    }
}

/* An entry of rilgar_moby_groups: the number of a moby, and a mark on the last one. */
#define GROUP_MOBY(entry) ((entry) & 0x7FFF)
#define GROUP_GOES_ON(entry) ((s16)(entry) >= 0)

/* Applies a trigger's settings to every object in one group list. */
/* rac1-decomp src/overlays/shared/trigger_switches_and_hoverboard.c: apply_spatial_trigger_to_moby_list() */
void trigger_apply_settings_to_group(Moby *trigger_moby, SpatialTriggerVars *trigger, int group, int inside) {
    u16 *entry = g_moby_group_lists_l12[group];
    if (entry != 0) {
        do {
            trigger_apply_settings_to_object(GROUP_MOBY(*entry), trigger, inside);
        } while (GROUP_GOES_ON(*entry++));
    }
}


/* Updates the enemy's timers and counts up its age, stopping at the maximum. */
void enemy_tick_timers_age(Moby *moby) {
    gfx_update_color_fade(moby, (&((PathEnemyVars *)moby->pvars)->fade));
    if (moby->state_time <= 0xFFFE)
        moby->state_time = moby->state_time + 1;
}

/* Near miss: nonmatching/levels/func_L12_0041A578.c - the scan and the returns are right,
   the index lives in $a2 here against retail's in-place `addiu $a1,$a1,1`, and this cc1
   folds the loop back into the float test (`bc1fl`) where retail keeps `bc1t` + `b`. */


/* Adds one to a counter on every Space Tourist in the group. */
void tourist_increment_counters(s32 groupId) {
    s16 *ids = g_moby_group_lists_l12[groupId];
    s32 mobyBase;

    if (ids == 0)
        return;
    mobyBase = g_moby_pool_start_l12;
    do {
        u32 offset = (*(u16 *)ids & 0x7FFF) << 8;

        if (*(s16 *)(mobyBase + offset + 0xAA) == MOBY_CLASS_SPACE_TOURIST) {
            u8 *vars = (u8 *)*(u32 *)(mobyBase + offset + 0x68);

            *(u32 *)(vars + 0x798) = *(u32 *)(vars + 0x798) + 1;
        }
    } while (*ids++ >= 0);
}


/* Counts down the enemy's timers, ages it, and updates its glow effects. */
void hopping_enemy_tick_timers(Moby *moby) {
    Moby *self = moby;
    HoppingEnemyVars *vars = self->pvars;

    FastDecTimer(&vars->alert_timer);
    FastDecTimer(&vars->idle_timer);
    if (self->state_time <= 0xFFFE)
        self->state_time = self->state_time + 1;
    joint_turn_update(self, &vars->head_turn, 0, 0.03f, 0.3f);
    joint_turn_set_cheat_scale(self, &vars->head_turn, 0, 1, 1.8f);
}

/* Wakes up every hopping enemy in the object's group by setting its alert flag. */
void hopping_enemy_alert_group(Moby *moby) {
    s32 mobyBase;
    s16 *ids;
    s16 *idList;

    if (moby->group == 0xFF)
        return;
    idList = g_moby_group_lists_l12[moby->group];
    if (idList == 0)
        return;
    ids = idList;
    mobyBase = g_moby_pool_start_l12;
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
    part_spawn_explosion_with_sparks(obj, pos, -1, 0.333f, 0.0f);
    FastVecSub(dir, obj->position, g_hero.motion.pos);
    vec_transform_and_set_height(obj, dir, dir, 0, 0.0f);
    vec_scale_to_length(dir, dir, PER_SEC(6));
    color = g_spherical_world_l12 ? math_random_int_below(0xFF) : 0xFF;
    part_spawn_masked_debris(obj, color & 0x1F, dir, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    DeleteMoby(obj);
}
