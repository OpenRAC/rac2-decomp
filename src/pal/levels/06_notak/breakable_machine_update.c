#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "structs/camera.h"

#include "pvars/breakable_machine.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern void moby_set_state(char *, int, int);
extern char *moby_get_hit(char *,int,int);
extern void DeleteMoby(char *);
extern void part_spawn_scaled_bolts_pal(char *,float,int);
extern void moby_compute_local_point(char *,float,float,float,void *);
extern void refresh_moby_spatial_bounds(char *);
extern float moby_update_aim_target_strength_pal(char *,char *);
extern void gfx_start_color_fade_pal(char *,void *);
extern void gfx_update_color_fade_pal(char *,void *);
extern char *SpawnExplosion_pal(void *,int,int,int,int,int,int,int,float,float,int,int,int,int);
extern int coll_sweep_from_object(char *,void *,float,float,float,int,int,int,int);
extern void part_spawn_masked_debris_pal(char *,int,void *,int,float,float,float,float);
extern void part_spawn_crash_debris_pal(char *);
extern float g_breakable_local_point __attribute__((sda));
extern float D_L06_001B1D70_4[] MACRO_ADDR;
extern CameraSystem g_camera_l06_state __attribute__((nosda));

/* The two height tests read their own values: with -frac2-gcse-unsplit-edges gcse leaves both
   loads in place, and reorg skips the second ground load on the first test's failure edge. */
/* Updates a Notak breakable machine: it takes damage until its health runs out, tips over with smoke and sparks, then falls and crashes (PAL: 50 Hz timings). */
void breakable_machine_update_pal(Moby *moby) {
 float pos[4],vec[4];
 BreakableMachineVars *vars=moby->pvars;
 float damage,step;
 int i;
 switch(moby->state) {
 case 0:
 vars->info.max_health=6; vars->info.health=6; vars->is_broken=0;
 *(VecQuad *)vec=0; vec[0]=0.080000006f; vec[2]=math_random_float_range(6,9)*0.020000001f;
 vec_copy(pos, vec);
 refresh_moby_spatial_bounds(moby);
 matrix_mul_vec3(vars->velocity,pos,moby->rot_rows);
 moby_set_state(moby,1,-1); break;
 case 1:
 damage=moby_update_aim_target_strength_pal(moby,moby_get_hit(moby,0x230000,0));
 if(damage>0) {
 vars->fade.color[0]=255; vars->fade.color[1]=128; vars->fade.color[2]=128;
 gfx_start_color_fade_pal(moby,(char *)vars+0x50);
 vars->info.health-=damage;
 }
 if(vars->info.health<0) moby_set_state(moby,2,-1);
 gfx_update_color_fade_pal(moby,(char *)vars+0x50); ((unsigned char *)moby)[0xA8]=255; break;
 case 2:
 if(flag_set_first_pending(moby)) {
 SpawnExplosion_pal(moby->position,1,25,20,20,20,45,1,1,20,1,1,0,0);
 PlayMobySound(1,0,moby);
 }
 gfx_update_color_fade_pal(moby,(char *)vars+0x50);
 vars->roll_speed+=PAL_ACCEL(DEG_PER_SEC(1));
 moby->rot[1]=FastAddRotations(moby->rot[1],vars->roll_speed);
 if(moby->rot[1]>0.62831855f && g_hero.state.current!=HERO_STATE_SURFACE_HURT) {
 moby->collision=0;
 for(i=0;i<6;i++) {
 step=i*0.2f;
 moby_compute_local_point(moby,step*1.5f+(-0.5f),0,step*7+2,pos);
 coll_sweep_from_object(moby,pos,0.8f,4,1,0x30009,0,1,0);
 }
 moby_compute_local_point(moby,g_breakable_local_point,D_L06_001B1D70_4[1],D_L06_001B1D70_4[2],pos);
 coll_sweep_from_object(moby,pos,2.5f,4,1,0x4030000,0,1,0);
 }
 if(moby->rot[1]>1.2566371f) moby_set_state(moby,3,-1);
 break;
 case 3:
 if(flag_set_first_pending(moby)) {
 *(VecQuad *)pos=0; pos[2]=0.080000006f;
 part_spawn_masked_debris_pal(moby,0x6FF,pos,255,3,6,3,7);
 PlayMobySound(0,0,moby);
 part_spawn_scaled_bolts_pal(moby,0,9);
 g_camera_l06_state.shake[2].amplitude=0.1f;
 g_camera_l06_state.shake[2].frames=75;
 g_camera_l06_state.shake[0].amplitude=0.2f;
 g_camera_l06_state.shake[0].frames=50;
 g_camera_l06_state.shake[0].frames_max=0;
 moby->parts_left=0x8100;
 matrix_mul_vec3(vec,&g_breakable_local_point,moby->rot_rows);
 FastVecAdd(moby->position,moby->position,vec);
 }
 coll_sweep_from_object(moby,moby->position,2.5f,4,1,0x4030000,0,1,0);
 FastVecAdd(moby->position,moby->position,vars->velocity);
 vars->velocity[2]-=PAL_ACCEL(0.003f);
 if (!vars->is_broken && moby->position[2] < vars->ground_z) {
     part_spawn_crash_debris_pal(moby);
     vars->is_broken=1;
 } else if (moby->position[2] < vars->ground_z-4.0f)
     DeleteMoby(moby);
 break;
 }
}
