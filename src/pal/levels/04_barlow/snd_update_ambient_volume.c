#include "include_asm.h"

#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
extern float g_camera_l04_position[4];
extern unsigned char *g_ambient_sound_table __attribute__((sda));
extern unsigned char *g_moby_l04_pool __attribute__((sda));
extern SoundVoices g_sound_state;
extern void FastVecSub(float *, float *, void *);
extern void matrix_mul_vec3(float *, float *, void *);
extern float FastVecLength(float *);
extern float math_fabs(float);
extern int snd_compute_falloff(void *, float, float, float);
extern float IntToFloat(int);
extern int FloatToInt(float);
extern int fast_dec_word_timer(int *);
extern int snd_start_from_table_entry(int,int,void *,int);
extern int math_random_int_below(int);
extern int snd_set_slot_field(int,int);
extern void FastVecAdd(float *,float *,void *);
extern void snd_stop_voice(int);
typedef struct { int sound, minTime, maxTime, timer, handle, target; float start, end; } AmbientState;

/* Updates an ambient sound inside a transformed volume, including its voice position. */
void snd_update_ambient_volume_pal(unsigned char *moby)
{
    float pos[4], scale[4], delta[4], extent[4];
    AmbientState *ambient = *(AmbientState **)(moby+8);
    float outer, distance, time, edge;
    int volume, flags;
    VoicePoolRow *slot;
    scale[2] = scale[1] = scale[0] = *(float *)(moby+0xC);
    FastVecSub(pos,g_camera_l04_position,moby+0x40);
    pos[3] = 0;
    matrix_mul_vec3(delta,pos,moby+0x50);
    matrix_mul_vec3(extent,scale,moby+0x50);
    outer = FastVecLength(extent);
    distance = FastVecLength(delta);
    if (distance < outer) {
        flags = 16;
        if (math_fabs(delta[0]) <= 1.0f && math_fabs(delta[1]) <= 1.0f && math_fabs(delta[2]) <= 1.0f) {
            volume = *(int *)(g_ambient_sound_table+ambient->sound*32+12);
        } else {
            if(delta[0]>1.0f) delta[0]=1.0f; else if(delta[0]<-1.0f) delta[0]=-1.0f;
            if(delta[1]>1.0f) delta[1]=1.0f; else if(delta[1]<-1.0f) delta[1]=-1.0f;
            if(delta[2]>1.0f) delta[2]=1.0f; else if(delta[2]<-1.0f) delta[2]=-1.0f;
            edge=FastVecLength(delta);
            volume=snd_compute_falloff(g_ambient_sound_table+ambient->sound*32,distance,edge,outer);
        }
        if(ambient->target!=-1) {
            Moby *target=g_moby_l04_pool+ambient->target*256;
            if(target->oclass==3004) {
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
        if(g_ambient_sound_table[ambient->sound*32+24]) flags=20;
        if((unsigned char *)slot->voice.owner_context!=moby || !slot->voice.state) {
            if(fast_dec_word_timer(&ambient->timer)) {
                ambient->handle=snd_start_from_table_entry(ambient->sound,flags,moby,volume);
                if(ambient->maxTime>0) ambient->timer=(ambient->minTime+math_random_int_below(ambient->maxTime-ambient->minTime))*5e+01f;
            } else ambient->handle=-1;
        }
        if(ambient->handle!=-1) {
            snd_set_slot_field(ambient->handle,volume);
            matrix_mul_vec3(pos,delta,moby+0x10);
            FastVecAdd(pos,pos,moby+0x40);
            qcopy((unsigned char *)g_sound_state.voices[ambient->handle].position.i,pos);
        }
    } else {
        if(ambient->handle!=-1) {
            VoicePoolRow *old_slot = VOICE_ROW(ambient->handle);
            if((unsigned char *)old_slot->voice.owner_context==moby && old_slot->voice.state) snd_stop_voice(ambient->handle);
        }
        ambient->handle=-1;
    }
}

