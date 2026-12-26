/* func_PAL_L03_004211B8, the PAL copy of func_L03_0041BE50: the same C, where frame counts become 5/6 of
   their value and the 0.1 vector scale becomes 0.12 for 50 Hz. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateEndakoRespawningEnemyVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x2A];
    /* 0x50 */ f32 radius;
    /* 0x54 */ u8 pad_54[0x34];
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ u8 pad_90[0x40];
    /* 0xD0 */ s32 unk_D0;
    /* 0xD4 */ u8 pad_D4[0xA4];
    /* 0x178 */ s16 unk_178;
    /* 0x17A */ u8 pad_17A[0x76];
    /* 0x1F0 */ f32 unk_1F0;
    /* 0x1F4 */ f32 unk_1F4;
    /* 0x1F8 */ u8 pad_1F8[0xC];
    /* 0x204 */ s32 unk_204;
    /* 0x208 */ u8 pad_208[0x88];
    /* 0x290 */ s32 path;
    /* 0x294 */ u8 pad_294[0x8];
    /* 0x29C */ s32 unk_29C;
    /* 0x2A0 */ s32 unk_2A0;
    /* 0x2A4 */ s32 unk_2A4;
    /* 0x2A8 */ s32 cuboid_index;
    /* 0x2AC */ s32 unk_2AC;
    /* 0x2B0 */ f32 unk_2B0[4];
    /* 0x2C0 */ f32 unk_2C0;
    /* 0x2C4 */ f32 unk_2C4;
    /* 0x2C8 */ s32 unk_2C8;
    /* 0x2CC */ u8 pad_2CC[0x4];
    /* 0x2D0 */ s16 unk_2D0;
    /* 0x2D2 */ u8 pad_2D2[0x4];
    /* 0x2D6 */ s16 unk_2D6;
    /* 0x2D8 */ s32 timer_2D8;
    /* 0x2DC */ u8 pad_2DC[0x4];
    /* 0x2E0 */ f32 unk_2E0;
    /* 0x2E4 */ s32 timer_2E4;
} UpdateEndakoRespawningEnemyVars;

