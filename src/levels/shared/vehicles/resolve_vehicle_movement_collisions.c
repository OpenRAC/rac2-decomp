#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"


typedef struct {
    u8 pad[0x18];
    u8 *object;
    int pad1C;
    Vec4 point, position, normal;
    float distance;
} Collision;

extern int g_race_mode_active_flag SDATA(D_L04_001B092C);
extern u8 *g_race_controller SDATA(D_L04_001B0914);
extern u8 *g_moby_l04_pool;
extern Collision g_probe_hit;

extern void func_001290E0(void *, void *);
extern float FastVecLength(void *);
extern float vec_length_xy(void *);
extern float FastVecDot(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void reflect_vector(void *, void *, void *);
extern float fast_arc_tan(float, float);
extern float fast_subtract_rotations(float, float);
extern int coll_test_point(void *, float, int, void *);
extern int CollLine(void *, void *, int, void *, int);
extern int GetCollHitMaterial(void);
extern void vec_clamp_length(void *, float);
extern int PlayMobySound(int, int, void *);
extern void anim_start_blended(void *, int, int, int);
extern void make_hit_descriptor(void *, void *, int, void *, float);
extern void QueueMobyImpact(void *, void *);
extern void part_l04_spawn_burst(void *, void *, int, int);


/* Moves a vehicle along its velocity in steps shorter than its collision radius,
   handles each hit by what was struck, and slides the velocity along the surface. */
int ResolveVehicleMovementCollisions(Moby *object, Vec4 *pos, Vec4 *vel, Vec4 *prev, Vec4 *hitpos,
                      Vec4 *bounce, Vec4 *normalOut, int *flag, int mode, int *wall,
                      float friction, float slope, float slopeLimit, float height, float radius)
{
    Vec4 oldpos, cur, direction, step, up, horizontal, normal;
    u8 damage[0x30] __attribute__((aligned(16)));
    int result = 0, ground, savedHit, type;
    float remaining, segment, dot, vertical, oldVertical, angle;
    int animation;
    u8 *a, *b, *anim;
    Moby *other;

    cur.q = oldpos.q = (VecQuad)pos->q;
    ground = 1;
    savedHit = 0;
    if (mode && g_race_mode_active_flag) {
        g_race_mode_active_flag = 0;
        return 2;
    }
    cur.f[2] += height;
    *flag = 0;
    up.f[0] = 0;
    up.f[1] = 0;
    up.f[2] = 1;
    up.f[3] = 0;
    remaining = FastVecLength(vel);
    segment = radius * 0.6f;
    vec_scale_to_length(&direction, vel, 1.0f);
    while (remaining > 0.0f) {
        if (remaining > segment) {
            vec_scale_to_length(&step, &direction, segment);
            remaining -= segment;
        } else {
            vec_scale_to_length(&step, &direction, remaining);
            remaining = 0;
        }
        FastVecAdd(&cur, &cur, &step);
        if (coll_test_point(&cur, radius, 4, object)) {
            vec_scale_to_length(&normal, &g_probe_hit.normal, 1.0f);
            if (g_probe_hit.object) {
                vertical = cur.f[2];
                cur.q = (VecQuad)((Vec4 *)(&g_probe_hit.position))->q;
                horizontal.q = (VecQuad)normal.q;
                cur.f[2] = vertical;
                horizontal.f[2] = 0;
                func_001290E0(&horizontal, &horizontal);
                if (!savedHit) {
                    hitpos->q = (VecQuad)((Vec4 *)(&g_probe_hit.point))->q;
                    savedHit = 1;
                }
                type = 0xA1F /* moby class 2591 */;
                result = 1;
                if (*(short *)((u8 *)(g_probe_hit.object) + 0xAA) == type) {
                    result = 2;
                } else if (!mode && *(short *)((u8 *)(g_probe_hit.object) + 0xAA) == MOBY_CLASS_ENEMY_HOVERBIKE) {
                    a = *(u8 **)((u8 *)(g_probe_hit.object) + 0x68);
                    *(int *)((u8 *)a + 0x178) = 40;
                    FastVecScale(a + 0x100, &horizontal, -0.05f);
                    a = object->pvars;
                    *(int *)((u8 *)a + 0x178) = 40;
                    FastVecScale(a + 0x100, &horizontal, 0.05f);
                } else if ((mode && *(short *)((u8 *)(g_probe_hit.object) + 0xAA) == MOBY_CLASS_ENEMY_HOVERBIKE)
                           || (!mode && *(short *)((u8 *)(g_probe_hit.object) + 0xAA) == 0xBBC /* moby class 3004 */)) {
                    part_l04_spawn_burst(&g_probe_hit.point, vel, 2, 0);
                    if (mode) {
                        b = object->pvars;
                        other = g_probe_hit.object;
                        a = other->pvars;
                        FastVecScale(b + 0x2F0, &horizontal, 0.04f);
                        FastVecScale(a + 0x100, &horizontal, -0.04f);
                    } else {
                        a = object->pvars;
                        other = object;
                        b = *(u8 **)((u8 *)*(u8 **)((u8 *)a + 0x164) + 0x68);
                        PlayMobySound(2, 0, *(u8 **)((u8 *)a + 0x164));
                        FastVecScale(b + 0x2F0, &horizontal, -0.04f);
                        FastVecScale(a + 0x100, &horizontal, 0.04f);
                        if (*(int *)((u8 *)b + 0x1DC) != -1) {
                            anim = g_moby_l04_pool + (*(int *)((u8 *)b + 0x1DC) << 8);
                            angle = fast_arc_tan(g_probe_hit.point.f[0] - object->position[0],
                                                  g_probe_hit.point.f[1] - object->position[1]);
                            angle = fast_subtract_rotations(*(float *)((u8 *)*(u8 **)((u8 *)a + 0x164) + 0xF8), angle);
                            if (angle > 0.52359885f && angle < 2.61799407f) {
                                animation = 3;
                            } else {
                                animation = 5;
                                if (angle < -0.52359885f && angle > -2.61799407f) animation = 4;
                            }
                            if (*(int *)((u8 *)b + 0x36C) && *(short *)((u8 *)b + 0x34A) == animation) {
                                *(int *)((u8 *)b + 0x36C) = 30;
                            } else {
                                *(int *)((u8 *)b + 0x36C) = 30;
                                *(short *)((u8 *)b + 0x34A) = animation;
                                anim_start_blended(anim, animation, 3, 3);
                            }
                        }
                    }
                    dot = FastVecDot(other->rot_rows[1], a + 0x100);
                    if (dot < 0) {
                        *(float *)((u8 *)a + 0x1F4) = 0.17453295f;
                        *(float *)((u8 *)b + 0x4C8) = -0.261799425f;
                        *(float *)((u8 *)a + 0x1F8) = 5;
                    } else {
                        *(float *)((u8 *)a + 0x1F4) = -0.17453295f;
                        *(float *)((u8 *)b + 0x4C8) = 0.261799425f;
                        *(float *)((u8 *)a + 0x1F8) = 5;
                    }
                    if (*(int *)((u8 *)a + 0x1C0) > 0) {
                        (*(int *)((u8 *)a + 0x1BC))++;
                        if (*(int *)((u8 *)a + 0x1BC) >= 4) FastVecScale(&step, other->rot_rows, 0.02f);
                        else FastVecScale(&step, other->rot_rows, 0.005f);
                        if (dot < 0) FastVecScale(a + 0x100, other->rot_rows[1], -0.035f);
                        else FastVecScale(a + 0x100, other->rot_rows[1], 0.035f);
                        FastVecAdd(a + 0x100, a + 0x100, &step);
                        FastVecScale(a + 0x100, a + 0x100, (float)*(int *)((u8 *)a + 0x1BC) * 0.05f + 1.0f);
                        FastVecScale(b + 0x2F0, b + 0x2F0, 1.15f);
                    } else {
                        dot = 1.0f;
                        if (*(int *)((u8 *)b + 0x4D8)) dot = 1.5f;
                        FastVecScale(a + 0x100, a + 0x100, dot);
                    }
                    if ((*(short *)((u8 *)b + 0x274) || (*((u8 *)(a) + 0xA5))) && FastVecDot(&up, &normal) > 0.707f) {
                        *(float *)((u8 *)a + 0x138) *= 0.65f;
                        *(float *)((u8 *)a + 0x13C) *= 0.65f;
                    }
                    *(int *)((u8 *)b + 0x71C) = 0;
                    *(int *)((u8 *)b + 0x64C) = 40;
                    if (*(int *)((u8 *)a + 0x178) <= 0) *(int *)((u8 *)a + 0x178) = 40;
                    if (*(int *)((u8 *)a + 0x1C0) > 0 && *(int *)((u8 *)a + 0x1F0) == 1) {
                        *(int *)((u8 *)b + 0x64C) = 58;
                        *(float *)((u8 *)a + 0x1E8) = 1;
                    }
                    *flag = 2;
                } else if (*(short *)((u8 *)(g_probe_hit.object) + 0xAA) == 0x8BA /* moby class 2234 */ || *(short *)((u8 *)(g_probe_hit.object) + 0xAA) == MOBY_CLASS_HOVERBIKE_RACE_BOMB) {
                    *flag = 3;
                    make_hit_descriptor(damage, object, 0x30000, &step, 1.0f);
                    (*((u8 *)(damage) + 0x18)) = 0;
                    (*((u8 *)(damage) + 0x19)) = 1;
                    *(short *)((u8 *)damage + 0x1A) = object->oclass;
                    QueueMobyImpact(g_probe_hit.object, damage);
                    if (friction > 0.25f || *(short *)((u8 *)(g_probe_hit.object) + 0xAA) == MOBY_CLASS_HOVERBIKE_RACE_BOMB) result = 2;
                }
            } else {
                cur.q = (VecQuad)((Vec4 *)(&g_probe_hit.position))->q;
                result = 1;
                if (!savedHit) {
                    hitpos->q = (VecQuad)((Vec4 *)(&g_probe_hit.point))->q;
                    savedHit = 1;
                }
                dot = FastVecDot(&direction, &normal);
                if (dot < -0.2f) *wall = 1;
                else *wall = 0;
                if ((slopeLimit < slope && dot < -0.866f) || GetCollHitMaterial() == 1 || GetCollHitMaterial() == 3) {
                    cur.q = (VecQuad)((Vec4 *)(&g_probe_hit.position))->q;
                    reflect_vector(bounce, vel, &normal);
                    result = 2;
                    ground = 0;
                    break;
                }
                if (GetCollHitMaterial() == 2 || GetCollHitMaterial() == 4) *flag = 1;
            }
            if (normal.f[2] > 0.707f && !g_probe_hit.object) {
                normalOut->q = (VecQuad)normal.q;
                dot = FastVecDot(vel, normalOut);
                FastVecScale(&step, normalOut, -dot);
                FastVecAdd(vel, vel, &step);
                vertical = vel->f[2];
                vel->f[2] = 0;
                vec_clamp_length(vel, friction);
                if (!g_probe_hit.object || vertical < 0) vel->f[2] = vertical;
                prev->f[2] = vel->f[2];
                ground = 0;
            } else {
                if (normal.f[2] > 0) normal.f[2] = 0;
                if (vel->f[2] > 0) {
                    vel->f[2] = 0;
                    direction.f[2] = 0;
                }
                func_001290E0(&normal, &normal);
                dot = FastVecDot(vel, &normal);
                FastVecScale(&step, &normal, -dot);
                FastVecAdd(vel, vel, &step);
                if (mode) {
                    a = object->pvars;
                    dot = FastVecLength(vel);
                    if (dot < (*(float *)((u8 *)a + 0x30C) + *(float *)((u8 *)a + 0x27C)) * 0.016666668f) {
                        *(float *)((u8 *)a + 0x27C) = 0;
                        if (dot < *(float *)((u8 *)a + 0x30C)) *(float *)((u8 *)a + 0x30C) = dot;
                    }
                }
            }
            dot = FastVecDot(&normal, &direction);
            FastVecScale(&step, &normal, -dot);
            FastVecAdd(&direction, &direction, &step);
        }
    }
    pos->q = (VecQuad)cur.q;
    if (ground) {
        pos->f[2] -= height;
        if (coll_test_point(pos, radius, 4, object)) {
            if (GetCollHitMaterial() == 1 || GetCollHitMaterial() == 3) result = 2;
            pos->q = (VecQuad)((Vec4 *)(&g_probe_hit.position))->q;
            angle = fast_arc_tan(g_probe_hit.normal.f[2], vec_length_xy(&g_probe_hit.normal));
            if (angle < 0.785398245f) {
                oldVertical = vel->f[2];
                vec_scale_to_length(normalOut, &g_probe_hit.normal, 1.0f);
                dot = FastVecDot(vel, normalOut);
                FastVecScale(&step, normalOut, -dot);
                FastVecAdd(vel, vel, &step);
                vertical = vel->f[2];
                vel->f[2] = 0;
                vec_clamp_length(vel, friction);
                if (!g_probe_hit.object || vertical < 0) vel->f[2] = vertical;
                if (oldVertical < 0 && vel->f[2] > 0) vel->f[2] = 0;
                prev->f[2] = vel->f[2];
            } else if (vel->f[2] > 0) {
                vel->f[2] = 0;
            }
        }
    }
    if (CollLine(&oldpos, pos, 4, object, 0)) {
        result = 2;
        pos->q = (VecQuad)oldpos.q;
    }
    if ((*((u8 *)(g_race_controller) + 0xBC)) == 1 || (*((u8 *)(g_race_controller) + 0xBC)) == 3 || (*((u8 *)(g_race_controller) + 0xBC)) == 4) result = 0;
    return result;
}
