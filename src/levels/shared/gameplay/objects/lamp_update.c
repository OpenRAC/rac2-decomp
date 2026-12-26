#include "common.h"
#include "pvars/lamp.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern void FastVecScale(void *,void *,float);
extern void DeleteMoby(void *);
extern unsigned char g_camera_target_view[];
extern char *part_spawn_object_following_effect(void *,void *,unsigned int,int,int,int,int,int,float,float);
extern void moby_set_state(unsigned char *,int,int);
extern void *moby_get_hit(void *,unsigned int,int);
extern void part_explode_object_into_pieces(void *,void *,void *,void *,int,int,int,int,int,unsigned char,int);
extern void vec_local_offset_to_world(char *,char *,float,float,float);
extern void part_l00_spawn_spark_burst(void *,void *,void *,int,int,float,float,float,float,float);
/* Two complete vectors supply the lower and upper component ranges. */
extern Vec4 g_lamp_piece_vectors[2] __attribute__((sda));
extern float g_lamp_piece_params_b[2] __attribute__((sda));
extern float g_lamp_piece_params_c[2] __attribute__((sda));
extern int g_lamp_piece_color __attribute__((sda));
/* Updates a Lamp: when it breaks it throws out a burst of sparks and then removes itself. */
void lamp_update(Moby *object)
{
    Vec4 velocity,zero,acceleration;
    LampVars *work=(*(int * *)((char *)(object)+0x68));
    velocity.q=0; velocity.f[2]=-23;
    switch(object->state) {
    case 0:
        FastVecScale(&velocity,&velocity,(*(float *)((char *)(object)+0x2C)));
        part_spawn_object_following_effect(&velocity,object,0x32608080,-1,1,-1,0,96,(*(float *)((char *)(object)+0x2C))*5250000,(*(float *)((char *)(object)+0x2C))*15);
        moby_set_state(object,1,-1); break;
    case 1:
        if(moby_get_hit(object,0x4010000,0) && !work->unk_00)moby_set_state(object,2,-1);
        object->hit_slot=MOBY_NO_HIT; break;
    case 2:
        part_explode_object_into_pieces(object,g_lamp_piece_vectors,g_lamp_piece_params_b,g_lamp_piece_params_c,65535,0,g_lamp_piece_color,0,65535,255,0);
        zero.q=0; vec_local_offset_to_world((char *)object,(char *)&zero,velocity.f[0],velocity.f[1],velocity.f[2]);
        acceleration.q=0; acceleration.f[2]=-0.083333336f;
        part_l00_spawn_spark_burst(object,&velocity,&acceleration,40,0,(*(float *)((char *)(object)+0x2C))+(*(float *)((char *)(object)+0x2C)),0.20000002f,1,5,1);
        DeleteMoby(object); break;
    }
}
