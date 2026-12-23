#include "include_asm.h"

#include "common.h"
typedef int VectorWord4140 __attribute__((mode(TI)));
typedef union { VectorWord4140 q; float f[4]; } Vector4140;
typedef struct {
    unsigned char pad0[128];
    Vector4140 pos;
    Vector4140 rot;
    unsigned char pada0[96];
    Vector4140 f100;
    unsigned char pad110[64];
    Vector4140 f150;
    Vector4140 f160;
    unsigned char pad170[52];
    float f1a4;
    unsigned char pad1a8[110];
    short f216;
    unsigned char pad218[14];
    short f226;
    unsigned char pad228[276];
    int ground_platform;
    unsigned char pad340[14];
    short platform_timer;
    Vector4140 f350;
    Vector4140 f360;
    Vector4140 f370;
    unsigned char pad380[16];
    Vector4140 platform_delta;
    int platform;
    int platform_flags;
    unsigned char pad3a8[424];
    Vector4140 ledge_offset;
    unsigned char pad560[20];
    float ledge_angle;
    unsigned char pad578[16];
    int ledge_platform;
    unsigned char pad58c[7428];
    int f2290;
    int state;
    unsigned char pad2298[4];
    int state2;
    unsigned char pad22a0[21];
    unsigned char f22b5;
} Hero4140;
extern Hero4140 g_hero_state_platform_view;
extern f32 IntToFloat(int);
typedef struct {
    unsigned char pad0[60];
    int flags;
} PlatformObject;
extern PlatformObject *moby_get_private_value_2(int);
extern float FastVecLength(void *);
extern float FastAddRotations(float, float);
extern float math_fast_sin_or_cos_a(float);
extern float math_fast_sin_or_cos_b(float);
extern int moby_transform_point_and_rotation_by_parent(int, int, void *, void *, void *, void *);
extern int moby_get_attachment_rotation_angles(int, int, void *, void *, void *, void *);
extern int coll_apply_push_to_object(int, int, void *, void *, void *, void *);
extern void vec_clear_128(void *);
extern float vec_length_xy(void *);
extern f32 ApproachValue(float *, float, float);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern float mat_fast_helper_a(float, float);
extern float fast_subtract_rotations(float, float);
typedef int Quadword __attribute__((mode(TI)));
extern void vec_fast_normalize_helper(char *a, int b, float f);

/* Carry the hero with the supporting platform, including ledge anchors,
 * rotation and the displacement retained while the hero leaves the platform.
 * Counterpart: RAC1 update_hero_attachment in hero_mapped_animations.c.
 */
