#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern void FastVecAdd(void *, void *, void *);
extern float FastVecLength(void *);
extern void vec_scale_to_length(float *, float *, float);
extern void FastVecSub(float *, float *, float *);
extern float FastVecDot(void *, void *);
extern void FastVecScale(void *, void *, float);

typedef int MovementQuadword __attribute__((mode(TI)));


extern void UpdateHeroAttachment(int, void *, void *);
extern float cam_get_view_space_vector_length(void *);
extern float cam_get_view_space_height(void *);
extern void cam_set_view_space_vector_length(void *, void *, float);
extern void cam_set_view_space_height(void *, void *, float);
extern void cam_project_vector_onto_view_plane(void *, void *);
extern void vec_clear_128(void *);
extern void hero_resolve_collision_with_rewind(void);
extern void Hero_ProbeGround(void);
extern void EaseHeroPositionToGoal(void);
extern float hero_get_speed_along_forward(void *);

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
    *(MovementQuadword *)horizontal = *(MovementQuadword *)g_hero.motion.resolved_velocity;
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

extern float vec_length_xy(void *);
extern float FastCos(float);
extern float FastSin(float);
extern float fast_arc_tan(float,float);
extern int coll_check_ground_below_point(void *,void *,int,float,float);
extern int math_blend_scaled_count(float,void *,void *,int,float,int);
extern float coll_probe_ground_height_below(void *,int,float);
typedef struct { float fields[16]; float normal[4]; } CollisionResult;
extern CollisionResult g_probe_hit;
typedef union { int q __attribute__((mode(TI))); float f[4]; } CollisionVec;
/* Accelerates obj toward target, probes the ground ahead and returns the collision flags. */
int moby_move_toward_target(Moby *obj,u8 *cfg,float *target,void *out,float scale)
{
    CollisionVec old;
    float move[4] __attribute__((aligned(16)));
    float test[4] __attribute__((aligned(16)));
    float probe[4] __attribute__((aligned(16)));
    float accel=*(float *)(cfg + 0x1C)*scale;
    float max=*(float *)(cfg + 0x24)*scale;
    float distance,step,height,first,second,speed;
    int flags=0,result;
    FastVecSub(move,target,obj->position);
    distance=vec_length_xy(move);
    old.q=((CollisionVec *)obj->position)->q;
    step=accel*distance;
    if (accel<step) step=accel;
    *(float *)(cfg + 0x10)+=step;
    if (distance<*(float *)(cfg + 0x10)*10.0f) *(float *)(cfg + 0x10)-=*(float *)(cfg + 0x20)**(float *)(cfg + 0x10);
    if (max<*(float *)(cfg + 0x10)) *(float *)(cfg + 0x10)=max;
    else if (*(float *)(cfg + 0x10)<-max) *(float *)(cfg + 0x10)=-max;
    if (*(int *)(cfg + 0x38)&4) {
        move[0]=FastCos(*(float *)(cfg + 0x4C))**(float *)(cfg + 0x10);
        move[1]=FastSin(*(float *)(cfg + 0x4C))**(float *)(cfg + 0x10);
    } else {
        move[0]=FastCos(obj->rot[2])**(float *)(cfg + 0x10);
        move[1]=FastSin(obj->rot[2])**(float *)(cfg + 0x10);
    }
    if (*(int *)(cfg + 0x38)&1) move[2]=0;
    else { move[2]=*(float *)(cfg + 0x18); *(float *)(cfg + 0x18)-=0.0025f; }
    height=obj->position[2]+0.04f;
    FastVecAdd(test,obj->position,move);
    test[2]=obj->position[2]-*(float *)(cfg + 0x30);
    if (coll_check_ground_below_point(test,obj,*(int *)(cfg + 0x38)&0x20,*(float *)(cfg + 0x8),*(float *)(cfg + 0xC))) {
        step=fast_arc_tan(g_probe_hit.normal[2],vec_length_xy(g_probe_hit.normal));
        first=g_probe_hit.fields[10];
        if (step>0.5f) {
            if (vec_length_xy(move)>0.1f) {
                vec_scale_to_length(probe,move,0.57f);
                FastVecAdd(probe,probe,obj->position);
                probe[2]=obj->position[2]-*(float *)(cfg + 0x30);
                if (coll_check_ground_below_point(probe,obj,*(int *)(cfg + 0x38)&0x20,*(float *)(cfg + 0x8),*(float *)(cfg + 0xC))) {
                    second=g_probe_hit.fields[10];
                    if (fast_arc_tan(g_probe_hit.normal[2],vec_length_xy(g_probe_hit.normal))>=0.5f) {
                        flags=0x22;
                        if ((*(int *)(cfg + 0x38)&8) && second<height && first<height) flags=8;
                    }
                } else {
                    flags=0x22;
                    if ((*(int *)(cfg + 0x38)&8) && first<height) flags=8;
                }
            }
        }
    } else {
        flags=0x22;
        if (*(int *)(cfg + 0x38)&8) flags=8;
    }
    if (!(flags&2)) {
        speed=vec_length_xy(move);
        FastVecScale(test,move,1.0f/speed);
        result=math_blend_scaled_count(*(float *)(cfg + 0x4),obj,move,*(int *)(cfg + 0x0),*(float *)(cfg + 0x30),*(int *)(cfg + 0x38));
        if (result&2) *(float *)(cfg + 0x18)=-0.01f;
        if (result&1) {
            flags|=1;
            if (move[0]*test[0]+move[1]*test[1]<speed*0.2f) flags|=2;
            {
                float ground=coll_probe_ground_height_below(obj->position,0,0.5f);
                float old_height=old.f[2];
                if (*(float *)(cfg + 0x8)<old_height-ground || *(float *)(cfg + 0xC)<ground-old_height) {
                    flags|=0x22;
                    ((CollisionVec *)obj->position)->q=old.q;
                }
            }
        }
        qcopy(out,move);
    } else if ((*(int *)(cfg + 0x38)^1)&1) *(float *)(cfg + 0x18)=-0.01f;
    if (distance<*(float *)(cfg + 0x2C)) flags|=4;
    return flags;
}
