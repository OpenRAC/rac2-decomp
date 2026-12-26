#include "common.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/moby.h"
#include "game/audio.h"
#include "vector_math.h"

#include "pvars/muckdweller.h"
#include "structs/moby.h"
typedef struct { u8 data[256]; } AttachObject;
extern AttachObject *g_moby_l01_table __attribute__((sda));
extern u8 *g_path_l01_table[] NOT_SDA;
extern s32 coll_sweep_from_object(void *, void *, f32, s32, f32, f32, s32, s32, s32);
extern s32 coll_cast_object_line(void *, void *, void *, f32, s32, f32, s32, s32, s32);
extern s32 func_001163B0(void);
extern void moby_follow_attached(void *, void *);
extern f32 func_310648();
extern f32 func_310580(f32 x, f32 y);
extern s32 func_310528(s32 a, s32 b);
extern f32 func_2E3A48(f32 x);
extern f32 func_2E3A60(f32 x);
extern s32 coll_process_hit(f32 radius, void *pos, s32 flag, void *obj, s32 arg);
extern u32 g_contact_moby_list[];
extern s32 g_current_map_index[] __attribute__((sda));
extern u8 g_moby_nibble_table[];
extern u8 *g_camera_path_configs __attribute__((sda));
extern s32 cam_is_hero_in_trigger(void *);

/* Pulls an object toward the platform or rider object its state points at, easing it each frame (PAL copy). */
void moby_follow_attached_pal(void *arg, void *fallback) {
    f32 pos[4] __attribute__((aligned(16)));
    f32 delta[4] __attribute__((aligned(16)));
    f32 matrix[16] __attribute__((aligned(16)));
    Moby *obj = arg;
    MuckdwellerVars *state = obj->pvars;
    Moby *target;
    u8 *path;
    s32 index = state->group_index;
    if (index != -1) {
        target = (u8 *)&g_moby_l01_table[index];
        if (!target) return;
        if (target->oclass == 0xA56) {
            if (vec_distance_xy(obj->position,target->position)>1.0f) {
                FastVecSub(delta,obj->position,target->position);
                vec_scale_to_length(delta,delta,1.0f);
                FastVecAdd(pos,target->position,delta);
            } else qcopy(pos,obj->position);
            if (pos[2] < target->position[2]+0.01f)
                pos[2] = target->position[2]+0.011f;
        } else if (target->oclass == 0xA53) {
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
        s32 path_index=state->move.area_path;
        if(path_index!=-1) {
            path=g_path_l01_table[path_index];
            if(path && !point_in_path_xy(obj->position,path+0x10,*(s32 *)path)) qcopy(obj->position,fallback);
        }
        {
            Moby *other = (u8 *)state->move.ground_moby;
            if (other && (other->oclass == 0xA56 ||
                          other->oclass == 0xA53))
                state->group_index = (AttachObject *)other - g_moby_l01_table;
        }
    }
}


