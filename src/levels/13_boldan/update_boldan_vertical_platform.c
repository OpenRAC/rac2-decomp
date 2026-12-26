/* Update the vertical platform, its motion sound, and its pulsing tint.
 * State 1 checks the automatic height transitions after handling its trigger.
 */
#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateBoldanVerticalPlatformVars {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ u8 pad_6C[0x8];
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ f32 unk_80[4];
    /* 0x90 */ f32 unk_90[4];
    /* 0xA0 */ u8 pad_A0[0x10];
    /* 0xB0 */ s32 sound_id;
    /* 0xB4 */ s32 unk_B4;
    /* 0xB8 */ void *unk_B8;
    /* 0xBC */ s32 unk_BC;
} UpdateBoldanVerticalPlatformVars;

extern SoundVoices g_sound_state NOT_SDA;
extern u8 *g_hit_l13_result;
extern int g_game_l13_frame_counter MACRO_ADDR;
extern void snd_stop_voice(int);
extern int hero_is_current_selected_id(void *);
extern u8 *cam_alloc_override_slot(int);
extern void cam_end_override(void *);
extern void moby_set_state(void *,int,int);
extern int coll_test_point(void *,int,void *,float);
extern int PlayMobySound(int,int,void *);
extern float math_step_value_toward_target(float *,float *,float,float,float,float);
extern void FastVecSub(void *,void *,void *);
extern void mat_combine_and_store(void *,void *,void *,void *);
/* Moves a platform between its starting height and a point one travel distance below, toward the
   player or when ridden, with a looping sound and an optional camera override. It also pulses
   the platform's tint on a one-second cycle. */
