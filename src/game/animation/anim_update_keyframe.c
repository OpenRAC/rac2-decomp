#include "common.h"
#include "structs/ui.h"

extern void keyframes_start(u8 *,int);
extern float math_eval_cubic_hermite(float, float, float, float, float);
/* Moves an animation forward or backward, finds the two keyframes around its position and blends between them. At the end it stops, repeats or reverses. */
void keyframes_update(UiKeyframes *anim, int advance)
{
 int hiIdx, loIdx, i;
 float blend, *keys;
 if (!anim->running) return;
 loIdx=0;hiIdx=0;
 if (anim->direction==1) {
  float value=anim->time;
  if (advance) value+=anim->speed;
  anim->time=value;
  anim->running=value<=1.0f;
  value=value<=1.0f?value:1.0f;
  anim->time=value;
  for(i=0,keys=(float *)anim->key_times;i<anim->key_count;i++) {
   int next=hiIdx+1;
   if(next<anim->key_count && keys[hiIdx]<=value) {loIdx=hiIdx;hiIdx=next;} else break;
  }
 } else {
  float value=anim->time;
  if(advance) value-=anim->speed;
  anim->time=value;
  anim->running=value>=0.0f;
  value=value>=0.0f?value:0.0f;
  anim->time=value;
  keys=(float *)anim->key_times;
  hiIdx=anim->key_count-1;loIdx=hiIdx;
  { int j; for(j=hiIdx;j>0;j--) {
   int next=loIdx-1;
   if(next>=0 && value<=anim->key_times[loIdx]) {hiIdx=loIdx;loIdx=next;} else break;
  }}
 }
 blend=math_eval_cubic_hermite((anim->time-anim->key_times[loIdx])/(anim->key_times[hiIdx]-anim->key_times[loIdx]),0.0f,anim->ease_out[0],anim->ease_out[3],1.0f);
 if((int)anim->target) {
  char *target=anim->setter;char *vt=*(char **)target;
  ((void (*)(void *,int,void *,void *,float))*(void **)(vt+0x14))(target+*(short *)(vt+0x10),(int)anim->target,anim->keys[loIdx],anim->keys[hiIdx],blend);
 }
 if(!anim->running) {
  switch(anim->loop) {
   case 0:break;
   case 1:keyframes_start((u8 *)anim,anim->direction);break;
   case 2:anim->direction=anim->direction==1?-1:1;keyframes_start((u8 *)anim,anim->direction);break;
  }
 }
}
