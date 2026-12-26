#include "include_asm.h"

#include "common.h"
#include "structs/vector.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaBeamsUpdateVars {
    /* 0x00 */ u8 pad_00[0x296];
    /* 0x296 */ s16 unk_296;
} JobaBeamsUpdateVars;

extern s32 coll_sweep_from_object(void *, void *, f32, s32, f32, f32, s32, s32, s32);
extern void vec_random_direction(void *, f32, f32);
extern f32 IntToFloat(s32);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, f32);
extern void make_hit_descriptor(void *, void *, s32, void *, f32);
extern s32 CollLine(void *, void *, s32, void *, void *);
extern s32 joba_beam_pick_target_point(void *, void *, void *);
extern void part_spawn_beam_hit_sparks_pal(void *, s32);
extern void UpdateTwinRecordAnglesAndPositions(void *);
extern void snd_stop_voice(s32);
extern SoundVoices g_sound_state;
extern s32 g_arena_progress_level;
typedef struct { u8 pad[0x18]; u8 *hit; u8 pad1c[4]; f32 point[4]; } PathHit;
extern PathHit g_collision_l11_result;
extern s32 g_joba_beam_repeat_count __attribute__((sda));
extern s32 g_joba_beam_phase_frames_a __attribute__((sda));
extern s32 g_joba_beam_phase_frames_b __attribute__((sda));
extern s32 g_joba_beam_hit_frames __attribute__((sda));
extern s32 g_joba_beam_phase_frames_c __attribute__((sda));
extern f32 g_joba_beam_dir_min_angle_a __attribute__((sda));
extern f32 g_joba_beam_dir_max_angle_a __attribute__((sda));
extern f32 g_joba_beam_dir_min_angle_b __attribute__((sda));
extern f32 g_joba_beam_dir_max_angle_b __attribute__((sda));
extern f32 g_joba_beam_dir_min_c __attribute__((sda));
extern f32 g_joba_beam_dir_max_c __attribute__((sda));
extern f32 g_joba_beam_dir_min_b __attribute__((sda));
extern f32 g_joba_beam_dir_max_b __attribute__((sda));
typedef struct { Vec4A pos; Vec4A end; u8 pad20[0x80]; } PathRec;
typedef struct { u8 pad[0xA0]; PathRec path[2]; u8 pad1e0[0x10]; Vec4A target[2]; Vec4A origin[2]; Vec4A last[2]; u8 pad250[0x10]; f32 scale[2]; u8 *hit[2]; u8 pad270[4]; s16 timer[2]; u16 state[2]; s16 repeat[2]; u8 pad280[0x10]; s32 sound; } PathState;

