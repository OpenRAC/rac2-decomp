#include "names.h"
/* func_PAL_L00_003BD904, the PAL copy of func_L00_003B9CD8: the same C, where the timers are scaled to 50 Hz
   ((x * 5 + 2) / 6 on every random 0x270 timer, with 300 becoming 250), the speeds, rates and thresholds
   change with them, and the release's own callees take their names. */
#include "common.h"
#include "pvars/path_walker.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "structs/hero.h"

extern int flyer_init_check_death_pal(char *);
extern void DeleteMoby(void *);
extern int flag_set_second_pending(char *);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern int fast_dec_word_timer(void *);
extern void moby_set_state(void *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern int math_random_int_range(int, int);
extern float FastAddRotations(float angle, float step);
extern int moby_dispatch_action_by_kind(char *, char *);
extern void snd_stop_voice(int);
extern void *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, void *);
extern int PlayMobySound(int, int, void *);
extern void SetDeathBits_pal(void *, int, int);
extern float FastSin(float);
extern float coll_probe_ground_height_below(void *, int, float);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float vec_distance_xy(void *, void *);
extern void func_002A677C(void *);
extern int moby_turn_toward_target_and_step_pal(void *, void *, float);
extern int coll_test_hit_at_bone(void *, int, float, float, int, float, int, int, int);
extern void flyer_tick_timers_pal(char *);
extern SoundVoices g_sound_state;
extern char *g_launch_path_table[];
/* Keeps state 6's transition from cross-jumping into state 10's identical call tail, as
   RAC1 pause.c does for its duplicate start_audio_stream_read_r3/r4 calls. Both names
   have the same EE interface. */
