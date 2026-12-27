#include "common.h"
#include "structs/collision.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"


#include "structs/moby.h"
#include "structs/vector.h"
#include "pvars/enemy_hoverbike.h"
extern int g_race_mode_active_flag SDATA(D_L04_001B092C);
extern u8 *g_race_controller SDATA(D_L04_001B0914);
extern Moby *g_moby_pool_start_l04;
extern CollisionHit g_collision_hit_l04;
extern int coll_test_point(void *, float, int, void *);
extern int CollLine(void *, void *, int, void *, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern void part_l04_spawn_burst_pal(void *, void *, int, int);

/* Moves a vehicle along its velocity in steps shorter than its collision radius,
   handles each hit by what was struck, and slides the velocity along the surface. */
int resolve_vehicle_movement_collisions_pal(Moby *object, Vec4 *pos, Vec4 *vel, Vec4 *prev, Vec4 *hitpos,
                      Vec4 *bounce, Vec4 *normal_out, int *flag, int mode, int *wall,
                      float friction, float slope, float slope_limit, float height, float radius)
{
    Vec4 oldpos, cur, direction, step, up, horizontal, normal;
    u8 damage[0x30] __attribute__((aligned(16)));
    int result = 0, ground, saved_hit, type;
    float remaining, segment, dot, vertical, old_vertical, angle;
    int animation;
    EnemyHoverbikeVars *a;
    u8 *b;
    Moby *anim;
    Moby *other;

    cur.q = oldpos.q = (VecQuad)pos->q;
    ground = 1;
    saved_hit = 0;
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
            vec_scale_to_length(&normal, &g_collision_hit_l04.normal, 1.0f);
            if (g_collision_hit_l04.moby) {
                vertical = cur.f[2];
                cur.q = (VecQuad)((Vec4 *)(&g_collision_hit_l04.pushed))->q;
                horizontal.q = (VecQuad)normal.q;
                cur.f[2] = vertical;
                horizontal.f[2] = 0;
                sceVu0Normalize(&horizontal, &horizontal);
                if (!saved_hit) {
                    hitpos->q = (VecQuad)((Vec4 *)(&g_collision_hit_l04.point))->q;
                    saved_hit = 1;
                }
                type = 0xA1F;
                result = 1;
                if (*(short *)((u8 *)g_collision_hit_l04.moby + 0xAA) == type) {
                    result = 2;
                } else if (!mode && *(short *)((u8 *)g_collision_hit_l04.moby + 0xAA) == MOBY_CLASS_ENEMY_HOVERBIKE) {
                    a = *(u8 **)((u8 *)g_collision_hit_l04.moby + 0x68);
                    a->knock_frames = 33;
                    FastVecScale(a->knock_direction, &horizontal, -0.05f);
                    a = object->pvars;
                    a->knock_frames = 33;
                    FastVecScale(a->knock_direction, &horizontal, 0.05f);
                } else if ((mode && *(short *)((u8 *)g_collision_hit_l04.moby + 0xAA) == MOBY_CLASS_ENEMY_HOVERBIKE)
                           || (!mode && *(short *)((u8 *)g_collision_hit_l04.moby + 0xAA) == 0xBBC)) {
                    part_l04_spawn_burst_pal(&g_collision_hit_l04.point, vel, 2, 0);
                    if (mode) {
                        b = object->pvars;
                        other = g_collision_hit_l04.moby;
                        a = other->pvars;
                        FastVecScale(b + 0x2F0, &horizontal, 0.04f);
                        FastVecScale(a->knock_direction, &horizontal, -0.04f);
                    } else {
                        a = object->pvars;
                        other = object;
                        b = *(u8 **)((u8 *)*(u8 **)(&a->target) + 0x68);
                        PlayMobySound(2, 0, a->target);
                        FastVecScale(b + 0x2F0, &horizontal, -0.04f);
                        FastVecScale(a->knock_direction, &horizontal, 0.04f);
                        if (*(int *)((u8 *)b + 0x1DC) != -1) {
                            anim = &g_moby_pool_start_l04[*(int *)((u8 *)b + 0x1DC)];
                            angle = fast_arc_tan(g_collision_hit_l04.point.f[0] - object->position[0],
                                                  g_collision_hit_l04.point.f[1] - object->position[1]);
                            angle = fast_subtract_rotations(*(float *)((u8 *)*(u8 **)(&a->target) + 0xF8), angle);
                            if (angle > 0.52359885f && angle < 2.617994f) {
                                animation = 3;
                            } else {
                                animation = 5;
                                if (angle < -0.52359885f && angle > -2.617994f) animation = 4;
                            }
                            if (*(int *)((u8 *)b + 0x36C) && *(short *)((u8 *)b + 0x34A) == animation) {
                                *(int *)((u8 *)b + 0x36C) = 25;
                            } else {
                                *(int *)((u8 *)b + 0x36C) = 25;
                                *(short *)((u8 *)b + 0x34A) = animation;
                                anim_start_blended_pal(anim, animation, 3, 2);
                            }
                        }
                    }
                    dot = FastVecDot(other->rot_rows[1], a->knock_direction);
                    if (dot < 0) {
                        a->target_roll = 0.17453295f;
                        *(float *)((u8 *)b + 0x4C8) = -0.26179942f;
                        a->rate_scale = 5;
                    } else {
                        a->target_roll = -0.17453295f;
                        *(float *)((u8 *)b + 0x4C8) = 0.26179942f;
                        a->rate_scale = 5;
                    }
                    if (a->route_frames > 0) {
                        a->spin_frames++;
                        if (a->spin_frames >= 4) FastVecScale(&step, other->rot_rows, 0.02f);
                        else FastVecScale(&step, other->rot_rows, 0.005f);
                        if (dot < 0) FastVecScale(a->knock_direction, other->rot_rows[1], -0.035f);
                        else FastVecScale(a->knock_direction, other->rot_rows[1], 0.035f);
                        FastVecAdd(a->knock_direction, a->knock_direction, &step);
                        FastVecScale(a->knock_direction, a->knock_direction, (float)*(int *)(&a->spin_frames) * 0.05f + 1.0f);
                        FastVecScale(b + 0x2F0, b + 0x2F0, 1.15f);
                    } else {
                        dot = 1.0f;
                        if (*(int *)((u8 *)b + 0x4D8)) dot = 1.5f;
                        FastVecScale(a->knock_direction, a->knock_direction, dot);
                    }
                    if ((*(short *)((u8 *)b + 0x274) || (*((u8 *)a + 0xA5))) && FastVecDot(&up, &normal) > 0.707f) {
                        a->speed_138 *= 0.65f;
                        a->effect_speed *= 0.65f;
                    }
                    *(int *)((u8 *)b + 0x71C) = 0;
                    *(int *)((u8 *)b + 0x64C) = 33;
                    if (a->knock_frames <= 0) a->knock_frames = 33;
                    if (a->route_frames > 0 && a->boost_mode == 1) {
                        *(int *)((u8 *)b + 0x64C) = 48;
                        a->boost_target = 1;
                    }
                    *flag = 2;
                } else if (*(short *)((u8 *)g_collision_hit_l04.moby + 0xAA) == 0x8BA || *(short *)((u8 *)g_collision_hit_l04.moby + 0xAA) == MOBY_CLASS_HOVERBIKE_RACE_BOMB) {
                    *flag = 3;
                    make_hit_descriptor(damage, object, 0x30000, &step, 1.0f);
                    (*((u8 *)damage + 0x18)) = 0;
                    (*((u8 *)damage + 0x19)) = 1;
                    *(short *)((u8 *)damage + 0x1A) = object->oclass;
                    QueueMobyImpact(g_collision_hit_l04.moby, damage);
                    if (friction > 0.3f || *(short *)((u8 *)g_collision_hit_l04.moby + 0xAA) == MOBY_CLASS_HOVERBIKE_RACE_BOMB) result = 2;
                }
            } else {
                cur.q = (VecQuad)((Vec4 *)(&g_collision_hit_l04.pushed))->q;
                result = 1;
                if (!saved_hit) {
                    hitpos->q = (VecQuad)((Vec4 *)(&g_collision_hit_l04.point))->q;
                    saved_hit = 1;
                }
                dot = FastVecDot(&direction, &normal);
                if (dot < -0.2f) *wall = 1;
                else *wall = 0;
                if ((slope_limit < slope && dot < -0.866f) || GetCollHitMaterial() == 1 || GetCollHitMaterial() == 3) {
                    cur.q = (VecQuad)((Vec4 *)(&g_collision_hit_l04.pushed))->q;
                    reflect_vector(bounce, vel, &normal);
                    result = 2;
                    ground = 0;
                    break;
                }
                if (GetCollHitMaterial() == 2 || GetCollHitMaterial() == 4) *flag = 1;
            }
            if (normal.f[2] > 0.707f && !g_collision_hit_l04.moby) {
                normal_out->q = (VecQuad)normal.q;
                dot = FastVecDot(vel, normal_out);
                FastVecScale(&step, normal_out, -dot);
                FastVecAdd(vel, vel, &step);
                vertical = vel->f[2];
                vel->f[2] = 0;
                vec_clamp_length(vel, friction);
                if (!g_collision_hit_l04.moby || vertical < 0) vel->f[2] = vertical;
                prev->f[2] = vel->f[2];
                ground = 0;
            } else {
                if (normal.f[2] > 0) normal.f[2] = 0;
                if (vel->f[2] > 0) {
                    vel->f[2] = 0;
                    direction.f[2] = 0;
                }
                sceVu0Normalize(&normal, &normal);
                dot = FastVecDot(vel, &normal);
                FastVecScale(&step, &normal, -dot);
                FastVecAdd(vel, vel, &step);
                if (mode) {
                    a = object->pvars;
                    dot = FastVecLength(vel);
                    if (dot < (*(float *)((u8 *)a + 0x30C) + a->child_turn.manip.scale.f[3]) * 0.020000001f) {
                        a->child_turn.manip.scale.f[3] = 0;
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
            pos->q = (VecQuad)((Vec4 *)(&g_collision_hit_l04.pushed))->q;
            angle = fast_arc_tan(g_collision_hit_l04.normal.f[2], vec_length_xy(&g_collision_hit_l04.normal));
            if (angle < 0.78539824f) {
                old_vertical = vel->f[2];
                vec_scale_to_length(normal_out, &g_collision_hit_l04.normal, 1.0f);
                dot = FastVecDot(vel, normal_out);
                FastVecScale(&step, normal_out, -dot);
                FastVecAdd(vel, vel, &step);
                vertical = vel->f[2];
                vel->f[2] = 0;
                vec_clamp_length(vel, friction);
                if (!g_collision_hit_l04.moby || vertical < 0) vel->f[2] = vertical;
                if (old_vertical < 0 && vel->f[2] > 0) vel->f[2] = 0;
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
    if ((*((u8 *)g_race_controller + 0xBC)) == 1 || (*((u8 *)g_race_controller + 0xBC)) == 3 || (*((u8 *)g_race_controller + 0xBC)) == 4) result = 0;
    return result;
}
