#include "common.h"
#include "pal_units.h"
#include "structs/hero.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "globals/item_large_anim_buffers.h"
#include "globals/item_small_anim_buffers.h"
/* update_hero_item_slot_animation_blends_pal, the PAL copy of update_hero_item_slot_animation_blends: the same C. */
typedef struct SlotAED68 {
 unsigned char pad0[6];
 unsigned char flags[2];
 float opacity;
 unsigned char padc[12];
 int icon;
 unsigned char pad1c[4];
 unsigned char ids[2];
 unsigned char modes[2];
 float progress, scale, speed;
 short transition;
 unsigned char active, fading;
 int destroy;
 void *buffers[2];
} SlotAED68;
typedef struct PlayerAED68 {
 unsigned char pad0[0x40];
 unsigned char ids[2], modes[2];
 float progress;
} PlayerAED68;
extern struct {
 char pad0[1508];
 float f5e4;
 char pad5e8[60];
 float f624;
 float f628;
 char pad62c[104];
 float f694;
 char pad698[60];
 float f6d4;
 float f6d8;
} g_hero_joint_eases;
extern int g_hero_item_anim_ids[2] __attribute__((sda));
extern unsigned char g_moby_class_slots_l00[];
extern int g_moby_classes_l00[];
extern ItemLargeAnimBuffers g_item_large_anim_buffers[];
extern ItemSmallAnimBuffers g_item_small_anim_buffers[];
extern int hero_get_item_aim_adjustment(int,float *);
extern int hero_get_value_or_default(void *,int);
/* Fades the two on-screen hero item slots in and out, tracks the equipped item ids and modes, and
   advances their icon animations (PAL copy of update_hero_item_slot_animation_blends). */
void update_hero_item_slot_animation_blends_pal(void)
{
 int i,j,enabled,different,active; struct { short v; } transition; float amount;
 for(i=0;i<2;i++) {
  Hero *g=((Hero *)&g_hero);
  SlotAED68 *t0=((SlotAED68 **)g_hero.hand_anim_slot)[i];
  if(t0 && t0->destroy) {
   if(ApproachValue(&t0->opacity,0.0f,PAL_SPEED(0.1f))==0.0f)
    release_moby_animation_slot(g->moby,&g_hero.hand_anim_slot[i]);
  } else {
   enabled=0;
   if(g->item_hands && (i==0 || g->item_hands==2)) enabled=1;
   { Hero *k=((Hero *)&g_hero);
   if(k->hide_item) {
    enabled=0;
    if(((SlotAED68 **)g_hero.hand_anim_slot)[i]) ((SlotAED68 **)g_hero.hand_anim_slot)[i]->destroy=1;
   } }
   if(enabled) {
    Hero *h=((Hero *)&g_hero);
    if(!((SlotAED68 **)g_hero.hand_anim_slot)[i]) {
     ((SlotAED68 **)g_hero.hand_anim_slot)[i]=allocate_moby_animation_slot(h->moby,g_hero_item_anim_ids[i]);
     ((SlotAED68 **)g_hero.hand_anim_slot)[i]->opacity=0.0f;
     ((SlotAED68 **)g_hero.hand_anim_slot)[i]->icon=g_moby_classes_l00[g_moby_class_slots_l00[i+1]];
    }
   } else {
    Hero *h=((Hero *)&g_hero);
    if(!((SlotAED68 **)g_hero.hand_anim_slot)[i]) continue;
    if(ApproachValue(&((SlotAED68 *)g_hero.hand_anim_slot[i])->opacity,0.0f,PAL_SPEED(0.15f))==0.0f)
     release_moby_animation_slot(h->moby,&g_hero.hand_anim_slot[i]);
   }
  }
  {
  Hero *h=((Hero *)&g_hero);
  SlotAED68 *p=((SlotAED68 **)g_hero.hand_anim_slot)[i]; if(!p) continue;
  different=((PlayerAED68 *)h->moby)->modes[0]!=((PlayerAED68 *)h->moby)->modes[1];
  if((int)h->held_item_anim_blend[0] && !h->item_anim_fade)
   ApproachValue(&p->opacity,0.0f,0.18f);
  else if(!p->destroy) ApproachValue(&p->opacity,1.0f,0.3f);
  transition.v=0;
  if(different && g_hero.anim_changing &&
     math_l00_return_argument(p->modes[1])!=math_l00_return_argument((((PlayerAED68 *)g_hero.moby))->modes[1]))
   transition.v=p->modes[0]!=p->modes[1];
  p->transition=transition.v;
  active=hero_get_item_aim_adjustment(((PlayerAED68 *)g->moby)->modes[1],&amount);
  if(active || p->active) {
   if(amount!=0.0f) {
    g_hero_joint_eases.f6d4=PAL_ACCEL(0.05f); g_hero_joint_eases.f6d8=PAL_ACCEL(0.3f);
    g_hero_joint_eases.f694=amount; g_hero_joint_eases.f5e4=amount;
    g_hero_joint_eases.f624=PAL_ACCEL(0.05f); g_hero_joint_eases.f628=PAL_ACCEL(0.3f);
   }
   if(active && (!p->active || p->modes[1])) {
     if(p->modes[0]==p->modes[1] || p->progress>0.5f) { p->modes[0]=p->modes[1]; p->ids[0]=p->ids[1]; }
     p->progress=0.0f; p->speed=0.083333336f; p->modes[1]=0; p->ids[1]=0;
     p->scale=1.0f; p->active=1; p->fading=0;
   }
   if(!active) {
    if(!p->fading) {
     p->modes[1]=hero_get_value_or_default(g->moby,((PlayerAED68 *)g->moby)->modes[1]);
     p->ids[1]=0; p->fading=1; p->progress=0; p->scale=0;
    } else {
     p->progress+=PAL_SPEED(0.1f); if(p->progress>1.0f) p->progress=1.0f;
     if(p->progress==1.0f) p->active=0;
    }
   } else p->scale=1.0f;
   { int k;
   for(k=0;k<2;k++) {
    if(p->modes[k]<23) { p->flags[k]=1; p->buffers[k]=&g_item_small_anim_buffers[i*2+k]; }
    else { p->flags[k]=0; p->buffers[k]=&g_item_large_anim_buffers[i*2+k]; }
   }
   }
   AdvanceAndDecodeAnimationFrames(g->moby,p);
  } else {
   if(!p->transition) for(j=0;j<2;j++) {
    if(different && j!=1) continue;
    p->modes[j]=hero_get_value_or_default(g_hero.moby,(((PlayerAED68 *)g_hero.moby))->modes[j]);
   }
   if(p->transition) {
    p->progress+=0.18f;
    if(p->progress>=1.0f) { p->modes[0]=p->modes[1]; p->ids[0]=p->ids[1]; p->transition=0; }
   } else {
    if(!different) {
     p->ids[0]=((PlayerAED68 *)g->moby)->ids[0];
     p->ids[1]=((PlayerAED68 *)g->moby)->ids[1];
     p->progress=((PlayerAED68 *)g->moby)->progress;
    } else {
     p->ids[1]=((PlayerAED68 *)g->moby)->ids[1];
     p->progress=((PlayerAED68 *)g->moby)->progress;
    }
   }
   { int l;
   for(l=0;l<2;l++) {
    if(p->modes[l]<23) { p->flags[l]=1; p->buffers[l]=&g_item_small_anim_buffers[i*2+l]; }
    else { p->flags[l]=0; p->buffers[l]=&g_item_large_anim_buffers[i*2+l]; }
   }
   }
   AdvanceAndDecodeAnimationFrames(g->moby,p);
  }
  }
 }
}