extern float g_sweeper_bot_speed_fast SDATA(D_L03_001B1BA4) __attribute__((sda));
extern float g_sweeper_bot_speed_slow SDATA(D_L03_001B1BA0) __attribute__((sda));
extern float g_sweeper_bot_idle_scale SDATA(D_L03_001B1B90) __attribute__((sda));
extern float g_sweeper_bot_turn_range SDATA(D_L03_001B1B98) __attribute__((sda));
extern float g_sweeper_bot_local_offset[4] SDATA(D_L03_001B1BB0) __attribute__((sda));
extern u8 g_camera_pose_buffer[];
extern u8 g_effect_descriptor_default[] NOT_SDA __attribute__((sda));
/* Two bounds of the spin-angle range, with an absolute view of its upper bound. */
extern float D_L03_001B1B98_abs[] __asm__("D_L03_001B1B98") __attribute__((sda));
extern int g_bot_hit_count;
extern int g_bot_hit_flag[] __attribute__((sda));
/* The 32 skill-point flags scanned by func_002B0E90. */
extern u8 g_item_enabled_flags[ITEM_SPIDERBOT_GLOVE] __attribute__((sda));
/* The same path-table pointer is read absolutely and through GP. */
extern u8 *g_linked_effect_records[] __attribute__((sda));
extern u8 *D_L03_001B2B0C_gp SDATA(D_L03_001B2B0C) __attribute__((sda));
extern u8 *g_collision_hit_result NOT_SDA;
extern void sweeper_bot_update_core_pal(void *);
extern int IsPointInCuboid(void *,int);
extern void moby_set_state(void *,int,int);
extern void anim_start_blended_pal(void *,int,int,int);
extern float vec_distance_xy(void *,void *);
extern int flag_set_second_pending(void *);
extern float math_random_signed_float_range(float,float);
extern int moby_dispatch_action_by_kind(void *,void *);
extern void matrix_mul_vec3(void *,void *,void *);
extern void FastVecAdd(void *,void *,void *);
extern int PlayMobySound(int,int,void *);
extern void part_spawn_explosion_with_sparks_pal(void *,void *,int,float,float);
extern void FastVecSub(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern void part_spawn_masked_debris_pal(void *,int,void *,float,float,float,float,int);
extern int snd_play_from_global_bank(int,int,void *);
extern void value_set_entry_by_index_pal(int,int);
extern void SetDeathBits_pal(void *,int,int);
extern void DeleteMoby(void *);
extern int math_random_int_range(int,int);
extern float math_random_float_range(float,float),math_random_angle(void),FastCos(float),FastSin(float);
extern void path_clamp_move_to_area(void *,void *,void *,int,float);
extern int flag_set_first_pending(void *),moby_l01_turn_toward_target_pal(void *,void *);
extern float fast_arc_tan(float,float);
extern int moby_start_effect_from_entry(void *,float);
extern int fast_dec_word_timer(void *),flag_is_third_pending_set(void *);
extern int enemy_aim_toward_target_pal(void *,void *,int,float,float,float);
extern int moby_move_to_target_temp_limits_pal(void *,void *,int,float,float,float);
extern int coll_sweep_from_object(void *,void *,int,int,int,int,float,float,float);
extern float coll_probe_ground_height_below(void *,int,float);
extern int coll_test_point(void *,int,void *,float);
extern void moby_set_flag_bit(void *,int),sweeper_bot_reset_delays_pal(void *);
extern int moby_fuse_linked_objects(void *,void *,void *,int,int);
extern void transform_vector(void *,void *,void *);
extern int path_check_point_reached(void *);
extern void sweeper_bot_update_warning_light_pal(void *);
/* Updates the actor's combat and movement states, including hiding and respawning. */
void UpdateEndakoRespawningEnemy_pal(Moby *moby) {
    UpdateEndakoRespawningEnemyVars *state=moby->pvars;
    Vec4 vec_a,vec_b;
    float speed,scale,angle;
    int hit;
    sweeper_bot_update_core_pal(moby);
    speed=state->unk_29C ? g_sweeper_bot_speed_fast : g_sweeper_bot_speed_slow;
    scale=state->unk_29C ? 1.0f : g_sweeper_bot_idle_scale;
    switch(moby->behavior) {
    case 0:
        if(state->cuboid_index!=-1) {
            hit=IsPointInCuboid(g_camera_pose_buffer,state->cuboid_index);
            if(!hit) { moby->in_view=0; moby->flags|=1; return; }
            moby->in_view=1; moby->flags&=0xfffe;
        }
        if(state->unk_204!=1) {
            if(state->unk_2D6) {
                moby_set_state(moby,3,1);
                state->unk_2D6=0;
                if(state->unk_2D0<250) state->unk_2D0=((s32)math_random_int_range(480,600)*5+2)/6;
            }
            break;
        }
        /* Fall through to the active-state transition. */
    case 1:
        if(state->unk_204==1) {
            moby_set_state(moby,5,2);
            if(moby->next_seq) anim_start_blended_pal(moby,0,0,8);
        } else if(vec_distance_xy(moby->position,(&g_hero.motion))>24.0f && state->unk_2D0==0) moby_set_state(moby,1,0);
        break;
    case 2:
        if(flag_set_second_pending(moby)) { float upper=D_L03_001B1B98_abs[1]; state->unk_2E0=math_random_signed_float_range(g_sweeper_bot_turn_range,upper)*0.017453294f; }
        if(state->unk_204!=1) {
            moby_set_state(moby,3,1);
            if(moby->next_seq) anim_start_blended_pal(moby,0,0,8);
            state->unk_2D0=((s32)math_random_int_range(580,600)*5+2)/6;
        }
        break;
    case 3:
        hit=moby_dispatch_action_by_kind(moby,(u8 *)state+0x140);
        if(hit&1) {
            matrix_mul_vec3(&vec_a,g_sweeper_bot_local_offset,moby->rot_rows);
            FastVecAdd(&vec_a,&vec_a,moby->position);
            PlayMobySound(2,0,moby);
            part_spawn_explosion_with_sparks_pal(moby,&vec_a,-1,0.333f,0.0f);
            FastVecSub(&vec_b,moby->position,(&g_hero.motion));
            vec_b.f[2]=0;
            vec_scale_to_length(&vec_b,&vec_b,0.120000005f);
            part_spawn_masked_debris_pal(moby,31,g_effect_descriptor_default,3.0f,6.0f,3.0f,6.0f,255);
            if(g_hero.state.current==HERO_STATE_RIDE) {
                g_bot_hit_count=g_bot_hit_count+1;
                if(g_bot_hit_count>=10 && !g_item_enabled_flags[ITEM_PLASMA_COIL]) {
                    g_item_enabled_flags[ITEM_PLASMA_COIL]=1; snd_play_from_global_bank(1,0,0); value_set_entry_by_index_pal(0x1233,-1); g_bot_hit_flag[0]=1;
                }
            }
            SetDeathBits_pal(moby,0,3);
            if(state->unk_2A4) {
                moby_set_state(moby,8,4); moby->collision=0; moby->flags=(moby->flags|0x41)&0xefff;
            } else {DeleteMoby(moby);return;}
        } else if(hit&2) {
            if(state->unk_204==1) moby_set_state(moby,6,2);
            else {moby_set_state(moby,3,1); state->unk_2D0=((s32)math_random_int_range(580,600)*5+2)/6;}
        }
        break;
    }
    switch(moby->state) {
    case 1:
        if(moby->in_view && moby->state_time>8 && vec_distance_xy(moby->position,g_camera_pose_buffer)<50.0f) {
            speed=math_random_float_range(2.0f,5.0f); angle=math_random_angle();
            state->unk_2C0=FastCos(angle)*speed;
            state->unk_2C4=FastSin(angle)*speed; state->unk_2C8=0;
            FastVecAdd(&state->unk_2C0,&state->unk_2C0,state->unk_2B0);
            vec_a.q=*(VecQuad *)state->unk_2B0;
            path_clamp_move_to_area(&vec_a,&state->unk_2C0,&state->unk_2C0,state->path,1.5f);
            moby_set_state(moby,2,-1);
        }
        break;
    case 2:
        if(flag_set_first_pending(moby)) state->unk_88&=~0x10;
        if((moby_l01_turn_toward_target_pal(moby,&state->unk_2C0)&0x80)||moby->state_time>250) moby_set_state(moby,1,-1);
        break;
    case 3:
        {
            float heading;
            if(g_hero.state.current==HERO_STATE_RIDE) {
                u8 *target=g_hero.ship_moby;
                heading=fast_arc_tan(*(float *)((u8 *)target + 0x10)-moby->position[0],*(float *)((u8 *)target + 0x14)-moby->position[1]);
            } else {
                heading=fast_arc_tan(g_hero.motion.pos[0]-moby->position[0],g_hero.motion.pos[1]-moby->position[1]);
            }
            moby_start_effect_from_entry(moby,heading);
        }
        if(moby->state_time>8) moby_set_state(moby,4,-1);
        break;
    case 4:
        if(flag_set_first_pending(moby)) {
            state->unk_88|=0x10;
            speed=math_random_float_range(2.0f,5.0f); angle=math_random_angle();
            state->unk_2C0=FastCos(angle)*speed;
            state->unk_2C4=FastSin(angle)*speed; state->unk_2C8=0;
            FastVecAdd(&state->unk_2C0,&state->unk_2C0,state->unk_2B0);
            vec_a.q=*(VecQuad *)state->unk_2B0;
            path_clamp_move_to_area(&vec_a,&state->unk_2C0,&state->unk_2C0,state->path,1.0f);
        }
        {
            float heading;
            if(g_hero.state.current==HERO_STATE_RIDE) {
                u8 *target=g_hero.ship_moby;
                heading=fast_arc_tan(*(float *)((u8 *)target + 0x10)-moby->position[0],*(float *)((u8 *)target + 0x14)-moby->position[1]);
            } else {
                heading=fast_arc_tan(g_hero.motion.pos[0]-moby->position[0],g_hero.motion.pos[1]-moby->position[1]);
            }
            moby_start_effect_from_entry(moby,heading);
        }
        if((moby_l01_turn_toward_target_pal(moby,&state->unk_2C0)&0x80)||moby->state_time>250) moby_set_state(moby,3,-1);
        break;
    case 5:
        if(flag_set_first_pending(moby)) PlayMobySound(5,0,moby);
        if(fast_dec_word_timer((u8 *)state+0x2e4) && state->unk_D0>50) {state->timer_2E4=50; state->unk_2E0=-state->unk_2E0;}
        angle=fast_arc_tan(state->unk_1F0-moby->position[0],state->unk_1F4-moby->position[1]);
        moby_start_effect_from_entry(moby,angle);
        enemy_aim_toward_target_pal(moby,&state->unk_1F0,16,state->unk_2E0,-1.0f,-1.0f);
        if(moby->state_time>50 && vec_distance_xy(moby->position,(&g_hero.motion))<scale*speed) {
            moby_set_state(moby,6,-1);
            if(moby->next_seq!=1) anim_start_blended_pal(moby,1,0,8);
        }
        break;
    case 6: {
        if(moby->state_time>37) {
            moby_set_state(moby,5,-1); if(moby->next_seq) anim_start_blended_pal(moby,0,0,8);
        } else if(moby->state_time>8) {
            qcopy(&vec_a,moby->position); vec_a.f[2]+=0.25f;
            coll_sweep_from_object(moby,&vec_a,0x4000001,0,1,0,speed*1.25f,(float)((u8 *)state)[0x34],1.0f);
        }
        {
            float *target=&state->unk_1F0;
            angle=fast_arc_tan(state->unk_1F0-moby->position[0],state->unk_1F4-moby->position[1]); moby_start_effect_from_entry(moby,angle);
            {
                float x=target[0];
                angle=fast_arc_tan(x-moby->position[0],state->unk_1F4-moby->position[1]);
                moby_move_to_target_temp_limits_pal(moby,target,16,angle,-1.0f,-1.0f);
            }
        }
        break;
    }
    case 8:
        if(flag_is_third_pending_set(moby) && fast_dec_word_timer(&state->timer_2D8)) {
            if(state->unk_2A0!=-1) {
                qcopy(&vec_a,D_L03_001B2B0C_gp+state->unk_2A0*128+0x30);
                vec_a.f[2]=coll_probe_ground_height_below(&vec_a,0,0.5f); qcopy(&vec_b,&vec_a);
                vec_b.f[2]+=state->radius+0.1f;
                coll_test_point(&vec_b,0,moby,state->radius);
                if(!g_collision_hit_result || *(s16 *)((u8 *)g_collision_hit_result + 0xaa)!=MOBY_CLASS_MEGACORP_SWEEPER_BOT) {
                    moby_set_flag_bit(moby,0); state->unk_8C=-1; sweeper_bot_reset_delays_pal(moby);moby_set_state(moby,9,-1);
                    moby->flags=(moby->flags&0xffbe)|0x1000; moby->collision=moby->pclass->collision;
                    if(moby->next_seq)anim_start_blended_pal(moby,0,0,0);
                    state->unk_178=0;
                    coll_sweep_from_object(moby,&vec_b,0x10001,0,1,0,state->radius,2.0f,1.0f);
                    moby_fuse_linked_objects(moby,&vec_a,g_linked_effect_records[0]+state->unk_2A0*128+0x70,0,0);
                } else {state->timer_2D8=((s32)math_random_int_range(10,20)*5+2)/6;}
            } else if(vec_distance_xy((&g_hero.motion),state->unk_2B0)>5.0f) {
                moby_set_flag_bit(moby,0);sweeper_bot_reset_delays_pal(moby); state->unk_178=0;state->unk_20=(float)state->unk_24;
                moby_set_state(moby,9,-1);
                moby->flags=(moby->flags&0xffbe)|0x1000;moby->collision=moby->pclass->collision;
                if(moby->next_seq)anim_start_blended_pal(moby,0,0,0);
                vec_b.q=0;vec_b.f[2]=math_random_angle();vec_a.q=(VecQuad)vec_b.q;
                moby_fuse_linked_objects(moby,state->unk_2B0,&vec_a,0,0);
            }
        }
        break;
    case 9:
        if(!state->unk_2AC) {PlayMobySound(3,0,moby);state->unk_2AC=1;}
        vec_a.q=0;vec_a.f[0]=6.0f;vec_a.f[3]=1.0f;
        transform_vector(&vec_a,&vec_a,g_linked_effect_records[0]+state->unk_2A0*128);
        moby_l01_turn_toward_target_pal(moby,&vec_a);
        if(path_check_point_reached(moby)) {state->unk_8C=state->path;moby_set_state(moby,5,2);}
        break;
    }
    sweeper_bot_update_warning_light_pal(moby);
}
