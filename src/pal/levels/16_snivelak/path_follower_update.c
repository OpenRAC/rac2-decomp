#include "include_asm.h"

#include "common.h"
#include "pvars/snivelak_path_follower.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

typedef struct { VecQuad position,angles,delta; } MovingPathWorkspace;
extern char *g_path_l16_table[];
extern char g_str_path_missing_warning[];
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
    SnivelakPathFollowerVars *state=object->pvars;
    char *path,*point;
    int index;
    qcopy(&local.position,object->position);
    qcopy(&local.angles,object->rot);
    switch(object->state) {
    case 0: {
        char *initial_path;
        index=state->path;
        initial_path=g_path_l16_table[index];
        qcopy(object->position,(initial_path+0x10));
        state->path_point=0;
        state->speed*=0.020000001f;
        if(index==-1) STUB_printf(g_str_path_missing_warning,object->oclass,object->uid);
        moby_set_state((unsigned char *)object,1,-1);
        break;
    }
    case 1:
        if(object->command!=0) moby_set_state((unsigned char *)object,2,-1);
        break;
    case 2:
        path=g_path_l16_table[state->path];
        point=path+0x20+state->path_point*0x10;
        FastVecSub(&local.delta,point,object->position);
        vec_scale_to_length(&local.delta,&local.delta,state->speed);
        FastVecAdd(object->position,object->position,&local.delta);
        if(fast_vec_dist(object->position,path+0x20+state->path_point*0x10)<=state->speed*0.88f) (state->path_point)++;
        if(state->path_point>=*(int *)path-1) moby_set_state((unsigned char *)object,3,-1);
        break;
    case 3:
        if(state->wait_frames<=object->state_time) moby_set_state((unsigned char *)object,4,-1);
        break;
    case 4:
        path=g_path_l16_table[state->path];

        if(g_hero.motion.pos[2]<object->position[2]) {
            if(vec_distance_xy(object->position,&g_hero.motion)<3.0f && math_fabs(object->position[2]-g_hero.motion.pos[2])<2.5f) goto skip_movement;
        }
        {
            FastVecSub(&local.delta,path+state->path_point*0x10,object->position);
            vec_scale_to_length(&local.delta,&local.delta,state->speed);
            FastVecAdd(object->position,object->position,&local.delta);
        }
        skip_movement:
        if(fast_vec_dist(object->position,path+state->path_point*0x10)<=state->speed*0.88f) (state->path_point)--;
        if(state->path_point<=0) {
            object->command=0;
            moby_set_state((unsigned char *)object,1,-1);
        }
        break;
    }
    ((s16)object->state_time)++;
    FastVecSub(&local.delta,object->position,&local.position);
    mat_combine_and_store(&state->ride,&local.delta,&local.angles,object->rot);
}
