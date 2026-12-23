#include "common.h"
#define F(p,o) (*(float *)((char *)(p)+(o)))
#define I(p,o) (*(int *)((char *)(p)+(o)))
typedef struct { char pad0[0x40]; float matrix[16]; float position[4]; char pad1[0x318-0x90]; float height; char pad2[0x2294-0x31c]; int mode; } ScorerState;
extern ScorerState g_hero_state_target_view;
typedef struct { char pad[0x140]; float position[4]; float pad1; float pitch; float heading; } ScorerCamera;
extern ScorerCamera g_scalar_transition_state;
extern float fast_vec_dist(void *, void *);
extern float mat_fast_helper_a(float, float);
extern float FastDiffRots(float, float);
extern int moby_is_in_special_class_range(void *);
extern void FastVecSub(void *, void *, void *);
extern void transform_vector(void *, void *, void *);
extern float vec_length_xy(void *);

/* Gives a target a score (lower is better) from how far off the aim line it is, and flags it if out of range. */
float hero_score_target_by_aim_axis(char *object, void *axis, float range, float hlimit, float vlimit, int *blocked, void *matrix)
{
    float position[4] __attribute__((aligned(16))), delta[4] __attribute__((aligned(16))), direction[4] __attribute__((aligned(16))), cameraDelta[4] __attribute__((aligned(16)));
    float distance, horizontal, vertical, sum, score, angle;
    *blocked=0;
    qcopy_nc(position,g_hero_state_target_view.position);
    if(g_hero_state_target_view.mode==20 && g_hero_state_target_view.height>0.0f) qcopy_nc(position,(char *)&g_hero_state_target_view+0x2d0);
    distance=fast_vec_dist(position,object+0x10);
    if(range<distance) *blocked=1;
    FastVecSub(delta,object+0x10,position);
    transform_vector(delta,delta,g_hero_state_target_view.matrix);
    qcopy_nc(direction,axis);
    transform_vector(direction,direction,g_hero_state_target_view.matrix);
    angle=mat_fast_helper_a(delta[0],delta[1]);
    sum=FastDiffRots(angle,mat_fast_helper_a(direction[0],direction[1]));
    horizontal=sum;
    vertical=mat_fast_helper_a(vec_length_xy(delta),delta[2]);
    if(g_hero_state_target_view.mode==1 || g_hero_state_target_view.mode==29) {
        FastVecSub(cameraDelta,object+0x10,g_scalar_transition_state.position);
        transform_vector(cameraDelta,cameraDelta,matrix);
        horizontal=mat_fast_helper_a(cameraDelta[0],cameraDelta[1]);
        vertical=mat_fast_helper_a(vec_length_xy(cameraDelta),cameraDelta[2]);
        sum=horizontal+vertical;
        horizontal=(horizontal > vertical ? horizontal : vertical);
    }
    if(hlimit>0.0f && hlimit<horizontal) *blocked=1;
    if(vlimit>0.0f && vlimit<vertical) *blocked=1;
    score=distance+sum*distance;
    if(moby_is_in_special_class_range(object)) score+=range*0.8f;
    return score;
}
