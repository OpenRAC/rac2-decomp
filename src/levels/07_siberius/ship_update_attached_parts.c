#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/siberius_ship.h"
#include "structs/vector.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"
typedef struct { f32 v[4]; } Vec;
extern Vec g_ship_attach_offsets_left[2] __attribute__((sda));
extern Vec g_ship_attach_offsets_right[2] __attribute__((sda));
typedef struct {u8 pad[0x108];u8 *children[2];f32 angles[2];} ShipAttachedPartsState;
/* Creates the two side parts and the top attachment of a Siberius ship and keeps them attached to its body every frame. */
void ship_update_attached_parts(Moby *moby)
{
 f32 mat[16],oldpos[4],oldrot[4],delta[4],rot[4];
 SiberiusShipVars *vars=moby->pvars;
 Moby *child;
 SiberiusShipVars *part_vars;
 VoicePoolRow *sound;
 s32 i,sound_id,side;
 Moby *attachment;
 SiberiusShipVars *new_part_vars;
 ShipAttachedPartsState *parts=(ShipAttachedPartsState *)vars;
 copy_matrix_rotation(mat,moby->rot_rows);
 qcopy(mat+12,moby->position);
 mat[15]=1.0f;
 for(i=0;i<2;i++) {
  child=parts->children[i];
  if(child==0) {
   child=CreateMoby(i?0x11e2 /* moby class 4578 */:0x11e1 /* moby class 4577 */);
   if(child) {
    moby_init_child_from_parent(child,moby);
    child->flags|=MOBY_HAS_BLOCKS | MOBY_OWN_MATRIX;
    new_part_vars=child->pvars;
    new_part_vars->blocks.ride=new_part_vars->pad_020;
    new_part_vars->draw_flags|=2;
    euler_rotation_basis(child->rot_rows,child->rot);
   }
   parts->children[i]=child;
   parts->angles[i]=i?1.2f:-1.2f;
  } else {
   qcopy_nc(oldpos,child->position);
   qcopy_nc(oldrot,child->rot);
   transform_vector(child->position,&g_ship_attach_offsets_left[i],mat);
   qzero_nc(rot);
   rot[1]=parts->angles[i];
   euler_rotation_basis(child->rot_rows,rot);
   multiply_matrix3x3(child->rot_rows,mat,child->rot_rows);
   refresh_moby_spatial_bounds(child);
   part_vars=child->pvars;
   FastVecSub(delta,child->position,oldpos);
   mat_get_euler_angles(child->rot_rows,child->rot);
   moby_ride_from_poses(part_vars->pad_020,delta,oldrot,child->rot);
  }
 }
 attachment=vars->attachment;
 if(attachment==0) {
  attachment=CreateMoby(0xd3b /* moby class 3387 */);
  if(attachment) {
   moby_init_child_from_parent(attachment,moby);
   attachment->scale=attachment->pclass->scale*1.1f;
   attachment->flags=(attachment->flags&~MOBY_HAS_BLOCKS)|MOBY_NO_UPDATE | MOBY_OWN_MATRIX;
   vars->attachment=attachment;
  }
 } else if((attachment->flags^1)&1) {
  if(vars->tilt_goal!=0.0f) {
   ApproachValue(&vars->tilt,vars->tilt_goal,1.0f/30.0f);
   if(vars->tilt>=vars->tilt_goal) {
    sound_id=vars->sound_id;
    if(sound_id!=-1) {
     sound=VOICE_ROW(sound_id);
     if((u8 *)sound->voice.moby==moby && sound->voice.state) snd_stop_voice(sound_id);
    }
    vars->sound_id=-1;
    attachment->in_view=0;
    attachment->flags|=MOBY_HIDDEN;
   }
  }
  side=moby->oclass!=MOBY_CLASS_SIBERIUS_SHIP;
  qcopy(attachment->position,&g_ship_attach_offsets_right[side]);
  attachment->position[2]+=vars->tilt;
  transform_vector(attachment->position,attachment->position,mat);
  *(VecQuad *)oldpos=0;
  oldpos[2]=(PI / 2);
  euler_rotation_basis(attachment->rot_rows,oldpos);
  multiply_matrix3x3(attachment->rot_rows,mat,attachment->rot_rows);
  refresh_moby_spatial_bounds(attachment);
 }
}
