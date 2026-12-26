#include "names.h"
/* func_US2_L11_00433090, the USA v2.00 copy of func_L11_00431860: the same C, where the
   counter increment is guarded by the release-only D_US2_001A9050 and type 0xed8 is also tested. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SaurBeastUpdateBaseVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ u8 pad_1C[0xC];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u8 pad_2A[0x6];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 pad_35[0x1];
    /* 0x36 */ u8 unk_36;
    /* 0x37 */ u8 pad_37[0x1];
    /* 0x38 */ void *unk_38;
    /* 0x3C */ u8 pad_3C[0xC];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 pad_49[0x1];
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 pad_4B[0x25];
    /* 0x70 */ u8 unk_70;
    /* 0x71 */ u8 unk_71;
    /* 0x72 */ u8 unk_72;
    /* 0x73 */ u8 pad_73[0x3];
    /* 0x76 */ u8 unk_76;
    /* 0x77 */ u8 pad_77[0x5];
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ u8 pad_98[0x4];
    /* 0x9C */ f32 unk_9C;
    /* 0xA0 */ u8 pad_A0[0x8];
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ u8 pad_AC[0x20];
    /* 0xCC */ s8 unk_CC;
    /* 0xCD */ s8 unk_CD;
    /* 0xCE */ s8 unk_CE;
    /* 0xCF */ s8 unk_CF;
    /* 0xD0 */ u8 pad_D0[0x2];
    /* 0xD2 */ s8 unk_D2;
    /* 0xD3 */ s8 unk_D3;
    /* 0xD4 */ u8 pad_D4[0x3];
    /* 0xD7 */ u8 unk_D7;
    /* 0xD8 */ u8 pad_D8[0x18];
    /* 0xF0 */ s32 unk_F0;
    /* 0xF4 */ f32 unk_F4;
    /* 0xF8 */ u8 pad_F8[0x18];
    /* 0x110 */ f32 unk_110[4];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ u8 pad_124[0x8];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ u8 pad_134[0xC];
    /* 0x140 */ f32 unk_140;
    /* 0x144 */ f32 unk_144;
    /* 0x148 */ f32 unk_148;
    /* 0x14C */ f32 unk_14C;
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ u8 pad_154[0x18];
    /* 0x16C */ f32 unk_16C;
    /* 0x170 */ f32 unk_170;
    /* 0x174 */ u8 pad_174[0xEC];
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ f32 pos_override;
    /* 0x26C */ f32 near_distance;
    /* 0x270 */ s16 unk_270;
    /* 0x272 */ u8 pad_272[0x2];
    /* 0x274 */ s16 unk_274;
    /* 0x276 */ u8 pad_276[0x6];
    /* 0x27C */ void *unk_27C;
    /* 0x280 */ u8 pad_280[0xC];
    /* 0x28C */ s32 unk_28C;
    /* 0x290 */ f32 unk_290;
    /* 0x294 */ u8 pad_294[0x8];
    /* 0x29C */ s32 unk_29C;
    /* 0x2A0 */ s32 unk_2A0;
    /* 0x2A4 */ u8 pad_2A4[0xC];
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ f32 unk_2B4;
    /* 0x2B8 */ f32 unk_2B8;
    /* 0x2BC */ s32 unk_2BC;
} SaurBeastUpdateBaseVars;

