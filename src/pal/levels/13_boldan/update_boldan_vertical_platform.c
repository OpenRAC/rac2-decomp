#include "names.h"
/* func_PAL_L13_004280E8, the PAL copy of func_L13_004230B0: the same C, where rename func_L00_002D70A0 becomes func_PAL_L00_002D7850; expr 0.016666668f becomes 0.02f; scale I(d,0x74); scale I(d,0x78); lit 6 becomes 5. */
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
extern u8 *cam_alloc_override_slot_pal(int);
extern void cam_end_override(void *);
extern void moby_set_state(void *,int,int);
extern int coll_test_point(void *,int,void *,float);
extern int PlayMobySound(int,int,void *);
extern float math_step_value_toward_target(float *,float *,float,float,float,float);
extern void FastVecSub(void *,void *,void *);
extern void mat_combine_and_store(void *,void *,void *,void *);
void UpdateBoldanVerticalPlatform_pal(Moby *moby) {
    UpdateBoldanVerticalPlatformVars *vars=moby->pvars;
    u8 old_pos[16] __attribute__((aligned(16)));
    u8 old_rot[16] __attribute__((aligned(16)));
    u8 delta[16] __attribute__((aligned(16)));
    int voice_index;
    unsigned int fade, color;
    int tick_phase;
    float phase;
    if(g_hero.state.current==HERO_STATE_LEVITATOR) return;
    qcopy_nc(old_pos,moby->position);
    qcopy_nc(old_rot,moby->rot);
    switch(moby->state) {
    case 0:
        moby->update_dist=255;
        vars->unk_7C=vars->unk_78;
        vars->unk_5C|=1;
        qcopy_nc(vars->unk_90,moby->position);
        qcopy_nc(vars->unk_80,vars->unk_90);
        vars->unk_80[2]=vars->unk_90[2]-vars->unk_68;
        vars->unk_60=(((int)(vars->unk_74) * 5 + 2) / 6);
        moby->state=1;
        vars->sound_id=-1;
        vars->unk_64=0;
        break;
    case 1:
        voice_index=vars->sound_id;
        if(voice_index!=-1) {
            VoicePoolRow *sound = VOICE_ROW(voice_index); if((u8 *)sound->voice.moby==moby && sound->voice.state) snd_stop_voice(voice_index);
        }
        vars->sound_id=-1;
        if(hero_is_current_selected_id(moby)) {
            if(moby->position[2]==vars->unk_90[2]) {
                if(vars->unk_B4) {
                    vars->unk_B8=cam_alloc_override_slot_pal(5);
                    *(float *)((u8 *)((u8 *)vars->unk_B8) + 0)=1.0f;
                    *(float *)((u8 *)((u8 *)vars->unk_B8) + 4)=4.5f;
                    vars->unk_BC=1;
                }
                moby_set_state(moby,2,-1);
            } else {
                if(vars->unk_B4) {
                    vars->unk_B8=cam_alloc_override_slot_pal(5);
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
            voice_index=vars->sound_id;
            if(voice_index!=-1) { VoicePoolRow *sound = VOICE_ROW(voice_index); if((u8 *)sound->voice.moby==moby && sound->voice.state) snd_stop_voice(voice_index); }
            vars->sound_id=-1;
            if(!hero_is_current_selected_id(moby)) moby->state=1;
        } else if(!coll_test_point(moby->position,1,moby,2.8f) ||
            (moby->position[2]<=g_hero.motion.pos[2] || (g_hero.ground_moby!=0 && g_hero.ground_moby==moby) || (g_hit_l13_result && *(short *)(g_hit_l13_result+0xAA)==0xEA3))) {
            { VoicePoolRow *sound = VOICE_ROW(vars->sound_id); if((u8 *)sound->voice.moby!=moby || !sound->voice.state) vars->sound_id=PlayMobySound(0,4,moby); }
            math_step_value_toward_target(&moby->position[2],&vars->unk_64,vars->unk_80[2],0.0028000001f,0.0024f,0.120000005f);
        } else {
            voice_index=vars->sound_id;
            if(voice_index!=-1) { VoicePoolRow *sound = VOICE_ROW(voice_index); if((u8 *)sound->voice.moby==moby && sound->voice.state) snd_stop_voice(voice_index); }
            vars->sound_id=-1;
        }
        break;
    case 3:
        math_step_value_toward_target(&moby->position[2],&vars->unk_64,vars->unk_90[2],0.0028000001f,0.0024f,0.120000005f);
        if(moby->position[2]>=vars->unk_90[2]) {
            if(vars->unk_BC) { cam_end_override(vars->unk_B8); vars->unk_BC=0; }
            voice_index=vars->sound_id;
            if(voice_index!=-1) { VoicePoolRow *sound = VOICE_ROW(voice_index); if((u8 *)sound->voice.moby==moby && sound->voice.state) snd_stop_voice(voice_index); }
            vars->sound_id=-1;
            if(!hero_is_current_selected_id(moby)) { vars->unk_60=(((int)(vars->unk_74) * 5 + 2) / 6); --vars->unk_78; moby->state=1; }
        } else {
            { VoicePoolRow *sound = VOICE_ROW(vars->sound_id); if((u8 *)sound->voice.moby!=moby || !sound->voice.state) vars->sound_id=PlayMobySound(0,4,moby); }
        }
        break;
    case 4:
        voice_index=vars->sound_id;
        if(voice_index!=-1) { VoicePoolRow *sound = VOICE_ROW(voice_index); if((u8 *)sound->voice.moby==moby && sound->voice.state) snd_stop_voice(voice_index); }
        vars->sound_id=-1; break;
    }
    phase=(float)g_game_l13_frame_counter*(0.02f);
    tick_phase=(int)phase;
    phase-=(float)tick_phase;
    if(!(tick_phase&1)) phase=1.0f-phase;
    fade=(int)(phase*255.0f);
    color=(fade<<8)|0x7F000000;
    moby->glow_color=(fade<<16)|color|fade;
    FastVecSub(delta,moby->position,old_pos);
    mat_combine_and_store((u8 *)vars+0x20,delta,old_rot,moby->rot);
}