void UpdateBoldanVerticalPlatform(Moby *moby) {
    UpdateBoldanVerticalPlatformVars *vars=moby->pvars;
    u8 old_position[16] __attribute__((aligned(16)));
    u8 old_rotation[16] __attribute__((aligned(16)));
    u8 movement[16] __attribute__((aligned(16)));
    int sound_id;
    unsigned int intensity, color;
    int whole_seconds;
    float phase;
    if(g_hero.state.current==HERO_STATE_LEVITATOR) return;
    qcopy_nc(old_position,moby->position);
    qcopy_nc(old_rotation,moby->rot);
    switch(moby->state) {
    case 0:
        moby->update_dist=255;
        vars->unk_7C=vars->unk_78;
        vars->unk_5C|=1;
        qcopy_nc(vars->unk_90,moby->position);
        qcopy_nc(vars->unk_80,vars->unk_90);
        vars->unk_80[2]=vars->unk_90[2]-vars->unk_68;
        vars->unk_60=vars->unk_74;
        moby->state=1;
        vars->sound_id=-1;
        vars->unk_64=0;
        break;
    case 1:
        sound_id=vars->sound_id;
        if(sound_id!=-1) {
            VoicePoolRow *sound = VOICE_ROW(sound_id); if((u8 *)sound->voice.moby==moby && sound->voice.state) snd_stop_voice(sound_id);
        }
        vars->sound_id=-1;
        if(hero_is_current_selected_id(moby)) {
            if(moby->position[2]==vars->unk_90[2]) {
                if(vars->unk_B4) {
                    vars->unk_B8=cam_alloc_override_slot(5);
                    *(float *)((u8 *)((u8 *)vars->unk_B8) + 0)=1.0f;
                    *(float *)((u8 *)((u8 *)vars->unk_B8) + 4)=4.5f;
                    vars->unk_BC=1;
                }
                moby_set_state(moby,2,-1);
            } else {
                if(vars->unk_B4) {
                    vars->unk_B8=cam_alloc_override_slot(5);
                    *(float *)((u8 *)((u8 *)vars->unk_B8) + 0)=1.0f;
                    *(float *)((u8 *)((u8 *)vars->unk_B8) + 4)=4.5f;
                    vars->unk_BC=1;
                }
                moby_set_state(moby,3,-1);
            }
        }
        {
            if(moby->position[2]-g_hero.motion.pos[2]>vars->unk_68*0.5f && moby->position[2]==vars->unk_90[2]) moby_set_state(moby,2,-1);
            else if(moby->position[2]-g_hero.motion.pos[2]<-vars->unk_68*0.5f && moby->position[2]==vars->unk_80[2] && g_hero.state.current!=HERO_STATE_LEVITATOR) moby_set_state(moby,3,-1);
        }
        break;
    case 2:
        if(moby->position[2]<=vars->unk_80[2]) {
            if(vars->unk_BC) { cam_end_override(vars->unk_B8); vars->unk_BC=0; }
            sound_id=vars->sound_id;
            if(sound_id!=-1) { VoicePoolRow *sound = VOICE_ROW(sound_id); if((u8 *)sound->voice.moby==moby && sound->voice.state) snd_stop_voice(sound_id); }
            vars->sound_id=-1;
            if(!hero_is_current_selected_id(moby)) moby->state=1;
        } else if(!coll_test_point(moby->position,1,moby,2.8f) ||
            (moby->position[2]<=g_hero.motion.pos[2] || (g_hero.ground_moby!=0 && g_hero.ground_moby==moby) || (g_hit_l13_result && *(short *)(g_hit_l13_result+0xAA)==0xEA3))) {
            { VoicePoolRow *sound = VOICE_ROW(vars->sound_id); if((u8 *)sound->voice.moby!=moby || !sound->voice.state) vars->sound_id=PlayMobySound(0,4,moby); }
            math_step_value_toward_target(&moby->position[2],&vars->unk_64,vars->unk_80[2],0.00194444449f,0.00166666671f,0.100000009f);
        } else {
            sound_id=vars->sound_id;
            if(sound_id!=-1) { VoicePoolRow *sound = VOICE_ROW(sound_id); if((u8 *)sound->voice.moby==moby && sound->voice.state) snd_stop_voice(sound_id); }
            vars->sound_id=-1;
        }
        break;
    case 3:
        math_step_value_toward_target(&moby->position[2],&vars->unk_64,vars->unk_90[2],0.00194444449f,0.00166666671f,0.100000009f);
        if(moby->position[2]>=vars->unk_90[2]) {
            if(vars->unk_BC) { cam_end_override(vars->unk_B8); vars->unk_BC=0; }
            sound_id=vars->sound_id;
            if(sound_id!=-1) { VoicePoolRow *sound = VOICE_ROW(sound_id); if((u8 *)sound->voice.moby==moby && sound->voice.state) snd_stop_voice(sound_id); }
            vars->sound_id=-1;
            if(!hero_is_current_selected_id(moby)) { vars->unk_60=vars->unk_74; --vars->unk_78; moby->state=1; }
        } else {
            { VoicePoolRow *sound = VOICE_ROW(vars->sound_id); if((u8 *)sound->voice.moby!=moby || !sound->voice.state) vars->sound_id=PlayMobySound(0,4,moby); }
        }
        break;
    case 4:
        sound_id=vars->sound_id;
        if(sound_id!=-1) { VoicePoolRow *sound = VOICE_ROW(sound_id); if((u8 *)sound->voice.moby==moby && sound->voice.state) snd_stop_voice(sound_id); }
        vars->sound_id=-1; break;
    }
    phase=(float)g_game_l13_frame_counter*(1.0f/60.0f);
    whole_seconds=(int)phase;
    phase-=(float)whole_seconds;
    if(!(whole_seconds&1)) phase=1.0f-phase;
    intensity=(int)(phase*255.0f);
    color=(intensity<<8)|0x7F000000;
    moby->glow_color=(intensity<<16)|color|intensity;
    FastVecSub(movement,moby->position,old_position);
    mat_combine_and_store((u8 *)vars+0x20,movement,old_rotation,moby->rot);
}
