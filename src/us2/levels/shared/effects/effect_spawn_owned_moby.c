#include "names.h"
/* effect_spawn_owned_moby_us2, the USA v2.00 copy of effect_spawn_owned_moby: the 5 stored at 0x78 becomes a fifth argument, which its caller passes as 5. */
#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/homing_projectile1497.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/collision.h"
#include "game/gameplay.h"

extern unsigned char g_seeker_weapon_index;
extern int part_alloc_effect_slot(void *,float,float,float,int);
/* Creates the owned seeker effect moby (class 0xD01) at a position with a velocity, timed from the weapon table (US2: the mode is a fifth argument). */
Moby *effect_spawn_owned_moby_us2(void *position,void *velocity,void *unused,void *owner,int mode)
{
 float view_direction[4];
 int r,g,b;
 Moby *moby=CreateMoby(MOBY_CLASS_HOMING_PROJECTILE);
 HomingProjectile1497Vars *vars;
 float flight_frames, inverse, speed_per_frame;
 int ticks;
 if(moby) {
 moby->update_dist=255; moby->draw_dist=255; moby->in_view=1; moby->state=0;
 vars=moby->pvars;
 speed_per_frame=(&g_weapon_table_l00[g_seeker_weapon_index])->shot_speed*(1.0f/60.0f);
 flight_frames=40.0f/speed_per_frame;
 ticks=FloatToInt(flight_frames);
 inverse=1.0f/flight_frames;
 *(int *)&vars->preset_target=(int)owner; vars->target=0;vars->turn_speed=0; vars->swirl_x=0;vars->swirl_y=0;vars->swirl_z=0;
 vars->mode=mode; vars->swirl_phase=PI;vars->lifetime_ticks=ticks;vars->life_step=inverse;
 vars->random_seed=math_random_int_below(255);
 vars->trail_frames=0;vars->is_dying=0;vars->side_offset=0;vars->side_speed=0;vars->glow=0.5f;vars->sound=-1;
 get_moby_color(moby,&r,&g,&b);
 vars->trail_color=(b<<16)|(g<<8)|r;
 moby->scale*=1.5f;
 qcopy(moby->position,position);
 qcopy(vars,velocity);
 moby->flags|=0x100;
 gravity_get_up_direction(moby->position,view_direction,1);
 vec_scale_to_length(moby->rot_rows,vars,1.0f);
 FastVecCross(moby->rot_rows[1],moby->rot_rows,view_direction);
 vec_scale_to_length(moby->rot_rows[1],moby->rot_rows[1],1.0f);
 FastVecCross(moby->rot_rows[2],moby->rot_rows[1],moby->rot_rows);
 anim_start_immediate(moby,2,0);
 vars->effect_slot=part_alloc_effect_slot(moby,1.0f,1.0f,1.0f,0);
 }
 return moby;
}
