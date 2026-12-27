#include "common.h"
#include "pal_frames.h"
#include "structs/particle.h"
#include "game/math.h"
#include "globals/part_tex_by_type.h"

/* part_emit_shot_trail_pal, the PAL copy of part_emit_shot_trail: emits randomized particles along the motion from the previous position. */
#include "pvars/homing_shot2.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern void FastVecSub(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
/* The EE assigns integer and floating-point arguments to independent register banks. */
extern void FastVecScale(float,void *,void *);
extern void FastVecAdd(void *,void *,void *);
extern float math_random_signed_float_range(float,float);
extern float math_random_float_range(float,float);
extern int math_random_int_range(int,int);
extern float IntToFloat(int);
extern int FloatToInt(float);
extern PartTexByType g_particle_texture_table_l00;
extern char *part_spawn_cloud_pal(void *,void *,int,int,int,int,float,float,float,float,float);
/* Emits randomized smoke particles along the moby's motion since its previous position (PAL: lifetimes at 50 Hz). */
void part_emit_shot_trail_pal(Moby *moby,void *previous_position)
{
 float start_position[4],velocity[4],position[4],step[4];
 float scale, size_step, spacing;
 float *start=start_position;
 float *point;
 float *velocity_in;
 float *cursor;
 int clouds_left,spin_speed,life,flags,color;
 Particle *particle;
 vec_copy(start, previous_position);
 scale=((HomingShot2Vars *)moby->pvars)->trail_length;
 clouds_left=FloatToInt(scale*10.0f);
 point=position;
 qcopy(point,start);
 FastVecSub(step,moby->position,start_position);
 spacing=IntToFloat(clouds_left);
 spacing=scale/spacing;
 vec_scale_to_length(step,step,spacing);
 if(clouds_left>0) do {
 spin_speed=FloatToInt(math_random_signed_float_range(1.0f,3.0f));
 FastVecScale(-(math_random_float_range(0.2f,1.0f)*0.020000001f),velocity,g_hero.gravity_dir);
 life=math_random_int_range(30,45);
 size_step=math_random_float_range(200.0f,1000.0f);
 if(rand()&2) {flags=32;color=0x404040;size_step+=size_step;}
 else {flags=64;color=0x7F7F7F;}
 velocity_in=velocity;
 cursor=position;
 particle=part_spawn_cloud_pal(cursor,velocity_in,PAL_FRAMES(life),flags,color,spin_speed,21000.0f,size_step,1.0f,0,0);
 FastVecAdd(cursor,cursor,step);
 if(particle) {particle->texture=g_particle_texture_table_l00.texture[0];particle->blend=flags==64?PARTICLE_ADDS:PARTICLE_BLENDS;}
 clouds_left--;
 } while(clouds_left);
}
