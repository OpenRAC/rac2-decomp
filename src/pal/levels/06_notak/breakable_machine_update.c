#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BreakableMachineVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x42];
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70[4];
    /* 0x80 */ s32 unk_80;
} BreakableMachineVars;

typedef unsigned int Quad __attribute__((mode(TI)));
extern void moby_set_state(char *, int, int);
extern float math_random_float_range(float,float);
extern char *moby_get_hit(char *,int,int);
extern void FastVecAdd(void *,void *,void *);
extern void matrix_mul_vec3(void *,void *,void *);
extern void DeleteMoby(char *);
extern void part_spawn_scaled_bolts_pal(char *,float,int);
extern void moby_compute_local_point(char *,float,float,float,void *);
extern void func_002A0F48(char *);
extern float moby_update_aim_target_strength_pal(char *,char *);
extern void gfx_start_color_fade_pal(char *,void *);
extern void gfx_update_color_fade_pal(char *,void *);
extern int flag_set_first_pending(char *);
extern char *SpawnExplosion_pal(void *,int,int,int,int,int,int,int,float,float,int,int,int,int);
extern int PlayMobySound(int,int,char *);
extern float FastAddRotations(float,float);
extern int coll_sweep_from_object(char *,void *,float,float,float,int,int,int,int);
extern void part_spawn_masked_debris_pal(char *,int,void *,int,float,float,float,float);
extern void part_spawn_crash_debris_pal(char *);
extern float g_breakable_local_point __attribute__((sda));
extern float D_L06_001B1D70_4[] MACRO_ADDR;
extern struct { char pad[0x160]; float f160; int pad164, n168, n16c; char pad170[16]; float f180; int pad184,n188; } g_camera_state __attribute__((nosda));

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
 vars->unk_24=6; vars->unk_20=6; vars->unk_80=0;
 *(Quad *)vec=0; vec[0]=0.080000006f; vec[2]=math_random_float_range(6,9)*0.020000001f;
 *(Quad *)pos=*(Quad *)vec;
 func_002A0F48(moby);
 matrix_mul_vec3(vars->unk_70,pos,moby->rot_rows);
 moby_set_state(moby,1,-1); break;
 case 1:
 damage=moby_update_aim_target_strength_pal(moby,moby_get_hit(moby,0x230000,0));
 if(damage>0) {
 ((unsigned char *)vars)[0x57]=255; ((unsigned char *)vars)[0x58]=128; ((unsigned char *)vars)[0x59]=128;
 gfx_start_color_fade_pal(moby,(char *)vars+0x50);
 vars->unk_20-=damage;
 }
 if(vars->unk_20<0) moby_set_state(moby,2,-1);
 gfx_update_color_fade_pal(moby,(char *)vars+0x50); ((unsigned char *)moby)[0xA8]=255; break;
 case 2:
 if(flag_set_first_pending(moby)) {
 SpawnExplosion_pal(moby->position,1,25,20,20,20,45,1,1,20,1,1,0,0);
 PlayMobySound(1,0,moby);
 }
 gfx_update_color_fade_pal(moby,(char *)vars+0x50);
 vars->unk_68+=0.0004188791f;
 moby->rot[1]=FastAddRotations(moby->rot[1],vars->unk_68);
 if(moby->rot[1]>0.628318548f && g_hero.state.current!=HERO_STATE_SURFACE_HURT) {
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
 *(Quad *)pos=0; pos[2]=0.080000006f;
 part_spawn_masked_debris_pal(moby,0x6FF,pos,255,3,6,3,7);
 PlayMobySound(0,0,moby);
 part_spawn_scaled_bolts_pal(moby,0,9);
 g_camera_state.f180=0.1f;
 g_camera_state.n188=75;
 g_camera_state.f160=0.2f;
 g_camera_state.n168=50;
 g_camera_state.n16c=0;
 moby->parts_left=0x8100;
 matrix_mul_vec3(vec,&g_breakable_local_point,moby->rot_rows);
 FastVecAdd(moby->position,moby->position,vec);
 }
 coll_sweep_from_object(moby,moby->position,2.5f,4,1,0x4030000,0,1,0);
 FastVecAdd(moby->position,moby->position,vars->unk_70);
 vars->unk_70[2]-=0.0043200003f;
 if (!vars->unk_80 && moby->position[2] < vars->unk_6C) {
     part_spawn_crash_debris_pal(moby);
     vars->unk_80=1;
 } else if (moby->position[2] < vars->unk_6C-4.0f)
     DeleteMoby(moby);
 break;
 }
}
