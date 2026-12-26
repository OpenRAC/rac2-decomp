#include "include_asm.h"

#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SweepingLaserVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 target[4];
    /* 0x20 */ u8 pad_20[0x4];
    /* 0x24 */ s32 sound;
    /* 0x28 */ s32 handle;
} SweepingLaserVars;

typedef struct { int a,b,c,d; } __attribute__((aligned(16))) Quad16;
typedef struct { Quad16 vector; int owner,flags; unsigned char enabled,kind; unsigned short id; float distance; int active; } CollisionRequest;
typedef struct { VecQuad beam; CollisionRequest request; VecQuad closest; } LaserWorkspace;
extern SoundVoices g_sound_state;
extern char *g_aim_target_moby;
extern char *g_sweeping_laser_target_a MACRO_ADDR;
extern char *g_sweeping_laser_target_b MACRO_ADDR;
extern Quad16 g_particle_template MACRO_ADDR;
extern float FastAddRotations(float,float);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecAdd(void *,void *,void *);
extern int snd_play_from_class_bank(int,int,char *,int);
extern float vec_spring_to_target(void *,void *,void *,float,float,float);
extern float vec_distance_xy(void *,void *);
extern void moby_set_state(unsigned char *,int,int);
extern void gfx_add_draw_callback_first(void (*)(void *),void *);
extern void DrawBeamQuads(void *);
extern void make_hit_descriptor(char *,int,int,float,Quad16 *);
extern int CollLine(void *,void *,int,void *,void *);
extern float math_closest_point_on_segment(void *,void *,void *,void *);
extern void tracked_moby_set_state_pal(int,int);
extern void global_object_start_pal(char *,int);

/* Swings a laser beam between two points, plays its sound, and hurts whatever the beam touches (PAL: 50 Hz rates). */
void sweeping_laser_update_pal(Moby *object)
{
    LaserWorkspace local;
    SweepingLaserVars *state=object->pvars;
    Moby *target;
    char *hit_voice,*voice_b,*voice_a;
    int handle;
    switch(object->state) {
    case 0:
        object->position[2]+=0.57f;
        qcopy(state,object->position);
        ((float *)&local.beam)[0]=FastCos(FastAddRotations(object->rot[2],1.570796490f))*9.5f;
        ((float *)&local.beam)[1]=FastSin(FastAddRotations(object->rot[2],1.570796490f))*9.5f;
        ((float *)&local.beam)[2]=0.0f;
        FastVecAdd(state->target,((float *)&local.beam),object->position);
        state->sound=-1;
        state->handle=-1;
        moby_set_state((unsigned char *)object,1,-1);
        break;
    case 1:
        voice_a=VOICE_ROW(state->sound);
        if(((char *)((VoicePoolRow *)voice_a)->voice.moby)!=object || (((VoicePoolRow *)voice_a)->voice.state)==VOICE_FREE) state->sound=snd_play_from_class_bank(0,4,object,0x113a);
        vec_spring_to_target(object->position,state->target,(char *)state+0x20,0.0016000001f,0.0032000002f,0.080000006f);
        if(vec_distance_xy(object->position,state->target)<0.040000003f) moby_set_state((unsigned char *)object,2,-1);
        break;
    case 2:
        voice_b=VOICE_ROW(state->sound);
        if(((char *)((VoicePoolRow *)voice_b)->voice.moby)!=object || (((VoicePoolRow *)voice_b)->voice.state)==VOICE_FREE) state->sound=snd_play_from_class_bank(0,4,object,0x113a);
        vec_spring_to_target(object->position,state,(char *)state+0x20,0.0016000001f,0.0032000002f,0.080000006f);
        if(vec_distance_xy(object->position,state)<0.040000003f) moby_set_state((unsigned char *)object,1,-1);
        break;
    }
    gfx_add_draw_callback_first(DrawBeamQuads,object);
    make_hit_descriptor((char *)&local.request,(int)object,1,4.0f,&g_particle_template);
    local.request.id=(u16)object->oclass;
    ((float *)&local.beam)[0]=FastCos(object->rot[2])*25.0f;
    ((float *)&local.beam)[1]=FastSin(object->rot[2])*25.0f;
    ((float *)&local.beam)[2]=0.0f;
    FastVecAdd(((float *)&local.beam),object->position,((float *)&local.beam));
    if(CollLine(object->position,((float *)&local.beam),0,object,&local.request)!=0 && g_aim_target_moby==g_hero.moby) {
        handle=state->handle;
        if(handle!=-1) {
            hit_voice=VOICE_ROW(handle);
            if(((char *)((VoicePoolRow *)hit_voice)->voice.moby)==object && (((VoicePoolRow *)hit_voice)->voice.state)!=VOICE_FREE) goto sound_ready;
        }
        state->handle=snd_play_from_class_bank(1,0,object,0x113a);
    }
sound_ready:
    target=g_sweeping_laser_target_a;
    if(target==0) target=g_sweeping_laser_target_b;
    if(target!=0) {
        math_closest_point_on_segment(&local.closest,object->position,((float *)&local.beam),target->position);
        if(vec_distance_xy(&local.closest,target->position)<0.15f) {
            if(target->oclass==MOBY_CLASS_SPIDER_BOT) {
                if(target->state!=5) tracked_moby_set_state_pal(1,2);
            } else if(target->state!=5) global_object_start_pal((char *)1,2);
        }
    }
}

