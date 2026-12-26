/* Creates an owned effect with a scaled lifetime and an orientation from its velocity. */
#include "common.h"
#include "structs/moby.h"
#define FIELD_F32(p,o) (*(float *)((char *)(p)+(o)))
#define FIELD_S32(p,o) (*(int *)((char *)(p)+(o)))
#define FIELD_S16(p,o) (*(short *)((char *)(p)+(o)))
#define FIELD_U8(p,o) (*(unsigned char *)((char *)(p)+(o)))
extern void gravity_get_up_direction(void *,void *,int);
extern void vec_scale_to_length(void *,void *,float);
extern unsigned char g_seeker_weapon_index;
typedef struct { char pad[0x50]; float speed; char tail[0x8C]; } EffectTiming;
extern EffectTiming g_weapon_l00_table[];
extern int FloatToInt(float);
extern int math_random_int_below(int);
extern void get_moby_color(void *,int *,int *,int *);
extern void FastVecCross(void *,void *,void *);
extern void anim_start_immediate(void *,int,int);
extern int part_alloc_effect_slot(void *,float,float,float,int);
/* Spawns a seeker projectile (moby class 0xD01) at `position` flying with `velocity`, with a
   lifetime set by how long the seeker weapon's speed takes to cover 40 units. The fourth
   argument, kept at pvars+0x74, is a target it takes on 5 frames later. Returns the moby, or 0
   if none could be created. */
char *effect_spawn_owned_moby(void *position,void *velocity,void *unused,void *preset_target)
{
 float view_direction[4];
 int r,g,b;
 Moby *moby=CreateMoby(0xD01 /* moby class 3329 */);
 char *vars;
 float flight_frames, inverse, speed_per_frame;
 int lifetime_ticks;
 if(moby) {
 FIELD_U8(moby,0x30)=255; FIELD_S16(moby,0x32)=255; FIELD_U8(moby,0x31)=1; FIELD_U8(moby,0x20)=0;
 vars=moby->pvars;
 speed_per_frame=((EffectTiming *)((char *)g_weapon_l00_table+g_seeker_weapon_index*sizeof(EffectTiming)))->speed*(1.0f/60.0f);
 flight_frames=40.0f/speed_per_frame;
 lifetime_ticks=FloatToInt(flight_frames);
 inverse=1.0f/flight_frames;
 FIELD_S32(vars,0x74)=(int)preset_target; FIELD_S32(vars,0x14)=0;FIELD_S32(vars,0x30)=0; FIELD_S32(vars,0x24)=0;FIELD_S32(vars,0x28)=0;FIELD_S32(vars,0x2C)=0;
 FIELD_S32(vars,0x78)=5; FIELD_F32(vars,0x20)=3.141592741f;FIELD_S16(vars,0x18)=lifetime_ticks;FIELD_F32(vars,0x34)=inverse;
 FIELD_S16(vars,0x1A)=math_random_int_below(255);
 FIELD_S32(vars,0x3C)=0;FIELD_S32(vars,0x1C)=0;FIELD_S32(vars,0x7C)=0;FIELD_S32(vars,0x58)=0;FIELD_F32(vars,0x50)=0.5f;FIELD_S32(vars,0x5C)=-1;
 get_moby_color(moby,&r,&g,&b);
 FIELD_S32(vars,0x38)=(b<<16)|(g<<8)|r;
 FIELD_F32(moby,0x2C)*=1.5f;
 qcopy(moby->position,position);
 qcopy(vars,velocity);
 FIELD_S16(moby,0x34)|=0x100;
 gravity_get_up_direction(moby->position,view_direction,1);
 vec_scale_to_length(moby->rot_rows,vars,1.0f);
 FastVecCross(moby->rot_rows[1],moby->rot_rows,view_direction);
 vec_scale_to_length(moby->rot_rows[1],moby->rot_rows[1],1.0f);
 FastVecCross(moby->rot_rows[2],moby->rot_rows[1],moby->rot_rows);
 anim_start_immediate(moby,2,0);
 FIELD_S32(vars,0x70)=part_alloc_effect_slot(moby,1.0f,1.0f,1.0f,0);
 }
 return moby;
}
