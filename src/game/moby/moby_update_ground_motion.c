#include "common.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
extern float vec_length_xy(void *);
extern f32 ApproachValue(float *,float,float);
extern void vec_set_length_xy(void *,void *,float);
extern void vec_clear_128(void *);
extern void matrix_mul_vec3(void *,void *,void *);
extern void FastVecAdd(void *,void *,void *);
extern void FastVecSub(void *,void *,void *);
extern void FastVecScale(void *,void *,float);
extern void vec_scale_to_length(void *,void *,float);
extern float FastVecDot(void *,void *);
extern float FastVecLength(void *);
extern float coll_probe_ground_height_below(void *,float,int);
extern int GetCollHitMaterial(void);
extern float coll_get_ground_height_under_object(void *);
extern float math_fabs(float);
extern float moby_get_anim_value(void *);
extern void anim_start_blended(void *,int,int,int);
extern int math_solve_quadratic(float *,float *,float,float,float);
extern int CollLine(void *,void *,int,void *,int);
extern float math_approach_target_with_direction_mode(void *,void *,int,float,float,float,float);
extern int coll_sweep_from_object(void *,float,void *,int,float,float,int,int,int);
extern int coll_test_point(void *,float,int,void *);
extern char *moby_get_private_value_0(void *);
extern void moby_queue_hit_default_push(void *,int,int,void *,float);
extern int path_push_point_away(int,void *,void *,float);
extern void euler_rotation_basis(void *,void *);
extern void multiply_matrix3x3(void *,void *,void *);
extern float FastAddRotations(float,float);
typedef int MotionQuad __attribute__((mode(TI)));
struct ImpactQueueState { char pad[20]; int index; int hit; int flags; MotionQuad point, offset, normal; };
extern struct ImpactQueueState g_collision_hit;
/* Steps motion, animation speed and collision response; returns motion flags. */
/* Moves an object with gravity, ground checks and bounces, and answers collisions; returns motion flags. */
int moby_update_ground_motion(Moby *object,HitReaction *state)
{
    float destination[4], original[4], offset[4], start[4];
    /* Collision vectors and the later 3x4 rotation matrix share stack storage. */
    union {
        struct { float normal[4], work[4], rayStart[4]; } collision;
        float rotation[12];
    } scratch;
    float rayEnd[4], impact[4];
    float speed, root1, root2, length;
    float fall_time, ground_height, anim_speed_target, bounce_scale, distance;
    int flags=0;
    int fallback;
    char *record;

    if (state->phase==0) state->velocity[2]=state->velocity[2]-state->gravity_now;
    else state->velocity[2]=state->velocity[2]-state->fall_gravity_now;

    speed=vec_length_xy(state->velocity);
    { float target=0.01666666753590107f;
      if (state->phase>=2) target=0.0f;
      ApproachValue(&speed,target,state->drag);
    }

    vec_set_length_xy(state->velocity,state->velocity,speed);
    vec_clear_128(offset);
    offset[2]=state->height;
    matrix_mul_vec3(offset,offset,object->rot_rows);
    FastVecAdd(original,offset,object->position);
    ground_height=coll_probe_ground_height_below(original,0.5f,0);
    if (!GetCollHitMaterial()) {
        if (!state->water_frames && ground_height<=original[2] && original[2]+state->velocity[2]<ground_height) state->water_frames=1;
        ground_height=coll_get_ground_height_under_object(object->position);
    }
    if (state->water_frames) {
        if (state->water_frames<4) FastVecScale(state->velocity,state->velocity,0.7f);
        if (state->water_frames<7) { state->water_frames++; state->fall_gravity_now*=0.75f; }
    }
    if (object->position[0]<2.0f || 1021.0f<object->position[0] || object->position[1]<2.0f || 1021.0f<object->position[1] || object->position[2]<2.0f || 1021.0f<object->position[2]) flags=1;
    if (state->phase && object->position[2]<state->min_height) flags|=1;
    else if (object->next_seq!=state->air_anim && state->land_anim_time!=-1.0f && state->top_anim_time!=-1.0f) {
        switch (state->phase) {
        case 0: {
            float flightTime, numerator;
            flightTime=math_fabs(state->velocity[2]/ state->gravity_now);
            if (2.0f<flightTime) {
                distance=moby_get_anim_value(object);
                numerator=state->top_anim_time-distance;
                numerator=numerator+numerator;
                anim_speed_target=numerator/flightTime;
                if (0.0f<anim_speed_target) ApproachValue(&object->anim_speed,anim_speed_target,0.2f);
            }
            break;
        }
        case 1:
            if (state->land_anim_time<=moby_get_anim_value(object)) { object->anim_speed=0; break; }
            else if (state->air_anim!=255 && (ground_height==0.0f || ground_height<state->min_height || 10.0f<object->position[2]-ground_height)) {
                if (object->next_seq!=state->air_anim) anim_start_blended(object,state->air_anim,0,5);
                if (0.004166666883975267f<state->fall_gravity_now) state->fall_gravity_now=0.004166666883975267f;
                break;
            }
            {
                float numerator;
                float halfGravity=state->fall_gravity_now*-0.5f;
                fall_time=60.0f;
                if (math_solve_quadratic(&root1,&root2,halfGravity,state->velocity[2]-halfGravity,object->position[2]-ground_height)>0 && 0.0f<root1 && root1<fall_time) fall_time=root1;
                if (fall_time<0.0001f) fall_time=0.0001f;
                distance=moby_get_anim_value(object);
                numerator=state->land_anim_time-distance;
                numerator=numerator+numerator;
                anim_speed_target=numerator/fall_time;
                if (2.0f<anim_speed_target) anim_speed_target=2.0f;
                else if (anim_speed_target<0.0f) anim_speed_target=0.0f;
                ApproachValue(&object->anim_speed,anim_speed_target,0.2f);
            }
            break;
        case 2:
            object->anim_speed=1.0f;
            qcopy(start,object->position); start[2]+=0.2f;
            qcopy(scratch.collision.normal,object->position); scratch.collision.normal[2]-=1.0f;
            if (!CollLine(start,scratch.collision.normal,2,object,0)) state->phase=1;
            break;
        }
    }
    math_approach_target_with_direction_mode(&object->rot[2],&state->turn_velocity,0,state->yaw,0.013962635770440102f,0.0034906589426100254f,3.140000104904175f);
    FastVecAdd(object->position,object->position,state->velocity);
    FastVecAdd(destination,original,state->velocity);
    FastVecScale(start,state->velocity,3.0f);
    FastVecAdd(start,start,destination);
    coll_sweep_from_object(object,state->radius,start,0x4000000,1.0f,1.0f,0,1,0);
    if (state->radius<FastVecLength(state->velocity)) {
        if (CollLine(original,destination,0x24,object,0)) qcopy(destination,&g_collision_hit.point);
    }
    fallback=0;
    if (!coll_test_point(destination,state->radius,0x24,object)) {
        int hit=CollLine(destination,object->position,0x24,object,0);
        fallback=1;
        if (!hit) goto finish;
    }
    flags|=4;
    if (fallback) qcopy(object->position,&g_collision_hit.point);
    else FastVecSub(object->position,&g_collision_hit.offset,offset);
    bounce_scale=1.0f;
    vec_scale_to_length(scratch.collision.normal,&g_collision_hit.normal,bounce_scale);
    if (0.7070000171661377f<=scratch.collision.normal[2]) {
        float projection=FastVecDot(state->velocity,scratch.collision.normal);
        if (projection<0.0f) {
            if (!g_collision_hit.hit || g_collision_hit.flags>0) {
                qcopy(scratch.collision.rayStart,object->position); scratch.collision.rayStart[2]+=0.2f;
                qcopy(rayEnd,object->position); rayEnd[2]-=2.0f;
                if (CollLine(scratch.collision.rayStart,rayEnd,2,object,0)) {
                    state->phase=2;
                    if (GetCollHitMaterial()==1) {
                        record=moby_get_private_value_0(object);
                        if (record) {
                            FastVecAdd(impact,object->rot_rows,object->position);
                            moby_queue_hit_default_push(object,0,0x110000,impact,(float)*(short *)(record+4));
                        }
                    }
                }
            }
            vec_scale_to_length(scratch.collision.work,scratch.collision.normal,projection);
            FastVecSub(state->velocity,state->velocity,scratch.collision.work);
            if (state->phase==2) {
                if (g_collision_hit.hit && g_collision_hit.flags<0) flags|=state->flags&1;
                length=FastVecLength(state->velocity);
                ApproachValue(&length,0.0f,state->fall_gravity_now);
                vec_scale_to_length(state->velocity,state->velocity,length);
            }
        }
    } else {
        float dot=FastVecDot(state->velocity,scratch.collision.normal);
        if (dot<0.0f) {
            dot=dot*-(state->bounce+bounce_scale);
            vec_scale_to_length(scratch.collision.work,scratch.collision.normal,dot);
            FastVecAdd(state->velocity,state->velocity,scratch.collision.work);
        }
    }
finish:
    if (state->area_path!=-1) path_push_point_away(state->area_path,object->position,object->position,state->radius);
    if (!state->phase && state->velocity[2]<0.0f) state->phase=1;
    else if (state->flags&2) {
        if (flags&4) { if (state->velocity[2]<=0.0f) flags|=1; }
        if (object->flags&MOBY_OWN_MATRIX) {
            euler_rotation_basis(scratch.rotation,state->spin);
            multiply_matrix3x3(object->rot_rows,object->rot_rows,scratch.rotation);
        } else {
            object->rot[0]=FastAddRotations(object->rot[0],state->spin[0]);
            object->rot[1]=FastAddRotations(object->rot[1],state->spin[1]);
            object->rot[2]=FastAddRotations(object->rot[2],state->spin[2]);
            euler_rotation_basis(object->rot_rows,object->rot);
        }
        vec_clear_128(scratch.collision.normal); scratch.collision.normal[2]=state->height;
        matrix_mul_vec3(scratch.collision.normal,scratch.collision.normal,object->rot_rows);
        FastVecSub(scratch.collision.work,offset,scratch.collision.normal);
        FastVecAdd(object->position,object->position,scratch.collision.work);
    } else {
        if (((object->anim_flags&MOBY_ANIM_ENDED) && object->next_seq!=state->air_anim) || (state->phase==2 && object->next_seq==state->air_anim)) {
            if (state->flags&1) flags|=3;
            else flags|=2;
        }
    }
    return flags;
}
