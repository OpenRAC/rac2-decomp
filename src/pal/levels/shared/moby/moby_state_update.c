#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/text.h"
#include "game/hero.h"
#include "game/render.h"
#include "structs/camera.h"
/* moby_state_update_pal, the PAL copy of moby_state_update: the same C, where rename part_spawn_spark_side becomes part_spawn_spark_side_pal; rename subtitle_request_voice_line becomes subtitle_request_voice_line_pal; rename part_spawn_blast_effect_moby becomes part_spawn_blast_effect_moby_pal; rename part_spawn_masked_debris becomes part_spawn_masked_debris_pal; rename level_l00_call_module_handler_with_arg_9 becomes level_l00_call_module_handler_with_arg_9_pal. */
#include "structs/voice.h"
#include "structs/moby.h"
#include "globals/camera_position_data.h"
#include "globals/particle_template.h"
typedef struct {
    int table_index; u8 pad04[12]; float origin[4];
    float angle, angular_speed; int counter, timer; u8 pad30[16];
    int flags, sound; float amount;
} ObjectState;
extern u8 g_moby_group_flags[];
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
extern CameraSystem g_camera_l16_state;
extern ParticleTemplate g_particle_template MACRO_ADDR;
extern CameraPositionData g_camera_l16_position;
extern float moby_get_linked_float(const u8 *);
extern void part_spawn_spark_side_pal(void *);
extern int coll_sweep_from_object(u8 *,void *,int,int,int,int,float,float,float);
extern int subtitle_request_voice_line_pal(int,int);
extern void DrawRotatingGroupInstances(void *);
extern char *part_spawn_blast_effect_moby_pal(void *,void *,void *,float);
extern void part_spawn_masked_debris_pal(char *,int,float *,u8,float,float,float,float);
extern int sprintf(char *,char *,...);
extern int level_l00_call_module_handler_with_arg_9_pal(char *,int);

/* Object state machine: it moves along its direction as the level value from
 * moby_get_linked_float rises, bursts once that value reaches 1 (effects, shake, a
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
        speed=g_moby_pulse_speed_a*PAL_SPEED(DEG_PER_SEC(1));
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
            vec_scale_to_length(point,object->rot_rows[2],g_moby_l16_push_scale*amount*(object->scale/ object->pclass->scale));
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
                FastVecSub(normal,g_camera_l16_position.position,point);
                vec_scale_to_length(normal,normal,1.0f);
                part_spawn_blast_effect_moby_pal(object,point,normal,0.0f);
                FastVecAdd(point,point,step);
            }
            g_camera_l16_state.shake[2].amplitude=0.1f;
            g_camera_l16_state.shake[2].frames=75;
            g_camera_l16_state.shake[0].amplitude=0.2f;
            g_camera_l16_state.shake[0].frames=50;
            g_camera_l16_state.shake[0].frames_max=0;
            mat_get_euler_angles(object->rot_rows,object->rot);
            part_spawn_masked_debris_pal((char *)object,0xFFF,(float *)&g_particle_template,255,2.0f,4.0f,10.0f,20.0f);
            state->counter=0;
            state->timer=150;
            state->flags=0;
            object->collision=0;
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
            rate=FastAddRotations(state->angle,g_moby_pulse_speed_b*PAL_SPEED(DEG_PER_SEC(1)));
            state->angle=rate;
            object->glow_color=PulseColor(g_moby_pulse_colors[2],g_moby_pulse_colors[3],rate);
        } else {
            rate=FastAddRotations(state->angle,g_moby_pulse_speed_a*PAL_SPEED(DEG_PER_SEC(1)));
            state->angle=rate;
            object->glow_color=PulseColor(colorFirst[0],g_moby_pulse_colors[1],rate);
        }
    }
}
