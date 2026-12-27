#include "common.h"
#include "units.h"
#include "structs/hero.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "globals/item_large_anim_buffers.h"
#include "globals/item_small_anim_buffers.h"
typedef struct ItemAnimSlot {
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
} ItemAnimSlot;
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
/* Maintains the two extra animation slots the hero layers on for held items: each fades in or
   out, follows or cross-blends the hero's current animations, and plays a one-off aim adjustment
   for the animations that need one. */
void update_hero_item_slot_animation_blends(void)
{
 int i,j,enabled,moby_blending,needs_aim_adjustment; struct { short v; } transition; float aim_adjustment;
 for(i=0;i<2;i++) {
  Hero *state=((Hero *)&g_hero);
  ItemAnimSlot *old_slot=((ItemAnimSlot **)g_hero.hand_anim_slot)[i];
  if(old_slot && old_slot->destroy) {
   if(ApproachValue(&old_slot->opacity,0.0f,0.1f)==0.0f)
    release_moby_animation_slot(state->moby,&g_hero.hand_anim_slot[i]);
  } else {
   enabled=0;
   if(state->item_hands && (i==0 || state->item_hands==2)) enabled=1;
   { Hero *k=((Hero *)&g_hero);
   if(k->hide_item) {
    enabled=0;
    if(((ItemAnimSlot **)g_hero.hand_anim_slot)[i]) ((ItemAnimSlot **)g_hero.hand_anim_slot)[i]->destroy=1;
   } }
   if(enabled) {
    Hero *hero=((Hero *)&g_hero);
    if(!((ItemAnimSlot **)g_hero.hand_anim_slot)[i]) {
     ((ItemAnimSlot **)g_hero.hand_anim_slot)[i]=allocate_moby_animation_slot(hero->moby,g_hero_item_anim_ids[i]);
     ((ItemAnimSlot **)g_hero.hand_anim_slot)[i]->opacity=0.0f;
     ((ItemAnimSlot **)g_hero.hand_anim_slot)[i]->icon=g_moby_classes_l00[g_moby_class_slots_l00[i+1]];
    }
   } else {
    Hero *hero=((Hero *)&g_hero);
    if(!((ItemAnimSlot **)g_hero.hand_anim_slot)[i]) continue;
    if(ApproachValue(&((ItemAnimSlot *)g_hero.hand_anim_slot[i])->opacity,0.0f,0.15f)==0.0f)
     release_moby_animation_slot(hero->moby,&g_hero.hand_anim_slot[i]);
   }
  }
  {
  Hero *hero=((Hero *)&g_hero);
  ItemAnimSlot *slot=((ItemAnimSlot **)g_hero.hand_anim_slot)[i]; if(!slot) continue;
  moby_blending=((PlayerAED68 *)hero->moby)->modes[0]!=((PlayerAED68 *)hero->moby)->modes[1];
  if((int)hero->held_item_anim_blend[0] && !hero->item_anim_fade)
   ApproachValue(&slot->opacity,0.0f,0.15f);
  else if(!slot->destroy) ApproachValue(&slot->opacity,1.0f,0.25f);
  transition.v=0;
  if(moby_blending && g_hero.anim_changing &&
     math_l00_return_argument(slot->modes[1])!=math_l00_return_argument((((PlayerAED68 *)g_hero.moby))->modes[1]))
   transition.v=slot->modes[0]!=slot->modes[1];
  slot->transition=transition.v;
  needs_aim_adjustment=hero_get_item_aim_adjustment(((PlayerAED68 *)state->moby)->modes[1],&aim_adjustment);
  if(needs_aim_adjustment || slot->active) {
   if(aim_adjustment!=0.0f) {
    g_hero_joint_eases.f6d4=0.05f; g_hero_joint_eases.f6d8=0.3f;
    g_hero_joint_eases.f694=aim_adjustment; g_hero_joint_eases.f5e4=aim_adjustment;
    g_hero_joint_eases.f624=0.05f; g_hero_joint_eases.f628=0.3f;
   }
   if(needs_aim_adjustment && (!slot->active || slot->modes[1])) {
     if(slot->modes[0]==slot->modes[1] || slot->progress>0.5f) { slot->modes[0]=slot->modes[1]; slot->ids[0]=slot->ids[1]; }
     slot->progress=0.0f; slot->speed=PER_SEC(4); slot->modes[1]=0; slot->ids[1]=0;
     slot->scale=1.0f; slot->active=1; slot->fading=0;
   }
   if(!needs_aim_adjustment) {
    if(!slot->fading) {
     slot->modes[1]=hero_get_value_or_default(state->moby,((PlayerAED68 *)state->moby)->modes[1]);
     slot->ids[1]=0; slot->fading=1; slot->progress=0; slot->scale=0;
    } else {
     slot->progress+=0.1f; if(slot->progress>1.0f) slot->progress=1.0f;
     if(slot->progress==1.0f) slot->active=0;
    }
   } else slot->scale=1.0f;
   { int k;
   for(k=0;k<2;k++) {
    if(slot->modes[k]<23) { slot->flags[k]=1; slot->buffers[k]=&g_item_small_anim_buffers[i*2+k]; }
    else { slot->flags[k]=0; slot->buffers[k]=&g_item_large_anim_buffers[i*2+k]; }
   }
   }
   AdvanceAndDecodeAnimationFrames(state->moby,slot);
  } else {
   if(!slot->transition) for(j=0;j<2;j++) {
    if(moby_blending && j!=1) continue;
    slot->modes[j]=hero_get_value_or_default(g_hero.moby,(((PlayerAED68 *)g_hero.moby))->modes[j]);
   }
   if(slot->transition) {
    slot->progress+=0.15f;
    if(slot->progress>=1.0f) { slot->modes[0]=slot->modes[1]; slot->ids[0]=slot->ids[1]; slot->transition=0; }
   } else {
    if(!moby_blending) {
     slot->ids[0]=((PlayerAED68 *)state->moby)->ids[0];
     slot->ids[1]=((PlayerAED68 *)state->moby)->ids[1];
     slot->progress=((PlayerAED68 *)state->moby)->progress;
    } else {
     slot->ids[1]=((PlayerAED68 *)state->moby)->ids[1];
     slot->progress=((PlayerAED68 *)state->moby)->progress;
    }
   }
   { int buffer_index;
   for(buffer_index=0;buffer_index<2;buffer_index++) {
    if(slot->modes[buffer_index]<23) { slot->flags[buffer_index]=1; slot->buffers[buffer_index]=&g_item_small_anim_buffers[i*2+buffer_index]; }
    else { slot->flags[buffer_index]=0; slot->buffers[buffer_index]=&g_item_large_anim_buffers[i*2+buffer_index]; }
   }
   }
   AdvanceAndDecodeAnimationFrames(state->moby,slot);
  }
  }
 }
}
