#include "include_asm.h"

#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/siberius_ship.h"
#include "structs/vector.h"
extern void copy_matrix_rotation(void *,void *);
extern void moby_init_child_from_parent(void *,void *);
extern void euler_rotation_basis(void *,void *);
extern void transform_vector(void *,void *,void *);
extern void multiply_matrix3x3(void *,void *,void *);
extern void func_002A0F48(void *);
extern void FastVecSub(void *,void *,void *);
extern void mat_get_euler_angles(void *,void *);
extern void mat_combine_and_store(void *,void *,void *,void *);
extern f32 ApproachValue(void *,f32,f32);
extern void snd_stop_voice(s32);
extern SoundVoices g_sound_state;
typedef struct { f32 v[4]; } Vec;
extern Vec g_ship_attach_offsets_left[2] __attribute__((sda));
extern Vec g_ship_attach_offsets_right[2] __attribute__((sda));
typedef struct {u8 pad[0x108];u8 *children[2];f32 angles[2];} State;

/* Creates the two side parts and the top attachment of a Siberius ship and keeps them attached to its body every frame. */
void ship_update_attached_parts_pal(Moby *moby)
{
 f32 matrix[16],old_position[4],old_rotation[4],delta[4],rotation[4];
 SiberiusShipVars *vars=moby->pvars;
 Moby *child;
 u8 *child_vars,*sound_slot;
 s32 i,sound_id,side_index;
 Moby *attachment;
 u8 *created_vars;
 State *ship_state=(State *)vars;
 copy_matrix_rotation(matrix,moby->rot_rows);
 qcopy(matrix+12,moby->position);
 matrix[15]=1.0f;
 for(i=0;i<2;i++) {
  child=ship_state->children[i];
  if(child==0) {
   child=CreateMoby(i?0x11e2:0x11e1);
   if(child) {
    moby_init_child_from_parent(child,moby);
    child->flags|=MOBY_HAS_BLOCKS | MOBY_OWN_MATRIX;
    created_vars=child->pvars;
    *(u8 **)(created_vars+8)=created_vars+0x20;
    *(u32 *)(created_vars+0x5c)|=2;
    euler_rotation_basis(child->rot_rows,child->rot);
   }
   ship_state->children[i]=child;
   ship_state->angles[i]=i?1.2f:-1.2f;
  } else {
   qcopy_nc(old_position,child->position);
   qcopy_nc(old_rotation,child->rot);
   transform_vector(child->position,&g_ship_attach_offsets_left[i],matrix);
   qzero_nc(rotation);
   rotation[1]=ship_state->angles[i];
   euler_rotation_basis(child->rot_rows,rotation);
   multiply_matrix3x3(child->rot_rows,matrix,child->rot_rows);
   func_002A0F48(child);
   child_vars=child->pvars;
   FastVecSub(delta,child->position,old_position);
   mat_get_euler_angles(child->rot_rows,child->rot);
   mat_combine_and_store(child_vars+0x20,delta,old_rotation,child->rot);
  }
 }
 attachment=vars->attachment;
 if(attachment==0) {
  attachment=CreateMoby(0xd3b);
  if(attachment) {
   moby_init_child_from_parent(attachment,moby);
   attachment->scale=attachment->pclass->scale*1.1f;
   attachment->flags=(attachment->flags&~MOBY_HAS_BLOCKS)|MOBY_NO_UPDATE | MOBY_OWN_MATRIX;
   vars->attachment=attachment;
  }
 } else if((attachment->flags^1)&1) {
  if(vars->unk_16C8!=0.0f) {
   ApproachValue(&vars->unk_16C4,vars->unk_16C8,0.040000003f);
   if(vars->unk_16C4>=vars->unk_16C8) {
    sound_id=vars->sound_id;
    if(sound_id!=-1) {
     sound_slot=VOICE_ROW(sound_id);
     if((u8 *)((VoicePoolRow *)sound_slot)->voice.moby==moby && ((VoicePoolRow *)sound_slot)->voice.state) snd_stop_voice(sound_id);
    }
    vars->sound_id=-1;
    attachment->in_view=0;
    attachment->flags|=MOBY_HIDDEN;
   }
  }
  side_index=moby->oclass!=0x11d9;
  qcopy(attachment->position,&g_ship_attach_offsets_right[side_index]);
  attachment->position[2]+=vars->unk_16C4;
  transform_vector(attachment->position,attachment->position,matrix);
  *(VecQuad *)old_position=0;
  old_position[2]=1.5707964f;
  euler_rotation_basis(attachment->rot_rows,old_position);
  multiply_matrix3x3(attachment->rot_rows,matrix,attachment->rot_rows);
  func_002A0F48(attachment);
 }
}
