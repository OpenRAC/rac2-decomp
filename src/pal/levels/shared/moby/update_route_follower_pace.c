/* func_PAL_L04_00407940, the PAL copy of func_L04_00403530: the same C for 50 Hz, with the per-frame speeds scaled by 6/5 and the frame counts by 5/6. */
#include "common.h"
#include "pvars/enemy_hoverbike.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* Own unit: the branch to the padding nop after the 15.0f constant needs -frac2-hazard-labels. */



extern int g_is_pal_video MACRO_ADDR;
extern int g_current_lap __attribute__((sda));

extern void UpdateRacerRouteChoice_pal(void *);
extern float IntToFloat(int);
extern int GetCollHitMaterial(void);
extern float math_fabs(float);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern float fast_arc_tan(float, float);
extern float fast_subtract_rotations(float, float);
extern void anim_start_blended(void *, int, int, int);
extern int vec_find_nearest_point_index(void *, void *);
extern float fast_vec_dist(void *, void *);
extern float math_distance_to_line(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecCross(void *, void *, void *);
extern float vec_distance_xy(void *, void *);
extern void anim_sample_key_track(float, float, void *, void *, void *, void *);
extern float FastDiffRots(float, float);
extern int FindNearestRoutePointIndex(void *, void *, int);
extern float math_random_float_range(float, float);
extern int FloatToInt(float);
extern float FastAddRotations(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern void add_vectors(void *, void *, void *);

/* Paces a route follower: derives its speed from the time left and from a peer at +0x164,
   steers its lateral offset (+0x16C) and advances its point on the route at +0x110. */
void UpdateRouteFollowerPace_pal(Moby *moby, EnemyHoverbikeVars *vars)
{
    float to_next[4], to_peer[4], cross[4], tmp[4];
    unsigned char *peer_vars;
    float speed, distance;
    int i, neighbor, next, old_index;

    if (vars->unk_180)
        (vars->unk_180)--;
    if (vars->unk_17E)
        (vars->unk_17E)--;
    {
        float extra = vars->unk_2D0;

        if (g_is_pal_video)
            speed = (vars->unk_1B4 - vars->unk_11C)
                    / ((vars->unk_1B0 + extra) - (float)vars->unk_1B8 * 0.02f);
        else
            speed = (vars->unk_1B4 - vars->unk_11C)
                    / ((vars->unk_1B0 + extra) - (float)vars->unk_1B8 * 0.016666668f);
    }
    vars->speed_2D4 = speed;
    if (speed < 6.645f)
        vars->speed_2D4 = 6.645f;
    if (vars->unk_1C0 > 0)
        return;

    UpdateRacerRouteChoice_pal(moby);

    if (speed < 0.0f
        || (speed >= 22.15f && vars->mode >= 2
            && vars->unk_11C / vars->unk_1B4 > 0.66f))
        speed = 22.15f;
    if (speed > 28.15f)
        speed = 28.15f;
    if (speed < 13.29f)
        speed = 13.29f;
    vars->cap = speed * 0.020000001f - IntToFloat(vars->unk_0A2 - 1) * 0.014f;

    if ((unsigned char *)vars->target && !vars->unk_0A5 && GetCollHitMaterial() != 5) {
        float delta;
        Moby *peer = (unsigned char *)vars->target;

        peer_vars = peer->pvars;
        delta = *(float *)(peer_vars + 0x310) - vars->unk_11C;
        /* Re-reading the peer's state here lets jump threading skip the identical test below. */
        if (vars->unk_11C + 12.0f < *(float *)(peer_vars + 0x310)
            && vars->unk_11C > *(float *)(peer_vars + 0x310) - 150.0f
            && g_current_lap >= vars->mode
            && *(unsigned char **)(peer_vars + 0x730) != moby
            && ((unsigned char *)vars->target)[0xBC] == 5)
            vars->cap += (delta - 12.0f) * 0.002f;
        if (((unsigned char *)vars->target)[0xBC] == 5 && !*(int *)(peer_vars + 0x724) && delta > 1.0f && delta < 10.0f) {
            *(unsigned char **)(peer_vars + 0x734) = moby;
            *(int *)(peer_vars + 0x720) = 1;
        }
        if (vars->unk_168 && vars->unk_0A2 != 1 && math_fabs(delta) < 10.0f
            && vars->mode >= g_current_lap) {
            int closest;

            vars->cap += (delta * 0.020000001f) + (delta * 0.020000001f);
            if (vars->unk_11C > *(float *)(peer_vars + 0x310) && !vars->unk_180
                && !vars->unk_17E && (unsigned char *)vars->child) {
                float lead = vars->unk_11C - *(float *)(peer_vars + 0x310);

                if (lead < 10.0f && lead > 2.0f && !math_random_int_below(1)) {
                    Moby *target = (unsigned char *)vars->target;
                    float angle = fast_subtract_rotations(moby->rot[2],
                                                fast_arc_tan(target->position[0] - moby->position[0],
                                                              target->position[1] - moby->position[1]));

                    if (angle > 0.0f)
                        anim_start_blended((unsigned char *)vars->child, 8, 0, 10);
                    else
                        anim_start_blended((unsigned char *)vars->child, 7, 0, 10);
                    vars->unk_180 = (math_random_int_range(120, 180) * 5 + 2) / 6;
                } else if (vars->unk_11C - *(float *)(peer_vars + 0x310) > -5.0f && !math_random_int_below(3)) {
                    Moby *target = (unsigned char *)vars->target;
                    float angle = fast_subtract_rotations(moby->rot[2],
                                                fast_arc_tan(target->position[0] - moby->position[0],
                                                              target->position[1] - moby->position[1]));

                    if (angle > 0.0f)
                        anim_start_blended((unsigned char *)vars->child, 5, 0, 10);
                    else
                        anim_start_blended((unsigned char *)vars->child, 6, 0, 10);
                    vars->unk_180 = (math_random_int_range(120, 300) * 5 + 2) / 6;
                } else
                    vars->unk_180 = 50;
            }
            *(VecQuad *)to_next = *(VecQuad *)((unsigned char *)vars->target + 0x10);
            closest = vec_find_nearest_point_index(to_next, vars->route);
            if (closest == 0 || closest == *(int *)(vars->route + 0) - 1)
                vars->unk_16C = 0;
            else {
                float next_dist, prev_dist;
                int prev;

                next = closest + 1;
                prev = closest - 1;
                next_dist = fast_vec_dist(vars->route + 16 + next * 16, (unsigned char *)vars->target + 16);
                prev_dist = fast_vec_dist(vars->route + 16 + prev * 16, (unsigned char *)vars->target + 16);
                neighbor = prev;
                if (next_dist < prev_dist)
                    neighbor = next;
                vars->unk_16C = math_distance_to_line(vars->route + 16 + closest * 16,
                                                          vars->route + 16 + neighbor * 16,
                                                          (unsigned char *)vars->target + 16);
                FastVecSub(tmp, vars->route + 16 + next * 16, vars->route + 16 + closest * 16);
                *(VecQuad *)to_next = *(VecQuad *)tmp;
                FastVecSub(tmp, (unsigned char *)vars->target + 16, vars->route + 16 + closest * 16);
                *(VecQuad *)to_peer = *(VecQuad *)tmp;
                FastVecCross(cross, to_next, to_peer);
                if (cross[2] > 0.0f)
                    vars->unk_16C = -vars->unk_16C;
                if (vars->unk_16C > 1.5f)
                    vars->unk_16C = 1.5f;
                if (vars->unk_16C < -1.5f)
                    vars->unk_16C = -1.5f;
            }
            vars->unk_174 = -1000;
        } else if ((float)vars->unk_174 < 0.0f)
            vars->unk_16C = 0.0f;
        if (vars->cap > 0.563f)
            vars->cap = 0.563f;
        if (vars->cap < 0.1772f)
            vars->cap = 0.1772f;
    }

    old_index = vars->old_index;
    distance = vec_distance_xy(vars->unk_0F0, moby->position);
    if ((vars->unk_244 && distance < 15.0f) || (!vars->unk_244 && distance < 5.0f)) {
        vars->target_distance += (vars->unk_244 ? 15.0f : 5.0f) - distance;
        if (*(float *)(vars->route + 0x1C) * IntToFloat(*(int *)(vars->route + 0)) < vars->target_distance)
            vars->target_distance -= *(float *)(vars->route + 0x1C) * IntToFloat(*(int *)(vars->route + 0));
        anim_sample_key_track(vars->target_distance, *(float *)(vars->route + 0x1C), vars->route,
                      &vars->old_index, (unsigned char *)vars + 0x118, vars->unk_0F0);
    } else {
        anim_sample_key_track(vars->target_distance, *(float *)(vars->route + 0x1C), vars->route,
                      &vars->old_index, (unsigned char *)vars + 0x118, vars->unk_0F0);
    }
    {
        float f = FastDiffRots(moby->rot[2],
                                fast_arc_tan(vars->unk_0F0[0] - moby->position[0],
                                              vars->unk_0F0[1] - moby->position[1]));

        if (f > 1.047197699546814f) {
            i = FindNearestRoutePointIndex(moby, vars->route, 0);
            {
                float along = IntToFloat(i) * *(float *)(vars->route + 0x1C);

                f = along + (vars->unk_244 ? 15.0f : 5.0f);
            }
            vars->target_distance = f;
            anim_sample_key_track(f, *(float *)(vars->route + 0x1C), vars->route,
                          &vars->old_index, (unsigned char *)vars + 0x118, vars->unk_0F0);
        }
    }
    for (i = old_index; i <= vars->old_index; i++) {
        unsigned char *point = vars->route + i * 16;
        float f = *(float *)(point + 0x1C);

        if (f >= 1000.0f) {
            vars->unk_16C += math_random_float_range(-0.25f, 0.25f);
            if (vars->unk_16C > 1.5f)
                vars->unk_16C = 1.5f;
            if (vars->unk_16C < -1.5f)
                vars->unk_16C = -1.5f;
            vars->unk_174 = FloatToInt((math_random_float_range(3.0f, 6.0f) * 300.0f + 2.0f) * 0.16666667f);
        } else if (f <= -1000.0f) {
            vars->unk_16C = 0.0f;
            vars->unk_174 = -1000;
        }
    }
    if (vars->unk_174 > 0) {
        (vars->unk_174)--;
        if (vars->unk_174 == -1) {
            vars->unk_16C += math_random_float_range(-0.25f, 0.25f);
            if (vars->unk_16C > 1.5f)
                vars->unk_16C = 1.5f;
            if (vars->unk_16C < -1.5f)
                vars->unk_16C = -1.5f;
            vars->unk_174 = FloatToInt((math_random_float_range(3.0f, 6.0f) * 300.0f + 2.0f) * 0.16666667f);
        }
    }
    distance = vars->unk_170 + vars->unk_16C;
    to_next[0] = FastCos(FastAddRotations(moby->rot[2], 1.5707964897155762f)) * distance;
    to_next[1] = FastSin(FastAddRotations(moby->rot[2], 1.5707964897155762f)) * distance;
    to_next[2] = 0.0f;
    add_vectors(to_peer, vars->unk_0F0, to_next);
}
