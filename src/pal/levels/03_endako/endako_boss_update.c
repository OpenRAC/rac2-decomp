#include "common.h"
#include "structs/hero.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "enums/game_mode.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/math.h"
#include "game/moby.h"
#include "globals/hero_state_block_data.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int flag_set_first_pending(struct Moby *moby);
extern int req_launch_queued(void *queue);
extern int req_push_queue(void *queue, int value);
extern void script_queue_keyed_request(int request_key, int request_value);
/* endako_boss_update_pal, the PAL copy of endako_boss_update: the same C, where rename endako_boss_update_damage becomes endako_boss_update_damage_pal; rename anim_start_blended becomes anim_start_blended_pal; rename boss_choose_next_behaviour becomes boss_choose_next_behaviour_pal; rename spark_shot_spawn becomes spark_shot_spawn_pal; rename math_is_value_within_step becomes math_is_value_within_step_pal; rename object_spawn_and_init becomes object_spawn_and_init_pal; rename SpawnExplosion becomes SpawnExplosion_pal; rename part_spawn_blast_effect_moby becomes part_spawn_blast_effect_moby_pal; rename SetDeathBits becomes SetDeathBits_pal; rename endako_boss_update_parts becomes endako_boss_update_helpers_pal; scale g_endako_boss_turn_count; wrap H(e,0x96) PAL_FRAMES({e}); .... */
/* The 15-state per-frame update of one Endako entity. -G8 for its small data;
 * -g (config/cflags.txt) gives the two nops retail has before state 12's div.s.
 *
 * func_002AA800 returns the angle still left, the result of its last call to
 * func_002AA738, as RAC1's ApproachValue returns the distance left. No caller
 * here reads it, but the call still defines $f0: that is why state 14's copy
 * right after it takes $f1.
 */
#include "pvars/endako_boss.h"
#include "structs/voice.h"
#include "game/particles.h"

