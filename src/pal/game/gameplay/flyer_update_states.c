#include "common.h"
#include "pvars/path_walker.h"
#include "structs/path.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/render.h"
/* flyer_update_states_pal, the PAL copy of flyer_update_states: the same C, with the animation rates,
   the draw scale and the timers changed for 50 Hz. */
#include "structs/moby.h"
#include "structs/voice.h"
#include "structs/hero.h"

extern void anim_start_blended_pal(void *, int, int, int);
extern int flyer_init_check_death_pal(char *);
extern int moby_update_hit_reaction_pal(char *, char *);
extern void *part_spawn_explosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, void *);
extern void SetDeathBits_pal(void *, int, int);
extern int moby_turn_toward_target_and_step_pal(void *, void *, float);
extern int coll_test_hit_at_bone(void *, int, float, float, int, float, int, int, int);
extern void flyer_tick_timers_pal(char *);
extern LevelPath *g_paths[];
/* Keeps state 6's transition from cross-jumping into state 10's identical call tail, as
   RAC1 pause.c does for its duplicate start_audio_stream_read_r3/r4 calls. Both names
   have the same EE interface. */
extern void changeMode3173Six(void *, int, int) __asm__("func_002A7750");

/* Updates the flying enemy each frame: handles its moods, rises, follows its path and attacks (PAL: 50 Hz timings). */
void flyer_update_states_pal(Moby *self)
{
    PathWalkerVars *data = self->pvars;
    int flags, n, i;
    VoicePoolRow *sound;
    LevelPath *path;
    float target[4], delta[4];
    float f, height, savedHeight;
    /* Written out here and at the end of state 3, not shared through a label: cross-jumping
       merges the two after sched1, which has to see DeleteMoby in the same block as the
       explosion's calls for it to set a3..t3 up before a0..a2. */
    if (flyer_init_check_death_pal(self)) {
        DeleteMoby(self);
        return;
    }
    switch (self->behavior) {
    case PATH_WALKER_IS_CALM:
        if (moby_enters_behavior(self))
            moby_set_controller_speed_limits(self,PAL_ACCEL(0.006666667f),PAL_SPEED(PER_SEC(4)),PAL_SPEED(PER_SEC(DEG(2880))),PAL_SPEED(PER_SEC(DEG(2880))));
        if (data->sees_target==1 && fast_dec_word_timer(&data->timer_2A4) && data->can_attack) {
            if (data->launch_path==-1) {
                moby_set_state(self,PATH_WALKER_STARTS_BLADES,PATH_WALKER_FIGHTS);
                self->position[2]=data->lowest_z;
                if (self->next_seq!=2) anim_start_blended_pal(self,2,0,4);
            } else moby_set_state(self,PATH_WALKER_FOLLOWS_PATH,PATH_WALKER_FIGHTS);
        } else if (data->was_hit) {
            moby_set_state(self,PATH_WALKER_LOOKS_AROUND,PATH_WALKER_IS_ALERT);
            data->was_hit=0;
            if (data->call_delay<250) data->call_delay=PAL_FRAMES(math_random_int_range(480,600));
        }
        self->rot[2]=FastAddRotations(self->rot[2],DEG(2));
        break;
    case PATH_WALKER_IS_ALERT:
        if (moby_enters_behavior(self))
            moby_set_controller_speed_limits(self,PAL_ACCEL(0.006666667f),PAL_SPEED(PER_SEC(4)),PAL_SPEED(PER_SEC(DEG(2880))),PAL_SPEED(PER_SEC(DEG(2880))));
        if ((data->sees_target==1 || data->sees_target_2==1) && data->can_attack) {
            if (data->launch_path!=-1) moby_set_state(self,PATH_WALKER_FOLLOWS_PATH,PATH_WALKER_FIGHTS);
            else {
                moby_set_state(self,PATH_WALKER_STARTS_BLADES,PATH_WALKER_FIGHTS);
                self->position[2]=data->lowest_z;
                if (self->next_seq!=2) anim_start_blended_pal(self,2,0,4);
            }
        }
        self->rot[2]=FastAddRotations(self->rot[2],DEG(2));
        break;
    case PATH_WALKER_FIGHTS:
        if (moby_enters_behavior(self))
            moby_set_controller_speed_limits(self,PAL_ACCEL(0.006666667f),PAL_SPEED(PER_SEC(4)),PAL_SPEED(PER_SEC(DEG(2880))),PAL_SPEED(PER_SEC(DEG(2880))));
        if (data->sees_target!=1 && data->sees_target_2!=1 && self->state!=PATH_WALKER_FOLLOWS_PATH) {
            moby_set_state(self,PATH_WALKER_GOES_TO_HEIGHT,PATH_WALKER_IS_ALERT);
            if (self->next_seq) anim_start_blended_pal(self,0,0,17);
            data->call_delay=(((int)(math_random_int_range(580,600)) * 5 + 2) / 6);
        }
        break;
    case PATH_WALKER_WAS_HIT:
        flags=moby_update_hit_reaction_pal(self,&data->reaction);
        if (flags&1) {
            n=data->voice;
            if (n!=-1) {
                sound=VOICE_ROW(n);
                if ((char *)sound->voice.moby==self && sound->voice.state) snd_stop_voice(n);
            }
            data->voice=-1;
            part_spawn_explosion_pal(self->position,0,0,0,0,20,45,1,0.3f,20.0f,1,0,0,0);
            PlayMobySound(0,0,self);
            SetDeathBits_pal(self,0,3);
            DeleteMoby(self);
            return;
        }
        if (flags&2) {
            if (data->sees_target==1 || data->sees_target_2==1) {
                moby_set_state(self,PATH_WALKER_CHASES,PATH_WALKER_FIGHTS);
                if (self->next_seq) anim_start_blended_pal(self,0,0,4);
                if (data->launch_path!=-1) moby_set_state(self,PATH_WALKER_FOLLOWS_PATH,PATH_WALKER_FIGHTS);
            } else {
                moby_set_state(self,PATH_WALKER_LOOKS_AROUND,PATH_WALKER_IS_ALERT);
                data->call_delay=(((int)(math_random_int_range(580,600)) * 5 + 2) / 6);
            }
        }
        break;
    }
    switch (self->state) {
    case PATH_WALKER_GOES_TO_HEIGHT:
        if (self->state_time>=26) {
            if (self->next_seq) anim_start_blended_pal(self,0,0,4);
            moby_set_state(self,PATH_WALKER_HOVERS,-1);
            self->position[2]=data->lowest_z;
        } else {
            f=FastSin((float)self->state_time*0.14842157f)*0.02f;
            if (self->position[2]>data->lowest_z) self->position[2]-=f;
            else self->position[2]+=f;
        }
        break;
    case PATH_WALKER_FOLLOWS_PATH:
        path=(char *)g_paths[data->launch_path];
        if (data->path_point>=path->count) {
            data->launch_path=-1;
            data->lowest_z=coll_probe_ground_height_below(self->position,0,0.5f)+0.5f;
            moby_set_state(self,PATH_WALKER_CHASES,-1);
        } else {
            qcopy(target,(char *)&path->points[data->path_point]);
            FastVecSub(delta,target,self->position);
            vec_scale_to_length(delta,delta,data->move.speed);
            FastVecAdd(self->position,self->position,delta);
            if (vec_distance_xy(self->position,target)<0.5f) (data->path_point)++;
            if (data->path_point>=path->count-6 && data->move.speed>=0.120000005f)
                data->move.speed-=0.0032000002f;
            height=coll_probe_ground_height_below(self->position,0,0.5f)+0.5f;
            if (self->position[2]<height) self->position[2]=height;
            data->lowest_z=self->position[2];
            light_moby_from_zones(self);
        }
        self->rot[2]=FastAddRotations(self->rot[2],DEG(2));
        break;
    case PATH_WALKER_CHASES:
        savedHeight=self->position[2];
        moby_turn_toward_target_and_step_pal(self,data->aim.position,data->turn_speed);
        self->position[2]=savedHeight;
        if (vec_distance_xy(self->position,*(char **)((u8 *)data + 0x240)+0x10)<1.3f) moby_set_state(self,PATH_WALKER_PREPARES,-1);
        self->rot[2]=FastAddRotations(self->rot[2],DEG(2));
        break;
    case PATH_WALKER_STARTS_BLADES:
        if (self->anim_flags&2) {
            if (self->next_seq!=3) anim_start_blended_pal(self,3,0,4);
            changeMode3173Six(self,8,-1);
        }
        break;
    case PATH_WALKER_ATTACKS:
        height=1.75f;
        self->anim_speed=height;
        for (i=0;i<4;i++) coll_test_hit_at_bone(self,i,0.17f,data->hit_damage,1,1.0f,0,1,0);
        if (g_hero.damage_source_moby==self) moby_set_state(self,PATH_WALKER_HAS_HIT,-1);
        if (vec_distance_xy(self->position,*(char **)((u8 *)data + 0x240)+0x10)>1.3f && (float)self->state_time>120.0f) {
            if (self->next_seq) anim_start_blended_pal(self,0,0,12);
            moby_set_state(self,PATH_WALKER_CHASES,-1);
            self->anim_speed=1.0f;
        }
        break;
    case PATH_WALKER_HAS_HIT:
        if ((float)self->state_time>20.0f) {
            moby_set_state(self,PATH_WALKER_ENDS_ATTACK,-1);
            if (self->next_seq!=4) anim_start_blended_pal(self,4,0,4);
            self->anim_speed=1.0f;
        }
        break;
    case PATH_WALKER_ENDS_ATTACK:
        if (self->anim_flags&2) {
            if (self->next_seq) anim_start_blended_pal(self,0,0,PAL_FRAMES(15));
            moby_set_state(self,PATH_WALKER_CHASES,-1);
        }
        break;
    case PATH_WALKER_PREPARES:
        if (self->state_time>=30) {
            moby_set_state(self,PATH_WALKER_STARTS_BLADES,-1);
            if (self->next_seq!=1) anim_start_blended_pal(self,1,0,2);
            self->anim_speed=1.0f;
        }
        break;
    }
    if (self->state!=PATH_WALKER_FOLLOWS_PATH && self->behavior==PATH_WALKER_FIGHTS && self->position[2]<data->lowest_z) self->position[2]=data->lowest_z;
    flyer_tick_timers_pal(self);
}
