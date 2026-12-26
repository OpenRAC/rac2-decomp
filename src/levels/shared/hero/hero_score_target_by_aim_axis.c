#include "common.h"
#include "structs/hero.h"
#define F(p,o) (*(float *)((char *)(p)+(o)))
#define I(p,o) (*(int *)((char *)(p)+(o)))
typedef struct { char pad[0x140]; float position[4]; float pad1; float pitch; float heading; } ScorerCamera;
extern ScorerCamera g_camera_l00_state;
extern float fast_vec_dist(void *, void *);
extern float fast_arc_tan(float, float);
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
    qcopy_nc(position,(&g_hero.motion));
    if(g_hero.state.current==HERO_STATE_WRENCH_SLAM && g_hero.ground_z>0.0f) qcopy_nc(position,g_hero.ground_point);
    distance=fast_vec_dist(position,object+0x10);
    if(range<distance) *blocked=1;
    FastVecSub(delta,object+0x10,position);
    transform_vector(delta,delta,(g_hero.inv_rot_matrix));
    qcopy_nc(direction,axis);
    transform_vector(direction,direction,(g_hero.inv_rot_matrix));
    angle=fast_arc_tan(delta[0],delta[1]);
    sum=FastDiffRots(angle,fast_arc_tan(direction[0],direction[1]));
    horizontal=sum;
    vertical=fast_arc_tan(vec_length_xy(delta),delta[2]);
    if(g_hero.state.current==HERO_STATE_LOOK || g_hero.state.current==HERO_STATE_LOOK_WITH_WEAPON) {
        FastVecSub(cameraDelta,object+0x10,g_camera_l00_state.position);
        transform_vector(cameraDelta,cameraDelta,matrix);
        horizontal=fast_arc_tan(cameraDelta[0],cameraDelta[1]);
        vertical=fast_arc_tan(vec_length_xy(cameraDelta),cameraDelta[2]);
        sum=horizontal+vertical;
        horizontal=(horizontal > vertical ? horizontal : vertical);
    }
    if(hlimit>0.0f && hlimit<horizontal) *blocked=1;
    if(vlimit>0.0f && vlimit<vertical) *blocked=1;
    score=distance+sum*distance;
    if(moby_is_in_special_class_range(object)) score+=range*0.8f;
    return score;
}
