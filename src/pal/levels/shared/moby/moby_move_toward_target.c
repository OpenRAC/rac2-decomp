#include "names.h"
/* func_PAL_L04_0033EB40, the PAL copy of func_L04_0033CC00: the same C with the per-frame values
   scale by (60/50)^2: the fall step 0.0025 becomes 0.0036000002f (0x3B6BEDFB) and the -0.01 drop
   speed -0.012. */
#include "common.h"
#include "structs/moby.h"

extern void FastVecAdd(void *, void *, void *);
extern void vec_scale_to_length(float *, float *, float);
extern void FastVecSub(float *, float *, float *);
extern void FastVecScale(void *, void *, float);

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
int moby_move_toward_target_pal(Moby *moby,u8 *config,float *target,void *out,float scale)
{
    CollisionVec old;
    float move[4] __attribute__((aligned(16)));
    float test[4] __attribute__((aligned(16)));
    float probe[4] __attribute__((aligned(16)));
    float accel=*(float *)(config + 0x1C)*scale;
    float max_step=*(float *)(config + 0x24)*scale;
    float distance,step,height,first,second,speed;
    int flags=0,result;
    FastVecSub(move,target,moby->position);
    distance=vec_length_xy(move);
    old.q=((CollisionVec *)moby->position)->q;
    step=accel*distance;
    if (accel<step) step=accel;
    *(float *)(config + 0x10)+=step;
    if (distance<*(float *)(config + 0x10)*10.0f) *(float *)(config + 0x10)-=*(float *)(config + 0x20)**(float *)(config + 0x10);
    if (max_step<*(float *)(config + 0x10)) *(float *)(config + 0x10)=max_step;
    else if (*(float *)(config + 0x10)<-max_step) *(float *)(config + 0x10)=-max_step;
    if (*(int *)(config + 0x38)&4) {
        move[0]=FastCos(*(float *)(config + 0x4C))**(float *)(config + 0x10);
        move[1]=FastSin(*(float *)(config + 0x4C))**(float *)(config + 0x10);
    } else {
        move[0]=FastCos(moby->rot[2])**(float *)(config + 0x10);
        move[1]=FastSin(moby->rot[2])**(float *)(config + 0x10);
    }
    if (*(int *)(config + 0x38)&1) move[2]=0;
    else { move[2]=*(float *)(config + 0x18); *(float *)(config + 0x18)-=0.0036000002f; }
    height=moby->position[2]+0.04f;
    FastVecAdd(test,moby->position,move);
    test[2]=moby->position[2]-*(float *)(config + 0x30);
    if (coll_check_ground_below_point(test,moby,*(int *)(config + 0x38)&0x20,*(float *)(config + 0x8),*(float *)(config + 0xC))) {
        step=fast_arc_tan(g_probe_hit.normal[2],vec_length_xy(g_probe_hit.normal));
        first=g_probe_hit.fields[10];
        if (step>0.5f) {
            if (vec_length_xy(move)>0.1f) {
                vec_scale_to_length(probe,move,0.57f);
                FastVecAdd(probe,probe,moby->position);
                probe[2]=moby->position[2]-*(float *)(config + 0x30);
                if (coll_check_ground_below_point(probe,moby,*(int *)(config + 0x38)&0x20,*(float *)(config + 0x8),*(float *)(config + 0xC))) {
                    second=g_probe_hit.fields[10];
                    if (fast_arc_tan(g_probe_hit.normal[2],vec_length_xy(g_probe_hit.normal))>=0.5f) {
                        flags=0x22;
                        if ((*(int *)(config + 0x38)&8) && second<height && first<height) flags=8;
                    }
                } else {
                    flags=0x22;
                    if ((*(int *)(config + 0x38)&8) && first<height) flags=8;
                }
            }
        }
    } else {
        flags=0x22;
        if (*(int *)(config + 0x38)&8) flags=8;
    }
    if (!(flags&2)) {
        speed=vec_length_xy(move);
        FastVecScale(test,move,1.0f/speed);
        result=math_blend_scaled_count(*(float *)(config + 0x4),moby,move,*(int *)(config + 0x0),*(float *)(config + 0x30),*(int *)(config + 0x38));
        if (result&2) *(float *)(config + 0x18)=-0.012f;
        if (result&1) {
            flags|=1;
            if (move[0]*test[0]+move[1]*test[1]<speed*0.2f) flags|=2;
            {
                float ground=coll_probe_ground_height_below(moby->position,0,0.5f);
                float old_height=old.f[2];
                if (*(float *)(config + 0x8)<old_height-ground || *(float *)(config + 0xC)<ground-old_height) {
                    flags|=0x22;
                    ((CollisionVec *)moby->position)->q=old.q;
                }
            }
        }
        qcopy(out,move);
    } else if ((*(int *)(config + 0x38)^1)&1) *(float *)(config + 0x18)=-0.012f;
    if (distance<*(float *)(config + 0x2C)) flags|=4;
    return flags;
}
