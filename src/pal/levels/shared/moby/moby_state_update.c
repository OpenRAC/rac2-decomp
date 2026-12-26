#include "names.h"
/* func_PAL_L16_003C6A00, the PAL copy of func_L16_003C2C08: the same C, where rename func_L14_004272D8 becomes func_PAL_L14_0042C988; rename func_00288E18 becomes func_PAL_00289730; rename func_0032DA58 becomes func_PAL_0032F3B8; rename func_002B0A68 becomes func_PAL_002B15D8; rename func_L00_0030DD70 becomes func_PAL_L00_0030FBC0. */
#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
typedef struct {
    int table_index; u8 pad04[12]; float origin[4];
    float angle, angular_speed; int counter, timer; u8 pad30[16];
    int flags, sound; float amount;
} ObjectState;
extern u8 g_moby_group_flags[];
extern SoundVoices g_sound_state;
extern int g_current_map_index MACRO_ADDR;
extern u16 g_state_update_id NOT_SDA;
extern int g_hero_l16_block_flag MACRO_ADDR;
extern u8 *g_moby_instance_table __attribute__((sda));
extern float g_moby_l16_push_scale __attribute__((sda));
extern float g_moby_pulse_speed_a __attribute__((sda));
extern u32 g_moby_pulse_colors[] MACRO_ADDR;
extern u32 colorFirst[] SDATA(D_L16_001B02C0);
extern float g_moby_pulse_speed_b MACRO_ADDR;

extern char g_str_moby_format[];
extern int g_frame_l16_counter MACRO_ADDR;
extern int g_last_frame_counter MACRO_ADDR;
typedef struct {
    u8 pad[0x160]; float strength; int pad164;
    int duration, timer; u8 pad170[0x10];
    float damping; int pad184, lifetime;
} EffectControls;
extern EffectControls g_camera_l16_state;
extern u8 g_particle_template[] MACRO_ADDR;
extern float g_camera_l16_position[4];
extern void moby_set_state(u8 *,s32,s32);
extern float moby_get_linked_float(const u8 *);
extern void part_spawn_spark_side_pal(void *);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern int coll_sweep_from_object(u8 *,void *,int,int,int,int,float,float,float);
extern int PlayMobySound(int,int,char *);
extern void snd_stop_voice(s32);
extern int subtitle_request_voice_line_pal(int,int);
extern void gfx_add_draw_callback_first(void (*)(void *),void *);
extern void DrawRotatingGroupInstances(void *);
extern void *moby_get_hit(void *,u32,s32);
extern void FastVecSub(void *,void *,void *);
extern char *part_spawn_blast_effect_moby_pal(void *,void *,void *,float);
extern void mat_get_euler_angles(float *,float *);
extern void part_spawn_masked_debris_pal(char *,int,float *,u8,float,float,float,float);
extern int moby_count_group_not_in_state(int,int);
extern char *GetLocalizedString(int);
extern int sprintf(char *,char *,...);
extern int level_l00_call_module_handler_with_arg_9_pal(char *,int);
extern int fast_dec_word_timer(int *);
extern void moby_mark_table_entry_flagged(unsigned int);
extern void DeleteMoby(void *);
extern float FastAddRotations(float,float);
extern int PulseColor(int,int,float);

/* Object state machine: it moves along its direction as the level value from
 * func_L16_003960E8 rises, bursts once that value reaches 1 (effects, shake, a
 * formatted message with a count), then deletes itself when its timer runs out.
 * The idle colour pulses while the object is visible. */
