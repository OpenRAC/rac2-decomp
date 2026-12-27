#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/particles.h"
/* mutant_squirrel_update_pal, the PAL copy of mutant_squirrel_update: the same C, where every blend time 10
 * becomes 8 and 20 becomes 17, the float pacing values take their 50 Hz forms, and the four timers from
 * math_random_int_range (three at +0x360, one at +0x362) are scaled by ((s32)(x) * 5 + 2) / 6 with their
 * arguments unchanged. */
#include "moby_classes.h"
#include "pvars/mutant_squirrel.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern int g_current_map_index MACRO_ADDR;
extern u8 g_moby_group_flags[];
extern float g_squirrel_speed_limit_a __attribute__((sda));
extern float g_squirrel_speed_limit_b __attribute__((sda));
extern float g_squirrel_vec[4] __attribute__((sda));
extern void guard_creature_update_pal(u8 *);
extern void joint_slots_reset_advance_pal(u8 *);
extern void anim_start_blended_pal(u8 *,int,int,int);
extern void SetDeathBits_pal(u8 *,int,int);
extern int moby_turn_toward_target_l01_pal(u8 *,void *);
extern int moby_step_controller_pal(u8 *,void *,float);
extern void squirrel_alert_group(u8 *);
extern int coll_test_hit_at_bone(u8 *,int,int,int,int,int,float,float,float);
extern int moby_step_at_own_position_pal(u8 *);
extern void sub_object_start_move_pal(void *,void *,void *,int);
/* Per-frame update of a mutant squirrel: switches between idle, wandering, chasing the hero, clawing at it and carrying a sub-object, driven by its aim-target check (PAL: 50 Hz timings). */
void mutant_squirrel_update_pal(Moby *moby) {
    MutantSquirrelVars *vars=moby->pvars;
    float temp[4] __attribute__((aligned(16)));
    float angle, speed;
    guard_creature_update_pal(moby);
    switch(moby->behavior) {
    case 5: {

        if(flag_set_second_pending(moby)) {
            moby->flags|=MOBY_HIDDEN;
            moby->collision=0;
            moby->in_view=0;

        }
        if(g_moby_group_flags[moby->mission+(g_current_map_index<<4)]&0x80) {
            if(vars->start_path==-1) {
                moby_set_state(moby,SQUIRREL_STANDS,0);
                if(moby->next_seq) anim_start_blended_pal(moby,0,0,0);
            } else {
                moby_set_state(moby,SQUIRREL_WAITS,4);
                if(moby->next_seq!=14) anim_start_blended_pal(moby,14,0,0);
                moby->position[2]+=4.0f;
                moby->collision=0;
                moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;
            }
            moby->collision=moby->pclass->collision;
            moby->in_view=1;
            moby->flags&=~MOBY_HIDDEN;
        }
        break; }
    case 0:
        if(flag_set_second_pending(moby)) moby_set_controller_speed_limits(moby,PAL_ACCEL(PER_SEC_SQ(4)),g_squirrel_speed_limit_a*PAL_SPEED(PER_SEC(1)),PAL_ACCEL(DEG_PER_SEC(3)),PAL_SPEED(PER_SEC(DEG(360))));
        if(vars->sees_target==1) {
            moby_set_state(moby,SQUIRREL_NOTICES,2);
            if(moby->next_seq!=2) anim_start_blended_pal(moby,2,0,8);
        } else if(vars->was_hit) {
            moby_set_state(moby,SQUIRREL_LISTENS,1);
            if(moby->next_seq!=3) anim_start_blended_pal(moby,3,0,17);
            vars->was_hit=0;
            if(vars->call_delay<250) vars->call_delay=PAL_FRAMES(math_random_int_range(480,600));
        }
        break;
    case 1:
        if(flag_set_second_pending(moby)) moby_set_controller_speed_limits(moby,PAL_ACCEL(0.0033333334f),g_squirrel_speed_limit_b*PAL_SPEED(PER_SEC(1)),PAL_ACCEL(DEG_PER_SEC(6)),PAL_SPEED(PER_SEC(DEG(720))));
        if(vars->sees_target==1) {
            moby_set_state(moby,SQUIRREL_CHASES,2);
            if(moby->next_seq!=7) anim_start_blended_pal(moby,7,0,8);
        } else if(!vars->call_delay) {
            moby_set_state(moby,SQUIRREL_STANDS,0);
            if(moby->next_seq) anim_start_blended_pal(moby,0,0,17);
        }
        break;
    case 2:
        if(flag_set_second_pending(moby)) moby_set_controller_speed_limits(moby,PAL_ACCEL(0.0033333334f),g_squirrel_speed_limit_b*PAL_SPEED(PER_SEC(1)),PAL_ACCEL(DEG_PER_SEC(6)),PAL_SPEED(PER_SEC(DEG(720))));
        if(vars->sees_target!=1) {
            moby_set_state(moby,SQUIRREL_LISTENS,1);
            if(moby->next_seq!=3) anim_start_blended_pal(moby,3,0,17);
            vars->call_delay=PAL_FRAMES(math_random_int_range(580,600));
        }
        break;
    case 3: {
        int hit; Moby *target;
        hit=moby_dispatch_action_by_kind(moby,&vars->reaction.fade.timer);
        target=(void *)vars->info.attacker;
        if(target && target->oclass==MOBY_CLASS_EXPANDING_RING_BLAST) {
            FastVecSub(temp,moby->position,target->position);
            vec_scale_to_length(temp,temp,1.0f);
            moby_queue_hit(moby,g_hero.moby,0x10000,vars->info.attacker->position,temp,50.0f);
        }
        if(hit&1) {
            SetDeathBits_pal(moby,0,3);
            qcopy(temp,moby->position);
            temp[2]+=0.25f;
            part_queue_moby_for_glow(moby,0,0);
            DeleteMoby(moby);
            return;
        }
        if(hit&2) {
            if(vars->sees_target==1) {
                moby_set_state(moby,SQUIRREL_CHASES,2);
                if(moby->next_seq!=7) anim_start_blended_pal(moby,7,0,17);
            } else {
                moby_set_state(moby,SQUIRREL_LISTENS,1);
                if(moby->next_seq!=3) anim_start_blended_pal(moby,3,0,17);
                vars->call_delay=PAL_FRAMES(math_random_int_range(580,600));
            }
        }
        break; }
    case 4:
        if(flag_set_second_pending(moby)) moby_set_controller_speed_limits(moby,PAL_ACCEL(PER_SEC_SQ(16)),g_squirrel_speed_limit_b*PAL_SPEED(PER_SEC(1)),PAL_ACCEL(DEG(0.2f)),PAL_SPEED(PER_SEC(DEG(720))));
        break;
    }
    switch(moby->state) {
    case SQUIRREL_STANDS:
        if(!vars->idle_frames) {
            moby_set_state(moby,SQUIRREL_WANDERS,-1);
            angle=math_random_angle();
            speed=math_random_float_range(3.0f,5.0f);
            vars->step_x=FastCos(angle)*speed;
            vars->step_y=FastSin(angle)*speed;
            vars->unk_358=0;
            FastVecAdd(&vars->step_x,&vars->step_x,vars->velocity_step);
            if(moby->next_seq!=15) anim_start_blended_pal(moby,15,0,8);
        }
        moby_step_at_own_position_pal(moby);
        break;
    case SQUIRREL_WANDERS: {
        int hit;
        hit=moby_turn_toward_target_l01_pal(moby,&vars->step_x);
        if((moby->state_time>=26 && (hit&0x80)) || moby->state_time>=501) {
            moby_set_state(moby,SQUIRREL_STANDS,-1);
            vars->idle_frames=PAL_FRAMES(math_random_int_range(300,500));
            if(moby->next_seq!=math_random_int_below(2)) anim_start_blended_pal(moby,math_random_int_below(2),0,17);
        }
        break; }
    case SQUIRREL_LISTENS: moby_step_at_own_position_pal(moby); break;
    case SQUIRREL_NOTICES: {
        u8 *position=moby->position;
        Moby *target=(void *)vars->target_368;
        int v;
        angle=fast_arc_tan(g_hero.motion.pos[0]-target->position[0],g_hero.motion.pos[1]-target->position[1]);
        moby_step_controller_pal(moby,position,angle);
        v=moby->anim_flags;
        v&=2;
        if(v) {
            moby_set_state(moby,SQUIRREL_CHASES,-1);
            if(moby->next_seq!=7) anim_start_blended_pal(moby,7,0,17);
        } else {
            v=moby->state_time;
            if(v==17) squirrel_alert_group(moby);
        }
        break; }
    case SQUIRREL_CHASES:
        if(moby_turn_toward_target_l01_pal(moby,vars->target_368->position)&0x80) {
            moby_set_state(moby,SQUIRREL_BITES,-1);
            if(moby->next_seq!=8) anim_start_blended_pal(moby,8,0,17);
        }
        break;
    case SQUIRREL_BITES:
        if(moby->anim_flags&MOBY_ANIM_ENDED) {
            moby_set_state(moby,SQUIRREL_CHASES,-1);
            if(moby->next_seq!=7) anim_start_blended_pal(moby,7,0,8);
        } else {
            float anim_time;
            u8 *yaw=&moby->rot[2];
            Moby *target=(void *)vars->target_368;
            angle=fast_arc_tan(target->position[0]-moby->position[0],target->position[1]-moby->position[1]);
            StepAngleTowardTarget(yaw,0,angle,0.06981318f);
            anim_time=moby_get_anim_value(moby);
            if(12.0f<=anim_time && anim_time<=14.0f) coll_test_hit_at_bone(moby,2,1,0,1,0,0.25f,vars->info.damage,1.0f);
            moby_step_at_own_position_pal(moby);
        }
        break;
    case SQUIRREL_TURNS_TO_THROWER: {
        u8 *position=moby->position;
        Moby *target=(void *)vars->target_374;
        angle=fast_arc_tan(target->position[0]-moby->position[0],target->position[1]-moby->position[1]);
        moby_step_controller_pal(moby,position,angle);
        if(moby->next_seq==5 && moby->position[2]<vars->velocity_step[2]+vars->move.velocity[2]*8.0f) anim_start_blended_pal(moby,6,0,8);
        if(moby->next_seq==6 && (moby->anim_flags&MOBY_ANIM_ENDED)) {
            moby_set_state(moby,SQUIRREL_RUNS_TO_THROWER,-1);
            if(moby->next_seq!=7) anim_start_blended_pal(moby,7,0,17);
        }
        break; }
    case SQUIRREL_RUNS_TO_THROWER:
        moby_turn_toward_target_l01_pal(moby,vars->target_374->position);
        if(vars->move.target_distance<2.0f) {
            moby_set_state(moby,SQUIRREL_PICKS_UP,-1);
            if(moby->next_seq!=8) anim_start_blended_pal(moby,8,0,17);
        }
        break;
    case SQUIRREL_PICKS_UP: {
        float anim_time;
        if(vars->target_374) {
            moby_turn_toward_target_l01_pal(moby,vars->target_374->position);
            anim_time=moby_get_anim_value(moby);
            if(11.0f<=anim_time) {
                int release=1;
                matrix_mul_vec3(temp,g_squirrel_vec,moby->rot_rows);
                FastVecAdd(temp,temp,moby->position);
                if(!(14.0f<=anim_time)) release=0;
                sub_object_start_move_pal(vars->target_374,temp,moby->rot,release);
                if(release) vars->target_374=0;
            }
        }
        if(moby->anim_flags&MOBY_ANIM_ENDED) {
            moby_set_state(moby,SQUIRREL_EATS,-1);
            if(moby->next_seq!=9) anim_start_blended_pal(moby,9,0,8);
        }
        break; }
    case SQUIRREL_EATS:
        if(moby->anim_flags&MOBY_ANIM_ENDED) {
            moby_set_state(moby,SQUIRREL_STANDS,0);
            if(moby->next_seq) anim_start_blended_pal(moby,0,0,8);
        }
        break;
    }
    joint_slots_reset_advance_pal(moby);
}