extern void changeMode3173Six(void *, int, int) __asm__("func_002A7750");
/* Updates a path-following enemy that idles, walks toward the player, reacts to hits and explodes when destroyed (PAL: 50 Hz timers). */
void path_walker_update_pal(Moby *self)
{
    PathWalkerVars *vars = self->pvars;
    int flags, voice, i;
    char *sound, *path;
    float target[4], delta[4];
    float bob, height, saved_height;
    /* Written out here and at the end of state 3, not shared through a label: cross-jumping
       merges the two after sched1, which has to see func_0029F338 in the same block as the
       explosion's calls for it to set a3..t3 up before a0..a2. */
    if (flyer_init_check_death_pal(self)) {
        DeleteMoby(self);
        return;
    }
    switch (self->behavior) {
    case 0:
        if (flag_set_second_pending(self))
            moby_set_controller_speed_limits(self,0.0096f,0.080000006f,1.0053098f,1.0053098f);
        if (vars->sees_target==1 && fast_dec_word_timer(&vars->timer_2A4) && vars->can_attack) {
            if (vars->launch_path==-1) {
                moby_set_state(self,6,2);
                self->position[2]=vars->unk_28C;
                if (self->next_seq!=2) anim_start_blended_pal(self,2,0,4);
            } else moby_set_state(self,4,2);
        } else if (vars->was_hit) {
            moby_set_state(self,3,1);
            vars->was_hit=0;
            if (vars->call_delay<250) vars->call_delay=(((int)(math_random_int_range(480,600)) * 5 + 2) / 6);
        }
        self->rot[2]=FastAddRotations(self->rot[2],0.03490659f);
        break;
    case 1:
        if (flag_set_second_pending(self))
            moby_set_controller_speed_limits(self,0.0096f,0.080000006f,1.0053098f,1.0053098f);
        if ((vars->sees_target==1 || vars->sees_target_2==1) && vars->can_attack) {
            if (vars->launch_path!=-1) moby_set_state(self,4,2);
            else {
                moby_set_state(self,6,2);
                self->position[2]=vars->unk_28C;
                if (self->next_seq!=2) anim_start_blended_pal(self,2,0,4);
            }
        }
        self->rot[2]=FastAddRotations(self->rot[2],0.03490659f);
        break;
    case 2:
        if (flag_set_second_pending(self))
            moby_set_controller_speed_limits(self,0.0096f,0.080000006f,1.0053098f,1.0053098f);
        if (vars->sees_target!=1 && vars->sees_target_2!=1 && self->state!=4) {
            moby_set_state(self,1,1);
            if (self->next_seq) anim_start_blended_pal(self,0,0,17);
            vars->call_delay=(((int)(math_random_int_range(580,600)) * 5 + 2) / 6);
        }
        break;
    case 3:
        flags=moby_dispatch_action_by_kind(self,&vars->reaction.fade.timer);
        if (flags&1) {
            voice=vars->voice;
            if (voice!=-1) {
                sound=VOICE_ROW(voice);
                if ((char *)((VoicePoolRow *)sound)->voice.moby==self && ((VoicePoolRow *)sound)->voice.state) snd_stop_voice(voice);
            }
            vars->voice=-1;
            SpawnExplosion_pal(self->position,0,0,0,0,20,45,1,0.3f,20.0f,1,0,0,0);
            PlayMobySound(0,0,self);
            SetDeathBits_pal(self,0,3);
            DeleteMoby(self);
            return;
        }
        if (flags&2) {
            if (vars->sees_target==1 || vars->sees_target_2==1) {
                moby_set_state(self,5,2);
                if (self->next_seq) anim_start_blended_pal(self,0,0,4);
                if (vars->launch_path!=-1) moby_set_state(self,4,2);
            } else {
                moby_set_state(self,3,1);
                vars->call_delay=(((int)(math_random_int_range(580,600)) * 5 + 2) / 6);
            }
        }
        break;
    }
    switch (self->state) {
    case 1:
        if (self->state_time>=26) {
            if (self->next_seq) anim_start_blended_pal(self,0,0,4);
            moby_set_state(self,2,-1);
            self->position[2]=vars->unk_28C;
        } else {
            bob=FastSin((float)self->state_time*0.14842157f)*0.02f;
            if (self->position[2]>vars->unk_28C) self->position[2]-=bob;
            else self->position[2]+=bob;
        }
        break;
    case 4:
        path=g_launch_path_table[vars->launch_path];
        if (vars->path_point>=*(int *)(path + 0)) {
            vars->launch_path=-1;
            vars->unk_28C=coll_probe_ground_height_below(self->position,0,0.5f)+0.5f;
            moby_set_state(self,5,-1);
        } else {
            qcopy(target,path+0x10+vars->path_point*16);
            FastVecSub(delta,target,self->position);
            vec_scale_to_length(delta,delta,vars->move.speed);
            FastVecAdd(self->position,self->position,delta);
            if (vec_distance_xy(self->position,target)<0.5f) (vars->path_point)++;
            if (vars->path_point>=*(int *)(path + 0)-6 && vars->move.speed>=0.120000005f)
                vars->move.speed-=0.0032000002f;
            height=coll_probe_ground_height_below(self->position,0,0.5f)+0.5f;
            if (self->position[2]<height) self->position[2]=height;
            vars->unk_28C=self->position[2];
            func_002A677C(self);
        }
        self->rot[2]=FastAddRotations(self->rot[2],0.03490659f);
        break;
    case 5:
        saved_height=self->position[2];
        moby_turn_toward_target_and_step_pal(self,vars->aim.position,vars->turn_speed);
        self->position[2]=saved_height;
        if (vec_distance_xy(self->position,vars->aim.moby->position)<1.3f) moby_set_state(self,7,-1);
        self->rot[2]=FastAddRotations(self->rot[2],0.03490659f);
        break;
    case 6:
        if (self->anim_flags&2) {
            if (self->next_seq!=3) anim_start_blended_pal(self,3,0,4);
            changeMode3173Six(self,8,-1);
        }
        break;
    case 8:
        height=1.75f;
        self->anim_speed=height;
        for (i=0;i<4;i++) coll_test_hit_at_bone(self,i,0.17f,vars->hit_damage,1,1.0f,0,1,0);
        if (g_hero.damage_source_moby==self) moby_set_state(self,9,-1);
        if (vec_distance_xy(self->position,vars->aim.moby->position)>1.3f && (float)self->state_time>120.0f) {
            if (self->next_seq) anim_start_blended_pal(self,0,0,12);
            moby_set_state(self,5,-1);
            self->anim_speed=1.0f;
        }
        break;
    case 9:
        if ((float)self->state_time>20.0f) {
            moby_set_state(self,10,-1);
            if (self->next_seq!=4) anim_start_blended_pal(self,4,0,4);
            self->anim_speed=1.0f;
        }
        break;
    case 10:
        if (self->anim_flags&2) {
            if (self->next_seq) anim_start_blended_pal(self,0,0,12);
            moby_set_state(self,5,-1);
        }
        break;
    case 7:
        if (self->state_time>=30) {
            moby_set_state(self,6,-1);
            if (self->next_seq!=1) anim_start_blended_pal(self,1,0,2);
            self->anim_speed=1.0f;
        }
        break;
    }
    if (self->state!=4 && self->behavior==2 && self->position[2]<vars->unk_28C) self->position[2]=vars->unk_28C;
    flyer_tick_timers_pal(self);
}
