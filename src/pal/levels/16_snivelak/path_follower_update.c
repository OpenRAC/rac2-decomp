#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
typedef int Vector128 __attribute__((mode(TI)));
typedef struct { Vector128 position,angles,delta; } MovingPathWorkspace;
extern char *g_path_l16_table[];
extern char g_str_path_missing_warning[];
extern float g_hero_state[];
extern void STUB_printf(const char *,...);
extern void moby_set_state(unsigned char *,int,int);
extern void FastVecSub(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern float fast_vec_dist(void *,void *);
extern float vec_distance_xy(void *,void *);
extern float math_fabs(float);
extern void mat_combine_and_store(void *,void *,void *,void *);

/* Moves an object along a path of points, waits, then walks back along the path in reverse (PAL: 50 Hz timings). */
void path_l16_follower_update_pal(Moby *object)
{
    MovingPathWorkspace local;
    char *state=object->pvars;
    char *path,*point;
    int index;
    qcopy(&local.position,object->position);
    qcopy(&local.angles,object->rot);
    switch(object->state) {
    case 0: {
        char *initial_path;
        index=*(int *)(state+0x60);
        initial_path=g_path_l16_table[index];
        qcopy(object->position,(initial_path+0x10));
        *(int *)(state+0x6c)=0;
        *(float *)(state+0x68)*=0.020000001f;
        if(index==-1) STUB_printf(g_str_path_missing_warning,object->oclass,object->uid);
        moby_set_state((unsigned char *)object,1,-1);
        break;
    }
    case 1:
        if(object->unk_BC!=0) moby_set_state((unsigned char *)object,2,-1);
        break;
    case 2:
        path=g_path_l16_table[*(int *)(state+0x60)];
        point=path+0x20+*(int *)(state+0x6c)*0x10;
        FastVecSub(&local.delta,point,object->position);
        vec_scale_to_length(&local.delta,&local.delta,*(float *)(state+0x68));
        FastVecAdd(object->position,object->position,&local.delta);
        if(fast_vec_dist(object->position,path+0x20+*(int *)(state+0x6c)*0x10)<=*(float *)(state+0x68)*0.88f) (*(int *)(state+0x6c))++;
        if(*(int *)(state+0x6c)>=*(int *)path-1) moby_set_state((unsigned char *)object,3,-1);
        break;
    case 3:
        if(*(int *)(state+0x64)<=object->state_time) moby_set_state((unsigned char *)object,4,-1);
        break;
    case 4:
        path=g_path_l16_table[*(int *)(state+0x60)];

        if(g_hero_state[34]<object->position[2]) {
            if(vec_distance_xy(object->position,g_hero_state+32)<3.0f && math_fabs(object->position[2]-g_hero_state[34])<2.5f) goto skip_movement;
        }
        {
            FastVecSub(&local.delta,path+*(int *)(state+0x6c)*0x10,object->position);
            vec_scale_to_length(&local.delta,&local.delta,*(float *)(state+0x68));
            FastVecAdd(object->position,object->position,&local.delta);
        }
        skip_movement:
        if(fast_vec_dist(object->position,path+*(int *)(state+0x6c)*0x10)<=*(float *)(state+0x68)*0.88f) (*(int *)(state+0x6c))--;
        if(*(int *)(state+0x6c)<=0) {
            object->unk_BC=0;
            moby_set_state((unsigned char *)object,1,-1);
        }
        break;
    }
    ((s16)object->state_time)++;
    FastVecSub(&local.delta,object->position,&local.position);
    mat_combine_and_store(state+0x20,&local.delta,&local.angles,object->rot);
}
