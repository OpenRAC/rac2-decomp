#include "include_asm.h"
#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/siberius_ship.h"
#include "structs/vector.h"
extern void func_2E4DD8(void *,void *);
extern u8 *func_306498(s32);
extern void func_31F9E0(void *,void *);
extern void func_2E4B70(void *,void *);
extern void func_2E47F8(void *,void *,void *);
extern void func_2E4EB8(void *,void *,void *);
extern float func_308EE8(void *);
extern void func_2E4340(void *,void *,void *);
extern void func_3152C0(void *,void *);
extern void func_317618(void *,void *,void *,void *);
extern void func_313DD8(void *,f32,f32);
extern void func_355188(s32);
extern SoundVoices g_sound_state;
typedef struct { f32 v[4]; } Vec;
extern Vec g_ship_attach_offsets_left[2] __attribute__((sda));
extern Vec g_ship_attach_offsets_right[2] __attribute__((sda));
typedef struct {u8 pad[0x108];u8 *children[2];f32 angles[2];} State;
/* Creates the two side parts and the top attachment of a Siberius ship and keeps them attached to its body every frame. */
void ship_update_attached_parts(Moby *moby)
{
 f32 mat[16],oldpos[4],oldrot[4],delta[4],rot[4];
 SiberiusShipVars *vars=moby->pvars;
 Moby *child;
 u8 *part_vars,*sound;
 s32 i,sound_id,side;
 Moby *attachment;
 u8 *new_part_vars;
 State *parts=(State *)vars;
 func_2E4DD8(mat,moby->rot_rows);
 qcopy(mat+12,moby->position);
 mat[15]=1.0f;
 for(i=0;i<2;i++) {
  child=parts->children[i];
  if(child==0) {
   child=func_306498(i?0x11e2 /* moby class 4578 */:0x11e1 /* moby class 4577 */);
   if(child) {
    func_31F9E0(child,moby);
    child->flags|=MOBY_HAS_BLOCKS | MOBY_OWN_MATRIX;
    new_part_vars=child->pvars;
    *(u8 **)(new_part_vars+8)=new_part_vars+0x20;
    *(u32 *)(new_part_vars+0x5c)|=2;
    func_2E4B70(child->rot_rows,child->rot);
   }
   parts->children[i]=child;
   parts->angles[i]=i?1.2f:-1.2f;
  } else {
   qcopy_nc(oldpos,child->position);
   qcopy_nc(oldrot,child->rot);
   func_2E47F8(child->position,&g_ship_attach_offsets_left[i],mat);
   qzero_nc(rot);
   rot[1]=parts->angles[i];
   func_2E4B70(child->rot_rows,rot);
   func_2E4EB8(child->rot_rows,mat,child->rot_rows);
   func_308EE8(child);
   part_vars=child->pvars;
   func_2E4340(delta,child->position,oldpos);
   func_3152C0(child->rot_rows,child->rot);
   func_317618(part_vars+0x20,delta,oldrot,child->rot);
  }
 }
 attachment=vars->attachment;
 if(attachment==0) {
  attachment=func_306498(0xd3b /* moby class 3387 */);
  if(attachment) {
   func_31F9E0(attachment,moby);
   attachment->scale=attachment->pclass->scale*1.1f;
   attachment->flags=(attachment->flags&~MOBY_HAS_BLOCKS)|MOBY_NO_UPDATE | MOBY_OWN_MATRIX;
   vars->attachment=attachment;
  }
 } else if((attachment->flags^1)&1) {
  if(vars->unk_16C8!=0.0f) {
   func_313DD8(&vars->unk_16C4,vars->unk_16C8,1.0f/30.0f);
   if(vars->unk_16C4>=vars->unk_16C8) {
    sound_id=vars->sound_id;
    if(sound_id!=-1) {
     sound=VOICE_ROW(sound_id);
     if((u8 *)((VoicePoolRow *)sound)->voice.moby==moby && ((VoicePoolRow *)sound)->voice.state) func_355188(sound_id);
    }
    vars->sound_id=-1;
    attachment->in_view=0;
    attachment->flags|=MOBY_HIDDEN;
   }
  }
  side=moby->oclass!=0x11d9 /* moby class 4569 */;
  qcopy(attachment->position,&g_ship_attach_offsets_right[side]);
  attachment->position[2]+=vars->unk_16C4;
  func_2E47F8(attachment->position,attachment->position,mat);
  *(VecQuad *)oldpos=0;
  oldpos[2]=1.5707964f;
  func_2E4B70(attachment->rot_rows,oldpos);
  func_2E4EB8(attachment->rot_rows,mat,attachment->rot_rows);
  func_308EE8(attachment);
 }
}
