#include "include_asm.h"

#include "common.h"
typedef struct Hero {
 char pad0[0x88]; float z;
 char pad8c[0xC]; float yaw;
 char pad9c[0xA38]; char *swing;
 char padad8[8]; float max_height;
 char padae4[0x17B0]; int state;
} Hero;
extern Hero g_hero_state_aim_view;
typedef struct CameraGlobals {char pad[0x190];char *follow;} CameraGlobals;
extern CameraGlobals D_L00_001B8C80_1;
extern char g_hero_position[];
extern float math_step_spring_damper_stored(float, float, char *, float, float, float);
extern void FastVecAdd(char *, char *, char *);
extern f32 ApproachValue(char *,float,float);
extern void FastVecSub(char *,char *,char *);
extern void vec_scale_to_length(char *,char *,float);
extern float math_fast_sin_or_cos_a(float);
extern float math_fast_sin_or_cos_b(float);
extern float FastVecDot(char *,char *);
extern float FastVecLength(char *);
extern float mat_fast_helper_a(float,float);
extern int FastDecTimer(char *);
extern int g_current_map_index MACRO_ADDR;
extern short *g_turn_state_table[];
extern char *g_moby_array_base MACRO_ADDR;

/* Per-frame swing shot update: eases the height and distance, turns the camera toward the next swing
   node (or the hero's facing) with a spring and places the camera behind it. */
void cam_swingshot_update_pal(char *moby)
{
 char out[16] __attribute__((aligned(16)));
 char diff[16] __attribute__((aligned(16)));
 char unit[16] __attribute__((aligned(16)));
 float axis[4] __attribute__((aligned(16)));
 char *vars=*(char **)(moby+0x70),*cfg=vars+0xA0,*part=vars+0x40,*angle=vars+0xB8;
 char *swing_moby,*best,*candidate,*turn;
 float height,dist,v,score,closest;
 short *list;
 if(g_hero_state_aim_view.swing && g_hero_state_aim_view.state==0x2B) {
  float v=*(float *)(g_hero_state_aim_view.swing+0x18)-g_hero_state_aim_view.z;
  if(v>g_hero_state_aim_view.max_height) v=g_hero_state_aim_view.max_height;
  else if(v<0.0f) v=0.0f;
  v/=g_hero_state_aim_view.max_height;
  height=v+3.65f; dist=v+v;
 } else {height=4.64f;dist=2.0f;}
 ApproachValue(*(char **)(D_L00_001B8C80_1.follow+0x70)+0xA0,height,0.16000001f);
 ApproachValue(*(char **)(D_L00_001B8C80_1.follow+0x70)+0xB0,dist,0.080000006f);
 ApproachValue(*(char **)(D_L00_001B8C80_1.follow+0x70)+0x8C,dist-0.5f,0.16000001f);
 if(g_hero_state_aim_view.state==0x2B) {
  if((g_current_map_index!=14 && g_current_map_index!=7 && g_current_map_index!=9) || (g_hero_state_aim_view.swing && *(unsigned char *)(g_hero_state_aim_view.swing+0x21)==255)) {
   *(float *)angle=math_step_spring_damper_stored(*(float *)angle,g_hero_state_aim_view.yaw,angle+4,0.00125f,0.175f,0.0f);
  } else {
   turn=angle+4; best=0; closest=1000.0f;
   swing_moby=g_hero_state_aim_view.swing;
   list=g_turn_state_table[*(unsigned char *)(swing_moby+0x21)];
   if(list) do {
    candidate=g_moby_array_base+(*list&0x7FFF)*0x100;
    if(candidate!=swing_moby && (*(short *)(candidate+0xAA)==0x323 || *(short *)(candidate+0xAA)==0x2F6)) {
     FastVecSub(diff,candidate+0x10,swing_moby+0x10);
     vec_scale_to_length(unit,diff,1.0f);
     axis[0]=math_fast_sin_or_cos_a(g_hero_state_aim_view.yaw);
     axis[1]=math_fast_sin_or_cos_b(g_hero_state_aim_view.yaw);axis[2]=0.0f;
     v=FastVecDot(unit,(char *)axis);
     if(v>0.0f) {score=FastVecLength(diff)-v*10.0f;if(score<closest){best=candidate;closest=score;}}
    }
   } while(*list++>=0);
   if(best) {
    FastVecSub(diff,best+0x10,swing_moby+0x10);
    *(float *)angle=math_step_spring_damper_stored(*(float *)angle,mat_fast_helper_a(*(float *)diff,*(float *)(diff+4)),turn,0.00125f,0.175f,0.0f);
   } else if(*(int *)(part+0x40)==1)
    *(float *)angle=math_step_spring_damper_stored(*(float *)angle,*(float *)(*(char **)(part+0x44)+0xF8),turn,0.00125f,0.175f,0.0f);
   else
    *(float *)angle=math_step_spring_damper_stored(*(float *)angle,g_hero_state_aim_view.yaw,turn,0.00125f,0.175f,0.0f);
  }
 } else if(g_hero_state_aim_view.state==0x24) {
  if(*(int *)(part+0x40)==1)
   *(float *)angle=math_step_spring_damper_stored(*(float *)angle,*(float *)(*(char **)(part+0x44)+0xF8),angle+4,0.00125f,0.175f,0.0f);
  else
   *(float *)angle=math_step_spring_damper_stored(*(float *)angle,g_hero_state_aim_view.yaw,angle+4,0.00125f,0.175f,0.0f);
 }
 *(float *)(part+0x30)=math_fast_sin_or_cos_a(*(float *)angle);
 *(float *)(part+0x34)=math_fast_sin_or_cos_b(*(float *)angle);
 *(float *)(part+0x38)=0.0f;*(float *)(part+0x3C)=*(float *)(part+0x38);
 vec_scale_to_length(out,part+0x30,-*(float *)cfg);
 *(float *)(out+8)+=*(float *)(cfg+0x10);
 FastVecAdd(out,out,g_hero_position);
 if(FastDecTimer(vars+0x1E)) {qcopy(moby+0x30,out);} else {qcopy(moby+0x30,out);}
}
