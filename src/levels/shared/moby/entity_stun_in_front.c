#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "pvars/bot.h"
#include "pvars/falling_debris.h"
#include "pvars/infiltrator_lock.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "pvars/timed_path_puzzle.h"
#include "game/math.h"
#include "globals/callback_timer.h"

extern void DeleteMoby(void *object);
extern void moby_set_state(struct Moby *moby, int new_state, int sub_state);

extern CameraSystem g_camera_l04;
extern f32 g_timer_tick_step_l04 __attribute__((sda));

/* The group count is read through $gp here; the group table and the resident word are
   absolute, and the entity base (g_moby_pool_start_l03 in the -G0 sibling) is the bare `lui`/`lw` pair,
   a second name sized over 8 bytes with `sda` in this -G8 unit. */

extern int g_moby_group_count_l03 __attribute__((sda));

extern Moby *g_moby_pool_start_l03[3] __attribute__((sda));

extern unsigned short *g_moby_group_lists_l03[];

/* Puts into state 5 every entity of the object's group (state byte other than 1, kind byte
   below 2) that lies in front of it, within 1.0 ahead, 0.7 sideways and 0.5 up or down in the
   object's own frame, storing a1 at +0x374 of its state and clearing its halfword at +0x96. */
void entity_stun_in_front(Moby *obj, float value) {
    float offset[4];
    unsigned short *idPtr;
    Moby *entity;
    BotVars *entityVars;

    if (obj->group == 0xFF)
        return;
    for (idPtr = g_moby_group_lists_l03[obj->group];
         obj->group != 0xFF && obj->group <= g_moby_group_count_l03 && idPtr != 0 &&
         ((idPtr != 0 && (short)idPtr[-1] >= 0) || idPtr == g_moby_group_lists_l03[obj->group]);
         idPtr++) {
        entity = &g_moby_pool_start_l03[0][*idPtr & 0x7FFF];
        if (entity == 0)
            break;
        if (entity->state == BOT_WAITS_TO_BE_FOUND)
            continue;
        if (entity->behavior < BOT_ATTACKS) {
            FastVecSub(offset, entity->position, obj->position);
            vec_transform_by_object_or_given(obj, offset, offset, 0);
            if (offset[0] > 0.0f && offset[0] < 1.0f && math_fabs(offset[1]) < 0.7f &&
                math_fabs(offset[2]) < 0.5f) {
                entityVars = (BotVars *)entity->pvars;
                moby_set_state(entity, 5, 1);
                entityVars->dodge_yaw = value;
                entity->state_time = 0;
            }
        }
    }
}

/* Answers 1 when the resident word at 0x18A15C equals the object's state word at +0x358, or
   when the state of an entity of the object's group holds it at +0x198; 0 otherwise. */
int group_is_state_word_matching(Moby *obj) {
    BotVars *vars = obj->pvars;
    unsigned short *idPtr;
    Moby *entity;

    if ((int)g_hero.ground_moby == (s32)vars->work_place)
        return 1;
    if (obj->group == 0xFF)
        return 0;
    for (idPtr = g_moby_group_lists_l03[obj->group];
         obj->group != 0xFF && obj->group <= g_moby_group_count_l03 && idPtr != 0 &&
         ((idPtr != 0 && (short)idPtr[-1] >= 0) || idPtr == g_moby_group_lists_l03[obj->group]);
         idPtr++) {
        entity = &g_moby_pool_start_l03[0][*idPtr & 0x7FFF];
        if (entity == 0)
            break;
        if (*(int *)(entity->pvars + 0x198) == (s32)vars->work_place)
            return 1;
    }
    return 0;
}

/* Answers 0 when another entity of the object's group, whose state holds the same word at
   +0x358, is nearer to a1 than the object is; 1 otherwise. */
int group_is_nearest_to_target(Moby *obj, u8 *target) {
    BotVars *vars = obj->pvars;
    float ownDist;
    unsigned short *idPtr;
    Moby *entity;

    ownDist = vec_distance_xy(obj->position, target);
    for (idPtr = g_moby_group_lists_l03[obj->group];
         obj->group != 0xFF && obj->group <= g_moby_group_count_l03 && idPtr != 0 &&
         ((idPtr != 0 && (short)idPtr[-1] >= 0) || idPtr == g_moby_group_lists_l03[obj->group]);
         idPtr++) {
        entity = &g_moby_pool_start_l03[0][*idPtr & 0x7FFF];
        if (entity == 0)
            break;
        if (entity == obj)
            continue;
        if (*(int *)(entity->pvars + 0x358) == (s32)vars->work_place &&
            vec_distance_xy(entity->position, target) < ownDist)
            return 0;
    }
    return 1;
}

typedef struct { u8 b[0x10]; } MobyComputeOppositeLocals;

extern f32 g_moby_opposite_point_distance __attribute__((sda));

extern f32 g_attached_child_speed __attribute__((sda));

extern CameraSystem g_camera_l03 __attribute__((nosda));

extern void refresh_moby_spatial_bounds(u8 *);

