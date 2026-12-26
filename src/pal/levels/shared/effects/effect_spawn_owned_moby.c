#include "include_asm.h"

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

/* Spawns a seeker effect moby that flies along the given direction, with a lifetime from the weapon speed and a light slot. */
char *effect_spawn_owned_moby_pal(void *position,void *velocity,void *unused,void *owner)
{
 float axis[4];
 int red,green,blue;
 Moby *moby=CreateMoby(0xD01);
 HomingProjectile1497Vars *vars;
 float duration, inverse, denominator;
 int ticks;
 if(moby) {
 moby->update_dist=255; moby->draw_dist=255; moby->in_view=1; moby->state=0;
 vars=moby->pvars;
 denominator=(&g_weapon_l00_table[g_seeker_weapon_index])->shot_speed*(0.020000001f);
 duration=40.0f/denominator;
 ticks=FloatToInt(duration);
 inverse=1.0f/duration;
 *(int *)&vars->preset_target=(int)owner; *(int *)&vars->target=0;vars->turn_speed=0; *(int *)&vars->swirl_x=0;vars->swirl_y=0;vars->swirl_z=0;
 vars->mode=4; vars->swirl_phase=3.141592741f;vars->lifetime_ticks=ticks;vars->life_step=inverse;
 vars->random_seed=math_random_int_below(255);
 vars->trail_frames=0;vars->is_dying=0;*(int *)&vars->side_offset=0;vars->side_speed=0;vars->glow=0.5f;vars->sound=-1;
 get_moby_color(moby,&red,&green,&blue);
 vars->trail_color=(blue<<16)|(green<<8)|red;
 moby->scale*=1.5f;
 qcopy(moby->position,position);
 qcopy(vars,velocity);
 moby->flags|=0x100;
 gravity_get_up_direction(moby->position,axis,1);
 vec_scale_to_length(moby->rot_rows,vars,1.0f);
 FastVecCross(moby->rot_rows[1],moby->rot_rows,axis);
 vec_scale_to_length(moby->rot_rows[1],moby->rot_rows[1],1.0f);
 FastVecCross(moby->rot_rows[2],moby->rot_rows[1],moby->rot_rows);
 anim_start_immediate(moby,2,0);
 vars->effect_slot=part_alloc_effect_slot(moby,1.0f,1.0f,1.0f,0);
 }
 return moby;
}
