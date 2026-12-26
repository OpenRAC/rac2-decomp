#include "names.h"
/* func_PAL_L04_00408A58, the PAL copy of func_L04_004045E0: the same C, where func_L04_00403530
   becomes func_PAL_L04_00407940; func_L04_004027B0 becomes func_PAL_L04_00406B68;
   func_L04_00400EE0 becomes func_PAL_L04_00405268; func_L04_004044B8 becomes
   func_PAL_L04_00408930; func_L04_00404100 becomes func_PAL_L04_00408578; 300 becomes 250. */
#include "common.h"
#include "structs/moby.h"
#include "pvars/enemy_hoverbike.h"
#include "structs/vector.h"

typedef struct { VecQuad v[3]; } __attribute__((aligned(16))) Axes4045E0;

extern char g_camera_l04_position[];
extern VecQuad g_collision_quad;
extern const Axes4045E0 g_hoverbike_axes;

extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);
extern int coll_test_point(void *, int, void *, float);
extern void racer_compute_route_lengths(u8 *);
extern void FastVecScale(void *, void *, float);
extern float math_random_float_range(float, float);
extern void UpdateRouteFollowerPace_pal(u8 *, u8 *);
extern void racer_update_boost_pad_contact_pal(u8 *, u8 *);
extern void hoverbike_update_racing_movement_pal(u8 *, u8 *);
extern void racer_update_checkpoint_progress_pal(u8 *, u8 *);
extern void racer_update_bike_lean_pal(u8 *, u8 *);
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
        Axes4045E0 axes;
        f32 d[4];
    } u;
    f32 scale;
    f32 f;
    int k;
    int i;
    VecQuad t0, t1, t2;
    int j;
    f32 *q;

    moby->scale = *(f32 *)((u8 *)moby->pclass + 0x24) * 0.25f;
    moby->update_dist = 0xFF;
    moby->draw_dist = 0x7F;
    if (moby->in_view != 0 && fast_vec_dist(moby->position, g_camera_l04_position) < 9.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 8;
    }
    if ((u8 *)vars->target != 0) {
        if (((u8 *)vars->target)[0x20] == 1 || ((u8 *)vars->target)[0x20] == 4 || ((u8 *)vars->target)[0x20] == 0)
            return;
        if (((u8 *)vars->target)[0x20] == 2 && (u8)(((u8 *)vars->target)[0xBC] - 5) < 2)
            (vars->unk_1B8)++;
    }
    switch (moby->state) {
    case 0:
        if (coll_test_point(moby->position, 4, moby, vars->radius))
            *(VecQuad *)moby->position = g_collision_quad;
        *(VecQuad *)vars->unk_0B0 = *(VecQuad *)moby->position;
        *(VecQuad *)vars->unk_0C0 = *(VecQuad *)moby->rot;
        dst = ((u8 *)vars->unk_200);
        ph = (f32 *)((u8 *)vars + 0x184);
        racer_compute_route_lengths(moby);
        moby->state = 1;
        *(s32 *)&vars->info.aim_height = 0;
        t0 = g_hoverbike_axes.v[0];
        t1 = g_hoverbike_axes.v[1];
        t2 = g_hoverbike_axes.v[2];
        moby->flags |= 0x41;
        moby->lod_dist = 1;
        u.axes.v[0] = t0;
        u.axes.v[1] = t1;
        u.axes.v[2] = t2;
        scale = moby->scale / *(f32 *)((u8 *)moby->pclass + 0x24);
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
        if ((u8 *)vars->target != 0 && ((u8 *)vars->target)[0x20] == 2 && ((u8 *)vars->target)[0xBC] == 0)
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
                (vars->unk_244 != 0 ? 15.0f : 5.0f);
            vars->target_distance = f;
            anim_sample_key_track(f, *(f32 *)(vars->route + 0x1C), vars->route,
                          &vars->old_index, (u8 *)vars + 0x118, vars->unk_0F0);
        }
        if (moby->state_time >= 250 && (e = (u8 *)vars->target) != 0) {
            pos = ((u8 *)moby->position);
            es = e->pvars;
            FastVecSub(u.d, pos, e->position);
            if (fast_bsphere_check(pos, 60.0f) == -1 && FastVecDot(u.d, u.d) > 25.0f) {
                moby->collision = *(s32 *)((u8 *)moby->pclass + 0x10);
                moby->flags = (moby->flags & 0xFFBE) | 0x1400;
                if ((u8 *)vars->child != 0)
                    *(u16 *)((u8 *)vars->child + 0x34) &= 0xFFBE;
                FindNearestRoutePoint(moby, es, &vars->anim_id, &vars->anim_frame, &vars->unk_11C, (void *)vars->mode);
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