void UpdateHeroAttachment_pal(void)
{
    float local_pos[4], local_rot[4], delta[4], next[4];
    float hero_pos[4], hero_rot[4], anchor_pos[4], anchor_rot[4], anchor2_pos[4], anchor2_rot[4];
    float offset[4];
    float height, length;
    int mode = 0;
    float blend = 0.0f;
    float old_yaw = g_hero_state_platform_view.rot.f[2];
    PlatformObject *object;

    if (g_hero_state_platform_view.platform_timer == 0) {
        if (g_hero_state_platform_view.ground_platform) {
            mode = 1;
            if (g_hero_state_platform_view.platform != g_hero_state_platform_view.ground_platform)
                g_hero_state_platform_view.platform_flags &= ~1;
            g_hero_state_platform_view.platform = g_hero_state_platform_view.ground_platform;
        } else {
            g_hero_state_platform_view.platform = 0;
            g_hero_state_platform_view.platform_flags &= ~1;
            g_hero_state_platform_view.platform_flags &= ~2;
        }
    } else if (g_hero_state_platform_view.state == 27 && g_hero_state_platform_view.ledge_platform) {
        g_hero_state_platform_view.platform = g_hero_state_platform_view.ledge_platform;
        mode = 1;
    } else if (g_hero_state_platform_view.state2 == 3 && g_hero_state_platform_view.ledge_platform) {
        g_hero_state_platform_view.platform = g_hero_state_platform_view.ledge_platform;
        mode = 1;
    } else if (g_hero_state_platform_view.platform) {
        mode = 1;
        IntToFloat(100 - g_hero_state_platform_view.platform_timer);
        blend = g_hero_state_platform_view.platform_timer;
    } else {
        g_hero_state_platform_view.platform = 0;
        g_hero_state_platform_view.platform_flags &= ~1;
        g_hero_state_platform_view.platform_flags &= ~2;
    }

    if (!mode)
        return;
    object = moby_get_private_value_2(g_hero_state_platform_view.platform);
    if (!object)
        return;

    if (((g_hero_state_platform_view.state2 == 0 || g_hero_state_platform_view.state2 == 12) &&
         FastVecLength(&g_hero_state_platform_view.f160) == 0.0f &&
         g_hero_state_platform_view.platform_timer == 0 && g_hero_state_platform_view.f216 == 0) ||
        (unsigned)(g_hero_state_platform_view.state - 23) < 2) {
        if (((g_hero_state_platform_view.platform_flags ^ 1) & 1)) {
            if ((unsigned)(g_hero_state_platform_view.state - 23) < 2) {
                qcopy(delta, &g_hero_state_platform_view.ledge_offset);
                delta[0] += math_fast_sin_or_cos_a(FastAddRotations(g_hero_state_platform_view.ledge_angle,
                        3.1415925f)) * 0.45f;
                delta[1] += math_fast_sin_or_cos_b(FastAddRotations(g_hero_state_platform_view.ledge_angle,
                        3.1415925f)) * 0.45f;
                delta[2] -= -1.43f;
                moby_transform_point_and_rotation_by_parent(g_hero_state_platform_view.f2290, g_hero_state_platform_view.platform,
                        &g_hero_state_platform_view.ledge_offset, &g_hero_state_platform_view.rot, next, hero_pos);
                moby_transform_point_and_rotation_by_parent(g_hero_state_platform_view.f2290, g_hero_state_platform_view.platform, delta,
                        &g_hero_state_platform_view.rot, delta, hero_pos);
                moby_get_attachment_rotation_angles(g_hero_state_platform_view.f2290, g_hero_state_platform_view.platform,
                        &g_hero_state_platform_view.ledge_offset, &g_hero_state_platform_view.rot, &g_hero_state_platform_view.f350,
                        hero_pos);
                moby_get_attachment_rotation_angles(g_hero_state_platform_view.f2290, g_hero_state_platform_view.platform, delta,
                        &g_hero_state_platform_view.rot, &g_hero_state_platform_view.f370, hero_pos);
            } else if (object->flags & 4) {
                moby_get_attachment_rotation_angles(g_hero_state_platform_view.f2290, g_hero_state_platform_view.platform,
                        &g_hero_state_platform_view.pos, &g_hero_state_platform_view.rot, &g_hero_state_platform_view.f350, delta);
            } else {
                moby_transform_point_and_rotation_by_parent(g_hero_state_platform_view.f2290, g_hero_state_platform_view.platform,
                        &g_hero_state_platform_view.pos, &g_hero_state_platform_view.rot, next, hero_pos);
                moby_get_attachment_rotation_angles(g_hero_state_platform_view.f2290, g_hero_state_platform_view.platform, next, hero_pos,
                        &g_hero_state_platform_view.f350, delta);
            }
            g_hero_state_platform_view.platform_flags |= 1;
        }
    } else
        g_hero_state_platform_view.platform_flags &= ~1;

    if ((g_hero_state_platform_view.state2 == 0 || g_hero_state_platform_view.state2 == 12) && g_hero_state_platform_view.f1a4 == 0.0f &&
        g_hero_state_platform_view.platform_timer == 0) {
        if (!(g_hero_state_platform_view.platform_flags & 2)) {
            moby_get_attachment_rotation_angles(g_hero_state_platform_view.f2290, g_hero_state_platform_view.platform, &g_hero_state_platform_view.pos,
                    &g_hero_state_platform_view.rot, delta, &g_hero_state_platform_view.f360);
            g_hero_state_platform_view.platform_flags |= 2;
        }
    } else
        g_hero_state_platform_view.platform_flags &= ~2;

    if (g_hero_state_platform_view.platform_flags & 3)
        mode = 2;
    vec_clear_128(delta);
    vec_clear_128(next);

    if (blend != 0.0f) {
        int flags;
        float planar = vec_length_xy(&g_hero_state_platform_view.platform_delta);

        flags = object->flags;
        height = g_hero_state_platform_view.platform_delta.f[2];
        length = planar;
        if (!(flags & 2)) {
            float rate = 2.0f;

            if (flags & 16)
                rate = 20.0f;
            rate *= 0.00040000002f;
            ApproachValue(&height, 0.0f, blend * 0.010000001f);
            ApproachValue(&length, 0.0f, rate * blend);
            vec_fast_normalize_helper((char *)delta, (int)&g_hero_state_platform_view.platform_delta, length);
            delta[2] = height;
        } else if (g_hero_state_platform_view.platform) {
            moby_transform_point_and_rotation_by_parent(g_hero_state_platform_view.f2290, g_hero_state_platform_view.platform, &g_hero_state_platform_view.pos,
                    &g_hero_state_platform_view.rot, local_pos, local_rot);
            if (g_hero_state_platform_view.f226 == 0)
                g_hero_state_platform_view.rot.q = *(Quadword *)local_rot;
            FastVecSub(delta, local_pos, &g_hero_state_platform_view.pos);
            qcopy(&g_hero_state_platform_view.platform_delta, delta);
        } else
            qcopy(delta, &g_hero_state_platform_view.platform_delta);
        qcopy(next, delta);
    } else if (mode == 1) {
        moby_transform_point_and_rotation_by_parent(g_hero_state_platform_view.f2290, g_hero_state_platform_view.platform, &g_hero_state_platform_view.pos,
                &g_hero_state_platform_view.rot, local_pos, local_rot);
        if (g_hero_state_platform_view.f226 == 0)
            g_hero_state_platform_view.rot.q = *(Quadword *)local_rot;
        FastVecSub(delta, local_pos, &g_hero_state_platform_view.pos);
        qcopy(&g_hero_state_platform_view.platform_delta, delta);
    } else if (mode == 2) {
        moby_transform_point_and_rotation_by_parent(g_hero_state_platform_view.f2290, g_hero_state_platform_view.platform, &g_hero_state_platform_view.pos,
                &g_hero_state_platform_view.rot, hero_pos, hero_rot);
        coll_apply_push_to_object(g_hero_state_platform_view.f2290, g_hero_state_platform_view.platform, &g_hero_state_platform_view.f350,
                &g_hero_state_platform_view.f360, anchor_pos, anchor_rot);
        coll_apply_push_to_object(g_hero_state_platform_view.f2290, g_hero_state_platform_view.platform, &g_hero_state_platform_view.f370,
                &g_hero_state_platform_view.f360, anchor2_pos, anchor2_rot);
        if (g_hero_state_platform_view.f226 == 0) {
            if ((g_hero_state_platform_view.state == 1 || g_hero_state_platform_view.state == 29) &&
                g_hero_state_platform_view.f22b5)
                g_hero_state_platform_view.rot.f[2] = hero_rot[2];
            else
                g_hero_state_platform_view.rot.f[2] =
                    (g_hero_state_platform_view.platform_flags & 2) ? anchor_rot[2] : hero_rot[2];
        }
        if (g_hero_state_platform_view.platform_flags & 1) {
            if ((unsigned)(g_hero_state_platform_view.state - 23) < 2) {
                offset[0] = math_fast_sin_or_cos_a(g_hero_state_platform_view.ledge_angle) * 0.45f;
                offset[1] = math_fast_sin_or_cos_b(g_hero_state_platform_view.ledge_angle) * 0.45f;
                offset[2] = 0;
                FastVecAdd(offset, offset, anchor2_pos);
                offset[2] += -1.43f;
                FastVecSub(delta, hero_pos, &g_hero_state_platform_view.pos);
                qcopy(&g_hero_state_platform_view.ledge_offset, offset);
                g_hero_state_platform_view.ledge_angle = mat_fast_helper_a(anchor_pos[0] - anchor2_pos[0],
                        anchor_pos[1] - anchor2_pos[1]);
            } else {
                float distance;

                FastVecSub(delta, anchor_pos, &g_hero_state_platform_view.pos);
                distance = FastVecLength(delta);
                if (distance < 0.0001f) {
                    vec_clear_128(delta);
                    qcopy(&g_hero_state_platform_view.pos, anchor_pos);
                } else if (distance > 2.0f) {
                    vec_clear_128(delta);
                    g_hero_state_platform_view.platform_flags &= ~2;
                    g_hero_state_platform_view.platform_flags &= ~1;
                }
                FastVecAdd(&g_hero_state_platform_view.ledge_offset, &g_hero_state_platform_view.ledge_offset, delta);
                FastVecSub(offset, delta, &g_hero_state_platform_view.f150);
                if (FastVecLength(offset) > 0.1f)
                    g_hero_state_platform_view.platform_flags &= ~1;
            }
        } else {
            FastVecSub(delta, hero_pos, &g_hero_state_platform_view.pos);
            qcopy(next, delta);
        }
        qcopy(&g_hero_state_platform_view.platform_delta, delta);
    }

    FastVecAdd(&g_hero_state_platform_view.f100, &g_hero_state_platform_view.f100, delta);
    g_hero_state_platform_view.f100.f[3] = fast_subtract_rotations(g_hero_state_platform_view.rot.f[2], old_yaw);
}

