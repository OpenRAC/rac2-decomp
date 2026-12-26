#include "names.h"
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
#include "pvars/endako_boss.h"
#include "structs/vector.h"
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
extern int math_is_value_within_step(void *,float);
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
extern void SetDeathBits(void *,int,int);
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

/* Runs one frame of the Endako boss: waits for the hero, flies along its paths, picks
 * attacks (fire shots, throw bombs, spin up) and plays its death. */
void endako_boss_update(Moby *moby) {
    EndakoBossVars *vars=moby->pvars;
    float a[4] __attribute__((aligned(16)));
    float b[4] __attribute__((aligned(16)));
    float c[16] __attribute__((aligned(16)));
    int i;
    endako_boss_update_damage(moby);
    switch(moby->state) {
    case 1:
        if (IsPointInCuboid(g_hero_l03_position,((AttackState *)vars)->activation[vars->area])) {
            u8 *path;
            moby_set_state(moby,2,-1);
            moby->flags=(moby->flags&0xFFBE)|0x1000;
            moby->collision=moby->pclass->collision;
            path=g_path_l03_entry_table[((AttackState *)vars)->paths[vars->area]];
            vars->path_target=0; vars->path=path; vars->path_point=0;
            qcopy(vars->base_position,path+0x10);
            vars->base_position[2]-=7.0f;
            qcopy(moby->position,vars->base_position); qzero(vars->base_rotation);
            vars->base_rotation[2]=fast_arc_tan(g_hero_l03_state_block.position[0]-moby->position[0],g_hero_l03_state_block.position[1]-moby->position[1]);
            vars->blend=0.16666667f;
        }
        if(IsPointInCuboid(g_hero_l03_position,vars->cuboid_index)) moby_set_state(moby,4,-1);
        break;
    case 2:
        if(IsPointInCuboid(g_hero_l03_position,((AttackState *)vars)->ready[vars->area])) {
            g_endako_boss_flags[0]=1; moby_set_state(moby,3,-1);
            vars->path_point=*(s32 *)((u8 *)((u8 *)vars->path) + 0)-1;
        }
        break;
    case 3:
        if(vars->path_target==vars->path_point) {
            if(vars->area==0) {
                moby->collision=0; moby->flags=(moby->flags|0x41)&0xEFFF;
                moby_set_state(moby,1,-1); vars->area++;
            } else {
                moby->collision=0; moby->flags=(moby->flags|0x41)&0xEFFF;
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
        if(moby->state_time>=21 && g_hero_l03_mode!=2) {
            u8 *path;
            moby_set_state(moby,6,2);
            moby->flags=(moby->flags&0xFFBE)|0x1000;
            moby->collision=moby->pclass->collision;
            path=g_path_l03_entry_table[vars->entry_path];
            vars->path_point=vars->start_point; vars->path=path; vars->path_target=vars->start_point;
            qcopy(vars->base_position,path+vars->start_point*16+0x10); qcopy(moby->position,vars->base_position);
            vars->base_rotation[2]=fast_arc_tan(g_hero_l03_state_block.position[0]-moby->position[0],g_hero_l03_state_block.position[1]-moby->position[1]);
            moby->rot[2]=vars->base_rotation[2];
            {u8 *linked_moby=g_moby_record_base+(vars->linked_moby_2<<8);
            vars->blend=0.16666667f; vars->timer_2E0=60; vars->base_position[2]-=7.0f;
            moby_set_flag_bit(linked_moby,0);}
            script_queue_keyed_request(vars->request_key_B0,-1);
        }
        break;
    case 6:
        if(flag_set_first_pending(moby)) {
            if(moby->next_seq!=0) anim_start_blended(moby,0,0,5);
            if(moby->prev_state!=4) endako_boss_pick_pose(moby,moby->prev_state!=8);
        }
        if(vars->path_target==vars->path_point && fast_dec_word_timer(&vars->timer_2E0)) boss_choose_next_behaviour(moby);
        break;
    case 7: {
        int done=1;
        vars->joint0_turn.goal[2]=vars->left_speed; vars->joint1_turn.goal[2]=vars->right_speed;
        if(math_fabs(vars->joint0_turn.rot[2]-vars->left_speed)>0.01f) done=0;
        else if(math_fabs(vars->joint1_turn.rot[2]-vars->right_speed)>0.01f) done=0;
        if(done) {
            if(vars->left_speed!=0 && vars->right_speed!=0) {if(moby->next_seq!=3) anim_start_blended(moby,3,0,5);}
            else if(vars->left_speed!=0) {if(moby->next_seq!=1) anim_start_blended(moby,1,0,5);}
            else {if(moby->next_seq!=2) anim_start_blended(moby,2,0,5);}
            moby_set_state(moby,8,-1);
            {float first=vars->left_speed,second=vars->right_speed;
            vars->gauge=(vars->gauge_min=first,vars->gauge_max=second,vars->gauge_step=0.0f);}
        }
        break;
    }
    /* Swings the two angles back past their targets, firing a spark shot from each moving side
       every 8 frames. */
    case 8: {
        int done=1,n;
        for(i=0;i<2;i++) {
            if(((AttackState *)vars)->target[i]!=0) {
                ApproachValue(&((AttackState *)vars)->blend[i],-((AttackState *)vars)->target[i],g_endako_boss_blend_rate*0.0002908882452175021f);
                *(float *)((u8 *)vars + (0x178+i*0x80))=((AttackState *)vars)->blend[i];
                if(math_fabs(((AttackState *)vars)->blend[i]+((AttackState *)vars)->target[i])>0.01f) done=0;
                if(((g_frame_l03_counter+i*4)&7)==0) {
                    *(VecQuad *)((u8 *)b + 0)=0; b[1]=math_random_signed_float_range(0,0.1f);b[2]=math_random_signed_float_range(0,0.1f);b[3]=1;
                    *(VecQuad *)((u8 *)a + 0)=*(VecQuad *)((u8 *)b + 0);moby_transform_joint_point(moby,i+2,c);transform_vector(a,a,c);
                    vec_scale_to_length(b,c,g_endako_boss_move_speed_a*0.016666668f);
                    PlayMobySound(3,0,moby);n=spark_shot_spawn(moby,a,b,vars->info.damage);endako_boss_add_target(moby,n);
                }
            }
        }
        if(done) {vars->left_speed=vars->right_speed=0;moby_set_state(moby,6,2);}
        break;
    }
    case 9: break;
    case 10:
        if(flag_set_first_pending(moby)) {
            switch(vars->lane) {
            case 3: vars->timer_33C=math_random_int_range(4,6); break;
            case 2: vars->timer_33C=math_random_int_range(3,5); break;
            case 1: default: vars->timer_33C=math_random_int_range(2,3); break;
            }
            if(moby->next_seq!=4) anim_start_blended(moby,4,0,5);
        }
        if(moby->anim_flags&MOBY_ANIM_ENDED) moby_set_state(moby,11,-1);
        break;
    case 11: {
        int n;
        if(flag_set_first_pending(moby) && moby->next_seq!=6) anim_start_blended(moby,6,0,5);
        if(math_is_value_within_step(moby,2.0f)) {
            moby_transform_joint_to_world(moby,4,a);qcopy(b,moby->rot_rows);b[2]=0;
            vec_scale_to_length(b,b,g_endako_boss_move_speed_b*0.016666668f);
            n=vars->info.attack_damage[1];PlayMobySound(4,0,moby);
            object_spawn_and_init(moby,a,b,b,30,(float)n,(float)n,80,1,1.0f);
        }
        if((moby->anim_flags&MOBY_ANIM_ENDED) && fast_dec_word_timer(&vars->timer_33C)) moby_set_state(moby,6,2);
        break;
    }
    /* Lobs shots from alternating sides until the timer runs out. */
    case 12: {
        int n;
        if(fast_dec_word_timer(&vars->timer_2E4)) {moby_set_state(moby,6,2);break;}
        if(moby->state_time && moby->state_time%g_endako_boss_attack_interval==0) {
            moby_transform_joint_to_world(moby,vars->side>0?6:5,a);
            {float limit=g_endako_boss_height_limit, height, side, lateral;
            n=g_endako_boss_turn_count; vars->side=-vars->side;
            height=limit-a[2];
            *(VecQuad *)((u8 *)c + 0)=0; c[0]=0.016666668f;
            side=(float)vars->side*0.016666668f;
            lateral=g_endako_boss_lateral_offsets[vars->lane-1]*side;
            c[2]=2*height/(float)n; c[1]=lateral;}
            *(VecQuad *)((u8 *)b + 0)=*(VecQuad *)((u8 *)c + 0);matrix_mul_vec3(b,b,moby->rot_rows);
            FastVecScale(c,b,(float)(n>>1));FastVecAdd(c,c,a);FastVecSub(c,vars->aim.position,c);c[2]=0;
            vec_scale_to_length(c,c,g_endako_boss_lateral_offsets[vars->lane-1]*0.016666668f);
            part_create_interpolated_emitter(moby,0,a,b,c,n,300,vars->info.attack_damage[0]);
        }
        break;
    }
    case 13:
        if(flag_set_first_pending(moby) && moby->next_seq!=8) anim_start_blended(moby,8,0,5);
        if(moby->anim_flags&MOBY_ANIM_ENDED) {moby_set_state(moby,10,4);endako_boss_pick_pose(moby,1);vars->blend=0;}
        break;
    /* States 14 and 15 are the death sequence: explosions, then the boss sinks and is removed. */
    case 14:
        if(flag_set_first_pending(moby)) {if(moby->next_seq!=8)anim_start_blended(moby,8,0,5);}
        else if(moby->next_seq!=0)anim_start_blended(moby,0,0,5);
        if(moby->state_time%45==0) {
            *(VecQuad *)((u8 *)b + 0)=0;b[0]=math_random_float_range(-2,2);b[1]=math_random_float_range(-4,4);b[2]=math_random_float_range(-1,3);
            *(VecQuad *)((u8 *)a + 0)=*(VecQuad *)((u8 *)b + 0);matrix_mul_vec3(a,a,moby->rot_rows);FastVecAdd(a,a,moby->position);PlayMobySound(2,0,moby);
            SpawnExplosion(a,0,25,20,20,20,45,1,0,0,0,0,1,20);
        }
        StepAngleTowardTarget(vars->base_rotation,0,0.26179942f,0.0014544413425028324f);
        vars->base_rotation[1]=vars->base_rotation[0];vars->path_point=vars->path_target;
        if(moby->state_time>=180) {
            FastVecSub(a,g_camera_pose_buffer,moby->position);vec_scale_to_length(a,a,1);part_spawn_blast_effect_moby(moby,moby->position,a,0);
            moby_set_state(moby,15,-1);*(s32 *)&vars->path=0;vars->blend=-0.083333336f;
        } else vars->bob_phase=FastAddRotations(vars->bob_phase,(float)moby->state_time*0.0024240687489509583f);
        break;
    case 15: {
        int n;
        float state_time;
        if(moby->state_time%15==0) {
            *(VecQuad *)((u8 *)b + 0)=0;b[0]=math_random_float_range(-2,2);b[1]=math_random_float_range(-2,2);b[2]=math_random_float_range(0,3);
            *(VecQuad *)((u8 *)a + 0)=*(VecQuad *)((u8 *)b + 0);matrix_mul_vec3(a,a,moby->rot_rows);FastVecAdd(a,a,moby->position);PlayMobySound(2,0,moby);
            SpawnExplosion(a,0,25,20,20,20,45,0,0,0,0,0,1,20);
        }
        StepAngleTowardTarget(vars->base_rotation,0,0.78539824f,0.02617994323372841f);StepAngleTowardTarget(&vars->base_rotation[1],0,1.5707965f,0.02617994323372841f);
        state_time=IntToFloat(moby->state_time);vars->blend-=state_time*9.259259968530387e-05f;vars->base_position[2]+=vars->blend;
        if(!vars->has_fallen && vars->base_position[2]<vars->fall_start_z-1) {vars->has_fallen=1;SetDeathBits(moby,0,3);}
        if(vars->base_position[2]<vars->fall_start_z-12) {
            cam_end_override((s32)vars->camera_override);moby_set_flag_bit(g_moby_record_base+(vars->linked_moby<<8),0);script_queue_keyed_request(vars->request_key_B4,vars->request);
            if((s32)vars->eased_child)DeleteMoby(vars->eased_child);
            g_endako_boss_flags[1]=1;moby_mark_table_entry_flagged(moby->mission);n=vars->sound;
            if(n!=-1) {u8 *sound=g_sound_l03_slot_table+n*0x70;if(*(u8 **)(sound+0x88)==moby && sound[0x74])snd_stop_voice(n);}
            vars->sound=-1;DeleteMoby(moby);return;
        }
        break;
    }
    }
    endako_boss_update_helpers(moby);
}
