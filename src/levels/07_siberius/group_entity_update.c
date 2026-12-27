#include "common.h"
#include "units.h"
#include "pvars/siberius_group_entity.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "game/moby.h"


extern void group_entity_base_update(void *);
extern float entity_move_to_tracked_height(void *,void *,float,float);
extern int coll_sweep_from_object(void *, void *, float, int, float, float, int, int, int);
extern void vec_clamp_length(void *,float);
extern void entity_spawn_particle_pair(void *);
extern float math_step_value_toward_target(void *,float,void *,float,float,float);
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
    SiberiusGroupEntityVars *vars=moby->pvars;
    int i;
    group_entity_base_update(moby);
    switch(moby->behavior) {
    case GROUP_ENTITY_IS_CALM:
        if (vars->aim.found==1) moby_set_state(moby,GROUP_ENTITY_ATTACKS,GROUP_ENTITY_FIGHTS);
        break;
    case GROUP_ENTITY_FIGHTS:
        if (vars->aim.found!=1) moby_set_state(moby,GROUP_ENTITY_FOLLOWS_GROUP,GROUP_ENTITY_IS_CALM);
        break;
    }
    switch(moby->state) {
    case GROUP_ENTITY_FOLLOWS_GROUP:
        if (moby_enters_state(moby) && moby->next_seq) anim_start_blended(moby,0,0,20);
        if (vars->platform) {
            matrix_mul_vec3(goal_pos,vars->goal_offset,(vars->platform)+0xC0);
            FastVecAdd(goal_pos,goal_pos,(vars->platform)+0x10);
        } else qcopy(goal_pos,vars->goal_offset);
        entity_move_to_tracked_height(moby,goal_pos,0,1);
        break;
    case GROUP_ENTITY_FLIES_AT_TARGET:
        if(moby_enters_state(moby)) vars->height_offset=math_random_signed_float_range(g_group_entity_turn_range[0],g_group_entity_turn_range[1])*DEG(1);
        if(entity_move_to_tracked_height(moby,vars->aim.position,vars->height_offset,1)<2) moby_set_state(moby,GROUP_ENTITY_STARTS_ATTACK,-1);
        break;
    case GROUP_ENTITY_STARTS_ATTACK:
        if(moby_enters_state(moby) && moby->next_seq!=2) anim_start_blended(moby,2,0,5);
        entity_move_to_tracked_height(moby,vars->aim.position,vars->height_offset,1);
        if(moby->anim_flags&MOBY_ANIM_ENDED) moby_set_state(moby,GROUP_ENTITY_ATTACKS,-1);
        break;
    case GROUP_ENTITY_ATTACKS:
        if(moby_enters_state(moby) && moby->next_seq!=3) anim_start_blended(moby,3,0,2);
        entity_move_to_tracked_height(moby,vars->aim.position,vars->height_offset,1);
        if(moby->state_time>10)
            coll_sweep_from_object(moby, moby->position, g_group_entity_sweep_radius, 0x4000001, (float)vars->info.damage, 1, 0, 1, 0);
        if(moby->state_time>30 &&
            (g_hero.state.control_mode==HERO_MODE_HURT || g_hero.state.control_mode==HERO_MODE_DYING) &&
            g_hero.damage_source_moby==moby) moby_set_state(moby,GROUP_ENTITY_HAS_HIT,-1);
        break;
    case GROUP_ENTITY_HAS_HIT:
        if(moby_enters_state(moby) && moby->next_seq!=4) anim_start_blended(moby,4,0,1);
        if(moby->anim_flags&MOBY_ANIM_ENDED) moby_set_state(moby,GROUP_ENTITY_ATTACKS,-1);
        break;
    case GROUP_ENTITY_SLOWS_DOWN: {
        float tolerance=PER_SEC(5);
        FastVecSub(goal_pos,vars->platform_rotation,moby->position);
        if(FastVecLength(goal_pos)>tolerance) vec_clamp_length(goal_pos,tolerance);
        else moby_set_state(moby,GROUP_ENTITY_GROWS,-1);
        FastVecAdd(moby->position,moby->position,goal_pos);
        entity_spawn_particle_pair(moby);
        break;
    }
    case GROUP_ENTITY_GROWS:
        if(moby_enters_state(moby)) moby->collision=moby->pclass->collision;
        lengths[1]=FastVecLength(moby->rot_rows);
        lengths[0]=FastVecLength(moby->rot_rows[2]);
        {
            float a=g_group_entity_accel_param*PER_SEC_SQ(1);
            float b=g_group_entity_speed_param*PER_SEC(1);
            math_step_value_toward_target(lengths,1,vars->length_speeds,a,a,b);
            if(lengths[0]>g_group_entity_length_threshold) math_step_value_toward_target(&lengths[1],1,&vars->length_speeds[1],a,a,b);
        }
        for(i=0;i<2;i++) vec_scale_to_length((unsigned char *)moby+0xC0+i*16,(unsigned char *)moby+0xC0+i*16,lengths[1]);
        vec_scale_to_length(moby->rot_rows[2],moby->rot_rows[2],lengths[0]);
        if(lengths[1]>=1) {
            for(i=0;i<3;i++) vec_scale_to_length((unsigned char *)moby+0xC0+i*16,(unsigned char *)moby+0xC0+i*16,1);
            moby_set_state(moby,GROUP_ENTITY_FLIES_AT_TARGET,GROUP_ENTITY_FIGHTS);
        }
        entity_spawn_particle_pair(moby);
        break;
    }
    entity_tick_timers(moby);
}
