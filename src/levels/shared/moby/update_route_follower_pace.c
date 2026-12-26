#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* Own unit: the branch to the padding nop after the 15.0f constant needs -frac2-hazard-labels. */



extern int g_is_pal_video MACRO_ADDR;
extern int g_current_lap __attribute__((sda));

extern void UpdateRacerRouteChoice(void *);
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
void UpdateRouteFollowerPace(Moby *moby, unsigned char *vars)
{
    float toNext[4], toPeer[4], cross[4], tmp[4];
    unsigned char *peerVars;
    float speed, distance;
    int i, neighbor, next, oldIndex;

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

    UpdateRacerRouteChoice(moby);

    if (speed < 0.0f
        || (speed >= 22.15f && *(int *)(vars + 0x160) >= 2
            && *(float *)(vars + 0x11C) / *(float *)(vars + 0x1B4) > 0.66f))
        speed = 22.15f;
    if (speed > 28.15f)
        speed = 28.15f;
    if (speed < 13.29f)
        speed = 13.29f;
    *(float *)(vars + 0x134) = speed * 0.016666668f - IntToFloat(vars[0xA2] - 1) * 0.011666667f;

    if (*(unsigned char **)(vars + 0x164) && !vars[0xA5] && GetCollHitMaterial() != 5) {
        float delta;
        unsigned char *peer = *(unsigned char **)(vars + 0x164);

        peerVars = *(unsigned char **)(peer + 0x68);
        delta = *(float *)(peerVars + 0x310) - *(float *)(vars + 0x11C);
        /* Re-reading the peer's state here lets jump threading skip the identical test below. */
        if (*(float *)(vars + 0x11C) + 12.0f < *(float *)(peerVars + 0x310)
            && *(float *)(vars + 0x11C) > *(float *)(peerVars + 0x310) - 150.0f
            && g_current_lap >= *(int *)(vars + 0x160)
            && *(unsigned char **)(peerVars + 0x730) != moby
            && (*(unsigned char **)(vars + 0x164))[0xBC] == 5)
            *(float *)(vars + 0x134) += (delta - 12.0f) * 0.0016666668234393f;
        if ((*(unsigned char **)(vars + 0x164))[0xBC] == 5 && !*(int *)(peerVars + 0x724) && delta > 1.0f && delta < 10.0f) {
            *(unsigned char **)(peerVars + 0x734) = moby;
            *(int *)(peerVars + 0x720) = 1;
        }
        if (*(int *)(vars + 0x168) && vars[0xA2] != 1 && math_fabs(delta) < 10.0f
            && *(int *)(vars + 0x160) >= g_current_lap) {
            int closest;

            *(float *)(vars + 0x134) += (delta * 0.016666668f) + (delta * 0.016666668f);
            if (*(float *)(vars + 0x11C) > *(float *)(peerVars + 0x310) && !*(int *)(vars + 0x180)
                && !*(short *)(vars + 0x17E) && *(unsigned char **)(vars + 0x8C)) {
                float lead = *(float *)(vars + 0x11C) - *(float *)(peerVars + 0x310);

                if (lead < 10.0f && lead > 2.0f && !math_random_int_below(1)) {
                    unsigned char *target = *(unsigned char **)(vars + 0x164);
                    float angle = fast_subtract_rotations(moby->rot[2],
                                                fast_arc_tan(*(float *)(target + 0x10) - moby->position[0],
                                                              *(float *)(target + 0x14) - moby->position[1]));

                    if (angle > 0.0f)
                        anim_start_blended(*(unsigned char **)(vars + 0x8C), 8, 0, 12);
                    else
                        anim_start_blended(*(unsigned char **)(vars + 0x8C), 7, 0, 12);
                    *(int *)(vars + 0x180) = math_random_int_range(120, 180);
                } else if (*(float *)(vars + 0x11C) - *(float *)(peerVars + 0x310) > -5.0f && !math_random_int_below(3)) {
                    unsigned char *target = *(unsigned char **)(vars + 0x164);
                    float angle = fast_subtract_rotations(moby->rot[2],
                                                fast_arc_tan(*(float *)(target + 0x10) - moby->position[0],
                                                              *(float *)(target + 0x14) - moby->position[1]));

                    if (angle > 0.0f)
                        anim_start_blended(*(unsigned char **)(vars + 0x8C), 5, 0, 12);
                    else
                        anim_start_blended(*(unsigned char **)(vars + 0x8C), 6, 0, 12);
                    *(int *)(vars + 0x180) = math_random_int_range(120, 300);
                } else
                    *(int *)(vars + 0x180) = 60;
            }
            *(VecQuad *)toNext = *(VecQuad *)(*(unsigned char **)(vars + 0x164) + 0x10);
            closest = vec_find_nearest_point_index(toNext, *(unsigned char **)(vars + 0x110));
            if (closest == 0 || closest == *(int *)(*(unsigned char **)(vars + 0x110) + 0) - 1)
                *(float *)(vars + 0x16C) = 0;
            else {
                float nextDist, prevDist;
                int prev;

                next = closest + 1;
                prev = closest - 1;
                nextDist = fast_vec_dist(*(unsigned char **)(vars + 0x110) + 16 + next * 16, *(unsigned char **)(vars + 0x164) + 16);
                prevDist = fast_vec_dist(*(unsigned char **)(vars + 0x110) + 16 + prev * 16, *(unsigned char **)(vars + 0x164) + 16);
                neighbor = prev;
                if (nextDist < prevDist)
                    neighbor = next;
                *(float *)(vars + 0x16C) = math_distance_to_line(*(unsigned char **)(vars + 0x110) + 16 + closest * 16,
                                                          *(unsigned char **)(vars + 0x110) + 16 + neighbor * 16,
                                                          *(unsigned char **)(vars + 0x164) + 16);
                FastVecSub(tmp, *(unsigned char **)(vars + 0x110) + 16 + next * 16, *(unsigned char **)(vars + 0x110) + 16 + closest * 16);
                *(VecQuad *)toNext = *(VecQuad *)tmp;
                FastVecSub(tmp, *(unsigned char **)(vars + 0x164) + 16, *(unsigned char **)(vars + 0x110) + 16 + closest * 16);
                *(VecQuad *)toPeer = *(VecQuad *)tmp;
                FastVecCross(cross, toNext, toPeer);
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
        if (*(float *)(vars + 0x134) > 0.4691667f)
            *(float *)(vars + 0x134) = 0.4691667f;
        if (*(float *)(vars + 0x134) < 0.14766668f)
            *(float *)(vars + 0x134) = 0.14766668f;
    }

    oldIndex = *(int *)(vars + 0x114);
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
    for (i = oldIndex; i <= *(int *)(vars + 0x114); i++) {
        unsigned char *point = *(unsigned char **)(vars + 0x110) + i * 16;
        float f = *(float *)(point + 0x1C);

        if (f >= 1000.0f) {
            *(float *)(vars + 0x16C) += math_random_float_range(-0.25f, 0.25f);
            if (*(float *)(vars + 0x16C) > 1.5f)
                *(float *)(vars + 0x16C) = 1.5f;
            if (*(float *)(vars + 0x16C) < -1.5f)
                *(float *)(vars + 0x16C) = -1.5f;
            *(int *)(vars + 0x174) = FloatToInt(math_random_float_range(3.0f, 6.0f) * 60.0f);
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
            *(int *)(vars + 0x174) = FloatToInt(math_random_float_range(3.0f, 6.0f) * 60.0f);
        }
    }
    distance = *(float *)(vars + 0x170) + *(float *)(vars + 0x16C);
    toNext[0] = FastCos(FastAddRotations(moby->rot[2], 1.5707964897155762f)) * distance;
    toNext[1] = FastSin(FastAddRotations(moby->rot[2], 1.5707964897155762f)) * distance;
    toNext[2] = 0.0f;
    add_vectors(toPeer, vars + 0xF0, toNext);
}
