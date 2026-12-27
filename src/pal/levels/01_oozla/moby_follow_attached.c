#include "common.h"
#include "structs/path.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/moby.h"
#include "game/audio.h"
#include "vector_math.h"
#include "moby_classes.h"
#include "globals/moby_entry.h"

#include "pvars/muckdweller.h"
#include "structs/moby.h"
extern MobyEntry *g_moby_pool_start_l01 __attribute__((sda));
extern LevelPath *g_paths_l01[] NOT_SDA;

/* Pulls an object toward the platform or rider object its state points at, easing it each frame (PAL copy). */
void moby_follow_attached_pal(void *moby_arg, void *fallback) {
    f32 pos[4] __attribute__((aligned(16)));
    f32 delta[4] __attribute__((aligned(16)));
    f32 matrix[16] __attribute__((aligned(16)));
    Moby *obj = moby_arg;
    MuckdwellerVars *state = obj->pvars;
    Moby *target;
    LevelPath *path;
    s32 index = state->group_index;
    if (index != -1) {
        target = &g_moby_pool_start_l01[index];
        if (!target) return;
        if (target->oclass == MOBY_CLASS_WATER_SURFACE) {
            if (vec_distance_xy(obj->position,target->position)>1.0f) {
                FastVecSub(delta,obj->position,target->position);
                vec_scale_to_length(delta,delta,1.0f);
                FastVecAdd(pos,target->position,delta);
            } else qcopy(pos,obj->position);
            if (pos[2] < target->position[2]+0.01f)
                pos[2] = target->position[2]+0.011f;
        } else if (target->oclass == MOBY_CLASS_OOZLA_TILTING_LIFT) {
            matrix_from_basis_rows(matrix,target->rot_rows);
            FastVecSub(delta,obj->position,target->position);
            transform_vector(delta,delta,matrix);
            if (delta[0]>2.0f) delta[0]=2.0f;
            else if (delta[0]<-2.0f) delta[0]=-2.0f;
            if (delta[1]>5.0f) delta[1]=5.0f;
            else if(delta[1]<-5.0f) delta[1]=-5.0f;
            if (delta[2]<0.01f) delta[2]=0.01f;
            matrix_mul_vec3(delta,delta,target->rot_rows);
            FastVecAdd(pos,target->position,delta);
        } else qcopy(pos,obj->position);
        FastVecSub(delta,pos,obj->position);
        clamp_vector_length(delta,delta,0.120000005f);
        FastVecAdd(obj->position,obj->position,delta);
        if (obj->position[2]<pos[2]) obj->position[2]=pos[2]+0.001f;
    } else {
        s32 pathIndex=state->move.area_path;
        if(pathIndex!=-1) {
            path=(unsigned char *)g_paths_l01[pathIndex];
            if(path && !point_in_path_xy(obj->position,path->points,path->count)) qcopy(obj->position,fallback);
        }
        {
            Moby *other = state->move.ground_moby;
            if (other && (other->oclass == MOBY_CLASS_WATER_SURFACE ||
                          other->oclass == MOBY_CLASS_OOZLA_TILTING_LIFT))
                state->group_index = (MobyEntry *)other - g_moby_pool_start_l01;
        }
    }
}
