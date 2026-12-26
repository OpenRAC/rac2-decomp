#include "names.h"
/* func_PAL_L03_003F8E58, the PAL copy of func_L03_003F4638: the same C, where rename func_L03_003F5590 becomes func_PAL_L03_003F9DE0; rename func_002A7470 becomes func_PAL_002A7E68; rename func_L03_003F62C8 becomes func_PAL_L03_003FAB20; rename func_L03_003D9820 becomes func_PAL_L03_003DDB50; rename func_002AEB60 becomes func_PAL_002AF6C0; rename func_L03_003E18D8 becomes func_PAL_L03_003E5DE8; rename func_0032C700 becomes func_PAL_L00_003FB330; rename func_0032DA58 becomes func_PAL_0032F3B8; rename func_002A6C58 becomes func_PAL_002A7650; rename func_L03_003F6080 becomes func_PAL_L03_003FA8D8; scale D_L03_001B1040; wrap H(e,0x96) (((int)({e}) * 5 + 2) / 6); .... */
/* The 15-state per-frame update of one Endako entity. -G8 for its small data;
 * -g (config/cflags.txt) gives the two nops retail has before state 12's div.s.
 *
 * func_002AA800 returns the angle still left, the result of its last call to
 * func_002AA738, as RAC1's ApproachValue returns the distance left. No caller
 * here reads it, but the call still defines $f0: that is why state 14's copy
 * right after it takes $f1.
 */
#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EndakoBossPalVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ f32 unk_50[4];
    /* 0x60 */ u8 pad_60[0x28];
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ u8 pad_8C[0x8];
    /* 0x94 */ s32 cuboid_index;
    /* 0x98 */ u8 pad_98[0xC];
    /* 0xA4 */ s32 unk_A4;
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ u8 pad_AC[0x4];
    /* 0xB0 */ s32 request_key_B0;
    /* 0xB4 */ s32 request_key_B4;
    /* 0xB8 */ s32 request;
    /* 0xBC */ u8 pad_BC[0x9C];
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ u8 pad_15C[0x1C];
    /* 0x178 */ f32 unk_178;
    /* 0x17C */ u8 pad_17C[0x5C];
    /* 0x1D8 */ f32 unk_1D8;
    /* 0x1DC */ u8 pad_1DC[0x1C];
    /* 0x1F8 */ f32 unk_1F8;
    /* 0x1FC */ u8 pad_1FC[0x94];
    /* 0x290 */ f32 unk_290[4];
    /* 0x2A0 */ f32 unk_2A0;
    /* 0x2A4 */ f32 angle;
    /* 0x2A8 */ f32 unk_2A8;
    /* 0x2AC */ u8 pad_2AC[0xC];
    /* 0x2B8 */ f32 unk_2B8;
    /* 0x2BC */ u8 pad_2BC[0x4];
    /* 0x2C0 */ f32 unk_2C0;
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ s32 unk_2C8;
    /* 0x2CC */ void *path;
    /* 0x2D0 */ f32 blend;
    /* 0x2D4 */ s32 unk_2D4;
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ s32 unk_2DC;
    /* 0x2E0 */ s32 timer_2E0;
    /* 0x2E4 */ u8 pad_2E4[0x4];
    /* 0x2E8 */ f32 unk_2E8;
    /* 0x2EC */ f32 unk_2EC;
    /* 0x2F0 */ f32 unk_2F0;
    /* 0x2F4 */ f32 unk_2F4;
    /* 0x2F8 */ f32 unk_2F8;
    /* 0x2FC */ f32 unk_2FC;
    /* 0x300 */ u8 pad_300[0x20];
    /* 0x320 */ s32 unk_320;
    /* 0x324 */ u8 pad_324[0xC];
    /* 0x330 */ s32 side;
    /* 0x334 */ u8 pad_334[0x8];
    /* 0x33C */ s32 timer_33C;
    /* 0x340 */ u8 pad_340[0x80];
    /* 0x3C0 */ s16 unk_3C0;
    /* 0x3C2 */ s16 unk_3C2;
    /* 0x3C4 */ u8 pad_3C4[0x8];
    /* 0x3CC */ s32 sound;
} EndakoBossPalVars;

