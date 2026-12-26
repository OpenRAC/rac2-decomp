#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern int g_last_explode_frame __attribute__((sda));
extern int g_frame_l00_counter;
extern int g_explode_piece_counter;
extern int ref_L00_0032A258_00 __attribute__((sda));
extern void part_spawn_scaled_bolts_pal(void *,int,float);
extern void moby_get_anim_entry_count(void *,int *,int *);
extern int PlayMobySound(int,int,void *);
extern float math_random_float_range(float,float);
extern float math_random_signed_float_range(float,float);
extern void matrix_mul_vec3(void *,void *,void *);
extern void *cam_moby_create_pal(void *,int,int,int,void *,void *,void *,int,float,float);
extern void STUB_printf(void *);
extern char g_str_explode_debug[];

/* Breaks an object into flying pieces, one per animation entry, with random speed and lifetime (PAL). */
void part_explode_object_into_pieces_pal(Moby *object,float *range,float *scale,float *lifetime,int kinds,int sound,int skip,int flags,int mask,unsigned char alpha,void *callback)
{
    float velocity[4], life, size;
    int first,count,i;
    unsigned char *particle;
    if(g_last_explode_frame != g_frame_l00_counter) {
        g_last_explode_frame=g_frame_l00_counter;
        g_explode_piece_counter=0;
    }
    ref_L00_0032A258_00=g_explode_piece_counter+1;
    if(!object) return;
    object->parts_left=0;
    object->collision=0;
    if((flags ^ 1)&1) part_spawn_scaled_bolts_pal(object,1,0.0f);
    if(flags&16) part_spawn_scaled_bolts_pal(object,9,0.0f);
    else if(flags&32) part_spawn_scaled_bolts_pal(object,2,0.0f);
    moby_get_anim_entry_count(object,&first,&count);
    if(sound!=-1) PlayMobySound(sound,0,object);
    for(i=0;i<count;++i) {
        if(skip==i || (((mask>>i)^1)&1)) continue;
        life=math_random_float_range(lifetime[0],lifetime[1]);
        size=math_random_float_range(scale[0],scale[1]);
        if(flags&2) velocity[0]=math_random_signed_float_range(range[0],range[4])*0.020000001f;
        else velocity[0]=math_random_float_range(range[0],range[4])*0.020000001f;
        if(flags&4) velocity[1]=math_random_signed_float_range(range[1],range[5])*0.020000001f;
        else velocity[1]=math_random_float_range(range[1],range[5])*0.020000001f;
        velocity[2]=math_random_float_range(range[2],range[6])*0.020000001f;
        if(!(flags&8)) matrix_mul_vec3(velocity,velocity,object->rot_rows);
        if((kinds>>i)&1)
            particle=cam_moby_create_pal(object,2,object->oclass,i,object->position,object->rot,velocity,alpha,size,life);
        else particle=cam_moby_create_pal(object,1,object->oclass,i,object->position,object->rot,velocity,alpha,size,life);
        if(particle) { if(callback) *(void **)(particle+0x64)=callback; }
        else STUB_printf(g_str_explode_debug);
    }
}
