#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/hero.h"
#include "game/collision.h"


extern float cam_get_view_space_height(void *);
extern void cam_set_view_space_vector_length(void *, void *, float);
extern void Hero_ProbeGround(void);

/* Moves the hero by its velocity, impulse and surface motion, then measures the
   resolved displacement and the speeds derived from it. */
void ApplyHeroVelocityAndResolveDisplacement(void) {
    float old[4];
    float horizontal[4];
    float flat[4];

    qcopy(old, g_hero.motion.pos);
    UpdateHeroAttachment((s32)g_hero.ledge_moby, g_hero.motion.platform_delta,
                      g_hero.motion.rot);
    if (g_hero.state.current == HERO_STATE_WRENCH_SLAM || g_hero.state.current == HERO_STATE_GIANT_CLANK_JUMP ||
        g_hero.state.current == HERO_STATE_GIANT_CLANK_FALL || g_hero.state.current == HERO_STATE_BOUNCE_JUMP) {
        if (g_hero.collision_off_frames == 0) {
            if (cam_get_view_space_vector_length(g_hero.motion.velocity) > g_hero.capsule_radius - 0.02f) {
                cam_set_view_space_vector_length(g_hero.motion.velocity, g_hero.motion.velocity,
                                  g_hero.capsule_radius - 0.02f);
            }
        }
        if (cam_get_view_space_height(g_hero.motion.velocity) < -g_hero.ground_distance) {
            float fall = -g_hero.ground_distance - 0.02f;

            if (fall > 0.0f)
                fall = 0.0f;
            cam_set_view_space_height(g_hero.motion.velocity, g_hero.motion.velocity, fall);
        }
    } else if (g_hero.state.control_mode != HERO_MODE_GRAPPLE) {
        if (g_hero.state.control_mode != HERO_MODE_GRAPPLE_SWING) {
            if (g_hero.collision_off_frames == 0) {
                if (FastVecLength(g_hero.motion.velocity) > g_hero.capsule_radius - 0.02f) {
                    vec_scale_to_length(g_hero.motion.velocity, g_hero.motion.velocity,
                                  g_hero.capsule_radius - 0.02f);
                }
            }
        }
    }
    FastVecAdd(g_hero.motion.pos, g_hero.motion.pos, g_hero.motion.velocity);
    FastVecAdd(g_hero.motion.pos, g_hero.motion.pos, g_hero.move_impulse);
    vec_clear_128(g_hero.move_impulse);
    g_hero.wall_hit = 0;
    *(s32 *)&g_hero.coll_hit_moby = 0;
    if (FastVecLength(g_hero.motion.platform_delta) <= 0.0001f) {
        hero_resolve_collision_with_rewind();
        Hero_ProbeGround();
        FastVecSub(g_hero.motion.displacement, g_hero.motion.pos, old);
        EaseHeroPositionToGoal();
    } else {
        Hero_ProbeGround();
    }

    /* the move actually made, projected on the velocity in three variants */
    FastVecSub(g_hero.motion.resolved_velocity, g_hero.motion.pos, old);
    qcopy(g_hero.motion.resolved_velocity_xy, g_hero.motion.resolved_velocity);
    qcopy(g_hero.motion.resolved_velocity_z, g_hero.motion.resolved_velocity);
    vec_scale_to_length(g_hero.motion.resolved_velocity, g_hero.motion.resolved_velocity, 1.0f);
    {
        float dot = FastVecDot(g_hero.motion.resolved_velocity, g_hero.motion.velocity);

        if (dot < 0.0f)
            dot = 0.0f;
        vec_scale_to_length(g_hero.motion.resolved_velocity, g_hero.motion.velocity, dot);
    }
    qcopy(horizontal, g_hero.motion.velocity);
    cam_project_vector_onto_view_plane(horizontal, horizontal);
    cam_project_vector_onto_view_plane(g_hero.motion.resolved_velocity_xy, g_hero.motion.resolved_velocity_xy);
    vec_scale_to_length(g_hero.motion.resolved_velocity_xy, g_hero.motion.resolved_velocity_xy,
                  1.0f);
    {
        float dot = FastVecDot(g_hero.motion.resolved_velocity_xy, horizontal);

        if (dot < 0.0f)
            dot = 0.0f;
        vec_scale_to_length(g_hero.motion.resolved_velocity_xy, horizontal, dot);
    }
    qcopy(flat, g_hero.motion.velocity);
    cam_set_view_space_vector_length(flat, flat, 0.0f);
    cam_set_view_space_vector_length(g_hero.motion.resolved_velocity_z, g_hero.motion.resolved_velocity_z, 0.0f);
    vec_scale_to_length(g_hero.motion.resolved_velocity_z, g_hero.motion.resolved_velocity_z, 1.0f);
    {
        float dot = FastVecDot(g_hero.motion.resolved_velocity_z, flat);

        if (dot < 0.0f)
            dot = 0.0f;
        vec_scale_to_length(g_hero.motion.resolved_velocity_z, flat, dot);
    }

    g_hero.motion.full_speed = FastVecLength(g_hero.motion.resolved_velocity);
    g_hero.motion.flat_speed = cam_get_view_space_vector_length(g_hero.motion.resolved_velocity);
    *(VecQuad *)horizontal = *(VecQuad *)g_hero.motion.resolved_velocity;
    g_hero.motion.forward_speed = hero_get_speed_along_forward(horizontal);
    g_hero.motion.vertical_speed = cam_get_view_space_height(g_hero.motion.resolved_velocity);
    if (g_hero.motion.forward_speed < 0.0f)
        g_hero.motion.forward_speed = 0.0f;

    /* the part of the move caused by the surface the hero stands on */
    qcopy(horizontal, g_hero.motion.pos);
    if (FastVecLength(g_hero.motion.platform_delta) > 0.0001f) {
        float w;

        FastVecAdd(g_hero.motion.pos, g_hero.motion.pos, g_hero.motion.platform_delta);
        w = g_hero.motion.platform_delta[3];
        vec_clear_128(g_hero.motion.platform_delta);
        g_hero.motion.platform_delta[3] = w;
        hero_resolve_collision_with_rewind();
        Hero_ProbeGround();
        FastVecSub(g_hero.motion.displacement, g_hero.motion.pos, old);
        EaseHeroPositionToGoal();
    }
    FastVecSub(g_hero.motion.platform_carry, g_hero.motion.pos, horizontal);
    g_hero.motion.platform_speed = FastVecLength(g_hero.motion.platform_carry);
    g_hero.motion.platform_carry[3] = g_hero.motion.platform_delta[3];
    g_hero.motion.platform_delta[3] = 0.0f;
    FastVecSub(g_hero.motion.displacement, g_hero.motion.pos, old);

    g_hero.motion.move_slope = 0.0f;
    if (g_hero.motion.flat_speed > 0.004f) {
        g_hero.motion.move_slope = g_hero.motion.displacement[2] / g_hero.motion.flat_speed;
        if (g_hero.motion.move_slope > 0.5f)
            g_hero.motion.move_slope = 0.5f;
        else if (g_hero.motion.move_slope < -0.5f)
            g_hero.motion.move_slope = -0.5f;
    }
    if (g_hero.motion.full_speed > 0.8666667342185974f) {
        FastVecScale(g_hero.motion.displacement, g_hero.motion.displacement,
                      0.8666667342185974f / g_hero.motion.full_speed);
        g_hero.motion.full_speed = 0.8666667342185974f;
    }
}

