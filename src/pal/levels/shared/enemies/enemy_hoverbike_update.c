#include "common.h"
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

extern char g_camera_l04_position[];
extern VecQuad g_collision_quad;
extern const HoverbikeAxes g_hoverbike_axes;

extern void racer_compute_route_lengths(u8 *);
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
void enemy_hoverbike_update_pal(Moby *moby)
{
    EnemyHoverbikeVars *vars = moby->pvars;
    Moby *e;
    u8 *es;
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
    int k;
    int i;
    VecQuad t0, t1, t2;
    int j;
    f32 *q;

    moby->scale = moby->pclass->scale * 0.25f;
    moby->update_dist = 0xFF;
    moby->draw_dist = 0x7F;
    if (moby->in_view != 0 && fast_vec_dist(moby->position, g_camera_l04_position) < 9.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 8;
    }
    if ((u8 *)vars->target != 0) {
        if (vars->target->state == 1 || vars->target->state == 4 || vars->target->state == 0)
            return;
        if (vars->target->state == 2 && (u8)(((u8 *)vars->target)[0xBC] - 5) < 2)
            (vars->place_penalty)++;
    }
    switch (moby->state) {
    case 0:
        if (coll_test_point(moby->position, 4, moby, vars->radius))
            *(VecQuad *)moby->position = g_collision_quad;
        *(VecQuad *)vars->saved_position = *(VecQuad *)moby->position;
        *(VecQuad *)vars->saved_rotation = *(VecQuad *)moby->rot;
        dst = ((u8 *)vars->left_trail);
        ph = (f32 *)(vars->phases);
        racer_compute_route_lengths(moby);
        moby->state = 1;
        *(s32 *)&vars->info.aim_height = 0;
        t0 = g_hoverbike_axes.unk_000[0];
        t1 = g_hoverbike_axes.unk_000[1];
        t2 = g_hoverbike_axes.unk_000[2];
        moby->flags |= 0x41;
        moby->lod_dist = 1;
        u.axes.unk_000[0] = t0;
        u.axes.unk_000[1] = t1;
        u.axes.unk_000[2] = t2;
        scale = moby->scale / moby->pclass->scale;
        src = (u8 *)&u.axes;
        for (i = 2; i >= 0; i--) {
            FastVecScale(dst, src, scale);
            src += 0x10;
            dst += 0x10;
        }
        q = ph;
        for (j = 5; j >= 0; j--)
            *q++ = math_random_float_range(0.0f, 1.0f);
        return;
    case 1:
        break;
    case 2:
        if ((u8 *)vars->target != 0 && vars->target->state == 2 && ((u8 *)vars->target)[0xBC] == 0)
            return;
        UpdateRouteFollowerPace_pal(moby, vars);
        racer_update_boost_pad_contact_pal(moby, vars);
        hoverbike_update_racing_movement_pal(moby, vars);
        racer_update_checkpoint_progress_pal(moby, vars);
        racer_update_bike_lean_pal(moby, vars);
        return;
    case 3:
        if (moby->state_time == 0) {
            k = FindNearestRoutePointIndex(moby, vars->route, 1);
            *(VecQuad *)moby->position = *(VecQuad *)(vars->route + k * 16 + 0x10);
            f = IntToFloat(k) * *(f32 *)(vars->route + 0x1C) +
                (vars->near_hero != 0 ? 15.0f : 5.0f);
            vars->target_distance = f;
            anim_sample_key_track(f, *(f32 *)(vars->route + 0x1C), vars->route,
                          &vars->old_index, &vars->route_node, vars->route_target);
        }
        if (moby->state_time >= 250 && (e = (u8 *)vars->target) != 0) {
            pos = ((u8 *)moby->position);
            es = e->pvars;
            FastVecSub(u.d, pos, e->position);
            if (fast_bsphere_check(pos, 60.0f) == -1 && FastVecDot(u.d, u.d) > 25.0f) {
                moby->collision = moby->pclass->collision;
                moby->flags = (moby->flags & 0xFFBE) | 0x1400;
                if ((u8 *)vars->child != 0)
                    vars->child->flags &= 0xFFBE;
                FindNearestRoutePoint(moby, es, &vars->anim_id, &vars->anim_frame, &vars->race_distance, (void *)vars->mode);
                moby->state = 2;
            }
        }
        (moby->state_time)++;
        break;
    case 4:
        *(s32 *)&moby->anim_speed = 0;
        if ((u8 *)vars->child != 0)
            *(s32 *)((u8 *)vars->child + 0x48) = 0;
        moby->state = 1;
        break;
    }
}
