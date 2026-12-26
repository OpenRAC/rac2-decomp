#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/moby.h"
#include "vector_math.h"

#include "pvars/rotating_platform.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"

typedef struct { VecQuad position,angles,delta,step; } RotatingMoverWorkspace;
extern char *g_moby_instance_table MACRO_ADDR;

/* Moves and turns a platform when its switch is on, and carries a linked object along with it (PAL: 50 Hz speeds). */
void rotating_platform_update_pal(Moby *object)
{
    RotatingMoverWorkspace local;
    RotatingPlatformVars *state=object->pvars;
    char *target;
    VoicePoolRow *sound;
    qcopy(&local.position,object->position);
    qcopy(&local.angles,object->rot);
    if(object->state==0) {
        object->update_dist=0xff;
        object->state=1;
        state->sound=-1;
        if(object->oclass==0x10fc) {
            object->collision=0;
            object->flags=(object->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xefff;
        }
    }
    if(object->state==1 && *(unsigned char *)(g_moby_instance_table+(state->linked_moby<<8)+0x20)==2) object->state=2;
    if(object->state==2) {
        if(state->has_started==0) {
            if(object->oclass==0x10fe) {
                object->rot[2]=fast_subtract_rotations(object->rot[2],PAL_SPEED(0.004537856f));
                vec_scale_to_length(&local.step,object->rot_rows,0.064f);
                FastVecAdd(object->position,&local.step,object->position);
            }
            if(object->oclass==0x10fd) {
                object->rot[2]=fast_subtract_rotations(object->rot[2],PAL_SPEED(0.00450295f));
                vec_scale_to_length(&local.step,object->rot_rows,PAL_SPEED(PER_SEC(2)));
                FastVecAdd(object->position,&local.step,object->position);
            }
            if(object->oclass==0x10fc) {
                object->rot[2]=fast_subtract_rotations(object->rot[2],PAL_SPEED(0.004537856f));
                vec_scale_to_length(&local.step,object->rot_rows,PAL_SPEED(PER_SEC_SQ(156)));
                FastVecAdd(object->position,&local.step,object->position);
                FastVecAdd(g_moby_instance_table+state->linked_moby*0x100+0x10,&local.step,g_moby_instance_table+state->linked_moby*0x100+0x10);
                sound=VOICE_ROW(state->sound);
                if(((char *)sound->voice.moby)!=object || sound->voice.state==VOICE_FREE) state->sound=PlayMobySound(0,4,object);
            }
        } else {
            if(object->oclass==0x10fe) {
                object->rot[2]=FastAddRotations(object->rot[2],PAL_SPEED(0.004537856f));
                vec_scale_to_length(&local.step,object->rot_rows,-1.0f);
                vec_scale_to_length(&local.step,&local.step,0.064f);
                FastVecAdd(object->position,&local.step,object->position);
            }
            if(object->oclass==0x10fd) {
                object->rot[2]=FastAddRotations(object->rot[2],PAL_SPEED(0.004537856f));
                vec_scale_to_length(&local.step,object->rot_rows,-1.0f);
                vec_scale_to_length(&local.step,&local.step,PAL_SPEED(PER_SEC(2)));
                FastVecAdd(object->position,&local.step,object->position);
            }
            if(object->oclass==0x10fc) {
                object->rot[2]=FastAddRotations(object->rot[2],PAL_SPEED(0.004537856f));
                vec_scale_to_length(&local.step,object->rot_rows,-1.0f);
                vec_scale_to_length(&local.step,&local.step,PAL_SPEED(PER_SEC_SQ(156)));
                FastVecAdd(object->position,&local.step,object->position);
                FastVecAdd(g_moby_instance_table+state->linked_moby*0x100+0x10,&local.step,g_moby_instance_table+state->linked_moby*0x100+0x10);
            }
        }
    }
    FastVecSub(&local.delta,object->position,&local.position);
    moby_ride_from_poses(&state->ride,&local.delta,&local.angles,object->rot);
}