/* Computes two points on opposite sides of the object, one along its direction and one against it. */
void moby_compute_opposite_points(Moby *obj, u8 *outA, u8 *outB) {
    MobyComputeOppositeLocals dirA;
    MobyComputeOppositeLocals dirB;

    vec_scale_to_length(dirA.b, obj->rot_rows, g_moby_opposite_point_distance);
    FastVecScale(dirB.b, dirA.b, -1.0f);
    FastVecAdd(outA, dirA.b, obj->position);
    FastVecAdd(outB, dirB.b, obj->position);
}

/* Moves the attached child object to a fixed spot, runs its callback if it has one, then refreshes it. */
void moby_update_attached_child(Moby *obj) {
    InfiltratorLockVars *vars = obj->pvars;
    Moby *child = (void *)vars->child;

    vec_scale_to_length(child->position, g_camera_l03.matrix[0], g_attached_child_speed);
    FastVecAdd(child->position, child->position, g_camera_l03.pos);
    if ((u32)child->update != 0)
        (vars->child->update)(child);
    refresh_moby_spatial_bounds((void *)vars->child);
}

/* updates the registered countdown state and clears its original completion flags */
void timer_tick_countdown(void) {
    CallbackTimer *timer = (CallbackTimer *)&g_camera_l04.target_look.camera;
    u32 mode = timer->keep;
    timer->unk_008 = 10000.0f;
    if (mode == 0) {
        timer->field0_c -= g_timer_tick_step_l04;
        if (timer->field0_c < 0.0f) timer->field0_c = 0.0f;
    } else {
        timer->keep = 0;
    }
    timer->unk_000 = 0;
}

/* The $gp float each of the two mutual twins reads (3.0f and 1.0f). */
extern f32 g_moby_point_ahead_scale __attribute__((sda));

extern f32 g_point_ahead_length __attribute__((sda));

/* Places a point at the object's position plus its direction scaled by a fixed amount. */
void moby_compute_point_ahead_scaled(Moby *obj, u8 *out) {
    FastVecScale(out, obj->rot_rows, g_moby_point_ahead_scale);
    FastVecAdd(out, out, obj->position);
}

/* The same body with vec_scale_to_length and 1.0f. */
void moby_compute_point_ahead_unit(u8 *obj, u8 *out) {
    vec_scale_to_length(out, obj + 0xC0, g_point_ahead_length);
    FastVecAdd(out, out, obj + 0x10);
}

extern f32 g_moby_hit_radius_scale __attribute__((sda));

/* Ages one entity: scales the rate the owner record holds by the shared $gp factor, drops
   the entity's own 1/240 timer, blends two matrix columns and then the three angles, and
   releases the entity when its 0xBC countdown runs out. */
void falling_debris_update_l03(Moby *obj) {
    FallingDebrisVars *vars = obj->pvars;
    MobyClass *owner = obj->pclass;

    obj->scale = owner->scale * g_moby_hit_radius_scale;
    vars->velocity_z = vars->velocity_z - PER_SEC_SQ(15);
    FastVecAdd(obj->position, obj->position, vars);
    FastVecAdd(obj->rot, obj->rot, vars->spin);
    obj->rot[0] = FastAddRotations(obj->rot[0], vars->spin[0]);
    obj->rot[1] = FastAddRotations(obj->rot[1], vars->spin[1]);
    obj->rot[2] = FastAddRotations(obj->rot[2], vars->spin[2]);
    obj->command = obj->command - 1;
    if (obj->command == 0)
        DeleteMoby(obj);
}

/* One sixteen-byte entry per path step: the step's type and the two nodes chosen for it. */
typedef struct {
    s32 type;
    s32 first;
    s32 second;
    s32 flag;
} PathEntry;


extern PathEntry g_path_entries[];

extern s32 g_path_puzzle_step_count __attribute__((sda));

extern s32 SelectUnusedTableEntry(u8 *, u32, s32, u32 *, s32);

/* Clears the entries of the first g_path_puzzle_step_count path steps and refills them by type, with
   SelectUnusedTableEntry (a neighbour of a node that is not on the path): type 1 picks one
   neighbour of the step's path node, type 2 also a neighbour of that pick, type 3 a second
   neighbour of the path node other than the first. */
/* Fills in the path choices for each step: picks one or two neighbouring nodes depending on the step type. */
void SelectPathStepNodes(Moby *obj) {
    TimedPathPuzzleVars *state = obj->pvars;
    s32 i;
    u32 node, prev, prev2;

    for (i = 0; i < g_path_puzzle_step_count; i++) {
        g_path_entries[i].first = -1;
        g_path_entries[i].second = -1;
        g_path_entries[i].flag = -1;
        node = state->path[i];
        switch (g_path_entries[i].type) {
        case 1:
            g_path_entries[i].first = SelectUnusedTableEntry(obj, node, i, 0, 0);
            break;
        case 2:
            g_path_entries[i].first = SelectUnusedTableEntry(obj, node, i, 0, 0);
            prev = g_path_entries[i].first;
            g_path_entries[i].second = SelectUnusedTableEntry(obj, prev, i, &prev, 1);
            break;
        case 3:
            g_path_entries[i].first = SelectUnusedTableEntry(obj, node, i, 0, 0);
            prev2 = g_path_entries[i].first;
            g_path_entries[i].second = SelectUnusedTableEntry(obj, node, i, &prev2, 1);
            break;
        }
    }
}
