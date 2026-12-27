#include "common.h"
#include "units.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/moby.h"
#include "structs/collision.h"
/* joba_beams_update: per-frame update of an object's two path records (one per
 * index of the pair at object+0x68). Needs -g for the nop pair before a div.s in
 * state 5 and -frac2-gcse-unsplit-edges for the hit[i] base in the delay slot of
 * the first test. g_active_attacker_robot is absolute here (NOT_SDA): its load
 * keeps its own %hi pseudo, and that insn sets the gcse table size which orders
 * the spill slots at 0x68/0x6C.
 */
#include "structs/vector.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/arachnoid.h"
#include "structs/hero.h"


extern s32 coll_sweep_from_object(void *, void *, f32, s32, f32, f32, s32, s32, s32);
extern s32 joba_beam_pick_target_point(void *, void *, void *);
extern void part_spawn_beam_hit_sparks(void *, s32);
extern void arachnoid_swing_beams(void *);
extern s32 g_level_frame_count_l11;
extern CollisionHit g_collision_hit_l11;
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


/* Runs the two Joba beams, one per side. Each one aims, shoots out, sparks where it hits something, and then resets. */
void joba_beams_update(Moby *object) {
    f32 starts[2][4] __attribute__((aligned(16)));
    f32 delta[4] __attribute__((aligned(16)));
    struct { u8 pad[0x18]; u8 kind, flags; u16 id; u8 tail[0x14]; } query __attribute__((aligned(16)));
    ArachnoidVars *vars = object->pvars;
    s32 i;
    f32 t;
    moby_transform_joint_to_world(object,1,starts[0]);
    moby_transform_joint_to_world(object,0,starts[1]);
    for (i=0;i<2;i++) {
        vars->beam_charge[i]=0;
        switch ((s16)(vars->beam_state[i]-1)) {
        case ARACHNOID_BEAM_READY - 1:
            qcopy(vars->beams[i].start,starts[i]);
            qcopy(vars->beams[i].end,starts[i^1]);
            break;
        case ARACHNOID_BEAM_CHARGES - 1:
            qcopy(vars->beams[i].start,starts[i]);
            qcopy(vars->beams[i].end,starts[i^1]);
            coll_sweep_from_object(object,starts[0],0.2f,0x10001,vars->info.damage,1.0f,0,1,0);
            coll_sweep_from_object(object,starts[1],0.2f,0x10001,vars->info.damage,1.0f,0,1,0);
            if (vars->beam_frames[i]>g_joba_beam_phase_frames_a) {
                WobbleCurve *beam=&vars->beams[i];
                vec_random_direction(beam->bend_turn[0],g_joba_beam_dir_min_angle_b*DEG_PER_SEC(1),g_joba_beam_dir_max_angle_b*DEG_PER_SEC(1));
                vec_random_direction(beam->bend_turn[1],g_joba_beam_dir_min_angle_b*DEG_PER_SEC(1),g_joba_beam_dir_max_angle_b*DEG_PER_SEC(1));
                vec_random_direction(beam->bend_size[0],g_joba_beam_dir_min_c,g_joba_beam_dir_max_c);
                vec_random_direction(beam->bend_size[1],g_joba_beam_dir_min_c,g_joba_beam_dir_max_c);
                vars->beam_frames[i]=0;
                vars->beam_state[i]=ARACHNOID_BEAM_SHOOTS;
                vars->beam_repeats[i]=0;
                qcopy(&vars->beam_origin[i],starts[i]);
                qcopy(vars->beams[i].start,&vars->beam_origin[i]);
                if (joba_beam_pick_target_point(object,&vars->beam_origin[i],&vars->beam_target[i]))
                    vars->beam_repeats[i]=g_joba_beam_repeat_count;
            } else {
                t=IntToFloat(vars->beam_frames[i]);
                t/=IntToFloat(g_joba_beam_phase_frames_a);
                vars->beam_charge[i]=t;
            }
            break;
        case ARACHNOID_BEAM_SHOOTS - 1:
            coll_sweep_from_object(object,starts[i],0.2f,0x10001,vars->info.damage,1.0f,0,1,0);
            if (vars->beam_frames[i]<=g_joba_beam_phase_frames_b) {
                WobbleCurve *beam;
                s32 off;
                t=IntToFloat(vars->beam_frames[i]);
                t/=IntToFloat(g_joba_beam_phase_frames_b);
                off=i*sizeof(WobbleCurve);
                beam=&vars->beams[i];
                /* beam->end */
                *(f32 *)((u8 *)((u8 *)vars+off) + 0xB0)=vars->beam_origin[i].x+(vars->beam_target[i].x-vars->beam_origin[i].x)*t;
                *(f32 *)((u8 *)((u8 *)vars+off) + 0xB4)=vars->beam_origin[i].y+(vars->beam_target[i].y-vars->beam_origin[i].y)*t;
                *(f32 *)((u8 *)((u8 *)vars+off) + 0xB8)=vars->beam_origin[i].z+(vars->beam_target[i].z-vars->beam_origin[i].z)*t;
                FastVecSub(delta,beam->end,beam->start);
                vec_scale_to_length(delta,delta,PER_SEC(2));
                make_hit_descriptor(&query,object,0x210001,delta,vars->info.damage);
                query.kind=5;
                query.flags=3;
                query.id=(u16)object->oclass;
                if (CollLine(beam->start,beam->end,0,object,&query)) {
                    Moby *hit=g_collision_hit_l11.moby;
                    if (hit && hit->oclass!=0xC7D /* moby class 3197 */) {
                        Moby *snapshot;
                        part_spawn_beam_hit_sparks(beam->end,15);
                        qcopy(&vars->beam_target[i],vars->beams[i].end);
                        vars->beam_frames[i]=0;
                        vars->beam_state[i]=ARACHNOID_BEAM_HOLDS;
                        snapshot=g_collision_hit_l11.moby;
                        vars->beam_hit[i]=snapshot;
                        qcopy(vars->beams[i].end,g_collision_hit_l11.point.f);
                        qcopy(vars->beam_hit_position[i],snapshot->position);
                        if (g_hero.damage_source_moby==object) vars->was_hit=1;
                    }
                }
            } else {
                f32 *end=vars->beams[i].end;
                vars->beam_state[i]=ARACHNOID_BEAM_FOLLOWS;
                part_spawn_beam_hit_sparks(end,10);
                vars->beam_frames[i]=0;
            }
            break;
        case ARACHNOID_BEAM_HOLDS - 1: {
            Moby *hit;
            if (vars->beam_frames[i]<=g_joba_beam_hit_frames && (hit=vars->beam_hit[i]) && hit->state!=0xFE && hit->state!=0xFD) {
                f32 *end;
                FastVecSub(delta,hit->position,vars->beam_hit_position[i]);
                end=vars->beams[i].end;
                FastVecAdd(end,end,delta);
                qcopy(vars->beam_hit_position[i],vars->beam_hit[i]->position);
                if ((g_level_frame_count_l11&15)==(((s32)object>>8)&15)) part_spawn_beam_hit_sparks(end,1);
            } else {
                vars->beam_frames[i]=0;
                vars->beam_hit[i]=0;
                vars->beam_repeats[i]=g_joba_beam_repeat_count;
                vars->beam_state[i]=ARACHNOID_BEAM_FOLLOWS;
            }
            break;
        }
        case ARACHNOID_BEAM_FOLLOWS - 1:
            if (vars->beam_frames[i]<g_joba_beam_phase_frames_c) {
                t=IntToFloat(vars->beam_frames[i]);
                t/=IntToFloat(g_joba_beam_phase_frames_c);
                ((ArachnoidVars *)((u8 *)vars+i*0xA0))->beams[0].start[0]=vars->beam_origin[i].x+(vars->beam_target[i].x-vars->beam_origin[i].x)*t;
                ((ArachnoidVars *)((u8 *)vars+i*0xA0))->beams[0].start[1]=vars->beam_origin[i].y+(vars->beam_target[i].y-vars->beam_origin[i].y)*t;
                ((ArachnoidVars *)((u8 *)vars+i*0xA0))->beams[0].start[2]=vars->beam_origin[i].z+(vars->beam_target[i].z-vars->beam_origin[i].z)*t;
            } else if (vars->beam_repeats[i]<g_joba_beam_repeat_count) {
                WobbleCurve *beam=&vars->beams[i];
                vars->beam_repeats[i]++;
                vec_random_direction(beam->bend_turn[0],g_joba_beam_dir_min_angle_b*DEG_PER_SEC(1),g_joba_beam_dir_max_angle_b*DEG_PER_SEC(1));
                vec_random_direction(beam->bend_turn[1],g_joba_beam_dir_min_angle_b*DEG_PER_SEC(1),g_joba_beam_dir_max_angle_b*DEG_PER_SEC(1));
                vec_random_direction(beam->bend_size[0],g_joba_beam_dir_min_c,g_joba_beam_dir_max_c);
                vec_random_direction(beam->bend_size[1],g_joba_beam_dir_min_c,g_joba_beam_dir_max_c);
                vars->beam_frames[i]=0;
                vars->beam_state[i]=ARACHNOID_BEAM_SHOOTS;
                qcopy(&vars->beam_origin[i],&vars->beam_target[i]);
                qcopy(vars->beams[i].start,&vars->beam_origin[i]);
                if (joba_beam_pick_target_point(object,&vars->beam_origin[i],&vars->beam_target[i])) vars->beam_repeats[i]=g_joba_beam_repeat_count;
            } else {
                s32 sound=vars->sound_index;
                WobbleCurve *beam;
                if (sound!=-1) {
                    VoicePoolRow *slot = VOICE_ROW(sound);
                    if ((u8 *)slot->voice.moby==object && slot->voice.state) snd_stop_voice(sound);
                }
                vars->sound_index=-1;
                vars->beam_frames[i]=0;
                vars->beam_state[i]=ARACHNOID_BEAM_OFF;
                beam=&vars->beams[i];
                vec_random_direction(beam->bend_turn[0],g_joba_beam_dir_min_angle_a*DEG_PER_SEC(1),g_joba_beam_dir_max_angle_a*DEG_PER_SEC(1));
                vec_random_direction(beam->bend_turn[1],g_joba_beam_dir_min_angle_a*DEG_PER_SEC(1),g_joba_beam_dir_max_angle_a*DEG_PER_SEC(1));
                vec_random_direction(beam->bend_size[0],g_joba_beam_dir_min_b,g_joba_beam_dir_max_b);
                vec_random_direction(beam->bend_size[1],g_joba_beam_dir_min_b,g_joba_beam_dir_max_b);
            }
            break;
        }
    }
    arachnoid_swing_beams(object);
}
