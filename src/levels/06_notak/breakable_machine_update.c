#include "common.h"
#include "units.h"
#include "pvars/breakable_machine.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "structs/camera.h"

extern void moby_set_state(char *, int, int);
extern void *moby_get_hit(char *,int,int);
extern void DeleteMoby(char *);
extern void part_spawn_scaled_bolts(char *, int, float);
extern void moby_compute_local_point(char *, void *, float, float, float);
extern void refresh_moby_spatial_bounds(char *);
extern float moby_update_aim_target_strength(char *,char *);
extern char *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);
extern int coll_sweep_from_object(char *, void *, float, int, float, float, int, int, int);
extern void part_spawn_masked_debris(char *, int, void *, float, float, float, float, int);
extern void part_spawn_crash_debris(char *);
extern float g_breakable_local_point __attribute__((sda));
extern float D_L06_001B1D70_4[] MACRO_ADDR;
extern CameraSystem g_camera_l06_state __attribute__((nosda));
/* The two height tests read their own values: with -frac2-gcse-unsplit-edges gcse leaves both
   loads in place, and reorg skips the second ground load on the first test's failure edge. */
/* Updates a Notak breakable machine: it takes damage until its health runs out, tips over with smoke and sparks, then falls and crashes. */
void breakable_machine_update(Moby *moby) {
 float pos[4],vel[4];
 BreakableMachineVars *vars=moby->pvars;
 float damage,frac;
 int i;
 switch(moby->state) {
 case 0:
 vars->info.max_health=6; vars->info.health=6; vars->is_broken=0;
 *(VecQuad *)vel=0; vel[0]=0.06666667f; vel[2]=math_random_float_range(6,9)*0.016666668f;
 vec_copy(pos, vel);
 refresh_moby_spatial_bounds(moby);
 matrix_mul_vec3(vars->velocity,pos,moby->rot_rows);
 moby_set_state(moby,1,-1); break;
 case 1:
 damage=moby_update_aim_target_strength(moby,moby_get_hit(moby,0x230000,0));
 if(damage>0) {
 vars->fade.color[0]=255; vars->fade.color[1]=128; vars->fade.color[2]=128;
 gfx_start_color_fade(moby,(char *)vars+0x50);
 vars->info.health-=damage;
 }
 if(vars->info.health<0) moby_set_state(moby,2,-1);
 gfx_update_color_fade(moby,(char *)vars+0x50); ((unsigned char *)moby)[0xA8]=255; break;
 case 2:
 if(flag_set_first_pending(moby)) {
 SpawnExplosion(moby->position, 1, 1, 25, 20, 20, 20, 45, 1, 1, 1, 0, 0, 20);
 PlayMobySound(1,0,moby);
 }
 gfx_update_color_fade(moby,(char *)vars+0x50);
 vars->roll_speed+=DEG_PER_SEC(1);
 moby->rot[1]=FastAddRotations(moby->rot[1],vars->roll_speed);
 if(moby->rot[1]>0.62831855f && g_hero.state.current!=HERO_STATE_SURFACE_HURT) {
 moby->collision=0;
 for(i=0;i<6;i++) {
 frac=i*0.2f;
 moby_compute_local_point(moby, pos, frac*1.5f+(-0.5f), 0, frac*7+2);
 coll_sweep_from_object(moby, pos, 0.8f, 0x30009, 4, 1, 0, 1, 0);
 }
 moby_compute_local_point(moby, pos, g_breakable_local_point, D_L06_001B1D70_4[1], D_L06_001B1D70_4[2]);
 coll_sweep_from_object(moby, pos, 2.5f, 0x4030000, 4, 1, 0, 1, 0);
 }
 if(moby->rot[1]>1.2566371f) moby_set_state(moby,3,-1);
 break;
 case 3:
 if(flag_set_first_pending(moby)) {
 *(VecQuad *)pos=0; pos[2]=0.06666667f;
 part_spawn_masked_debris(moby, 0x6FF, pos, 3, 6, 3, 7, 255);
 PlayMobySound(0,0,moby);
 part_spawn_scaled_bolts(moby, 9, 0);
 g_camera_l06_state.shake[2].amplitude=0.1f;
 g_camera_l06_state.shake[2].frames=90;
 g_camera_l06_state.shake[0].amplitude=0.2f;
 g_camera_l06_state.shake[0].frames=60;
 g_camera_l06_state.shake[0].frames_max=0;
 moby->parts_left=0x8100;
 matrix_mul_vec3(vel,&g_breakable_local_point,moby->rot_rows);
 FastVecAdd(moby->position,moby->position,vel);
 }
 coll_sweep_from_object(moby, moby->position, 2.5f, 0x4030000, 4, 1, 0, 1, 0);
 FastVecAdd(moby->position,moby->position,vars->velocity);
 vars->velocity[2]-=0.003f;
 if (!vars->is_broken && moby->position[2] < vars->ground_z) {
     part_spawn_crash_debris(moby);
     vars->is_broken=1;
 } else if (moby->position[2] < vars->ground_z-4.0f)
     DeleteMoby(moby);
 break;
 }
}
