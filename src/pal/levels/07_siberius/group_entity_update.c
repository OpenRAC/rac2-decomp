#include "include_asm.h"

#include "common.h"
#include "pvars/siberius_group_entity.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern void group_entity_base_update_pal(void *);
extern void moby_set_state(void *, int, int);
extern int flag_set_first_pending(void *);
extern void anim_start_blended_pal(void *, int, int, int);
extern void matrix_mul_vec3(void *,void *,void *);
extern void FastVecAdd(void *,void *,void *);
extern void FastVecSub(void *,void *,void *);
extern float entity_move_to_tracked_height_pal(void *,void *,float,float);
extern float math_random_signed_float_range(float,float);
extern int coll_sweep_from_object(void *,void *,float,float,float,int,int,int,int);
extern float FastVecLength(void *);
extern void vec_clamp_length(void *,float);
extern void entity_spawn_particle_pair_pal(void *);
extern float math_step_value_toward_target(void *,float,void *,float,float,float);
extern void vec_scale_to_length(void *,void *,float);
extern void entity_tick_timers(void *);
extern float g_group_entity_accel_param __attribute__((sda));
extern float g_group_entity_speed_param __attribute__((sda));
extern float g_group_entity_length_threshold __attribute__((sda));
extern float g_group_entity_sweep_radius __attribute__((sda));
extern float g_group_entity_turn_range[] __attribute__((sda));

/* Advance the entity state machine, movement and recovery scaling. */
void group_entity_update_pal(Moby *moby)
{
    float vec[4] __attribute__((aligned(16)));
    float len[2];
    SiberiusGroupEntityVars *vars=moby->pvars;
    int i;
    group_entity_base_update_pal(moby);
    switch(moby->behavior) {
    case 0:
        if (vars->aim.found==1) moby_set_state(moby,5,2);
        break;
    case 2:
        if (vars->aim.found!=1) moby_set_state(moby,1,0);
        break;
    }
    switch(moby->state) {
    case 1:
        if (flag_set_first_pending(moby) && moby->next_seq) anim_start_blended_pal(moby,0,0,17);
        if (vars->platform) {
            matrix_mul_vec3(vec,vars->goal_offset,((char *)vars->platform)+0xC0);
            FastVecAdd(vec,vec,((char *)vars->platform)+0x10);
        } else qcopy(vec,vars->goal_offset);
        entity_move_to_tracked_height_pal(moby,vec,0,1);
        break;
    case 3:
        if(flag_set_first_pending(moby)) vars->height_offset=math_random_signed_float_range(g_group_entity_turn_range[0],g_group_entity_turn_range[1])*0.01745329424738884f;
        if(entity_move_to_tracked_height_pal(moby,vars->aim.position,vars->height_offset,1)<2) moby_set_state(moby,4,-1);
        break;
    case 4:
        if(flag_set_first_pending(moby) && moby->next_seq!=2) anim_start_blended_pal(moby,2,0,5);
        entity_move_to_tracked_height_pal(moby,vars->aim.position,vars->height_offset,1);
        if(moby->anim_flags&MOBY_ANIM_ENDED) moby_set_state(moby,5,-1);
        break;
    case 5:
        if(flag_set_first_pending(moby) && moby->next_seq!=3) anim_start_blended_pal(moby,3,0,2);
        entity_move_to_tracked_height_pal(moby,vars->aim.position,vars->height_offset,1);
        if(moby->state_time>8)
            coll_sweep_from_object(moby,moby->position,g_group_entity_sweep_radius,(float)vars->info.damage,1,0x4000001,0,1,0);
        if(moby->state_time>25 &&
            (g_hero.state.control_mode==HERO_MODE_HURT || g_hero.state.control_mode==HERO_MODE_DYING) &&
            g_hero.damage_source_moby==moby) moby_set_state(moby,6,-1);
        break;
    case 6:
        if(flag_set_first_pending(moby) && moby->next_seq!=4) anim_start_blended_pal(moby,4,0,1);
        if(moby->anim_flags&MOBY_ANIM_ENDED) moby_set_state(moby,5,-1);
        break;
    case 9: {
        float tolerance=0.10000001f;
        FastVecSub(vec,vars->platform_rotation,moby->position);
        if(FastVecLength(vec)>tolerance) vec_clamp_length(vec,tolerance);
        else moby_set_state(moby,10,-1);
        FastVecAdd(moby->position,moby->position,vec);
        entity_spawn_particle_pair_pal(moby);
        break;
    }
    case 10:
        if(flag_set_first_pending(moby)) moby->collision=moby->pclass->collision;
        len[1]=FastVecLength(moby->rot_rows);
        len[0]=FastVecLength(moby->rot_rows[2]);
        {
            float accel=g_group_entity_accel_param*0.00040000002f;
            float speed_limit=g_group_entity_speed_param*0.020000001f;
            math_step_value_toward_target(len,1,(char *)vars+0x254,accel,accel,speed_limit);
            if(len[0]>g_group_entity_length_threshold) math_step_value_toward_target(&len[1],1,(char *)vars+0x258,accel,accel,speed_limit);
        }
        for(i=0;i<2;i++) vec_scale_to_length((unsigned char *)moby+0xC0+i*16,(unsigned char *)moby+0xC0+i*16,len[1]);
        vec_scale_to_length(moby->rot_rows[2],moby->rot_rows[2],len[0]);
        if(len[1]>=1) {
            for(i=0;i<3;i++) vec_scale_to_length((unsigned char *)moby+0xC0+i*16,(unsigned char *)moby+0xC0+i*16,1);
            moby_set_state(moby,3,2);
        }
        entity_spawn_particle_pair_pal(moby);
        break;
    }
    entity_tick_timers(moby);
}
