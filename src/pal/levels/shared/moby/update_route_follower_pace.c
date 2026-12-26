/* func_PAL_L04_00407940, the PAL copy of func_L04_00403530: the same C for 50 Hz, with the per-frame speeds scaled by 6/5 and the frame counts by 5/6. */
#include "common.h"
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
void UpdateRouteFollowerPace_pal(Moby *moby, unsigned char *vars)
{
    float to_next[4], to_peer[4], cross[4], tmp[4];
    unsigned char *peer_vars;
    float speed, distance;
    int i, neighbor, next, old_index;

    if (*(int *)(vars + 0x180))
        (*(int *)(vars + 0x180))--;
    if (*(short *)(vars + 0x17E))
        (*(short *)(vars + 0x17E))--;
    {
        float extra = *(float *)(vars + 0x2D0);

        if (g_is_pal_video)
            speed = (*(float *)(vars + 0x1B4) - *(float *)(vars + 0x11C))
                    / ((*(float *)(vars + 0x1B0) + extra) - (float)*(int *)(vars + 0x1B8) * 0.02f);
        else
            speed = (*(float *)(vars + 0x1B4) - *(float *)(vars + 0x11C))
                    / ((*(float *)(vars + 0x1B0) + extra) - (float)*(int *)(vars + 0x1B8) * 0.016666668f);
    }
    *(float *)(vars + 0x2D4) = speed;
    if (speed < 6.645f)
        *(float *)(vars + 0x2D4) = 6.645f;
    if (*(int *)(vars + 0x1C0) > 0)
        return;

    UpdateRacerRouteChoice_pal(moby);

    if (speed < 0.0f
        || (speed >= 22.15f && *(int *)(vars + 0x160) >= 2
            && *(float *)(vars + 0x11C) / *(float *)(vars + 0x1B4) > 0.66f))
        speed = 22.15f;
    if (speed > 28.15f)
        speed = 28.15f;
    if (speed < 13.29f)
        speed = 13.29f;
    *(float *)(vars + 0x134) = speed * 0.020000001f - IntToFloat(vars[0xA2] - 1) * 0.014f;

    if (*(unsigned char **)(vars + 0x164) && !vars[0xA5] && GetCollHitMaterial() != 5) {
        float delta;
        unsigned char *peer = *(unsigned char **)(vars + 0x164);

        peer_vars = *(unsigned char **)(peer + 0x68);
        delta = *(float *)(peer_vars + 0x310) - *(float *)(vars + 0x11C);
        /* Re-reading the peer's state here lets jump threading skip the identical test below. */
        if (*(float *)(vars + 0x11C) + 12.0f < *(float *)(peer_vars + 0x310)
            && *(float *)(vars + 0x11C) > *(float *)(peer_vars + 0x310) - 150.0f
            && g_current_lap >= *(int *)(vars + 0x160)
            && *(unsigned char **)(peer_vars + 0x730) != moby
            && (*(unsigned char **)(vars + 0x164))[0xBC] == 5)
            *(float *)(vars + 0x134) += (delta - 12.0f) * 0.002f;
        if ((*(unsigned char **)(vars + 0x164))[0xBC] == 5 && !*(int *)(peer_vars + 0x724) && delta > 1.0f && delta < 10.0f) {
            *(unsigned char **)(peer_vars + 0x734) = moby;
            *(int *)(peer_vars + 0x720) = 1;
        }
        if (*(int *)(vars + 0x168) && vars[0xA2] != 1 && math_fabs(delta) < 10.0f
            && *(int *)(vars + 0x160) >= g_current_lap) {
            int closest;

            *(float *)(vars + 0x134) += (delta * 0.020000001f) + (delta * 0.020000001f);
            if (*(float *)(vars + 0x11C) > *(float *)(peer_vars + 0x310) && !*(int *)(vars + 0x180)
                && !*(short *)(vars + 0x17E) && *(unsigned char **)(vars + 0x8C)) {
                float lead = *(float *)(vars + 0x11C) - *(float *)(peer_vars + 0x310);

                if (lead < 10.0f && lead > 2.0f && !math_random_int_below(1)) {
                    unsigned char *target = *(unsigned char **)(vars + 0x164);
                    float angle = fast_subtract_rotations(moby->rot[2],
                                                fast_arc_tan(*(float *)(target + 0x10) - moby->position[0],
                                                              *(float *)(target + 0x14) - moby->position[1]));

                    if (angle > 0.0f)
                        anim_start_blended(*(unsigned char **)(vars + 0x8C), 8, 0, 10);
                    else
                        anim_start_blended(*(unsigned char **)(vars + 0x8C), 7, 0, 10);
                    *(int *)(vars + 0x180) = (math_random_int_range(120, 180) * 5 + 2) / 6;
                } else if (*(float *)(vars + 0x11C) - *(float *)(peer_vars + 0x310) > -5.0f && !math_random_int_below(3)) {
                    unsigned char *target = *(unsigned char **)(vars + 0x164);
                    float angle = fast_subtract_rotations(moby->rot[2],
                                                fast_arc_tan(*(float *)(target + 0x10) - moby->position[0],
                                                              *(float *)(target + 0x14) - moby->position[1]));

                    if (angle > 0.0f)
                        anim_start_blended(*(unsigned char **)(vars + 0x8C), 5, 0, 10);
                    else
                        anim_start_blended(*(unsigned char **)(vars + 0x8C), 6, 0, 10);
                    *(int *)(vars + 0x180) = (math_random_int_range(120, 300) * 5 + 2) / 6;
                } else
                    *(int *)(vars + 0x180) = 50;
            }
            *(VecQuad *)to_next = *(VecQuad *)(*(unsigned char **)(vars + 0x164) + 0x10);
            closest = vec_find_nearest_point_index(to_next, *(unsigned char **)(vars + 0x110));
            if (closest == 0 || closest == *(int *)(*(unsigned char **)(vars + 0x110) + 0) - 1)
                *(float *)(vars + 0x16C) = 0;
            else {
                float next_dist, prev_dist;
                int prev;

                next = closest + 1;
                prev = closest - 1;
                next_dist = fast_vec_dist(*(unsigned char **)(vars + 0x110) + 16 + next * 16, *(unsigned char **)(vars + 0x164) + 16);
                prev_dist = fast_vec_dist(*(unsigned char **)(vars + 0x110) + 16 + prev * 16, *(unsigned char **)(vars + 0x164) + 16);
                neighbor = prev;
                if (next_dist < prev_dist)
                    neighbor = next;
                *(float *)(vars + 0x16C) = math_distance_to_line(*(unsigned char **)(vars + 0x110) + 16 + closest * 16,
                                                          *(unsigned char **)(vars + 0x110) + 16 + neighbor * 16,
                                                          *(unsigned char **)(vars + 0x164) + 16);
                FastVecSub(tmp, *(unsigned char **)(vars + 0x110) + 16 + next * 16, *(unsigned char **)(vars + 0x110) + 16 + closest * 16);
                *(VecQuad *)to_next = *(VecQuad *)tmp;
                FastVecSub(tmp, *(unsigned char **)(vars + 0x164) + 16, *(unsigned char **)(vars + 0x110) + 16 + closest * 16);
                *(VecQuad *)to_peer = *(VecQuad *)tmp;
                FastVecCross(cross, to_next, to_peer);
                if (cross[2] > 0.0f)
                    *(float *)(vars + 0x16C) = -*(float *)(vars + 0x16C);
                if (*(float *)(vars + 0x16C) > 1.5f)
                    *(float *)(vars + 0x16C) = 1.5f;
                if (*(float *)(vars + 0x16C) < -1.5f)
                    *(float *)(vars + 0x16C) = -1.5f;
            }
            *(int *)(vars + 0x174) = -1000;
        } else if ((float)*(int *)(vars + 0x174) < 0.0f)
            *(float *)(vars + 0x16C) = 0.0f;
        if (*(float *)(vars + 0x134) > 0.563f)
            *(float *)(vars + 0x134) = 0.563f;
        if (*(float *)(vars + 0x134) < 0.1772f)
            *(float *)(vars + 0x134) = 0.1772f;
    }

    old_index = *(int *)(vars + 0x114);
    distance = vec_distance_xy(vars + 0xF0, moby->position);
    if ((*(int *)(vars + 0x244) && distance < 15.0f) || (!*(int *)(vars + 0x244) && distance < 5.0f)) {
        *(float *)(vars + 0xA8) += (*(int *)(vars + 0x244) ? 15.0f : 5.0f) - distance;
        if (*(float *)(*(unsigned char **)(vars + 0x110) + 0x1C) * IntToFloat(*(int *)(*(unsigned char **)(vars + 0x110) + 0)) < *(float *)(vars + 0xA8))
            *(float *)(vars + 0xA8) -= *(float *)(*(unsigned char **)(vars + 0x110) + 0x1C) * IntToFloat(*(int *)(*(unsigned char **)(vars + 0x110) + 0));
        anim_sample_key_track(*(float *)(vars + 0xA8), *(float *)(*(unsigned char **)(vars + 0x110) + 0x1C), *(unsigned char **)(vars + 0x110),
                      vars + 0x114, vars + 0x118, vars + 0xF0);
    } else {
        anim_sample_key_track(*(float *)(vars + 0xA8), *(float *)(*(unsigned char **)(vars + 0x110) + 0x1C), *(unsigned char **)(vars + 0x110),
                      vars + 0x114, vars + 0x118, vars + 0xF0);
    }
    {
        float f = FastDiffRots(moby->rot[2],
                                fast_arc_tan(*(float *)(vars + 0xF0) - moby->position[0],
                                              *(float *)(vars + 0xF4) - moby->position[1]));

        if (f > 1.047197699546814f) {
            i = FindNearestRoutePointIndex(moby, *(unsigned char **)(vars + 0x110), 0);
            {
                float along = IntToFloat(i) * *(float *)(*(unsigned char **)(vars + 0x110) + 0x1C);

                f = along + (*(int *)(vars + 0x244) ? 15.0f : 5.0f);
            }
            *(float *)(vars + 0xA8) = f;
            anim_sample_key_track(f, *(float *)(*(unsigned char **)(vars + 0x110) + 0x1C), *(unsigned char **)(vars + 0x110),
                          vars + 0x114, vars + 0x118, vars + 0xF0);
        }
    }
    for (i = old_index; i <= *(int *)(vars + 0x114); i++) {
        unsigned char *point = *(unsigned char **)(vars + 0x110) + i * 16;
        float f = *(float *)(point + 0x1C);

        if (f >= 1000.0f) {
            *(float *)(vars + 0x16C) += math_random_float_range(-0.25f, 0.25f);
            if (*(float *)(vars + 0x16C) > 1.5f)
                *(float *)(vars + 0x16C) = 1.5f;
            if (*(float *)(vars + 0x16C) < -1.5f)
                *(float *)(vars + 0x16C) = -1.5f;
            *(int *)(vars + 0x174) = FloatToInt((math_random_float_range(3.0f, 6.0f) * 300.0f + 2.0f) * 0.16666667f);
        } else if (f <= -1000.0f) {
            *(float *)(vars + 0x16C) = 0.0f;
            *(int *)(vars + 0x174) = -1000;
        }
    }
    if (*(int *)(vars + 0x174) > 0) {
        (*(int *)(vars + 0x174))--;
        if (*(int *)(vars + 0x174) == -1) {
            *(float *)(vars + 0x16C) += math_random_float_range(-0.25f, 0.25f);
            if (*(float *)(vars + 0x16C) > 1.5f)
                *(float *)(vars + 0x16C) = 1.5f;
            if (*(float *)(vars + 0x16C) < -1.5f)
                *(float *)(vars + 0x16C) = -1.5f;
            *(int *)(vars + 0x174) = FloatToInt((math_random_float_range(3.0f, 6.0f) * 300.0f + 2.0f) * 0.16666667f);
        }
    }
    distance = *(float *)(vars + 0x170) + *(float *)(vars + 0x16C);
    to_next[0] = FastCos(FastAddRotations(moby->rot[2], 1.5707964897155762f)) * distance;
    to_next[1] = FastSin(FastAddRotations(moby->rot[2], 1.5707964897155762f)) * distance;
    to_next[2] = 0.0f;
    add_vectors(to_peer, vars + 0xF0, to_next);
}