/* Runs the two Joba beams, one per side. Each one aims, shoots out, sparks where it hits something, and then resets (PAL: frame counts rescaled for 50 Hz). */
void joba_beams_update_pal(Moby *object) {
    f32 starts[2][4] __attribute__((aligned(16)));
    f32 delta[4] __attribute__((aligned(16)));
    struct { u8 pad[0x18]; u8 kind, flags; u16 id; u8 tail[0x14]; } query __attribute__((aligned(16)));
    JobaBeamsUpdateVars *data = object->pvars;
    s32 i;
    f32 fraction;
    moby_transform_joint_to_world(object,1,starts[0]);
    moby_transform_joint_to_world(object,0,starts[1]);
    for (i=0;i<2;i++) {
        ((PathState *)data)->scale[i]=0;
        switch ((s16)(((PathState *)data)->state[i]-1)) {
        case 0:
            qcopy((u8 *)data+0xA0+i*0xA0,starts[i]);
            qcopy((u8 *)data+0xB0+i*0xA0,starts[i^1]);
            break;
        case 1:
            qcopy((u8 *)data+0xA0+i*0xA0,starts[i]);
            qcopy((u8 *)data+0xB0+i*0xA0,starts[i^1]);
            coll_sweep_from_object(object,starts[0],0.2f,0x10001,((u8 *)data)[0x34],1.0f,0,1,0);
            coll_sweep_from_object(object,starts[1],0.2f,0x10001,((u8 *)data)[0x34],1.0f,0,1,0);
            if (((PathState *)data)->timer[i]>g_joba_beam_phase_frames_a) {
                u8 *path=(u8 *)data+0xA0+i*0xA0;
                vec_random_direction(path+0x60,g_joba_beam_dir_min_angle_b*0.0003490659f,g_joba_beam_dir_max_angle_b*0.0003490659f);
                vec_random_direction(path+0x70,g_joba_beam_dir_min_angle_b*0.0003490659f,g_joba_beam_dir_max_angle_b*0.0003490659f);
                vec_random_direction(path+0x80,g_joba_beam_dir_min_c,g_joba_beam_dir_max_c);
                vec_random_direction(path+0x90,g_joba_beam_dir_min_c,g_joba_beam_dir_max_c);
                ((PathState *)data)->timer[i]=0;
                ((PathState *)data)->state[i]=3;
                ((PathState *)data)->repeat[i]=0;
                qcopy((u8 *)data+0x210+i*16,starts[i]);
                qcopy((u8 *)data+0xA0+i*0xA0,(u8 *)data+0x210+i*16);
                if (joba_beam_pick_target_point(object,(u8 *)data+0x210+i*16,(u8 *)data+0x1F0+i*16))
                    ((PathState *)data)->repeat[i]=g_joba_beam_repeat_count;
            } else {
                fraction=IntToFloat(((PathState *)data)->timer[i]);
                fraction/=IntToFloat(g_joba_beam_phase_frames_a);
                ((PathState *)data)->scale[i]=fraction;
            }
            break;
        case 2:
            coll_sweep_from_object(object,starts[i],0.2f,0x10001,((u8 *)data)[0x34],1.0f,0,1,0);
            if (((PathState *)data)->timer[i]<=((s32)(g_joba_beam_phase_frames_b) * 5 + 2) / 6) {
                u8 *path;
                s32 off;
                fraction=IntToFloat(((PathState *)data)->timer[i]);
                fraction/=IntToFloat(((s32)(g_joba_beam_phase_frames_b) * 5 + 2) / 6);
                off=i*0xA0;
                path=(u8 *)data+0xA0+off;
                *(f32 *)((u8 *)((u8 *)data+off) + 0xB0)=((PathState *)data)->origin[i].x+(((PathState *)data)->target[i].x-((PathState *)data)->origin[i].x)*fraction;
                *(f32 *)((u8 *)((u8 *)data+off) + 0xB4)=((PathState *)data)->origin[i].y+(((PathState *)data)->target[i].y-((PathState *)data)->origin[i].y)*fraction;
                *(f32 *)((u8 *)((u8 *)data+off) + 0xB8)=((PathState *)data)->origin[i].z+(((PathState *)data)->target[i].z-((PathState *)data)->origin[i].z)*fraction;
                FastVecSub(delta,path+0x10,path);
                vec_scale_to_length(delta,delta,0.040000003f);
                make_hit_descriptor(&query,object,0x210001,delta,((u8 *)data)[0x34]);
                query.kind=5;
                query.flags=3;
                query.id=(u16)object->oclass;
                if (CollLine(path,path+0x10,0,object,&query)) {
                    u8 *hit=g_collision_l11_result.hit;
                    if (hit && *(s16 *)((u8 *)hit + 0xAA)!=0xC7D) {
                        u8 *snapshot;
                        part_spawn_beam_hit_sparks_pal(path+0x10,15);
                        qcopy((u8 *)data+0x1F0+i*16,(u8 *)data+i*0xA0+0xB0);
                        ((PathState *)data)->timer[i]=0;
                        ((PathState *)data)->state[i]=4;
                        snapshot=g_collision_l11_result.hit;
                        ((PathState *)data)->hit[i]=snapshot;
                        qcopy((u8 *)data+i*0xA0+0xB0,g_collision_l11_result.point);
                        qcopy((u8 *)data+0x230+i*16,snapshot+0x10);
                        if (g_hero.damage_source_moby==object) data->unk_296=1;
                    }
                }
            } else {
                u8 *end=(u8 *)data+i*0xA0+0xB0;
                ((PathState *)data)->state[i]=5;
                part_spawn_beam_hit_sparks_pal(end,10);
                ((PathState *)data)->timer[i]=0;
            }
            break;
        case 3: {
            u8 *hit;
            if (((PathState *)data)->timer[i]<=((s32)(g_joba_beam_hit_frames) * 5 + 2) / 6 && (hit=((PathState *)data)->hit[i]) && hit[0x20]!=0xFE && hit[0x20]!=0xFD) {
                u8 *end;
                FastVecSub(delta,hit+0x10,(u8 *)data+0x230+i*16);
                end=(u8 *)data+i*0xA0+0xB0;
                FastVecAdd(end,end,delta);
                qcopy((u8 *)data+0x230+i*16,((PathState *)data)->hit[i]+0x10);
                if ((g_arena_progress_level&15)==(((s32)object>>8)&15)) part_spawn_beam_hit_sparks_pal(end,1);
            } else {
                ((PathState *)data)->timer[i]=0;
                ((PathState *)data)->hit[i]=0;
                ((PathState *)data)->repeat[i]=g_joba_beam_repeat_count;
                ((PathState *)data)->state[i]=5;
            }
            break;
        }
        case 4:
            if (((PathState *)data)->timer[i]<((s32)(g_joba_beam_phase_frames_c) * 5 + 2) / 6) {
                fraction=IntToFloat(((PathState *)data)->timer[i]);
                fraction/=IntToFloat(((s32)(g_joba_beam_phase_frames_c) * 5 + 2) / 6);
                *(f32 *)((u8 *)((u8 *)data+i*0xA0) + 0xA0)=((PathState *)data)->origin[i].x+(((PathState *)data)->target[i].x-((PathState *)data)->origin[i].x)*fraction;
                *(f32 *)((u8 *)((u8 *)data+i*0xA0) + 0xA4)=((PathState *)data)->origin[i].y+(((PathState *)data)->target[i].y-((PathState *)data)->origin[i].y)*fraction;
                *(f32 *)((u8 *)((u8 *)data+i*0xA0) + 0xA8)=((PathState *)data)->origin[i].z+(((PathState *)data)->target[i].z-((PathState *)data)->origin[i].z)*fraction;
            } else if (((PathState *)data)->repeat[i]<g_joba_beam_repeat_count) {
                u8 *path=(u8 *)data+0xA0+i*0xA0;
                ((PathState *)data)->repeat[i]++;
                vec_random_direction(path+0x60,g_joba_beam_dir_min_angle_b*0.0003490659f,g_joba_beam_dir_max_angle_b*0.0003490659f);
                vec_random_direction(path+0x70,g_joba_beam_dir_min_angle_b*0.0003490659f,g_joba_beam_dir_max_angle_b*0.0003490659f);
                vec_random_direction(path+0x80,g_joba_beam_dir_min_c,g_joba_beam_dir_max_c);
                vec_random_direction(path+0x90,g_joba_beam_dir_min_c,g_joba_beam_dir_max_c);
                ((PathState *)data)->timer[i]=0;
                ((PathState *)data)->state[i]=3;
                qcopy((u8 *)data+0x210+i*16,(u8 *)data+0x1F0+i*16);
                qcopy((u8 *)data+0xA0+i*0xA0,(u8 *)data+0x210+i*16);
                if (joba_beam_pick_target_point(object,(u8 *)data+0x210+i*16,(u8 *)data+0x1F0+i*16)) ((PathState *)data)->repeat[i]=g_joba_beam_repeat_count;
            } else {
                s32 sound=((PathState *)data)->sound;
                u8 *path;
                if (sound!=-1) {
                    VoicePoolRow *slot = VOICE_ROW(sound);
                    if ((u8 *)slot->voice.moby==object && slot->voice.state) snd_stop_voice(sound);
                }
                ((PathState *)data)->sound=-1;
                ((PathState *)data)->timer[i]=0;
                ((PathState *)data)->state[i]=0;
                path=(u8 *)data+0xA0+i*0xA0;
                vec_random_direction(path+0x60,g_joba_beam_dir_min_angle_a*0.0003490659f,g_joba_beam_dir_max_angle_a*0.0003490659f);
                vec_random_direction(path+0x70,g_joba_beam_dir_min_angle_a*0.0003490659f,g_joba_beam_dir_max_angle_a*0.0003490659f);
                vec_random_direction(path+0x80,g_joba_beam_dir_min_b,g_joba_beam_dir_max_b);
                vec_random_direction(path+0x90,g_joba_beam_dir_min_b,g_joba_beam_dir_max_b);
            }
            break;
        }
    }
    UpdateTwinRecordAnglesAndPositions(object);
}
