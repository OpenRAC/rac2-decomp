/* func_US2_L00_003AB8F8, the USA v2.00 copy of func_L00_003AA4C8: the 5 stored at 0x78 becomes a fifth argument, which its caller passes as 5. */
#include "common.h"
#include "pvars/homing_projectile1497.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
extern void gravity_get_up_direction(void *,void *,int);
extern void vec_scale_to_length(void *,void *,float);
extern unsigned char g_seeker_weapon_index;
extern WeaponRow g_weapon_l00_table[];
extern int FloatToInt(float);
extern int math_random_int_below(int);
extern void get_moby_color(void *,int *,int *,int *);
extern void FastVecCross(void *,void *,void *);
extern void anim_start_immediate(void *,int,int);
extern int part_alloc_effect_slot(void *,float,float,float,int);
/* Creates the owned seeker effect moby (class 0xD01) at a position with a velocity, timed from the weapon table (US2: the mode is a fifth argument). */
char *effect_spawn_owned_moby_us2(void *position,void *velocity,void *unused,void *owner,int mode)
{
 float axis[4];
 int red,green,blue;
 Moby *effect=CreateMoby(0xD01);
 HomingProjectile1497Vars *vars;
 float duration, inverse, denominator;
 int ticks;
 if(effect) {
 effect->update_dist=255; effect->draw_dist=255; effect->in_view=1; effect->state=0;
 vars=effect->pvars;
 denominator=(&g_weapon_l00_table[g_seeker_weapon_index])->shot_speed*(1.0f/60.0f);
 duration=40.0f/denominator;
 ticks=FloatToInt(duration);
 inverse=1.0f/duration;
 *(int *)&vars->preset_target=(int)owner; *(int *)&vars->target=0;vars->turn_speed=0; *(int *)&vars->swirl_x=0;vars->swirl_y=0;vars->swirl_z=0;
 vars->mode=mode; vars->swirl_phase=3.141592741f;vars->lifetime_ticks=ticks;vars->life_step=inverse;
 vars->random_seed=math_random_int_below(255);
 vars->trail_frames=0;vars->is_dying=0;*(int *)&vars->side_offset=0;vars->side_speed=0;vars->glow=0.5f;vars->sound=-1;
 get_moby_color(effect,&red,&green,&blue);
 vars->trail_color=(blue<<16)|(green<<8)|red;
 effect->scale*=1.5f;
 qcopy(effect->position,position);
 qcopy(vars,velocity);
 effect->flags|=0x100;
 gravity_get_up_direction(effect->position,axis,1);
 vec_scale_to_length(effect->rot_rows,vars,1.0f);
 FastVecCross(effect->rot_rows[1],effect->rot_rows,axis);
 vec_scale_to_length(effect->rot_rows[1],effect->rot_rows[1],1.0f);
 FastVecCross(effect->rot_rows[2],effect->rot_rows[1],effect->rot_rows);
 anim_start_immediate(effect,2,0);
 vars->effect_slot=part_alloc_effect_slot(effect,1.0f,1.0f,1.0f,0);
 }
 return effect;
}
