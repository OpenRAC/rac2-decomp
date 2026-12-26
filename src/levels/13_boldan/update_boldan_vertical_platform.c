/* Update the vertical platform, its motion sound, and its pulsing tint.
 * State 1 checks the automatic height transitions after handling its trigger.
 */
#include "common.h"
#include "pvars/boldan_vertical_platform.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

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
    BoldanVerticalPlatformVars *vars=moby->pvars;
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
        vars->uses=vars->uses_left;
        vars->ride.flags|=1;
        qcopy_nc(vars->upper_position,moby->position);
        qcopy_nc(vars->lower_position,vars->upper_position);
        vars->lower_position[2]=vars->upper_position[2]-vars->travel;
        vars->delay_left=vars->delay;
        moby->state=1;
        vars->sound_id=-1;
        vars->speed=0;
        break;
    case 1:
        sound_id=vars->sound_id;
        if(sound_id!=-1) {
            VoicePoolRow *sound = VOICE_ROW(sound_id); if((u8 *)sound->voice.moby==moby && sound->voice.state) snd_stop_voice(sound_id);
        }
        vars->sound_id=-1;
        if(hero_is_current_selected_id(moby)) {
            if(moby->position[2]==vars->upper_position[2]) {
                if(vars->unk_B4) {
                    vars->camera=cam_alloc_override_slot(5);
                    *(float *)((u8 *)((u8 *)vars->camera) + 0)=1.0f;
                    *(float *)((u8 *)((u8 *)vars->camera) + 4)=4.5f;
                    vars->has_camera=1;
                }
                moby_set_state(moby,2,-1);
            } else {
                if(vars->unk_B4) {
                    vars->camera=cam_alloc_override_slot(5);
                    *(float *)((u8 *)((u8 *)vars->camera) + 0)=1.0f;
                    *(float *)((u8 *)((u8 *)vars->camera) + 4)=4.5f;
                    vars->has_camera=1;
                }
                moby_set_state(moby,3,-1);
            }
        }
        {
            if(moby->position[2]-g_hero.motion.pos[2]>vars->travel*0.5f && moby->position[2]==vars->upper_position[2]) moby_set_state(moby,2,-1);
            else if(moby->position[2]-g_hero.motion.pos[2]<-vars->travel*0.5f && moby->position[2]==vars->lower_position[2] && g_hero.state.current!=HERO_STATE_LEVITATOR) moby_set_state(moby,3,-1);
        }
        break;
    case 2:
        if(moby->position[2]<=vars->lower_position[2]) {
            if(vars->has_camera) { cam_end_override(vars->camera); vars->has_camera=0; }
            sound_id=vars->sound_id;
            if(sound_id!=-1) { VoicePoolRow *sound = VOICE_ROW(sound_id); if((u8 *)sound->voice.moby==moby && sound->voice.state) snd_stop_voice(sound_id); }
            vars->sound_id=-1;
            if(!hero_is_current_selected_id(moby)) moby->state=1;
        } else if(!coll_test_point(moby->position,1,moby,2.8f) ||
            (moby->position[2]<=g_hero.motion.pos[2] || (g_hero.ground_moby!=0 && g_hero.ground_moby==moby) || (g_hit_l13_result && *(short *)(g_hit_l13_result+0xAA)==0xEA3))) {
            { VoicePoolRow *sound = VOICE_ROW(vars->sound_id); if((u8 *)sound->voice.moby!=moby || !sound->voice.state) vars->sound_id=PlayMobySound(0,4,moby); }
            math_step_value_toward_target(&moby->position[2],&vars->speed,vars->lower_position[2],0.00194444449f,0.00166666671f,0.100000009f);
        } else {
            sound_id=vars->sound_id;
            if(sound_id!=-1) { VoicePoolRow *sound = VOICE_ROW(sound_id); if((u8 *)sound->voice.moby==moby && sound->voice.state) snd_stop_voice(sound_id); }
            vars->sound_id=-1;
        }
        break;
    case 3:
        math_step_value_toward_target(&moby->position[2],&vars->speed,vars->upper_position[2],0.00194444449f,0.00166666671f,0.100000009f);
        if(moby->position[2]>=vars->upper_position[2]) {
            if(vars->has_camera) { cam_end_override(vars->camera); vars->has_camera=0; }
            sound_id=vars->sound_id;
            if(sound_id!=-1) { VoicePoolRow *sound = VOICE_ROW(sound_id); if((u8 *)sound->voice.moby==moby && sound->voice.state) snd_stop_voice(sound_id); }
            vars->sound_id=-1;
            if(!hero_is_current_selected_id(moby)) { vars->delay_left=vars->delay; --vars->uses_left; moby->state=1; }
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
    mat_combine_and_store(&vars->ride,movement,old_rotation,moby->rot);
}