extern int g_level_event_state;
extern int g_active_rider_count;
extern int g_enemy_spawn_enabled;
extern char g_camera_l11_position[];
extern float coll_probe_ground_height_below(void *, int, float);
extern int FloatToInt(float);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern int math_random_int_range(int, int);
extern void moby_set_state(void *, int, int);
extern void anim_play_on_self_and_owner(void *, int, int, int, int);
extern float math_random_float_range(float, float);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);
extern int moby_apply_damage_to_object(void *, void *, int);
extern void gfx_free_point_light(int);
extern void anim_start_blended(void *, int, int, int);
extern void saur_beast_flag_id_list(void *);
extern int hero_check_distance_zones(void *, void *, int, int, float, float, int);
/* Runs the Saur-Beast's basic setup and per-frame checks: sets its stats on the first frame, keeps it on the ground, and reacts when it is hit. (USA v2.00) */
/* Runs the Saur-Beast's basic setup and per-frame checks: sets its stats on the first frame, keeps it on the ground, and reacts when it is hit. (USA v2.00) */
void saur_beast_update_base_us2(Moby *obj) {
 SaurBeastUpdateBaseVars *d=obj->pvars; int state; u8 *p;
 if (!obj->state) {
  float height;
  if(!g_level_event_state) g_active_rider_count++;
  height=coll_probe_ground_height_below(obj->position,0,0.5f);
  d->unk_18=&d->unk_140;
  obj->position[2]=height;
  d->unk_2A0=0;
  d->unk_48=FloatToInt(20.0f);
  d->unk_4A=FloatToInt(12.8f);
  d->unk_70=26; d->unk_71=11; d->unk_72=11; d->unk_76=13;
  d->unk_7C=0.10000000894f; d->unk_80=0.0666666701f; d->unk_84=0.00416666688f;
  d->unk_88=0.00833333377f; d->unk_8C=0.00416666688f;
  d->unk_A8=3; d->unk_90=0.5f; d->unk_94=0.5f; d->unk_9C=0.4f;
  d->unk_CC=-1; d->unk_CD=-1; d->unk_CE=-1; d->unk_CF=-1;
  d->unk_D2=-1; d->unk_D3=-1; d->unk_D7=1;
  d->unk_140=1; d->unk_144=0.25f; d->unk_148=0.6f; d->unk_14C=0.6f; d->unk_150=1.48353004f;
  d->unk_170=1.48353004f; d->unk_16C=0.00138888892f;
  moby_set_controller_speed_limits(obj,0.00222222228f,0.0666666701f,0.0011635529808700085f,0.10471977293491364f);
  qcopy(d->unk_110,obj->position);
  d->unk_120=1.25f; d->unk_12C=d->unk_290; d->unk_130=10;
  d->unk_28C=math_random_int_range(120,700);
  d->unk_28=3; d->unk_29=1; d->unk_2B4=d->unk_34; d->unk_2B8=d->unk_36; d->unk_30=0.75f;
  moby_set_state(obj,1,0); anim_play_on_self_and_owner(obj,4,1,0,0);
  obj->anim_speed=math_random_float_range(0.5f,1.25f);
  if (d->unk_2BC!=-1) moby_set_state(obj,2,-1);
 }
 if(obj->in_view && fast_vec_dist(obj->position,g_camera_l11_position)<24.0f) {moby_update_ground_check(obj);obj->shadow_range=22;}
 if(obj->behavior!=3) {
  float height=coll_probe_ground_height_below(obj->position,0,0.5f);
  obj->position[2]-=1.146666765f;
  if(obj->position[2]<height) obj->position[2]=height;
 }
 state=moby_apply_damage_to_object(obj,(u8 *)d+0x60,0);
 if(state) {
  p=d->unk_38;
  if(p) {int type=*(short *)(p+0xaa); if(type!=0xed8 && type!=0x47 && type!=0xdd9 && type!=0xd1b && type!=0xce7 && type!=0xd07 && type) g_enemy_spawn_enabled=0;}
  d->unk_2A0=0;
  if(d->unk_2B0>=0) {gfx_free_point_light(d->unk_2B0);d->unk_2B0=-1;}
  if(state==5) {d->unk_F0=0;d->unk_F4=0.837758183f;}
  if((int)d->unk_27C) {
   switch(state) {
   case 1: break;
   case 2: case 3: anim_start_blended(d->unk_27C,8,0,3);break;
   case 4: case 5: anim_start_blended(d->unk_27C,9,0,3); *(int *)(*(u8 **)(((u8 *)d->unk_27C)+0x68)+0x26c)=0;break;
   }
  }
  saur_beast_flag_id_list(obj);
  if(!obj->behavior) {
   if(d->unk_29C!=-1) {moby_set_state(obj,12,1);anim_play_on_self_and_owner(obj,4,3,0,12);}
   else {moby_set_state(obj,11,1);d->unk_270=math_random_int_range(580,600);anim_play_on_self_and_owner(obj,6,5,0,10);}
  }
 }
 d->unk_274=hero_check_distance_zones(obj,(u8 *)d+0x278,d->unk_260,d->unk_264,d->pos_override,d->near_distance,0);
}
