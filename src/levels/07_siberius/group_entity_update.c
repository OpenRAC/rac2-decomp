#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SiberiusGroupEntity2Vars {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 pad_35[0xDF];
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ u8 pad_118[0x108];
    /* 0x220 */ f32 unk_220[4];
    /* 0x230 */ f32 unk_230[4];
    /* 0x240 */ u8 pad_240[0x10];
    /* 0x250 */ f32 unk_250;
    /* 0x254 */ u8 pad_254[0xC];
    /* 0x260 */ void *unk_260;
} SiberiusGroupEntity2Vars;

extern void group_entity_base_update(void *);
extern void moby_set_state(void *, int, int);
extern int flag_set_first_pending(void *);
extern void anim_start_blended(void *, int, int, int);
extern void matrix_mul_vec3(void *,void *,void *);
extern void FastVecAdd(void *,void *,void *);
extern void FastVecSub(void *,void *,void *);
extern float entity_move_to_tracked_height(void *,void *,float,float);
extern float math_random_signed_float_range(float,float);
extern int coll_sweep_from_object(void *,void *,float,float,float,int,int,int,int);
extern float FastVecLength(void *);
extern void vec_clamp_length(void *,float);
extern void entity_spawn_particle_pair(void *);
extern float math_step_value_toward_target(void *,float,void *,float,float,float);
extern void vec_scale_to_length(void *,void *,float);
extern void entity_tick_timers(void *);
extern float g_group_entity_accel_param __attribute__((sda));
extern float g_group_entity_speed_param __attribute__((sda));
extern float g_group_entity_length_threshold __attribute__((sda));
extern float g_group_entity_sweep_radius __attribute__((sda));
extern float g_group_entity_turn_range[] __attribute__((sda));
/* Advance the entity state machine, movement and recovery scaling. */
/* Per-frame update for moby class 3357: runs its behaviour states and eases the object toward
   its goals. */
void group_entity_update(Moby *moby)
{
    float goal_pos[4] __attribute__((aligned(16)));
    float lengths[2];
    SiberiusGroupEntity2Vars *vars=moby->pvars;
    int i;
    group_entity_base_update(moby);
    switch(moby->behavior) {
    case 0:
        if (vars->unk_114==1) moby_set_state(moby,5,2);
        break;
    case 2:
        if (vars->unk_114!=1) moby_set_state(moby,1,0);
        break;
    }
    switch(moby->state) {
    case 1:
        if (flag_set_first_pending(moby) && moby->next_seq) anim_start_blended(moby,0,0,20);
        if (vars->unk_260) {
            matrix_mul_vec3(goal_pos,vars->unk_220,((char *)vars->unk_260)+0xC0);
            FastVecAdd(goal_pos,goal_pos,((char *)vars->unk_260)+0x10);
        } else qcopy(goal_pos,vars->unk_220);
        entity_move_to_tracked_height(moby,goal_pos,0,1);
        break;
    case 3:
        if(flag_set_first_pending(moby)) vars->unk_250=math_random_signed_float_range(g_group_entity_turn_range[0],g_group_entity_turn_range[1])*0.01745329424738884f;
        if(entity_move_to_tracked_height(moby,(char *)vars+0x100,vars->unk_250,1)<2) moby_set_state(moby,4,-1);
        break;
    case 4:
        if(flag_set_first_pending(moby) && moby->next_seq!=2) anim_start_blended(moby,2,0,5);
        entity_move_to_tracked_height(moby,(char *)vars+0x100,vars->unk_250,1);
        if(moby->anim_flags&MOBY_ANIM_ENDED) moby_set_state(moby,5,-1);
        break;
    case 5:
        if(flag_set_first_pending(moby) && moby->next_seq!=3) anim_start_blended(moby,3,0,2);
        entity_move_to_tracked_height(moby,(char *)vars+0x100,vars->unk_250,1);
        if(moby->state_time>10)
            coll_sweep_from_object(moby,moby->position,g_group_entity_sweep_radius,(float)vars->unk_34,1,0x4000001,0,1,0);
        if(moby->state_time>30 &&
            (g_hero.state.control_mode==HERO_MODE_HURT || g_hero.state.control_mode==HERO_MODE_DYING) &&
            g_hero.damage_source_moby==moby) moby_set_state(moby,6,-1);
        break;
    case 6:
        if(flag_set_first_pending(moby) && moby->next_seq!=4) anim_start_blended(moby,4,0,1);
        if(moby->anim_flags&MOBY_ANIM_ENDED) moby_set_state(moby,5,-1);
        break;
    case 9: {
        float tolerance=0.08333333582f;
        FastVecSub(goal_pos,vars->unk_230,moby->position);
        if(FastVecLength(goal_pos)>tolerance) vec_clamp_length(goal_pos,tolerance);
        else moby_set_state(moby,10,-1);
        FastVecAdd(moby->position,moby->position,goal_pos);
        entity_spawn_particle_pair(moby);
        break;
    }
    case 10:
        if(flag_set_first_pending(moby)) moby->collision=moby->pclass->collision;
        lengths[1]=FastVecLength(moby->rot_rows);
        lengths[0]=FastVecLength(moby->rot_rows[2]);
        {
            float a=g_group_entity_accel_param*0.0002777777845f;
            float b=g_group_entity_speed_param*0.01666666754f;
            math_step_value_toward_target(&lengths[0],1,(char *)vars+0x254,a,a,b);
            if(lengths[0]>g_group_entity_length_threshold) math_step_value_toward_target(&lengths[1],1,(char *)vars+0x258,a,a,b);
        }
        for(i=0;i<2;i++) vec_scale_to_length((unsigned char *)moby+0xC0+i*16,(unsigned char *)moby+0xC0+i*16,lengths[1]);
        vec_scale_to_length(moby->rot_rows[2],moby->rot_rows[2],lengths[0]);
        if(lengths[1]>=1) {
            for(i=0;i<3;i++) vec_scale_to_length((unsigned char *)moby+0xC0+i*16,(unsigned char *)moby+0xC0+i*16,1);
            moby_set_state(moby,3,2);
        }
        entity_spawn_particle_pair(moby);
        break;
    }
    entity_tick_timers(moby);
}
