#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EndakoBossUs2Vars {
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
} EndakoBossUs2Vars;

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
extern void endako_boss_update_damage(void *);
extern int IsPointInCuboid(void *, int);
extern void moby_set_state(void *, int, int);
extern float fast_arc_tan(float,float);
extern int req_push_queue(void *,int);
extern s32 req_launch_queued(void *);
extern void moby_set_flag_bit(void *,int);
extern void script_queue_keyed_request(int,int);
extern int flag_set_first_pending(void *);
extern void anim_start_blended(void *,int,int,int);
extern void endako_boss_pick_pose(void *,int);
extern int fast_dec_word_timer(void *);
extern void boss_choose_next_behaviour(void *);
extern float math_fabs(float);
extern f32 ApproachValue(void *,float,float);
extern float math_random_signed_float_range(float,float);
extern void moby_transform_joint_point(void *,int,void *);
extern void transform_vector(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern int PlayMobySound(int,int,void *);
extern u8 *spark_shot_spawn(void *,void *,void *,int);
extern void endako_boss_add_target(void *,int);
extern int math_random_int_range(int,int);
extern int math_is_value_within_step_us2(void *,float);
extern u8 *object_spawn_and_init(void *,void *,void *,void *,int,float,float,int,int,float);
extern void matrix_mul_vec3(void *,void *,void *);
extern void FastVecScale(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern void FastVecSub(void *,void *,void *);
extern char *part_create_interpolated_emitter(void *,int,void *,void *,void *,int,int,int);
extern float math_random_float_range(float,float);
extern char *SpawnExplosion(void *,int,int,int,int,int,int,int,int,int,int,int,float,float);
extern float StepAngleTowardTarget(void *,int,float,float);
extern char *part_spawn_blast_effect_moby(void *,void *,void *,float);
extern float FastAddRotations(float,float);
extern float IntToFloat(int);
extern void SetDeathBits_us2(void *,int,int);
extern void cam_end_override(int);
extern void DeleteMoby(void *);
extern void moby_mark_table_entry_flagged(int);
extern void snd_stop_voice(int);
extern void endako_boss_update_helpers(void *);
typedef struct {
    u8 pad[0x80];
    int paths[3], activation[2], trigger, ready[2];
    u8 padA0[0x2A0-0xA0];
    float angles[4];
    u8 pad2B0[0x2E8-0x2B0];
    float blend[4], target[2];
} AttackState;

/* Runs one frame of the Endako boss: waits for the hero, flies along its paths, picks attacks (fire shots, throw bombs, spin up) and plays its death. */
void endako_boss_update_us2(Moby *moby) {
    EndakoBossUs2Vars *vars=moby->pvars;
    float position[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    float work[16] __attribute__((aligned(16)));
    int i;
    endako_boss_update_damage(moby);
    switch(moby->state) {
    case 1:
        if (IsPointInCuboid(g_hero_l03_position,((AttackState *)vars)->activation[vars->unk_2D4])) {
            u8 *path;
            moby_set_state(moby,2,-1);
            *(u16 *)((u8 *)moby + 0x34)=(*(u16 *)((u8 *)moby + 0x34)&0xFFBE)|0x1000;
            *(s32 *)((u8 *)moby + 0x98)=*(s32 *)((u8 *)moby->pclass + 0x10);
            path=g_path_l03_entry_table[((AttackState *)vars)->paths[vars->unk_2D4]];
            vars->unk_2D8=0; vars->path=path; vars->unk_2DC=0;
            qcopy(vars->unk_290,path+0x10);
            vars->unk_290[2]-=7.0f;
            qcopy(moby->position,vars->unk_290); qzero(&vars->unk_2A0);
            vars->unk_2A8=fast_arc_tan(g_hero_l03_state_block.position[0]-*(float *)((u8 *)moby + 0x10),g_hero_l03_state_block.position[1]-*(float *)((u8 *)moby + 0x14));
            vars->blend=0.16666667f;
        }
        if(IsPointInCuboid(g_hero_l03_position,vars->cuboid_index)) moby_set_state(moby,4,-1);
        break;
    case 2:
        if(IsPointInCuboid(g_hero_l03_position,((AttackState *)vars)->ready[vars->unk_2D4])) {
            g_endako_boss_flags[0]=1; moby_set_state(moby,3,-1);
            vars->unk_2DC=*(s32 *)((u8 *)((u8 *)vars->path) + 0)-1;
        }
        break;
    case 3:
        if(vars->unk_2D8==vars->unk_2DC) {
            if(vars->unk_2D4==0) {
                *(s32 *)((u8 *)moby + 0x98)=0; *(u16 *)((u8 *)moby + 0x34)=(*(u16 *)((u8 *)moby + 0x34)|0x41)&0xEFFF;
                moby_set_state(moby,1,-1); vars->unk_2D4++;
            } else {
                *(s32 *)((u8 *)moby + 0x98)=0; *(u16 *)((u8 *)moby + 0x34)=(*(u16 *)((u8 *)moby + 0x34)|0x41)&0xEFFF;
                moby_set_state(moby,4,-1);
            }
        }
        break;
    case 4:
        if(g_endako_boss_zone_check_enabled && IsPointInCuboid(g_hero_l03_position,vars->cuboid_index)) {
            if(g_endako_boss_launch_queued) moby_set_state(moby,5,-1);
            else if(req_push_queue(g_str_clank_scene_key,0x36)) {
                g_endako_boss_launch_queued=1;req_launch_queued(g_str_clank_scene_key);moby_set_state(moby,5,-1);
            }
        }
        break;
    case 5:
        if(*(u16 *)((u8 *)moby + 0x96)>=21 && g_hero_l03_mode!=2) {
            u8 *path;
            moby_set_state(moby,6,2);
            *(u16 *)((u8 *)moby + 0x34)=(*(u16 *)((u8 *)moby + 0x34)&0xFFBE)|0x1000;
            *(s32 *)((u8 *)moby + 0x98)=*(s32 *)((u8 *)moby->pclass + 0x10);
            path=g_path_l03_entry_table[vars->unk_88];
            vars->unk_2DC=vars->unk_320; vars->path=path; vars->unk_2D8=vars->unk_320;
            qcopy(vars->unk_290,path+vars->unk_320*16+0x10); qcopy(moby->position,vars->unk_290);
            vars->unk_2A8=fast_arc_tan(g_hero_l03_state_block.position[0]-*(float *)((u8 *)moby + 0x10),g_hero_l03_state_block.position[1]-*(float *)((u8 *)moby + 0x14));
            *(float *)((u8 *)moby + 0xF8)=vars->unk_2A8;
            {u8 *linked=g_moby_record_base+(vars->unk_A8<<8);
            vars->blend=0.16666667f; vars->timer_2E0=60; vars->unk_290[2]-=7.0f;
            moby_set_flag_bit(linked,0);}
            script_queue_keyed_request(vars->request_key_B0,-1);
        }
        break;
    case 6:
        if(flag_set_first_pending(moby)) {
            if(moby->next_seq!=0) anim_start_blended(moby,0,0,5);
            if(moby->prev_state!=4) endako_boss_pick_pose(moby,moby->prev_state!=8);
        }
        if(vars->unk_2D8==vars->unk_2DC && fast_dec_word_timer(&vars->timer_2E0)) boss_choose_next_behaviour(moby);
        break;
    case 7: {
        int done=1;
        vars->unk_178=vars->unk_2F8; vars->unk_1F8=vars->unk_2FC;
        if(math_fabs(vars->unk_158-vars->unk_2F8)>0.01f) done=0;
        else if(math_fabs(vars->unk_1D8-vars->unk_2FC)>0.01f) done=0;
        if(done) {
            if(vars->unk_2F8!=0 && vars->unk_2FC!=0) {if(moby->next_seq!=3) anim_start_blended(moby,3,0,5);}
            else if(vars->unk_2F8!=0) {if(moby->next_seq!=1) anim_start_blended(moby,1,0,5);}
            else {if(moby->next_seq!=2) anim_start_blended(moby,2,0,5);}
            moby_set_state(moby,8,-1);
            {float first=vars->unk_2F8,second=vars->unk_2FC;
            vars->unk_2F0=(vars->unk_2E8=first,vars->unk_2EC=second,vars->unk_2F4=0.0f);}
        }
        break;
    }
    case 8: {
        int done=1,count;
        for(i=0;i<2;i++) {
            if(((AttackState *)vars)->target[i]!=0) {
                ApproachValue(&((AttackState *)vars)->blend[i],-((AttackState *)vars)->target[i],g_endako_boss_blend_rate*0.0002908882452175021f);
                *(float *)((u8 *)vars + (0x178+i*0x80))=((AttackState *)vars)->blend[i];
                if(math_fabs(((AttackState *)vars)->blend[i]+((AttackState *)vars)->target[i])>0.01f) done=0;
                if(((g_frame_l03_counter+i*4)&7)==0) {
                    *(VecQuad *)((u8 *)velocity + 0)=0; velocity[1]=math_random_signed_float_range(0,0.1f);velocity[2]=math_random_signed_float_range(0,0.1f);velocity[3]=1;
                    *(VecQuad *)((u8 *)position + 0)=*(VecQuad *)((u8 *)velocity + 0);moby_transform_joint_point(moby,i+2,work);transform_vector(position,position,work);
                    vec_scale_to_length(velocity,work,g_endako_boss_move_speed_a*0.016666668f);
                    PlayMobySound(3,0,moby);count=spark_shot_spawn(moby,position,velocity,((u8 *)vars)[0x34]);endako_boss_add_target(moby,count);
                }
            }
        }
        if(done) {vars->unk_2F8=vars->unk_2FC=0;moby_set_state(moby,6,2);}
        break;
    }
    case 9: break;
    case 10:
        if(flag_set_first_pending(moby)) {
            switch(vars->unk_3C2) {
            case 3: vars->timer_33C=math_random_int_range(4,6); break;
            case 2: vars->timer_33C=math_random_int_range(3,5); break;
            case 1: default: vars->timer_33C=math_random_int_range(2,3); break;
            }
            if(moby->next_seq!=4) anim_start_blended(moby,4,0,5);
        }
        if(moby->anim_flags&MOBY_ANIM_ENDED) moby_set_state(moby,11,-1);
        break;
    case 11: {
        int count;
        if(flag_set_first_pending(moby) && moby->next_seq!=6) anim_start_blended(moby,6,0,5);
        if(math_is_value_within_step_us2(moby,2.0f)) {
            moby_transform_joint_to_world(moby,4,position);qcopy(velocity,moby->rot_rows);velocity[2]=0;
            vec_scale_to_length(velocity,velocity,g_endako_boss_move_speed_b*0.016666668f);
            count=((u8 *)vars)[0x36];PlayMobySound(4,0,moby);
            object_spawn_and_init(moby,position,velocity,velocity,30,(float)count,(float)count,80,1,1.0f);
        }
        if((moby->anim_flags&MOBY_ANIM_ENDED) && fast_dec_word_timer(&vars->timer_33C)) moby_set_state(moby,6,2);
        break;
    }
    case 12: {
        int count;
        if(fast_dec_word_timer((u8 *)vars+0x2E4)) {moby_set_state(moby,6,2);break;}
        if(*(u16 *)((u8 *)moby + 0x96) && *(u16 *)((u8 *)moby + 0x96)%g_endako_boss_attack_interval==0) {
            moby_transform_joint_to_world(moby,vars->side>0?6:5,position);
            {float limit=g_endako_boss_height_limit, height, side, lateral;
            count=g_endako_boss_turn_count; vars->side=-vars->side;
            height=limit-position[2];
            *(VecQuad *)((u8 *)work + 0)=0; work[0]=0.016666668f;
            side=(float)vars->side*0.016666668f;
            lateral=g_endako_boss_lateral_offsets[vars->unk_3C2-1]*side;
            work[2]=2*height/(float)count; work[1]=lateral;}
            *(VecQuad *)((u8 *)velocity + 0)=*(VecQuad *)((u8 *)work + 0);matrix_mul_vec3(velocity,velocity,moby->rot_rows);
            FastVecScale(work,velocity,(float)(count>>1));FastVecAdd(work,work,position);FastVecSub(work,vars->unk_50,work);work[2]=0;
            vec_scale_to_length(work,work,g_endako_boss_lateral_offsets[vars->unk_3C2-1]*0.016666668f);
            part_create_interpolated_emitter(moby,0,position,velocity,work,count,300,((u8 *)vars)[0x35]);
        }
        break;
    }
    case 13:
        if(flag_set_first_pending(moby) && moby->next_seq!=8) anim_start_blended(moby,8,0,5);
        if(moby->anim_flags&MOBY_ANIM_ENDED) {moby_set_state(moby,10,4);endako_boss_pick_pose(moby,1);vars->blend=0;}
        break;
    case 14:
        if(flag_set_first_pending(moby)) {if(moby->next_seq!=8)anim_start_blended(moby,8,0,5);}
        else if(moby->next_seq!=0)anim_start_blended(moby,0,0,5);
        if(*(u16 *)((u8 *)moby + 0x96)%45==0) {
            *(VecQuad *)((u8 *)velocity + 0)=0;velocity[0]=math_random_float_range(-2,2);velocity[1]=math_random_float_range(-4,4);velocity[2]=math_random_float_range(-1,3);
            *(VecQuad *)((u8 *)position + 0)=*(VecQuad *)((u8 *)velocity + 0);matrix_mul_vec3(position,position,moby->rot_rows);FastVecAdd(position,position,moby->position);PlayMobySound(2,0,moby);
            SpawnExplosion(position,0,25,20,20,20,45,1,0,0,0,0,1,20);
        }
        StepAngleTowardTarget(&vars->unk_2A0,0,0.26179942f,0.0014544413425028324f);
        vars->angle=vars->unk_2A0;vars->unk_2DC=vars->unk_2D8;
        if(*(u16 *)((u8 *)moby + 0x96)>=180) {
            FastVecSub(position,g_camera_pose_buffer,moby->position);vec_scale_to_length(position,position,1);part_spawn_blast_effect_moby(moby,moby->position,position,0);
            moby_set_state(moby,15,-1);*(s32 *)&vars->path=0;vars->blend=-0.083333336f;
        } else vars->unk_2C0=FastAddRotations(vars->unk_2C0,(float)*(u16 *)((u8 *)moby + 0x96)*0.0024240687489509583f);
        break;
    case 15: {
        int count;
        float x;
        if(*(u16 *)((u8 *)moby + 0x96)%15==0) {
            *(VecQuad *)((u8 *)velocity + 0)=0;velocity[0]=math_random_float_range(-2,2);velocity[1]=math_random_float_range(-2,2);velocity[2]=math_random_float_range(0,3);
            *(VecQuad *)((u8 *)position + 0)=*(VecQuad *)((u8 *)velocity + 0);matrix_mul_vec3(position,position,moby->rot_rows);FastVecAdd(position,position,moby->position);PlayMobySound(2,0,moby);
            SpawnExplosion(position,0,25,20,20,20,45,0,0,0,0,0,1,20);
        }
        StepAngleTowardTarget(&vars->unk_2A0,0,0.78539824f,0.02617994323372841f);StepAngleTowardTarget(&vars->angle,0,1.5707965f,0.02617994323372841f);
        x=IntToFloat(*(u16 *)((u8 *)moby + 0x96));vars->blend-=x*9.259259968530387e-05f;vars->unk_290[2]+=vars->blend;
        if(!vars->unk_3C0 && vars->unk_290[2]<vars->unk_2B8-1) {vars->unk_3C0=1;SetDeathBits_us2(moby,0,3);}
        if(vars->unk_290[2]<vars->unk_2B8-12) {
            cam_end_override(vars->unk_2C8);moby_set_flag_bit(g_moby_record_base+(vars->unk_A4<<8),0);script_queue_keyed_request(vars->request_key_B4,vars->request);
            if(vars->unk_2C4)DeleteMoby((void *)vars->unk_2C4);
            g_endako_boss_flags[1]=1;moby_mark_table_entry_flagged(moby->mission);count=vars->sound;
            if(count!=-1) {u8 *sound=g_sound_l03_slot_table+count*0x70;if(*(u8 **)(sound+0x88)==moby && sound[0x74])snd_stop_voice(count);}
            vars->sound=-1;DeleteMoby(moby);return;
        }
        break;
    }
    }
    endako_boss_update_helpers(moby);
}