extern u8 g_hero_position_l03[], g_request_queue_l03[], g_camera_eye_l03[];
extern Hero g_hero_l03;
extern u8 g_endako_boss_flags[2] NOT_SDA;
extern u8 *g_paths_l03[], *g_moby_pool_start_l03;
extern int g_endako_boss_zone_check_enabled __attribute__((sda)), g_endako_boss_launch_queued __attribute__((sda)), g_current_game_mode_l03 __attribute__((sda));
extern float g_endako_boss_blend_rate __attribute__((sda)), g_endako_boss_move_speed_a __attribute__((sda)), g_endako_boss_move_speed_b __attribute__((sda));
extern int g_endako_boss_attack_interval __attribute__((sda)), g_endako_boss_turn_count __attribute__((sda));
extern float g_endako_boss_lateral_offsets[3] SDATA(D_L03_001B1030);
extern float g_endako_boss_height_limit __attribute__((sda));
extern int g_level_frame_count_l03;
extern void endako_boss_update_damage_pal(void *);
extern void anim_start_blended_pal(void *,int,int,int);
extern void endako_boss_pick_pose(void *,int);
extern void boss_choose_next_behaviour_pal(void *);
extern u8 *spark_shot_spawn_pal(void *,void *,void *,int);
extern void endako_boss_add_target(void *,int);
extern int math_is_value_within_step_pal(void *,float);
extern u8 *object_spawn_and_init_pal(void *,void *,void *,void *,int,float,float,int,int,float);
extern char *SpawnExplosion_pal(void *,int,int,int,int,int,int,int,int,int,int,int,float,float);
extern float StepAngleTowardTarget(void *,int,float,float);
extern char *part_spawn_blast_effect_moby_pal(void *,void *,void *,float);
extern void SetDeathBits_pal(void *,int,int);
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
    EndakoBossVars *vars=entity->pvars;
    float a[4] __attribute__((aligned(16)));
    float b[4] __attribute__((aligned(16)));
    float c[16] __attribute__((aligned(16)));
    int i;
    endako_boss_update_damage_pal(entity);
    switch(entity->state) {
    case ENDAKO_BOSS_WAITS:
        if (IsPointInCuboid(g_hero_position_l03,((AttackState *)vars)->activation[vars->area])) {
            u8 *path;
            moby_set_state(entity,ENDAKO_BOSS_FLIES_ALONG_PATH,-1);
            entity->flags=(entity->flags&0xFFBE)|0x1000;
            entity->collision=entity->pclass->collision;
            path=g_paths_l03[((AttackState *)vars)->paths[vars->area]];
            vars->path_target=0; vars->path=path; vars->path_point=0;
            qcopy(vars->base_position,path+0x10);
            vars->base_position[2]-=7.0f;
            qcopy(entity->position,vars->base_position); qzero(vars->base_rotation);
            vars->base_rotation[2]=fast_arc_tan(g_hero_l03.motion.pos[0]-entity->position[0],g_hero_l03.motion.pos[1]-entity->position[1]);
            vars->blend=PAL_SPEED(PER_SEC(10));
        }
        if(IsPointInCuboid(g_hero_position_l03,vars->cuboid_index)) moby_set_state(entity,ENDAKO_BOSS_WAITS_FOR_PLAYER,-1);
        break;
    case ENDAKO_BOSS_FLIES_ALONG_PATH:
        if(IsPointInCuboid(g_hero_position_l03,((AttackState *)vars)->ready[vars->area])) {
            g_endako_boss_flags[0]=1; moby_set_state(entity,ENDAKO_BOSS_ENDS_PATH,-1);
            vars->path_point=*(s32 *)((u8 *)(vars->path))-1;
        }
        break;
    case ENDAKO_BOSS_ENDS_PATH:
        if(vars->path_target==vars->path_point) {
            if(vars->area==0) {
                entity->collision=0; entity->flags=(entity->flags|0x41)&0xEFFF;
                moby_set_state(entity,ENDAKO_BOSS_WAITS,-1); vars->area++;
            } else {
                entity->collision=0; entity->flags=(entity->flags|0x41)&0xEFFF;
                moby_set_state(entity,ENDAKO_BOSS_WAITS_FOR_PLAYER,-1);
            }
        }
        break;
    case ENDAKO_BOSS_WAITS_FOR_PLAYER:
        if(g_endako_boss_zone_check_enabled && IsPointInCuboid(g_hero_position_l03,vars->cuboid_index)) {
            if(g_endako_boss_launch_queued) moby_set_state(entity,ENDAKO_BOSS_STARTS_FIGHT,-1);
            else if(req_push_queue(g_request_queue_l03,0x36)) {
                g_endako_boss_launch_queued=1;req_launch_queued(g_request_queue_l03);moby_set_state(entity,ENDAKO_BOSS_STARTS_FIGHT,-1);
            }
        }
        break;
    case ENDAKO_BOSS_STARTS_FIGHT:
        if(entity->state_time>=18 && g_current_game_mode_l03!=GAME_MODE_CUTSCENE) {
            u8 *path;
            moby_set_state(entity,ENDAKO_BOSS_STANDS,2);
            entity->flags=(entity->flags&0xFFBE)|0x1000;
            entity->collision=entity->pclass->collision;
            path=g_paths_l03[vars->entry_path];
            vars->path_point=vars->start_point; vars->path=path; vars->path_target=vars->start_point;
            qcopy(vars->base_position,path+vars->start_point*16+0x10); qcopy(entity->position,vars->base_position);
            vars->base_rotation[2]=fast_arc_tan(g_hero_l03.motion.pos[0]-entity->position[0],g_hero_l03.motion.pos[1]-entity->position[1]);
            entity->rot[2]=vars->base_rotation[2];
            {u8 *linked=g_moby_pool_start_l03+(vars->linked_moby_2<<8);
            vars->blend=PAL_SPEED(PER_SEC(10)); vars->timer_2E0=50; vars->base_position[2]-=7.0f;
            moby_set_flag_bit(linked,0);}
            script_queue_keyed_request(vars->request_key_B0,-1);
        }
        break;
    case ENDAKO_BOSS_STANDS:
        if(flag_set_first_pending(entity)) {
            if(entity->next_seq!=0) anim_start_blended_pal(entity,0,0,5);
            if(entity->prev_state!=4) endako_boss_pick_pose(entity,entity->prev_state!=8);
        }
        if(vars->path_target==vars->path_point && fast_dec_word_timer(&vars->timer_2E0)) boss_choose_next_behaviour_pal(entity);
        break;
    case ENDAKO_BOSS_PREPARES_SHOT: {
        int done=1;
        vars->joint0_turn.goal[2]=vars->left_speed; vars->joint1_turn.goal[2]=vars->right_speed;
        if(math_fabs(vars->joint0_turn.rot[2]-vars->left_speed)>0.01f) done=0;
        else if(math_fabs(vars->joint1_turn.rot[2]-vars->right_speed)>0.01f) done=0;
        if(done) {
            if(vars->left_speed!=0 && vars->right_speed!=0) {if(entity->next_seq!=3) anim_start_blended_pal(entity,3,0,4);}
            else if(vars->left_speed!=0) {if(entity->next_seq!=1) anim_start_blended_pal(entity,1,0,4);}
            else {if(entity->next_seq!=2) anim_start_blended_pal(entity,2,0,4);}
            moby_set_state(entity,ENDAKO_BOSS_SHOOTS,-1);
            {float first=vars->left_speed,second=vars->right_speed;
            vars->gauge=(vars->gauge_min=first,vars->gauge_max=second,vars->gauge_step=0.0f);}
        }
        break;
    }
    case ENDAKO_BOSS_SHOOTS: {
        int done=1,n;
        for(i=0;i<2;i++) {
            if(((AttackState *)vars)->target[i]!=0) {
                ApproachValue(&((AttackState *)vars)->blend[i],-((AttackState *)vars)->target[i],g_endako_boss_blend_rate*PAL_SPEED(DEG_PER_SEC(1)));
                *(float *)((u8 *)vars + (0x178+i*0x80))=((AttackState *)vars)->blend[i];
                if(math_fabs(((AttackState *)vars)->blend[i]+((AttackState *)vars)->target[i])>0.01f) done=0;
                if(((g_level_frame_count_l03+i*4)&7)==0) {
                    *(VecQuad *)(b)=0; b[1]=math_random_signed_float_range(0,0.1f);b[2]=math_random_signed_float_range(0,0.1f);b[3]=1;
                    vec_copy(a, b);moby_transform_joint_point(entity,i+2,c);transform_vector(a,a,c);
                    vec_scale_to_length(b,c,g_endako_boss_move_speed_a*PAL_SPEED(PER_SEC(1)));
                    PlayMobySound(3,0,entity);n=spark_shot_spawn_pal(entity,a,b,vars->info.damage);endako_boss_add_target(entity,n);
                }
            }
        }
        if(done) {vars->left_speed=vars->right_speed=0;moby_set_state(entity,ENDAKO_BOSS_STANDS,2);}
        break;
    }
    case 9: break;
    case ENDAKO_BOSS_PREPARES_THROW:
        if(flag_set_first_pending(entity)) {
            switch(vars->lane) {
            case 3: vars->timer_33C=math_random_int_range(4,6); break;
            case 2: vars->timer_33C=math_random_int_range(3,5); break;
            case 1: default: vars->timer_33C=math_random_int_range(2,3); break;
            }
            if(entity->next_seq!=4) anim_start_blended_pal(entity,4,0,4);
        }
        if(entity->anim_flags&MOBY_ANIM_ENDED) moby_set_state(entity,ENDAKO_BOSS_THROWS,-1);
        break;
    case ENDAKO_BOSS_THROWS: {
        int n;
        if(flag_set_first_pending(entity) && entity->next_seq!=6) anim_start_blended_pal(entity,6,0,4);
        if(math_is_value_within_step_pal(entity,2.0f)) {
            moby_transform_joint_to_world(entity,4,a);qcopy(b,entity->rot_rows);b[2]=0;
            vec_scale_to_length(b,b,g_endako_boss_move_speed_b*PAL_SPEED(PER_SEC(1)));
            n=vars->info.attack_damage[1];PlayMobySound(4,0,entity);
            object_spawn_and_init_pal(entity,a,b,b,30,(float)n,(float)n,80,1,1.0f);
        }
        if((entity->anim_flags&MOBY_ANIM_ENDED) && fast_dec_word_timer(&vars->timer_33C)) moby_set_state(entity,ENDAKO_BOSS_STANDS,2);
        break;
    }
    case ENDAKO_BOSS_FIRES_BEAM: {
        int n;
        if(fast_dec_word_timer(&vars->timer_2E4)) {moby_set_state(entity,ENDAKO_BOSS_STANDS,2);break;}
        if(entity->state_time && entity->state_time%PAL_FRAMES(g_endako_boss_attack_interval)==0) {
            moby_transform_joint_to_world(entity,vars->side>0?6:5,a);
            {float limit=g_endako_boss_height_limit, height, side, lateral;
            n=PAL_FRAMES(g_endako_boss_turn_count); vars->side=-vars->side;
            height=limit-a[2];
            *(VecQuad *)(c)=0; c[0]=0.020000001f;
            side=(float)vars->side*PAL_SPEED(PER_SEC(1));
            lateral=g_endako_boss_lateral_offsets[vars->lane-1]*side;
            c[2]=2*height/(float)n; c[1]=lateral;}
            vec_copy(b, c);matrix_mul_vec3(b,b,entity->rot_rows);
            FastVecScale(c,b,(float)(n>>1));FastVecAdd(c,c,a);FastVecSub(c,vars->aim.position,c);c[2]=0;
            vec_scale_to_length(c,c,g_endako_boss_lateral_offsets[vars->lane-1]*PAL_SPEED(PER_SEC(1)));
            part_create_interpolated_emitter(entity,0,a,b,c,n,250,vars->info.attack_damage[0]);
        }
        break;
    }
    case ENDAKO_BOSS_IS_HIT:
        if(flag_set_first_pending(entity) && entity->next_seq!=8) anim_start_blended_pal(entity,8,0,4);
        if(entity->anim_flags&MOBY_ANIM_ENDED) {moby_set_state(entity,ENDAKO_BOSS_PREPARES_THROW,4);endako_boss_pick_pose(entity,1);vars->blend=0;}
        break;
    case ENDAKO_BOSS_FALLS:
        if(flag_set_first_pending(entity)) {if(entity->next_seq!=8)anim_start_blended_pal(entity,8,0,5);}
        else if(entity->next_seq!=0)anim_start_blended_pal(entity,0,0,5);
        if(entity->state_time%37==0) {
            *(VecQuad *)(b)=0;b[0]=math_random_float_range(-2,2);b[1]=math_random_float_range(-4,4);b[2]=math_random_float_range(-1,3);
            vec_copy(a, b);matrix_mul_vec3(a,a,entity->rot_rows);FastVecAdd(a,a,entity->position);PlayMobySound(2,0,entity);
            SpawnExplosion_pal(a,0,25,20,20,20,45,1,0,0,0,0,1,20);
        }
        StepAngleTowardTarget(vars->base_rotation,0,DEG_PER_SEC(900),0.0017453296f);
        vars->base_rotation[1]=vars->base_rotation[0];vars->path_point=vars->path_target;
        if(entity->state_time>=150) {
            FastVecSub(a,g_camera_eye_l03,entity->position);vec_scale_to_length(a,a,1);part_spawn_blast_effect_moby_pal(entity,entity->position,a,0);
            moby_set_state(entity,ENDAKO_BOSS_DIES,-1);vars->path=0;vars->blend=-PAL_SPEED(PER_SEC(5));
        } else vars->bob_phase=FastAddRotations(vars->bob_phase,(float)entity->state_time*PAL_ACCEL(DEG_PER_SEC_SQ(500)));
        break;
    case ENDAKO_BOSS_DIES: {
        int n;
        float fall_time;
        if(entity->state_time%12==0) {
            *(VecQuad *)(b)=0;b[0]=math_random_float_range(-2,2);b[1]=math_random_float_range(-2,2);b[2]=math_random_float_range(0,3);
            vec_copy(a, b);matrix_mul_vec3(a,a,entity->rot_rows);FastVecAdd(a,a,entity->position);PlayMobySound(2,0,entity);
            SpawnExplosion_pal(a,0,25,20,20,20,45,0,0,0,0,0,1,20);
        }
        StepAngleTowardTarget(vars->base_rotation,0,DEG(45),PAL_SPEED(PER_SEC(DEG(90))));StepAngleTowardTarget(&vars->base_rotation[1],0,DEG(90),PAL_SPEED(PER_SEC(DEG(90))));
        fall_time=IntToFloat(entity->state_time);vars->blend-=fall_time*0.00016000001f;vars->base_position[2]+=vars->blend;
        if(!vars->has_fallen && vars->base_position[2]<vars->fall_start_z-1) {vars->has_fallen=1;SetDeathBits_pal(entity,0,3);}
        if(vars->base_position[2]<vars->fall_start_z-12) {
            cam_end_override(vars->camera_override);moby_set_flag_bit(g_moby_pool_start_l03+(vars->linked_moby<<8),0);script_queue_keyed_request(vars->request_key_B4,vars->request);
            if((s32)vars->eased_child)DeleteMoby((void *)(s32)vars->eased_child);
            g_endako_boss_flags[1]=1;moby_mark_table_entry_flagged(entity->mission);n=vars->sound;
            if(n!=-1) {if(g_sound_state.voices[n].moby==entity && g_sound_state.voices[n].state)snd_stop_voice(n);}
            vars->sound=-1;DeleteMoby(entity);return;
        }
        break;
    }
    }
    endako_boss_update_helpers_pal(entity);
}
