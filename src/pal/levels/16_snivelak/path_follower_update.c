#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"

#include "pvars/snivelak_path_follower.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

typedef struct { VecQuad position,angles,delta; } MovingPathWorkspace;
extern LevelPath *g_paths_l16[];
extern char g_str_path_missing_warning[];
extern void STUB_printf(const char *,...);

/* Moves an object along a path of points, waits, then walks back along the path in reverse (PAL: 50 Hz timings). */
void path_l16_follower_update_pal(Moby *object)
{
    MovingPathWorkspace local;
    SnivelakPathFollowerVars *state=object->pvars;
    LevelPath *path;
    char *point;
    int index;
    qcopy(&local.position,object->position);
    qcopy(&local.angles,object->rot);
    switch(object->state) {
    case 0: {
        LevelPath *initial_path;
        index=state->path;
        initial_path=(char *)g_paths_l16[index];
        qcopy(object->position,((char *)initial_path->points));
        state->path_point=0;
        state->speed*=PAL_SPEED(PER_SEC(1));
        if(index==-1) STUB_printf(g_str_path_missing_warning,object->oclass,object->uid);
        moby_set_state(object,1,-1);
        break;
    }
    case 1:
        if(object->command!=0) moby_set_state(object,2,-1);
        break;
    case 2:
        path=(char *)g_paths_l16[state->path];
        point=(char *)&path->points[state->path_point + 1];
        FastVecSub(&local.delta,point,object->position);
        vec_scale_to_length(&local.delta,&local.delta,state->speed);
        FastVecAdd(object->position,object->position,&local.delta);
        if(fast_vec_dist(object->position,(char *)&path->points[state->path_point + 1])<=state->speed*0.88f) state->path_point++;
        if(state->path_point>=path->count-1) moby_set_state(object,3,-1);
        break;
    case 3:
        if(state->wait_frames<=object->state_time) moby_set_state(object,4,-1);
        break;
    case 4:
        path=(char *)g_paths_l16[state->path];

        if(g_hero.motion.pos[2]<object->position[2]) {
            if(vec_distance_xy(object->position,g_hero.motion.pos)<3.0f && math_fabs(object->position[2]-g_hero.motion.pos[2])<2.5f) goto skip_movement;
        }
        {
            FastVecSub(&local.delta,(char *)((u8 *)path + (state->path_point) * 16),object->position);
            vec_scale_to_length(&local.delta,&local.delta,state->speed);
            FastVecAdd(object->position,object->position,&local.delta);
        }
        skip_movement:
        if(fast_vec_dist(object->position,(char *)((u8 *)path + (state->path_point) * 16))<=state->speed*0.88f) state->path_point--;
        if(state->path_point<=0) {
            object->command=0;
            moby_set_state(object,1,-1);
        }
        break;
    }
    ((s16)object->state_time)++;
    FastVecSub(&local.delta,object->position,&local.position);
    moby_ride_from_poses(&state->ride,&local.delta,&local.angles,object->rot);
}
