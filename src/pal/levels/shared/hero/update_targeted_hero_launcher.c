#include "names.h"
/* UpdateTargetedHeroLauncher_pal, the PAL copy of UpdateTargetedHeroLauncher: the same C, where 0.00027777778f becomes
   0.00040000002f, the timer 10 becomes 8, the limit 1080 becomes 900, the callees take their PAL names, and
   g_frame_counter is read through the 50 Hz scale PAL_FRAMES(x) and without $gp. */
/* Update the launch target, hero motion, fade state, tutorial and looping sound. */
#include "common.h"
#include "globals/cam_override_slots.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "enums/level.h"
#include "structs/usage_stat.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/camera.h"
typedef struct { float f0,f4,f8,f12,f16,f20; u8 f24,f25; s16 f26; u8 f28,f29,f30,f31,pad32[16]; s16 f48,f50; int f52,f56,f60; } PoolRecord64;
extern UsageStat g_subtitle_history[];
extern u32 g_current_map_index[] __attribute__((sda));
extern u32 level_gp SDATA(D_001A79F0);
extern u32 g_frame_counter[] __attribute__((sda));
extern int g_current_game_mode_l16[] __attribute__((sda));
extern float g_hero_speed_param_a[] __attribute__((sda));
extern float launch_gp SDATA(D_L16_001A7CD8);
extern float g_hero_speed_param_b[] __attribute__((sda));
extern u32 g_level_frame_count_l16 __attribute__((sda));
extern u8 (*g_moby_pool_start_l16[])[256] __attribute__((sda));
extern u8 (*objects_gp)[256] SDATA(D_L16_001B2B1C);
extern u8 (*g_cuboids_l16)[128] __attribute__((sda));
extern float g_effect_float_param __attribute__((sda));
extern float g_effect_field_a __attribute__((sda)),g_effect_field_b __attribute__((sda));
extern float g_effect_angle_degrees __attribute__((sda));
extern VecQuad g_effect_quad_pad __attribute__((sda));
typedef struct { s32 target_index, object_index, pad8; float rate; float velocity[4], position[4]; s32 sound, pad34, active, pad3C; PoolRecord64 *effect; } LaunchState;
extern void moby_get_launch_target_pos(u8 *,void *);
extern PoolRecord64 *cam_alloc_override_slot_pal(int);
extern void part_spawn_sparkle_in_triangle_pal(u8 *);
extern int subtitle_request_voice_line_pal(int,int);
void UpdateTargetedHeroLauncher_pal(Moby *object)
{
    float difference[4],value,distance,rate,multiplier;
    LaunchState *state=object->pvars;
    u8 *target;
    CamOverrideSlots *effect;
    int handle;
    if (g_current_game_mode_l16[0]==2) return;
    switch (object->state) {
    case 0:
        if (level_gp==16) g_hero_speed_param_b[0]=g_effect_float_param;
        if (state->target_index!=-1) {
            target=(u8 *)((state->target_index<<7)+(u32)g_cuboids_l16);
            object->rot[2]=fast_arc_tan(object->position[0]-*(float *)((u8 *)target + 0x30),object->position[1]-*(float *)((u8 *)target + 0x34));
        } else {
            if (state->object_index==-1) { DeleteMoby(object); return; }
            target=(u8 *)((state->object_index<<8)+(u32)objects_gp);
            object->rot[2]=fast_arc_tan(object->position[0]-*(float *)((u8 *)target + 0x10),object->position[1]-*(float *)((u8 *)target + 0x14));
        }
        state->sound=-1;
        object->update_dist=255;
        object->flags|=0x2000;
        moby_set_state(object,1,-1);
        break;
    case 1:
        if (g_hero.ground_moby==object) {
            moby_get_launch_target_pos(object,state->position);
            launch_gp=(state->position[2]-g_hero.motion.pos[2])*2.5f;
            if (launch_gp<37.0f) g_hero_speed_param_a[0]=37.0f;
        }
        if (g_hero.state.current==HERO_STATE_BOUNCE_JUMP) {
            if (g_hero.ground_moby==object && g_hero.motion.velocity[2]>0.0f) {
                multiplier=0.5f;
                PlayMobySound(1,0,object);
                if (g_current_map_index[0]==LEVEL_SNIVELAK) multiplier=0.3f;
                distance=vec_distance_xy(g_hero.motion.pos,state->position);
                rate=g_hero_speed_param_b[0]*(distance*PAL_ACCEL(PER_SEC_SQ(1)))*multiplier/g_hero_speed_param_a[0];
                value=square_root((rate+rate)*distance);
                FastVecSub(difference,state->position,g_hero.motion.pos);
                difference[2]=0.0f;
                vec_set_length_xy(state->velocity,difference,value);
                vec_set_length_xy(g_hero.motion.velocity,g_hero.motion.velocity,0.0f);
                state->rate=rate;
                moby_set_state(object,2,-1);
            }
        } else if ((g_level_frame_count_l16&15)==(((s32)object>>8)&15)) {
            if (state->object_index!=-1 && (*(u16 *)(objects_gp[state->object_index]+0x34)&1)) moby_set_state(object,3,-1);
        }
        break;
    case 2:
        if (g_hero.state.current==HERO_STATE_BOUNCE_JUMP) {
            value=vec_length_xy(state->velocity);
            distance=vec_distance_xy(g_hero.motion.pos,state->position);
            if (distance<0.5f) value=0.0f;
            else if (value!=0.0f) {
                FastVecSub(difference,state->position,g_hero.motion.pos);
                difference[2]=0.0f;
                if (FastVecDot(difference,state->velocity)<0.0f) value=0.0f;
            }
            value-=state->rate;
            vec_set_length_xy(state->velocity,state->velocity,value);
            vec_set_length_xy(g_hero.motion.velocity,g_hero.motion.velocity,0.0f);
            qcopy(g_hero.motion.platform_delta,state->velocity);
            g_hero.motion.platform_delta[3]=0.0f;
            if (value!=0.0f) g_hero.motion.move_yaw=fast_arc_tan(state->velocity[0],state->velocity[1]);
            g_hero.invulnerable_frames=8;
            if (g_current_map_index[0]==LEVEL_SMOLG && !state->active) {
                effect=cam_alloc_override_slot_pal(5);
                state->effect=(PoolRecord64 *)effect;
                if (effect) {
                    state->active=1;
                    qcopy((unsigned char *)((u8 *)effect + 0x20),&g_effect_quad_pad);
                    effect->unk_000=g_effect_field_a;
                    state->effect->f4=g_effect_field_b;
                    state->effect->f12=g_effect_angle_degrees*DEG(1);
                    state->effect->f30=1;
                    state->effect->f26=1;
                }
            }
        } else {
            if (state->active) {
                state->effect->f26=0;
                cam_end_override(state->effect);
                state->active=0;
            }
            moby_set_state(object,1,-1);
        }
        break;
    case 3: {
        u8 *fade_target=g_moby_pool_start_l16[0][state->object_index];
        if ((*(u16 *)(fade_target+0x34)&1)) {
            if (object->alpha) {
                object->collision=0;
                if (object->alpha>3) object->alpha-=4;
                else object->alpha=0;
                break;
            }
        }
        if (((*(u16 *)(fade_target+0x34)^1)&1)) {
            if (object->alpha<124) object->alpha+=4;
            else {
                object->alpha=128;
                moby_set_state(object,1,-1);
                object->collision=object->pclass->collision;
            }
        }
        break;
    }
    }
    if (object->in_view && object->state!=3) part_spawn_sparkle_in_triangle_pal(object);
    if (g_current_map_index[0]==LEVEL_SNIVELAK && vec_distance_squared_xy(g_hero.motion.pos,object->position)<9.0f) {
        if (g_subtitle_history[99].count!=0) {
            if (PAL_FRAMES(g_frame_counter[0])-g_subtitle_history[99].last_time>900 || g_subtitle_history[99].last_time==0) subtitle_request_voice_line_pal(0xA0C,99);
            else if (PAL_FRAMES(g_frame_counter[0])>g_subtitle_history[99].last_time) g_subtitle_history[99].last_time=PAL_FRAMES(g_frame_counter[0]);
        } else {
            g_subtitle_history[99].count++;
            if (g_subtitle_history[99].last_time<PAL_FRAMES(g_frame_counter[0])) g_subtitle_history[99].last_time=PAL_FRAMES(g_frame_counter[0]);
            g_subtitle_history[99].level_mask=(g_subtitle_history[99].level_mask|(1<<g_current_map_index[0]))|0x80000000;
        }
    }
    if (object->state==2) g_subtitle_history[99].count=-1;
    if (((object->flags^1)&1) && object->collision!=0) {
        VoicePoolRow *sound = VOICE_ROW(state->sound);
        if ((u8 *)sound->voice.moby==object && sound->voice.state) return;
        state->sound=PlayMobySound(0,4,object);
        return;
    }
    handle=state->sound;
    if (handle!=-1) {
        VoicePoolRow *sound = VOICE_ROW(handle);
        if ((u8 *)sound->voice.moby==object && sound->voice.state) snd_stop_voice(handle);
    }
    state->sound=-1;
}