extern u8 g_hero_l03_position[], g_str_clank_scene_key[], g_camera_pose_buffer[];
typedef struct {u8 pad[0x80]; float position[4];} HeroState;
extern HeroState g_hero_l03_state_block;
extern u8 g_endako_boss_flags[2] NOT_SDA;
extern u8 *g_path_l03_entry_table[], *g_moby_record_base;
extern u8 g_sound_l03_slot_table[];
extern int g_endako_boss_zone_check_enabled __attribute__((sda)), g_endako_boss_launch_queued __attribute__((sda)), g_hero_l03_mode __attribute__((sda));
extern float g_endako_boss_blend_rate __attribute__((sda)), g_endako_boss_move_speed_a __attribute__((sda)), g_endako_boss_move_speed_b __attribute__((sda));
extern int g_endako_boss_attack_interval __attribute__((sda)), g_endako_boss_turn_count __attribute__((sda));
extern float g_endako_boss_lateral_offsets[3] SDATA(D_L03_001B1030);
extern float g_endako_boss_height_limit __attribute__((sda));
extern int g_frame_l03_counter;
extern void endako_boss_update_damage_pal(void *);
extern int IsPointInCuboid(void *, int);
extern void moby_set_state(void *, int, int);
extern float fast_arc_tan(float,float);
extern int req_push_queue(void *,int);
extern s32 req_launch_queued(void *);
extern void moby_set_flag_bit(void *,int);
extern void script_queue_keyed_request(int,int);
extern int flag_set_first_pending(void *);
extern void anim_start_blended_pal(void *,int,int,int);
extern void endako_boss_pick_pose(void *,int);
extern int fast_dec_word_timer(void *);
extern void boss_choose_next_behaviour_pal(void *);
extern float math_fabs(float);
extern f32 ApproachValue(void *,float,float);
extern float math_random_signed_float_range(float,float);
extern void moby_transform_joint_point(void *,int,void *);
extern void transform_vector(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern int PlayMobySound(int,int,void *);
extern u8 *spark_shot_spawn_pal(void *,void *,void *,int);
extern void endako_boss_add_target(void *,int);
extern int math_random_int_range(int,int);
extern int math_is_value_within_step_pal(void *,float);
extern u8 *object_spawn_and_init_pal(void *,void *,void *,void *,int,float,float,int,int,float);
extern void matrix_mul_vec3(void *,void *,void *);
extern void FastVecScale(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern void FastVecSub(void *,void *,void *);
extern char *part_create_interpolated_emitter(void *,int,void *,void *,void *,int,int,int);
extern float math_random_float_range(float,float);
extern char *SpawnExplosion_pal(void *,int,int,int,int,int,int,int,int,int,int,int,float,float);
extern float StepAngleTowardTarget(void *,int,float,float);
extern char *part_spawn_blast_effect_moby_pal(void *,void *,void *,float);
extern float FastAddRotations(float,float);
extern float IntToFloat(int);
extern void SetDeathBits_pal(void *,int,int);
extern void cam_end_override(int);
extern void DeleteMoby(void *);
extern void moby_mark_table_entry_flagged(int);
extern void snd_stop_voice(int);
extern void endako_boss_update_helpers_pal(void *);

typedef struct {
    u8 pad[0x80];
    int paths[3], activation[2], trigger, ready[2];
    u8 padA0[0x2A0-0xA0];
    float angles[4];
    u8 pad2B0[0x2E8-0x2B0];
    float blend[4], target[2];
} AttackState;

/* Endako boss update (PAL): runs the damage update, then the 15 behaviour states (walk the path,
   attack, spit objects, die in explosions), then the helpers. */
void endako_boss_update_pal(Moby *entity) {
    EndakoBossPalVars *state=entity->pvars;
    float pos[4] __attribute__((aligned(16)));
    float vel[4] __attribute__((aligned(16)));
    float work[16] __attribute__((aligned(16)));
    int i;
    endako_boss_update_damage_pal(entity);
    switch(entity->state) {
    case 1:
        if (IsPointInCuboid(g_hero_l03_position,((AttackState *)state)->activation[state->unk_2D4])) {
            u8 *path;
            moby_set_state(entity,2,-1);
            *(u16 *)((u8 *)entity + 0x34)=(*(u16 *)((u8 *)entity + 0x34)&0xFFBE)|0x1000;
            *(s32 *)((u8 *)entity + 0x98)=*(s32 *)((u8 *)entity->pclass + 0x10);
            path=g_path_l03_entry_table[((AttackState *)state)->paths[state->unk_2D4]];
            state->unk_2D8=0; state->path=path; state->unk_2DC=0;
            qcopy(state->unk_290,path+0x10);
            state->unk_290[2]-=7.0f;
            qcopy(entity->position,state->unk_290); qzero(&state->unk_2A0);
            state->unk_2A8=fast_arc_tan(g_hero_l03_state_block.position[0]-*(float *)((u8 *)entity + 0x10),g_hero_l03_state_block.position[1]-*(float *)((u8 *)entity + 0x14));
            state->blend=0.20000002f;
        }
        if(IsPointInCuboid(g_hero_l03_position,state->cuboid_index)) moby_set_state(entity,4,-1);
        break;
    case 2:
        if(IsPointInCuboid(g_hero_l03_position,((AttackState *)state)->ready[state->unk_2D4])) {
            g_endako_boss_flags[0]=1; moby_set_state(entity,3,-1);
            state->unk_2DC=*(s32 *)((u8 *)((u8 *)state->path) + 0)-1;
        }
        break;
    case 3:
        if(state->unk_2D8==state->unk_2DC) {
            if(state->unk_2D4==0) {
                *(s32 *)((u8 *)entity + 0x98)=0; *(u16 *)((u8 *)entity + 0x34)=(*(u16 *)((u8 *)entity + 0x34)|0x41)&0xEFFF;
                moby_set_state(entity,1,-1); state->unk_2D4++;
            } else {
                *(s32 *)((u8 *)entity + 0x98)=0; *(u16 *)((u8 *)entity + 0x34)=(*(u16 *)((u8 *)entity + 0x34)|0x41)&0xEFFF;
                moby_set_state(entity,4,-1);
            }
        }
        break;
    case 4:
        if(g_endako_boss_zone_check_enabled && IsPointInCuboid(g_hero_l03_position,state->cuboid_index)) {
            if(g_endako_boss_launch_queued) moby_set_state(entity,5,-1);
            else if(req_push_queue(g_str_clank_scene_key,0x36)) {
                g_endako_boss_launch_queued=1;req_launch_queued(g_str_clank_scene_key);moby_set_state(entity,5,-1);
            }
        }
        break;
    case 5:
        if(*(u16 *)((u8 *)entity + 0x96)>=18 && g_hero_l03_mode!=2) {
            u8 *path;
            moby_set_state(entity,6,2);
            *(u16 *)((u8 *)entity + 0x34)=(*(u16 *)((u8 *)entity + 0x34)&0xFFBE)|0x1000;
            *(s32 *)((u8 *)entity + 0x98)=*(s32 *)((u8 *)entity->pclass + 0x10);
            path=g_path_l03_entry_table[state->unk_88];
            state->unk_2DC=state->unk_320; state->path=path; state->unk_2D8=state->unk_320;
            qcopy(state->unk_290,path+state->unk_320*16+0x10); qcopy(entity->position,state->unk_290);
            state->unk_2A8=fast_arc_tan(g_hero_l03_state_block.position[0]-*(float *)((u8 *)entity + 0x10),g_hero_l03_state_block.position[1]-*(float *)((u8 *)entity + 0x14));
            *(float *)((u8 *)entity + 0xF8)=state->unk_2A8;
            {u8 *linked=g_moby_record_base+(state->unk_A8<<8);
            state->blend=0.20000002f; state->timer_2E0=50; state->unk_290[2]-=7.0f;
            moby_set_flag_bit(linked,0);}
            script_queue_keyed_request(state->request_key_B0,-1);
        }
        break;
    case 6:
        if(flag_set_first_pending(entity)) {
            if(entity->next_seq!=0) anim_start_blended_pal(entity,0,0,5);
            if(entity->prev_state!=4) endako_boss_pick_pose(entity,entity->prev_state!=8);
        }
        if(state->unk_2D8==state->unk_2DC && fast_dec_word_timer(&state->timer_2E0)) boss_choose_next_behaviour_pal(entity);
        break;
    case 7: {
        int done=1;
        state->unk_178=state->unk_2F8; state->unk_1F8=state->unk_2FC;
        if(math_fabs(state->unk_158-state->unk_2F8)>0.01f) done=0;
        else if(math_fabs(state->unk_1D8-state->unk_2FC)>0.01f) done=0;
        if(done) {
            if(state->unk_2F8!=0 && state->unk_2FC!=0) {if(entity->next_seq!=3) anim_start_blended_pal(entity,3,0,4);}
            else if(state->unk_2F8!=0) {if(entity->next_seq!=1) anim_start_blended_pal(entity,1,0,4);}
            else {if(entity->next_seq!=2) anim_start_blended_pal(entity,2,0,4);}
            moby_set_state(entity,8,-1);
            {float first=state->unk_2F8,second=state->unk_2FC;
            state->unk_2F0=(state->unk_2E8=first,state->unk_2EC=second,state->unk_2F4=0.0f);}
        }
        break;
    }
    case 8: {
        int done=1,value;
        for(i=0;i<2;i++) {
            if(((AttackState *)state)->target[i]!=0) {
                ApproachValue(&((AttackState *)state)->blend[i],-((AttackState *)state)->target[i],g_endako_boss_blend_rate*0.0003490659f);
                *(float *)((u8 *)state + (0x178+i*0x80))=((AttackState *)state)->blend[i];
                if(math_fabs(((AttackState *)state)->blend[i]+((AttackState *)state)->target[i])>0.01f) done=0;
                if(((g_frame_l03_counter+i*4)&7)==0) {
                    *(VecQuad *)((u8 *)vel + 0)=0; vel[1]=math_random_signed_float_range(0,0.1f);vel[2]=math_random_signed_float_range(0,0.1f);vel[3]=1;
                    *(VecQuad *)((u8 *)pos + 0)=*(VecQuad *)((u8 *)vel + 0);moby_transform_joint_point(entity,i+2,work);transform_vector(pos,pos,work);
                    vec_scale_to_length(vel,work,g_endako_boss_move_speed_a*0.020000001f);
                    PlayMobySound(3,0,entity);value=spark_shot_spawn_pal(entity,pos,vel,((u8 *)state)[0x34]);endako_boss_add_target(entity,value);
                }
            }
        }
        if(done) {state->unk_2F8=state->unk_2FC=0;moby_set_state(entity,6,2);}
        break;
    }
    case 9: break;
    case 10:
        if(flag_set_first_pending(entity)) {
            switch(state->unk_3C2) {
            case 3: state->timer_33C=math_random_int_range(4,6); break;
            case 2: state->timer_33C=math_random_int_range(3,5); break;
            case 1: default: state->timer_33C=math_random_int_range(2,3); break;
            }
            if(entity->next_seq!=4) anim_start_blended_pal(entity,4,0,4);
        }
        if(entity->anim_flags&MOBY_ANIM_ENDED) moby_set_state(entity,11,-1);
        break;
    case 11: {
        int value;
        if(flag_set_first_pending(entity) && entity->next_seq!=6) anim_start_blended_pal(entity,6,0,4);
        if(math_is_value_within_step_pal(entity,2.0f)) {
            moby_transform_joint_to_world(entity,4,pos);qcopy(vel,entity->rot_rows);vel[2]=0;
            vec_scale_to_length(vel,vel,g_endako_boss_move_speed_b*0.020000001f);
            value=((u8 *)state)[0x36];PlayMobySound(4,0,entity);
            object_spawn_and_init_pal(entity,pos,vel,vel,30,(float)value,(float)value,80,1,1.0f);
        }
        if((entity->anim_flags&MOBY_ANIM_ENDED) && fast_dec_word_timer(&state->timer_33C)) moby_set_state(entity,6,2);
        break;
    }
    case 12: {
        int value;
        if(fast_dec_word_timer((u8 *)state+0x2E4)) {moby_set_state(entity,6,2);break;}
        if(*(u16 *)((u8 *)entity + 0x96) && *(u16 *)((u8 *)entity + 0x96)%(((int)(g_endako_boss_attack_interval) * 5 + 2) / 6)==0) {
            moby_transform_joint_to_world(entity,state->side>0?6:5,pos);
            {float limit=g_endako_boss_height_limit, height, side, lateral;
            value=(((int)(g_endako_boss_turn_count) * 5 + 2) / 6); state->side=-state->side;
            height=limit-pos[2];
            *(VecQuad *)((u8 *)work + 0)=0; work[0]=0.020000001f;
            side=(float)state->side*0.020000001f;
            lateral=g_endako_boss_lateral_offsets[state->unk_3C2-1]*side;
            work[2]=2*height/(float)value; work[1]=lateral;}
            *(VecQuad *)((u8 *)vel + 0)=*(VecQuad *)((u8 *)work + 0);matrix_mul_vec3(vel,vel,entity->rot_rows);
            FastVecScale(work,vel,(float)(value>>1));FastVecAdd(work,work,pos);FastVecSub(work,state->unk_50,work);work[2]=0;
            vec_scale_to_length(work,work,g_endako_boss_lateral_offsets[state->unk_3C2-1]*0.020000001f);
            part_create_interpolated_emitter(entity,0,pos,vel,work,value,250,((u8 *)state)[0x35]);
        }
        break;
    }
    case 13:
        if(flag_set_first_pending(entity) && entity->next_seq!=8) anim_start_blended_pal(entity,8,0,4);
        if(entity->anim_flags&MOBY_ANIM_ENDED) {moby_set_state(entity,10,4);endako_boss_pick_pose(entity,1);state->blend=0;}
        break;
    case 14:
        if(flag_set_first_pending(entity)) {if(entity->next_seq!=8)anim_start_blended_pal(entity,8,0,5);}
        else if(entity->next_seq!=0)anim_start_blended_pal(entity,0,0,5);
        if(*(u16 *)((u8 *)entity + 0x96)%37==0) {
            *(VecQuad *)((u8 *)vel + 0)=0;vel[0]=math_random_float_range(-2,2);vel[1]=math_random_float_range(-4,4);vel[2]=math_random_float_range(-1,3);
            *(VecQuad *)((u8 *)pos + 0)=*(VecQuad *)((u8 *)vel + 0);matrix_mul_vec3(pos,pos,entity->rot_rows);FastVecAdd(pos,pos,entity->position);PlayMobySound(2,0,entity);
            SpawnExplosion_pal(pos,0,25,20,20,20,45,1,0,0,0,0,1,20);
        }
        StepAngleTowardTarget(&state->unk_2A0,0,0.26179942f,0.0017453296f);
        state->angle=state->unk_2A0;state->unk_2DC=state->unk_2D8;
        if(*(u16 *)((u8 *)entity + 0x96)>=150) {
            FastVecSub(pos,g_camera_pose_buffer,entity->position);vec_scale_to_length(pos,pos,1);part_spawn_blast_effect_moby_pal(entity,entity->position,pos,0);
            moby_set_state(entity,15,-1);*(s32 *)&state->path=0;state->blend=-0.10000001f;
        } else state->unk_2C0=FastAddRotations(state->unk_2C0,(float)*(u16 *)((u8 *)entity + 0x96)*0.0034906592f);
        break;
    case 15: {
        int value;
        float fall_time;
        if(*(u16 *)((u8 *)entity + 0x96)%12==0) {
            *(VecQuad *)((u8 *)vel + 0)=0;vel[0]=math_random_float_range(-2,2);vel[1]=math_random_float_range(-2,2);vel[2]=math_random_float_range(0,3);
            *(VecQuad *)((u8 *)pos + 0)=*(VecQuad *)((u8 *)vel + 0);matrix_mul_vec3(pos,pos,entity->rot_rows);FastVecAdd(pos,pos,entity->position);PlayMobySound(2,0,entity);
            SpawnExplosion_pal(pos,0,25,20,20,20,45,0,0,0,0,0,1,20);
        }
        StepAngleTowardTarget(&state->unk_2A0,0,0.78539824f,0.031415932f);StepAngleTowardTarget(&state->angle,0,1.5707965f,0.031415932f);
        fall_time=IntToFloat(*(u16 *)((u8 *)entity + 0x96));state->blend-=fall_time*0.00016000001f;state->unk_290[2]+=state->blend;
        if(!state->unk_3C0 && state->unk_290[2]<state->unk_2B8-1) {state->unk_3C0=1;SetDeathBits_pal(entity,0,3);}
        if(state->unk_290[2]<state->unk_2B8-12) {
            cam_end_override(state->unk_2C8);moby_set_flag_bit(g_moby_record_base+(state->unk_A4<<8),0);script_queue_keyed_request(state->request_key_B4,state->request);
            if(state->unk_2C4)DeleteMoby((void *)state->unk_2C4);
            g_endako_boss_flags[1]=1;moby_mark_table_entry_flagged(entity->mission);value=state->sound;
            if(value!=-1) {u8 *sound=g_sound_l03_slot_table+value*0x70;if(*(u8 **)(sound+0x88)==entity && sound[0x74])snd_stop_voice(value);}
            state->sound=-1;DeleteMoby(entity);return;
        }
        break;
    }
    }
    endako_boss_update_helpers_pal(entity);
}
