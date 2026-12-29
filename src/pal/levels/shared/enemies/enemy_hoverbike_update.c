#include "common.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/math.h"
#include "globals/hoverbike_axes.h"
/* enemy_hoverbike_update_pal, the PAL copy of enemy_hoverbike_update: the same C, where UpdateRouteFollowerPace
   becomes UpdateRouteFollowerPace_pal; racer_update_boost_pad_contact becomes racer_update_boost_pad_contact_pal;
   hoverbike_update_racing_movement becomes hoverbike_update_racing_movement_pal; racer_update_checkpoint_progress becomes
   racer_update_checkpoint_progress_pal; racer_update_bike_lean becomes racer_update_bike_lean_pal; 300 becomes 250. */
#include "structs/moby.h"
#include "pvars/enemy_hoverbike.h"
#include "structs/vector.h"
#include "game/particles.h"

extern CameraSystem g_camera_l04;
extern CollisionHit g_collision_hit_l04;
extern const HoverbikeAxes g_hoverbike_axes;

extern void UpdateRouteFollowerPace_pal(u8 *, u8 *);
extern void racer_update_boost_pad_contact_pal(u8 *, u8 *);
extern void hoverbike_update_racing_movement_pal(u8 *, u8 *);
extern void racer_update_checkpoint_progress_pal(u8 *, u8 *);
extern void racer_update_bike_lean_pal(u8 *, u8 *);
extern void FindNearestRoutePoint(u8 *, u8 *, void *, void *, void *, void *);

/* Update of the path follower: state 0 lands it, scales its three axes and draws six random
   phases; state 2 runs its behaviours while the leader is not waiting; state 3 walks to the
   nearest path node and, after 300 frames, leaves for the leader once it is 5 units away and
   out of sight; state 4 drops both targets. The leader's own state can hold it entirely. */
void enemy_hoverbike_update_pal(Moby *bike)
{
    EnemyHoverbikeVars *vars = bike->pvars;
    Moby *leader;
    u8 *leader_vars;
    u8 *pos;
    u8 *dst;
    u8 *src;
    f32 *ph;
    union {
        HoverbikeAxes axes;
        f32 d[4];
    } u;
    f32 scale;
    f32 f;
    int nearest_point;
    int i;
    VecQuad axis_row0, axis_row1, axis_row2;
    int j;
    f32 *phase_ptr;

    bike->scale = bike->pclass->scale * 0.25f;
    bike->update_dist = 0xFF;
    bike->draw_dist = 0x7F;
    if (bike->in_view != 0 && fast_vec_dist(bike->position, g_camera_l04.pos) < 9.0f) {
        moby_update_ground_check(bike);
        bike->shadow_range = 8;
    }
    if ((void *)vars->target != 0) {
        if (vars->target->state == 1 || vars->target->state == 4 || vars->target->state == 0)
            return;
        if (vars->target->state == 2 && (u8)(((u8 *)vars->target)[0xBC] - 5) < 2)
            vars->place_penalty++;
    }
    switch (bike->state) {
    case 0:
        if (coll_test_point(bike->position, 4, bike, vars->radius))
            vec_copy(bike->position, ((u8 *)&g_collision_hit_l04 + 0x30));
        vec_copy(vars->start_position, bike->position);
        vec_copy(vars->start_rotation, bike->rot);
        dst = ((u8 *)vars->left_trail);
        ph = (f32 *)vars->phases;
        racer_compute_route_lengths(bike);
        bike->state = 1;
        vars->info.aim_height = 0;
        axis_row0 = g_hoverbike_axes.rows[0];
        axis_row1 = g_hoverbike_axes.rows[1];
        axis_row2 = g_hoverbike_axes.rows[2];
        bike->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        bike->lod_dist = 1;
        u.axes.rows[0] = axis_row0;
        u.axes.rows[1] = axis_row1;
        u.axes.rows[2] = axis_row2;
        scale = bike->scale / bike->pclass->scale;
        src = (u8 *)&u.axes;
        for (i = 2; i >= 0; i--) {
            FastVecScale(dst, src, scale);
            src += 0x10;
            dst += 0x10;
        }
        phase_ptr = ph;
        for (j = 5; j >= 0; j--)
            *phase_ptr++ = math_random_float_range(0.0f, 1.0f);
        return;
    case 1:
        break;
    case 2:
        if ((u8 *)vars->target != 0 && vars->target->state == 2 && ((u8 *)vars->target)[0xBC] == 0)
            return;
        UpdateRouteFollowerPace_pal(bike, vars);
        racer_update_boost_pad_contact_pal(bike, vars);
        hoverbike_update_racing_movement_pal(bike, vars);
        racer_update_checkpoint_progress_pal(bike, vars);
        racer_update_bike_lean_pal(bike, vars);
        return;
    case 3:
        if (bike->state_time == 0) {
            nearest_point = FindNearestRoutePointIndex(bike, vars->route, 1);
            vec_copy(bike->position, &vars->route->points[nearest_point]);
            f = IntToFloat(nearest_point) * vars->route->points[0].w +
                (vars->near_hero != 0 ? 15.0f : 5.0f);
            vars->route_distance = f;
            anim_sample_key_track(f, vars->route->points[0].w, vars->route,
                          &vars->route_key, &vars->route_fraction, vars->route_point);
        }
        if (bike->state_time >= 250 && (leader = vars->target) != 0) {
            pos = (bike->position);
            leader_vars = leader->pvars;
            FastVecSub(u.d, pos, leader->position);
            if (fast_bsphere_check(pos, 60.0f) == -1 && FastVecDot(u.d, u.d) > 25.0f) {
                bike->collision = bike->pclass->collision;
                bike->flags = (bike->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1400;
                if ((void *)vars->rider != 0)
                    vars->rider->flags &= 0xFFBE;
                FindNearestRoutePoint(bike, leader_vars, &vars->course_path, &vars->course_point, &vars->race_distance, (void *)vars->lap);
                bike->state = 2;
            }
        }
        bike->state_time++;
        break;
    case 4:
        bike->anim_speed = 0;
        if ((void *)vars->rider != 0)
            *(s32 *)((u8 *)vars->rider + 0x48) = 0;
        bike->state = 1;
        break;
    }
}
