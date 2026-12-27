#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/render.h"
#include "globals/particle_template.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern void moby_set_state(struct Moby *moby, int new_state, int sub_state);

#include "pvars/sweeping_laser.h"

typedef struct { VecQuad beam; HitInfo request; VecQuad closest; } LaserWorkspace;
extern CollisionHit g_collision_hit_l16;
extern char *g_hud_timer_a_state_l16 MACRO_ADDR;
extern char *g_sweeping_laser_target_b MACRO_ADDR;
extern Vec4 g_zero_vector_l16 MACRO_ADDR;
extern void DrawBeamQuads(void *);
extern void make_hit_descriptor(char *,int,int,float,ParticleTemplate *);
extern void tracked_moby_set_state_pal(int,int);
extern void global_object_start_pal(char *,int);

/* Swings a laser beam between two points, plays its sound, and hurts whatever the beam touches (PAL: 50 Hz rates). */
void sweeping_laser_update_pal(Moby *object)
{
    LaserWorkspace local;
    SweepingLaserVars *state=object->pvars;
    Moby *target;
    VoicePoolRow *hit_voice;
    VoicePoolRow *voice_b;
    VoicePoolRow *voice_a;
    int handle;
    switch(object->state) {
    case 0:
        object->position[2]+=0.57f;
        qcopy(state,object->position);
        ((float *)&local.beam)[0]=FastCos(FastAddRotations(object->rot[2],DEG(90)))*9.5f;
        ((float *)&local.beam)[1]=FastSin(FastAddRotations(object->rot[2],DEG(90)))*9.5f;
        ((float *)&local.beam)[2]=0.0f;
        FastVecAdd(state->target,((float *)&local.beam),object->position);
        state->sound=-1;
        state->handle=-1;
        moby_set_state((unsigned char *)object,1,-1);
        break;
    case 1:
        voice_a=VOICE_ROW(state->sound);
        if((voice_a->voice.moby)!=object || voice_a->voice.state==VOICE_FREE) state->sound=snd_play_from_class_bank(0,4,object,0x113a);
        vec_spring_to_target(object->position,state->target,&state->velocity,PAL_ACCEL(PER_SEC_SQ(4)),PAL_ACCEL(PER_SEC_SQ(8)),PAL_SPEED(PER_SEC(4)));
        if(vec_distance_xy(object->position,state->target)<PAL_SPEED(PER_SEC(2))) moby_set_state((unsigned char *)object,2,-1);
        break;
    case 2:
        voice_b=VOICE_ROW(state->sound);
        if((voice_b->voice.moby)!=object || voice_b->voice.state==VOICE_FREE) state->sound=snd_play_from_class_bank(0,4,object,0x113a);
        vec_spring_to_target(object->position,state,&state->velocity,PAL_ACCEL(PER_SEC_SQ(4)),PAL_ACCEL(PER_SEC_SQ(8)),PAL_SPEED(PER_SEC(4)));
        if(vec_distance_xy(object->position,state)<PAL_SPEED(PER_SEC(2))) moby_set_state((unsigned char *)object,1,-1);
        break;
    }
    gfx_add_draw_callback_first(DrawBeamQuads,object);
    make_hit_descriptor((char *)&local.request,(int)object,1,4.0f,(ParticleTemplate *)&g_zero_vector_l16);
    local.request.source_class=(u16)object->oclass;
    ((float *)&local.beam)[0]=FastCos(object->rot[2])*25.0f;
    ((float *)&local.beam)[1]=FastSin(object->rot[2])*25.0f;
    ((float *)&local.beam)[2]=0.0f;
    FastVecAdd(((float *)&local.beam),object->position,((float *)&local.beam));
    if(CollLine(object->position,((float *)&local.beam),0,object,&local.request)!=0 && (char *)g_collision_hit_l16.moby==g_hero.moby) {
        handle=state->handle;
        if(handle!=-1) {
            hit_voice=VOICE_ROW(handle);
            if((hit_voice->voice.moby)==object && hit_voice->voice.state!=VOICE_FREE) goto sound_ready;
        }
        state->handle=snd_play_from_class_bank(1,0,object,0x113a);
    }
sound_ready:
    target=g_hud_timer_a_state_l16;
    if(target==0) target=g_sweeping_laser_target_b;
    if(target!=0) {
        math_closest_point_on_segment(&local.closest,object->position,((float *)&local.beam),target->position);
        if(vec_distance_xy(&local.closest,target->position)<0.15f) {
            if(target->oclass==MOBY_CLASS_SPIDER_BOT) {
                if(target->state!=5) tracked_moby_set_state_pal(1,2);
            } else if(target->state!=5) global_object_start_pal(1,2);
        }
    }
}
