#include "include_asm.h"

#include "common.h"
#include "structs/hero.h"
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
extern f32 IntToFloat(int);
typedef struct {
    unsigned char pad0[60];
    int flags;
} PlatformObject;
extern PlatformObject *moby_get_private_value_2(int);
extern float FastVecLength(void *);
extern float FastAddRotations(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern int moby_transform_point_and_rotation_by_parent(int, int, void *, void *, void *, void *);
extern int moby_get_attachment_rotation_angles(int, int, void *, void *, void *, void *);
extern int coll_apply_push_to_object(int, int, void *, void *, void *, void *);
extern void vec_clear_128(void *);
extern float vec_length_xy(void *);
extern f32 ApproachValue(float *, float, float);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern float fast_arc_tan(float, float);
extern float fast_subtract_rotations(float, float);
typedef int Quadword __attribute__((mode(TI)));
extern void vec_set_length_xy(char *a, int b, float f);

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
    float old_yaw = g_hero.motion.rot[2];
    PlatformObject *object;

    if (g_hero.air_frames == 0) {
        if ((int)g_hero.ground_moby) {
            mode = 1;
            if ((int)g_hero.platform_moby != (int)g_hero.ground_moby)
                ((Hero4140 *)&g_hero)->platform_flags &= ~1;
            *(int *)&g_hero.platform_moby = (int)g_hero.ground_moby;
        } else {
            *(int *)&g_hero.platform_moby = 0;
            *(int *)((char *)&g_hero + 0x3A4) &= ~1;
            *(int *)((char *)&g_hero + 0x3A4) &= ~2;
        }
    } else if (g_hero.state.current == HERO_STATE_LEDGE_JUMP && (int)g_hero.ledge_moby) {
        *(int *)&g_hero.platform_moby = (int)g_hero.ledge_moby;
        mode = 1;
    } else if (g_hero.state.control_mode == HERO_MODE_LEDGE && (int)g_hero.ledge_moby) {
        *(int *)&g_hero.platform_moby = (int)g_hero.ledge_moby;
        mode = 1;
    } else if ((int)g_hero.platform_moby) {
        mode = 1;
        IntToFloat(100 - g_hero.air_frames);
        blend = g_hero.air_frames;
    } else {
        *(int *)&g_hero.platform_moby = 0;
        *(int *)((char *)&g_hero + 0x3A4) &= ~1;
        *(int *)((char *)&g_hero + 0x3A4) &= ~2;
    }

    if (!mode)
        return;
    object = moby_get_private_value_2((int)g_hero.platform_moby);
    if (!object)
        return;

    if (((g_hero.state.control_mode == HERO_MODE_IDLE || g_hero.state.control_mode == HERO_MODE_CROUCH) &&
         FastVecLength((Vector4140 *)g_hero.motion.momentum) == 0.0f &&
         g_hero.air_frames == 0 && g_hero.path_push_timer == 0) ||
        (unsigned)(g_hero.state.current - 23) < 2) {
        if (((((Hero4140 *)&g_hero)->platform_flags ^ 1) & 1)) {
            if ((unsigned)(g_hero.state.current - 23) < 2) {
                qcopy(delta, (Vector4140 *)g_hero.unk_550);
                delta[0] += FastCos(FastAddRotations(g_hero.ledge_normal_yaw,
                        3.1415925f)) * 0.45f;
                delta[1] += FastSin(FastAddRotations(g_hero.ledge_normal_yaw,
                        3.1415925f)) * 0.45f;
                delta[2] -= -1.43f;
                moby_transform_point_and_rotation_by_parent((int)g_hero.moby, (int)g_hero.platform_moby,
                        (Vector4140 *)g_hero.unk_550, (Vector4140 *)g_hero.motion.rot, next, hero_pos);
                moby_transform_point_and_rotation_by_parent((int)g_hero.moby, (int)g_hero.platform_moby, delta,
                        (Vector4140 *)g_hero.motion.rot, delta, hero_pos);
                moby_get_attachment_rotation_angles((int)g_hero.moby, (int)g_hero.platform_moby,
                        (Vector4140 *)g_hero.unk_550, (Vector4140 *)g_hero.motion.rot, (Vector4140 *)((char *)&g_hero + 0x350),
                        hero_pos);
                moby_get_attachment_rotation_angles((int)g_hero.moby, (int)g_hero.platform_moby, delta,
                        (Vector4140 *)g_hero.motion.rot, (Vector4140 *)((char *)&g_hero + 0x370), hero_pos);
            } else if (object->flags & 4) {
                moby_get_attachment_rotation_angles((int)g_hero.moby, (int)g_hero.platform_moby,
                        (Vector4140 *)&g_hero.motion, (Vector4140 *)g_hero.motion.rot, (Vector4140 *)((char *)&g_hero + 0x350), delta);
            } else {
                moby_transform_point_and_rotation_by_parent((int)g_hero.moby, (int)g_hero.platform_moby,
                        (Vector4140 *)&g_hero.motion, (Vector4140 *)g_hero.motion.rot, next, hero_pos);
                moby_get_attachment_rotation_angles((int)g_hero.moby, (int)g_hero.platform_moby, next, hero_pos,
                        (Vector4140 *)((char *)&g_hero + 0x350), delta);
            }
            ((Hero4140 *)&g_hero)->platform_flags |= 1;
        }
    } else
        *(int *)((char *)&g_hero + 0x3A4) &= ~1;

    if ((g_hero.state.control_mode == HERO_MODE_IDLE || g_hero.state.control_mode == HERO_MODE_CROUCH) && g_hero.motion.yaw_rate == 0.0f &&
        g_hero.air_frames == 0) {
        if (!(*(int *)((char *)&g_hero + 0x3A4) & 2)) {
            moby_get_attachment_rotation_angles((int)g_hero.moby, (int)g_hero.platform_moby, (Vector4140 *)&g_hero.motion,
                    (Vector4140 *)g_hero.motion.rot, delta, (Vector4140 *)((char *)&g_hero + 0x360));
            *(int *)((char *)&g_hero + 0x3A4) |= 2;
        }
    } else
        ((Hero4140 *)&g_hero)->platform_flags &= ~2;

    if (((Hero4140 *)&g_hero)->platform_flags & 3)
        mode = 2;
    vec_clear_128(delta);
    vec_clear_128(next);

    if (blend != 0.0f) {
        int flags;
        float planar = vec_length_xy((Vector4140 *)((char *)&g_hero + 0x390));

        flags = object->flags;
        height = *(float *)((char *)&g_hero + 0x398);
        length = planar;
        if (!(flags & 2)) {
            float rate = 2.0f;

            if (flags & 16)
                rate = 20.0f;
            rate *= 0.00040000002f;
            ApproachValue(&height, 0.0f, blend * 0.010000001f);
            ApproachValue(&length, 0.0f, rate * blend);
            vec_set_length_xy((char *)delta, (int)(Vector4140 *)((char *)&g_hero + 0x390), length);
            delta[2] = height;
        } else if ((int)g_hero.platform_moby) {
            moby_transform_point_and_rotation_by_parent((int)g_hero.moby, (int)g_hero.platform_moby, (Vector4140 *)&g_hero.motion,
                    (Vector4140 *)g_hero.motion.rot, local_pos, local_rot);
            if (g_hero.unk_226 == 0)
                *(VectorWord4140 *)g_hero.motion.rot = *(Quadword *)local_rot;
            FastVecSub(delta, local_pos, (Vector4140 *)g_hero.motion.pos);
            qcopy((Vector4140 *)((char *)&g_hero + 0x390), delta);
        } else
            qcopy(delta, (Vector4140 *)((char *)&g_hero + 0x390));
        qcopy(next, delta);
    } else if (mode == 1) {
        moby_transform_point_and_rotation_by_parent((int)g_hero.moby, (int)g_hero.platform_moby, (Vector4140 *)&g_hero.motion,
                (Vector4140 *)g_hero.motion.rot, local_pos, local_rot);
        if (g_hero.unk_226 == 0)
            *(VectorWord4140 *)g_hero.motion.rot = *(Quadword *)local_rot;
        FastVecSub(delta, local_pos, (Vector4140 *)g_hero.motion.pos);
        qcopy((Vector4140 *)((char *)&g_hero + 0x390), delta);
    } else if (mode == 2) {
        moby_transform_point_and_rotation_by_parent((int)g_hero.moby, (int)g_hero.platform_moby, (Vector4140 *)&g_hero.motion,
                (Vector4140 *)g_hero.motion.rot, hero_pos, hero_rot);
        coll_apply_push_to_object((int)g_hero.moby, (int)g_hero.platform_moby, (Vector4140 *)((char *)&g_hero + 0x350),
                (Vector4140 *)((char *)&g_hero + 0x360), anchor_pos, anchor_rot);
        coll_apply_push_to_object((int)g_hero.moby, (int)g_hero.platform_moby, (Vector4140 *)((char *)&g_hero + 0x370),
                (Vector4140 *)((char *)&g_hero + 0x360), anchor2_pos, anchor2_rot);
        if (g_hero.unk_226 == 0) {
            if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) &&
                g_hero.hide_hero)
                g_hero.motion.rot[2] = hero_rot[2];
            else
                g_hero.motion.rot[2] =
                    (*(int *)((char *)&g_hero + 0x3A4) & 2) ? anchor_rot[2] : hero_rot[2];
        }
        if (((Hero4140 *)&g_hero)->platform_flags & 1) {
            if ((unsigned)(g_hero.state.current - 23) < 2) {
                offset[0] = FastCos(g_hero.ledge_normal_yaw) * 0.45f;
                offset[1] = FastSin(g_hero.ledge_normal_yaw) * 0.45f;
                offset[2] = 0;
                FastVecAdd(offset, offset, anchor2_pos);
                offset[2] += -1.43f;
                FastVecSub(delta, hero_pos, (Vector4140 *)g_hero.motion.pos);
                qcopy((Vector4140 *)g_hero.unk_550, offset);
                g_hero.ledge_normal_yaw = fast_arc_tan(anchor_pos[0] - anchor2_pos[0],
                        anchor_pos[1] - anchor2_pos[1]);
            } else {
                float distance;

                FastVecSub(delta, anchor_pos, (Vector4140 *)g_hero.motion.pos);
                distance = FastVecLength(delta);
                if (distance < 0.0001f) {
                    vec_clear_128(delta);
                    qcopy((Vector4140 *)g_hero.motion.pos, anchor_pos);
                } else if (distance > 2.0f) {
                    vec_clear_128(delta);
                    *(int *)((char *)&g_hero + 0x3A4) &= ~2;
                    *(int *)((char *)&g_hero + 0x3A4) &= ~1;
                }
                FastVecAdd((Vector4140 *)g_hero.unk_550, (Vector4140 *)g_hero.unk_550, delta);
                FastVecSub(offset, delta, (Vector4140 *)g_hero.motion.platform_carry);
                if (FastVecLength(offset) > 0.1f)
                    ((Hero4140 *)&g_hero)->platform_flags &= ~1;
            }
        } else {
            FastVecSub(delta, hero_pos, (Vector4140 *)g_hero.motion.pos);
            qcopy(next, delta);
        }
        qcopy((Vector4140 *)((char *)&g_hero + 0x390), delta);
    }

    FastVecAdd((Vector4140 *)g_hero.motion.platform_delta, (Vector4140 *)g_hero.motion.platform_delta, delta);
    g_hero.motion.platform_delta[3] = fast_subtract_rotations(g_hero.motion.rot[2], old_yaw);
}

