#include "common.h"
#include "pvars/enemy_hoverbike.h"
#include "structs/moby.h"
#include "structs/vector.h"

typedef struct { VecQuad v[3]; } __attribute__((aligned(16))) Axes4045E0;

extern char g_camera_l04_position[];
extern VecQuad g_collision_quad;
/* const: retail loads the three rows past the flag stores before them. */
extern const Axes4045E0 g_hoverbike_axes;

extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);
extern int coll_test_point(void *, int, void *, float);
extern void racer_compute_route_lengths(u8 *);
extern void FastVecScale(void *, void *, float);
extern float math_random_float_range(float, float);
extern void UpdateRouteFollowerPace(u8 *, u8 *);
extern void racer_update_boost_pad_contact(u8 *, u8 *);
extern void hoverbike_update_racing_movement(u8 *, u8 *);
extern void racer_update_checkpoint_progress(u8 *, u8 *);
extern void racer_update_bike_lean(u8 *, u8 *);
extern s32 FindNearestRoutePointIndex(void *, void *, s32);
extern float IntToFloat(int);
extern void anim_sample_key_track(float, float, void *, void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern int fast_bsphere_check(void *, float);
extern float FastVecDot(void *, void *);
extern void FindNearestRoutePoint(u8 *, u8 *, void *, void *, void *, void *);

/* Update of the path follower: state 0 lands it, scales its three axes and draws six random
   phases; state 2 runs its behaviours while the leader is not waiting; state 3 walks to the
   nearest path node and, after 300 frames, leaves for the leader once it is 5 units away and
   out of sight; state 4 drops both targets. The leader's own state can hold it entirely. */
/* Updates the enemy hoverbike that follows a race path behind its leader. */
void enemy_hoverbike_update(Moby *bike)
{
    EnemyHoverbikeVars *vars = bike->pvars;
    Moby *leader;
    u8 *leader_vars;
    u8 *pos;
    u8 *dst;
    u8 *src;
    f32 *phases;
    union {
        Axes4045E0 axes;
        f32 d[4];
    } u;
    f32 scale;
    f32 target_distance;
    int nearest_point;
    int i;
    VecQuad axis_row0, axis_row1, axis_row2;
    int j;
    f32 *phase_ptr;

    bike->scale = bike->pclass->scale * 0.25f;
    bike->update_dist = 0xFF;
    bike->draw_dist = 0x7F;
    if (bike->in_view != 0 && fast_vec_dist(bike->position, g_camera_l04_position) < 9.0f) {
        moby_update_ground_check(bike);
        bike->shadow_range = 8;
    }
    if ((void *)vars->target != 0) {
        if ((((u8 *)(void *)vars->target))[0x20] == 1 || (((u8 *)(void *)vars->target))[0x20] == 4 || (((u8 *)(void *)vars->target))[0x20] == 0)
            return;
        if ((((u8 *)(void *)vars->target))[0x20] == 2 && (u8)((((u8 *)(void *)vars->target))[0xBC] - 5) < 2)
            (vars->place_penalty)++;
    }
    switch (bike->state) {
    case 0:
        if (coll_test_point(bike->position, 4, bike, vars->radius))
            *(VecQuad *)bike->position = g_collision_quad;
        *(VecQuad *)vars->saved_position = *(VecQuad *)bike->position;
        *(VecQuad *)vars->saved_rotation = *(VecQuad *)bike->rot;
        dst = ((u8 *)vars->left_trail);
        phases = (f32 *)(vars->phases);
        racer_compute_route_lengths(bike);
        bike->state = 1;
        *(s32 *)&vars->info.aim_height = 0;
        axis_row0 = g_hoverbike_axes.v[0];
        axis_row1 = g_hoverbike_axes.v[1];
        axis_row2 = g_hoverbike_axes.v[2];
        bike->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        bike->lod_dist = 1;
        u.axes.v[0] = axis_row0;
        u.axes.v[1] = axis_row1;
        u.axes.v[2] = axis_row2;
        scale = bike->scale / bike->pclass->scale;
        src = (u8 *)&u.axes;
        for (i = 2; i >= 0; i--) {
            FastVecScale(dst, src, scale);
            src += 0x10;
            dst += 0x10;
        }
        phase_ptr = phases;
        for (j = 5; j >= 0; j--)
            *phase_ptr++ = math_random_float_range(0.0f, 1.0f);
        return;
    case 1:
        break;
    case 2:
        if ((void *)vars->target != 0 && (((u8 *)(void *)vars->target))[0x20] == 2 && (((u8 *)(void *)vars->target))[0xBC] == 0)
            return;
        UpdateRouteFollowerPace(bike, vars);
        racer_update_boost_pad_contact(bike, vars);
        hoverbike_update_racing_movement(bike, vars);
        racer_update_checkpoint_progress(bike, vars);
        racer_update_bike_lean(bike, vars);
        return;
    case 3:
        if (bike->state_time == 0) {
            nearest_point = FindNearestRoutePointIndex(bike, vars->route, 1);
            *(VecQuad *)bike->position = *(VecQuad *)(((u8 *)vars->route) + nearest_point * 16 + 0x10);
            target_distance = IntToFloat(nearest_point) * *(f32 *)(((u8 *)vars->route) + 0x1C) +
                (vars->near_hero != 0 ? 15.0f : 5.0f);
            vars->target_distance = target_distance;
            anim_sample_key_track(target_distance, *(f32 *)(((u8 *)vars->route) + 0x1C), vars->route,
                          &vars->old_index, &vars->route_node, vars->route_target);
        }
        if (bike->state_time >= 300 && (leader = (void *)vars->target) != 0) {
            pos = bike->position;
            leader_vars = leader->pvars;
            FastVecSub(u.d, pos, leader->position);
            if (fast_bsphere_check(pos, 60.0f) == -1 && FastVecDot(u.d, u.d) > 25.0f) {
                bike->collision = bike->pclass->collision;
                bike->flags = (bike->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1400;
                if ((void *)vars->child != 0)
                    vars->child->flags &= 0xFFBE;
                FindNearestRoutePoint(bike, leader_vars, &vars->anim_id, &vars->anim_frame, &vars->race_distance, (void *)vars->mode);
                bike->state = 2;
            }
        }
        (bike->state_time)++;
        break;
    case 4:
        bike->anim_speed = 0;
        if ((void *)vars->child != 0)
            *(s32 *)(((u8 *)(void *)vars->child) + 0x48) = 0;
        bike->state = 1;
        break;
    }
}
