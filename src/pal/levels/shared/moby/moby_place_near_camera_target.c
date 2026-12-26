#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
typedef int Quadword __attribute__((mode(TI)));
typedef union { Quadword bits; float f[4]; } Vector4;
#define FIELD(type,p,off) (*(type *)((char *)(p)+(off)))
extern void FastVecSub(void *,void *,void *);
extern void FastVecAdd(void *,void *,void *);
extern void FastVecScale(void *,void *,float);
extern float FastVecDot(void *,void *);
extern float FastVecLength(void *);
extern float math_fabs(float);
extern float FastDiffRots(float,float);
typedef struct { unsigned char prefix[0x158];float heading;unsigned char gap15C[0x34];char *target; } CameraTargetView;
extern CameraTargetView g_camera_target_view;

/* Places the object at the camera target's position, pushed to the hero's side axis when the hero is
   moving toward it, or to a far default when there is no target. */
void moby_place_near_camera_target_pal(char *object)
{
    Vector4 difference, projected;
    float amount;
    if (g_camera_target_view.target) {
        FIELD(Quadword,object,0x10)=FIELD(Quadword,g_camera_target_view.target,0x30);
        FastVecSub(&difference,object+0x10,(Vector4 *)g_hero.motion.pos);
        amount=FastVecDot(&difference,g_hero.moby->rot_rows[2]);
        FastVecScale(&projected,g_hero.moby->rot_rows[2],amount);
        FastVecSub(&difference,&difference,&projected);
        if (math_fabs(amount)<2.5f) {
            if (FastVecLength(&difference)<0.1f ||
                FastDiffRots(g_hero.motion.rot[2],g_camera_target_view.heading)<2.3561947f ||
                g_hero.motion.flat_speed<0.002f) {
                FIELD(float,object,0x10)=FIELD(float,object,0x14)=FIELD(float,object,0x18)=15;
            }
            else {
                amount=FastVecDot(object+0x10,g_hero.moby->rot_rows[2]);
                FastVecScale(&projected,g_hero.moby->rot_rows[2],amount);
                FastVecSub(&difference,object+0x10,&projected);
                amount=FastVecDot((Vector4 *)g_hero.motion.pos,g_hero.moby->rot_rows[2]);
                FastVecScale(&projected,g_hero.moby->rot_rows[2],amount);
                FastVecAdd(object+0x10,&difference,&projected);
            }
        }
    } else {
        FIELD(float,object,0x10)=FIELD(float,object,0x14)=FIELD(float,object,0x18)=5;
    }
}