extern int coll_check_ground_below_point(void *,void *,int,float,float);
extern int math_blend_scaled_count(float,void *,void *,int,float,int);
typedef struct { float fields[16]; float normal[4]; } CollisionResult;
extern CollisionResult g_probe_hit;
/* Accelerates obj toward target, probes the ground ahead and returns the collision flags. */
int moby_move_toward_target(Moby *obj,MoveController *cfg,float *target,void *out,float scale)
{
    Vec4 old;
    float move[4] __attribute__((aligned(16)));
    float test[4] __attribute__((aligned(16)));
    float probe[4] __attribute__((aligned(16)));
    float accel=cfg->max_turn_speed*scale;
    float max=cfg->braking*scale;
    float distance,step,height,first,second,speed;
    int flags=0,result;
    FastVecSub(move,target,obj->position);
    distance=vec_length_xy(move);
    old.q=(VecQuad)((Vec4 *)obj->position)->q;
    step=accel*distance;
    if (accel<step) step=accel;
    cfg->max_slope+=step;
    if (distance<cfg->max_slope*10.0f) cfg->max_slope-=cfg->accel*cfg->max_slope;
    if (max<cfg->max_slope) cfg->max_slope=max;
    else if (cfg->max_slope<-max) cfg->max_slope=-max;
    if (cfg->flags&4) {
        move[0]=FastCos(*(float *)((char *)cfg + 0x4C))*cfg->max_slope;
        move[1]=FastSin(*(float *)((char *)cfg + 0x4C))*cfg->max_slope;
    } else {
        move[0]=FastCos(obj->rot[2])*cfg->max_slope;
        move[1]=FastSin(obj->rot[2])*cfg->max_slope;
    }
    if (cfg->flags&1) move[2]=0;
    else { move[2]=cfg->turn_braking; cfg->turn_braking-=0.0025f; }
    height=obj->position[2]+0.04f;
    FastVecAdd(test,obj->position,move);
    test[2]=obj->position[2]-cfg->walk_angle;
    if (coll_check_ground_below_point(test,obj,cfg->flags&0x20,cfg->max_step_up,cfg->max_step_down)) {
        step=fast_arc_tan(g_probe_hit.normal[2],vec_length_xy(g_probe_hit.normal));
        first=g_probe_hit.fields[10];
        if (step>0.5f) {
            if (vec_length_xy(move)>0.1f) {
                vec_scale_to_length(probe,move,0.57f);
                FastVecAdd(probe,probe,obj->position);
                probe[2]=obj->position[2]-cfg->walk_angle;
                if (coll_check_ground_below_point(probe,obj,cfg->flags&0x20,cfg->max_step_up,cfg->max_step_down)) {
                    second=g_probe_hit.fields[10];
                    if (fast_arc_tan(g_probe_hit.normal[2],vec_length_xy(g_probe_hit.normal))>=0.5f) {
                        flags=0x22;
                        if ((cfg->flags&8) && second<height && first<height) flags=8;
                    }
                } else {
                    flags=0x22;
                    if ((cfg->flags&8) && first<height) flags=8;
                }
            }
        }
    } else {
        flags=0x22;
        if (cfg->flags&8) flags=8;
    }
    if (!(flags&2)) {
        speed=vec_length_xy(move);
        FastVecScale(test,move,1.0f/speed);
        result=math_blend_scaled_count(cfg->clearance,obj,move,*(int *)((char *)cfg + 0x0),cfg->walk_angle,cfg->flags);
        if (result&2) cfg->turn_braking=-0.01f;
        if (result&1) {
            flags|=1;
            if (move[0]*test[0]+move[1]*test[1]<speed*0.2f) flags|=2;
            {
                float ground=coll_probe_ground_height_below(obj->position,0,0.5f);
                float old_height=old.f[2];
                if (cfg->max_step_up<old_height-ground || cfg->max_step_down<ground-old_height) {
                    flags|=0x22;
                    ((Vec4 *)obj->position)->q=(VecQuad)old.q;
                }
            }
        }
        qcopy(out,move);
    } else if ((cfg->flags^1)&1) cfg->turn_braking=-0.01f;
    if (distance<cfg->gravity) flags|=4;
    return flags;
}
