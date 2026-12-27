#include "common.h"
#include "structs/collision.h"
#include "units.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/collision.h"
#include "game/math.h"
#include "vector_math.h"
/* Update the vertical platform, its motion sound, and its pulsing tint.
 * State 1 checks the automatic height transitions after handling its trigger.
 */
#include "pvars/boldan_vertical_platform.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern CollisionHit g_collision_hit_l13;
extern int g_level_frame_count_l13 MACRO_ADDR;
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
                    *(float *)((u8 *)(vars->camera))=1.0f;
                    *(float *)((u8 *)(vars->camera) + 4)=4.5f;
                    vars->has_camera=1;
                }
                moby_set_state(moby,2,-1);
            } else {
                if(vars->unk_B4) {
                    vars->camera=cam_alloc_override_slot(5);
                    *(float *)((u8 *)(vars->camera))=1.0f;
                    *(float *)((u8 *)(vars->camera) + 4)=4.5f;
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
            (moby->position[2]<=g_hero.motion.pos[2] || (g_hero.ground_moby!=0 && g_hero.ground_moby==moby) || ((u8 *)g_collision_hit_l13.moby && *(short *)((u8 *)g_collision_hit_l13.moby+0xAA)==0xEA3))) {
            { VoicePoolRow *sound = VOICE_ROW(vars->sound_id); if((u8 *)sound->voice.moby!=moby || !sound->voice.state) vars->sound_id=PlayMobySound(0,4,moby); }
            math_step_value_toward_target(&moby->position[2],&vars->speed,vars->lower_position[2],PER_SEC_SQ(7),PER_SEC_SQ(6),PER_SEC(6));
        } else {
            sound_id=vars->sound_id;
            if(sound_id!=-1) { VoicePoolRow *sound = VOICE_ROW(sound_id); if((u8 *)sound->voice.moby==moby && sound->voice.state) snd_stop_voice(sound_id); }
            vars->sound_id=-1;
        }
        break;
    case 3:
        math_step_value_toward_target(&moby->position[2],&vars->speed,vars->upper_position[2],PER_SEC_SQ(7),PER_SEC_SQ(6),PER_SEC(6));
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
    phase=(float)g_level_frame_count_l13*(1.0f/60.0f);
    whole_seconds=(int)phase;
    phase-=(float)whole_seconds;
    if(!(whole_seconds&1)) phase=1.0f-phase;
    intensity=(int)(phase*255.0f);
    color=(intensity<<8)|0x7F000000;
    moby->glow_color=(intensity<<16)|color|intensity;
    FastVecSub(movement,moby->position,old_position);
    moby_ride_from_poses(&vars->ride,movement,old_rotation,moby->rot);
}
