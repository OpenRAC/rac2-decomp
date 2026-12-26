#include "common.h"
#include "structs/moby.h"
typedef int HeroQ __attribute__((mode(TI)));
typedef union { unsigned char b[0x2600]; signed char c[0x2600]; short h[0x1300]; unsigned short uh[0x1300]; int i[0x980]; unsigned int u[0x980]; float f[0x980]; char *ptr[0x980]; HeroQ q[0x260]; } Hero;
extern unsigned char g_hero_state[];
#define H ((Hero *)D_00189E20)
typedef int Vector128 __attribute__((mode(TI)));
typedef struct { Vector128 position,angles,delta,step; } RotatingMoverWorkspace;
extern char *g_moby_instance_table MACRO_ADDR;
extern char g_sound_state[];
extern float fast_subtract_rotations(float,float);
extern float FastAddRotations(float,float);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern int PlayMobySound(int,int,char *);
extern void FastVecSub(void *,void *,void *);
extern void mat_combine_and_store(void *,void *,void *,void *);
/* Moves and turns a platform when its switch is on, and carries a linked object along with it. */
void rotating_platform_update(Moby *object)
{
    RotatingMoverWorkspace local;
    char *state=object->pvars;
    char *target;
    char *sound;
    qcopy(&local.position,object->position);
    qcopy(&local.angles,object->rot);
    if(object->state==0) {
        object->update_dist=0xff;
        object->state=1;
        *(int *)(state+0x70)=-1;
        if(object->oclass==0x10fc) {
            object->collision=0;
            object->flags=(object->flags|0x41)&0xefff;
        }
    }
    if(object->state==1 && *(unsigned char *)(g_moby_instance_table+(*(int *)(state+0x6c)<<8)+0x20)==2) object->state=2;
    if(object->state==2) {
        if(*(int *)(state+0x68)==0) {
            if(object->oclass==0x10fe) {
                object->rot[2]=fast_subtract_rotations(object->rot[2],0.0045378562063f);
                vec_scale_to_length(&local.step,object->rot_rows,0.05333333835f);
                FastVecAdd(object->position,&local.step,object->position);
            }
            if(object->oclass==0x10fd) {
                object->rot[2]=fast_subtract_rotations(object->rot[2],0.00450294977f);
                vec_scale_to_length(&local.step,object->rot_rows,0.03333333507f);
                FastVecAdd(object->position,&local.step,object->position);
            }
            if(object->oclass==0x10fc) {
                object->rot[2]=fast_subtract_rotations(object->rot[2],0.0045378562063f);
                vec_scale_to_length(&local.step,object->rot_rows,0.04333333299f);
                FastVecAdd(object->position,&local.step,object->position);
                FastVecAdd(g_moby_instance_table+*(int *)(state+0x6c)*0x100+0x10,&local.step,g_moby_instance_table+*(int *)(state+0x6c)*0x100+0x10);
                sound=g_sound_state+0x70**(int *)(state+0x70);
                if((*(char **)(sound+0x88))!=object || (*(unsigned char *)(sound+0x74))==0) *(int *)(state+0x70)=PlayMobySound(0,4,object);
            }
        } else {
            if(object->oclass==0x10fe) {
                object->rot[2]=FastAddRotations(object->rot[2],0.0045378562063f);
                vec_scale_to_length(&local.step,object->rot_rows,-1.0f);
                vec_scale_to_length(&local.step,&local.step,0.05333333835f);
                FastVecAdd(object->position,&local.step,object->position);
            }
            if(object->oclass==0x10fd) {
                object->rot[2]=FastAddRotations(object->rot[2],0.0045378562063f);
                vec_scale_to_length(&local.step,object->rot_rows,-1.0f);
                vec_scale_to_length(&local.step,&local.step,0.03333333507f);
                FastVecAdd(object->position,&local.step,object->position);
            }
            if(object->oclass==0x10fc) {
                object->rot[2]=FastAddRotations(object->rot[2],0.0045378562063f);
                vec_scale_to_length(&local.step,object->rot_rows,-1.0f);
                vec_scale_to_length(&local.step,&local.step,0.04333333299f);
                FastVecAdd(object->position,&local.step,object->position);
                FastVecAdd(g_moby_instance_table+*(int *)(state+0x6c)*0x100+0x10,&local.step,g_moby_instance_table+*(int *)(state+0x6c)*0x100+0x10);
            }
        }
    }
    FastVecSub(&local.delta,object->position,&local.position);
    mat_combine_and_store(state+0x20,&local.delta,&local.angles,object->rot);
}
