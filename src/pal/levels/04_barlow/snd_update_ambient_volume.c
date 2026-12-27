#include "common.h"
#include "structs/camera.h"
#include "game/audio.h"
#include "game/math.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "structs/voice.h"
#include "structs/moby.h"

typedef struct { int sound, minTime, maxTime, timer, handle, target; float start, end; } AmbientState;

extern CameraSystem g_camera_l04;
extern unsigned char *g_level_sounds_l04 __attribute__((sda));
extern Moby *g_moby_pool_start_l04 __attribute__((sda));
extern int snd_compute_falloff(void *, float, float, float);

/* Updates an ambient sound inside a transformed volume, including its voice position. */
void snd_update_ambient_volume_pal(unsigned char *obj)
{
    float pos[4], scale[4], delta[4], extent[4];
    AmbientState *ambient = *(AmbientState **)(obj+8);
    float outer, distance, time, edge;
    int volume, flags;
    VoicePoolRow *slot;
    scale[2] = scale[1] = scale[0] = *(float *)(obj+0xC);
    FastVecSub(pos,g_camera_l04.pos,obj+0x40);
    pos[3] = 0;
    matrix_mul_vec3(delta,pos,(u8 *)obj+0x50);
    matrix_mul_vec3(extent,scale,(u8 *)obj+0x50);
    outer = FastVecLength(extent);
    distance = FastVecLength(delta);
    if (distance < outer) {
        flags = 16;
        if (math_fabs(delta[0]) <= 1.0f && math_fabs(delta[1]) <= 1.0f && math_fabs(delta[2]) <= 1.0f) {
            volume = *(int *)(g_level_sounds_l04+ambient->sound*32+12);
        } else {
            if(delta[0]>1.0f) delta[0]=1.0f; else if(delta[0]<-1.0f) delta[0]=-1.0f;
            if(delta[1]>1.0f) delta[1]=1.0f; else if(delta[1]<-1.0f) delta[1]=-1.0f;
            if(delta[2]>1.0f) delta[2]=1.0f; else if(delta[2]<-1.0f) delta[2]=-1.0f;
            edge=FastVecLength(delta);
            volume=snd_compute_falloff(g_level_sounds_l04+ambient->sound*32,distance,edge,outer);
        }
        if(ambient->target!=-1) {
            Moby *target=&g_moby_pool_start_l04[ambient->target];
            if(target->oclass==MOBY_CLASS_HOVERBIKE_RACE) {
                unsigned char *vars=target->pvars;
                int cap;
                time=*(float *)(vars+0x30C)+*(float *)(vars+0x27C);
                if(ambient->end*(0.020000001f)<time) time=ambient->end*(0.020000001f);
                time-=ambient->start*(0.020000001f);
                if(time<0) time=0;
                cap=FloatToInt(IntToFloat(1024)*(time/((ambient->end-ambient->start)*(0.020000001f))));
                if(cap<volume) volume=cap;
            }
        }
        slot=VOICE_ROW(ambient->handle);
        if(g_level_sounds_l04[ambient->sound*32+24]) flags=20;
        if((unsigned char *)slot->voice.owner_context!=obj || !slot->voice.state) {
            if(fast_dec_word_timer(&ambient->timer)) {
                ambient->handle=snd_start_from_table_entry(ambient->sound,flags,obj,volume);
                if(ambient->maxTime>0) ambient->timer=(ambient->minTime+math_random_int_below(ambient->maxTime-ambient->minTime))*50.0f;
            } else ambient->handle=-1;
        }
        if(ambient->handle!=-1) {
            snd_set_slot_field(ambient->handle,volume);
            matrix_mul_vec3(pos,delta,(u8 *)obj+0x10);
            FastVecAdd(pos,pos,(u8 *)obj+0x40);
            qcopy((unsigned char *)g_sound_state.voices[ambient->handle].position.i,pos);
        }
    } else {
        if(ambient->handle!=-1) {
            VoicePoolRow *oldSlot = VOICE_ROW(ambient->handle);
            if((unsigned char *)oldSlot->voice.owner_context==obj && oldSlot->voice.state) snd_stop_voice(ambient->handle);
        }
        ambient->handle=-1;
    }
}