void moby_state_update_pal(Moby *object)
{
    float point[4],step[4],normal[4];
    char message[128];
    ObjectState *state=object->pvars;
    float amount,rate;
    char *string;
    int count,i;
    u32 timer,old_timer;
    switch (object->state) {
    case 0: {
        float speed;
        if (g_moby_group_flags[object->mission+g_current_map_index*16]&0x80) goto remove;
        object->update_dist=255;
        object->draw_dist=0x113;
        object->flags|=MOBY_TAKES_HITS;
        qcopy_nc(state->origin,object->position);
        speed=g_moby_pulse_speed_a*0.0003490659f;
        state->amount=0.0f;
        state->sound=-1;
        state->angular_speed=speed;
        moby_set_state(object,1,-1);
        break;
    }
    case 1:
        if (!g_hero_l16_block_flag) break;
        amount=moby_get_linked_float(g_moby_instance_table+(state->table_index<<8));
        if (amount!=0.0f || state->amount!=0.0f) {
            part_spawn_spark_side_pal(object);
            vec_scale_to_length(point,object->rot_rows[2],g_moby_l16_push_scale*amount*(*(float *)((u8 *)object + 0x2C)/ *(float *)((u8 *)object->pclass + 0x24)));
            FastVecAdd(object->position,state->origin,point);
            if (amount<state->amount) coll_sweep_from_object(object,object->position,0x10000,0,1,0,2.1f,3.0f,1.0f);
        }
        if (amount!=state->amount && amount!=1.0f && amount!=0.0f) {
            VoicePoolRow *playing_sound = VOICE_ROW(state->sound);
            if ((u8 *)playing_sound->voice.moby!=object || !playing_sound->voice.state) state->sound=PlayMobySound(2,4,(char *)object);
        } else {
            int sound=state->sound;
            if (sound!=-1) {
                VoicePoolRow *stopping_sound = VOICE_ROW(sound);
                if ((u8 *)stopping_sound->voice.moby==object && stopping_sound->voice.state) snd_stop_voice(sound);
            }
            state->sound=-1;
        }
        if (amount==1.0f && state->amount!=1.0f) subtitle_request_voice_line_pal(0x9EC,67);
        state->amount=amount;
        if (g_last_frame_counter!=g_frame_l16_counter) {
            g_last_frame_counter=g_frame_l16_counter;
            gfx_add_draw_callback_first(DrawRotatingGroupInstances,object);
        }
        if (amount>=1.0f) {
            if (moby_get_hit(object,0x10000,0)) {
                PlayMobySound(0,0,(char *)object);
                object->hit_slot=MOBY_NO_HIT;
                moby_set_state(object,2,-1);
                g_state_update_id=65535;
            }
        } else object->hit_slot=MOBY_NO_HIT;
        break;
    case 2:
        timer=object->state_time;
        old_timer=timer++;
        object->state_time=timer;
        if (old_timer>=50) {
            vec_scale_to_length(point,object->rot_rows[2],-2.0f);
            vec_scale_to_length(step,object->rot_rows[2],5.0f);
            FastVecAdd(point,point,object->position);
            coll_sweep_from_object(object,point,0x10000,0,1,0,6.0f,3.0f,1.0f);
            PlayMobySound(1,0,(char *)object);
            for (i=0;i<2;i++) {
                FastVecSub(normal,g_camera_l16_position,point);
                vec_scale_to_length(normal,normal,1.0f);
                part_spawn_blast_effect_moby_pal(object,point,normal,0.0f);
                FastVecAdd(point,point,step);
            }
            g_camera_l16_state.damping=0.1f;
            g_camera_l16_state.lifetime=75;
            g_camera_l16_state.strength=0.2f;
            g_camera_l16_state.duration=50;
            g_camera_l16_state.timer=0;
            mat_get_euler_angles(object->rot_rows,object->rot);
            part_spawn_masked_debris_pal((char *)object,0xFFF,(float *)g_particle_template,255,2.0f,4.0f,10.0f,20.0f);
            state->counter=0;
            state->timer=150;
            state->flags=0;
            *(int *)((u8 *)object + 0x98)=0;
            object->flags=(object->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;
            count=moby_count_group_not_in_state(object->group,-1)-1;
            if (count!=0) {
                char *format=g_str_moby_format;
                char *text=message;
                string=GetLocalizedString(0xe5f);
                sprintf(text,format,string,count);
                string=text;
                moby_set_state(object,4,-1);
                level_l00_call_module_handler_with_arg_9_pal(string,150);
            } else {
                string=GetLocalizedString(0xe60);
                level_l00_call_module_handler_with_arg_9_pal(string,150);
                moby_set_state(object,5,-1);
            }
        } else {
            if (object->state_time%17==8) PlayMobySound(3,0,(char *)object);
        }
        break;
    case 4:
        if (fast_dec_word_timer(&state->timer)) {
remove:
            DeleteMoby(object);
            return;
        }
        break;
    case 5:
        if (fast_dec_word_timer(&state->timer)) {
            if (object->mission!=MISSION_NONE) moby_mark_table_entry_flagged(object->mission);
            DeleteMoby(object);
            return;
        }
        break;
    }
    if (object->in_view) {
        if (object->state==2) {
            rate=FastAddRotations(state->angle,g_moby_pulse_speed_b*0.0003490659f);
            state->angle=rate;
            object->glow_color=PulseColor(g_moby_pulse_colors[2],g_moby_pulse_colors[3],rate);
        } else {
            rate=FastAddRotations(state->angle,g_moby_pulse_speed_a*0.0003490659f);
            state->angle=rate;
            object->glow_color=PulseColor(colorFirst[0],g_moby_pulse_colors[1],rate);
        }
    }
}
