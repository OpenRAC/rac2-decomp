#include "common.h"
#include "game/moby.h"
#include "game/audio.h"
#include "vector_math.h"

#include "structs/moby.h"
extern int g_last_explode_frame __attribute__((sda));
extern int g_level_frame_count_l00;
extern int g_explode_piece_counter;
extern int g_explode_piece_counter_any __attribute__((sda));
extern void part_spawn_scaled_bolts_pal(void *,int,float);
extern Moby *cam_moby_create_pal(void *,int,int,int,void *,void *,void *,int,float,float);
extern void STUB_printf(void *);
extern char g_str_explode_debug[];

/* Breaks an object into flying pieces, one per animation entry, with random speed and lifetime (PAL). */
void part_explode_object_into_pieces_pal(Moby *moby,float *range,float *spin_range,float *life_range,int kinds,int sound,int skip,int flags,int mask,unsigned char alpha,void *callback)
{
    float velocity[4], life, spin;
    int part_flags,part_count,i;
    Moby *particle;
    if(g_last_explode_frame != g_level_frame_count_l00) {
        g_last_explode_frame=g_level_frame_count_l00;
        g_explode_piece_counter=0;
    }
    g_explode_piece_counter_any=g_explode_piece_counter+1;
    if(!moby) return;
    moby->parts_left=0;
    moby->collision=0;
    if((flags ^ 1)&1) part_spawn_scaled_bolts_pal(moby,1,0.0f);
    if(flags&16) part_spawn_scaled_bolts_pal(moby,9,0.0f);
    else if(flags&32) part_spawn_scaled_bolts_pal(moby,2,0.0f);
    moby_get_anim_entry_count(moby,&part_flags,&part_count);
    if(sound!=-1) PlayMobySound(sound,0,moby);
    for(i=0;i<part_count;++i) {
        if(skip==i || (((mask>>i)^1)&1)) continue;
        life=math_random_float_range(life_range[0],life_range[1]);
        spin=math_random_float_range(spin_range[0],spin_range[1]);
        if(flags&2) velocity[0]=math_random_signed_float_range(range[0],range[4])*0.020000001f;
        else velocity[0]=math_random_float_range(range[0],range[4])*0.020000001f;
        if(flags&4) velocity[1]=math_random_signed_float_range(range[1],range[5])*0.020000001f;
        else velocity[1]=math_random_float_range(range[1],range[5])*0.020000001f;
        velocity[2]=math_random_float_range(range[2],range[6])*0.020000001f;
        if(!(flags&8)) matrix_mul_vec3(velocity,velocity,moby->rot_rows);
        if((kinds>>i)&1)
            particle=cam_moby_create_pal(moby,2,moby->oclass,i,moby->position,moby->rot,velocity,alpha,spin,life);
        else particle=cam_moby_create_pal(moby,1,moby->oclass,i,moby->position,moby->rot,velocity,alpha,spin,life);
        if(particle) { if(callback) particle->update=callback; }
        else STUB_printf(g_str_explode_debug);
    }
}
