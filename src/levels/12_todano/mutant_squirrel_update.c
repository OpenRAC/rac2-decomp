#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MutantSquirrelVars {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ void *target;
    /* 0x3C */ u8 pad_3C[0x100];
    /* 0x13C */ s32 unk_13C;
    /* 0x140 */ u8 pad_140[0xB8];
    /* 0x1F8 */ f32 unk_1F8;
    /* 0x1FC */ u8 pad_1FC[0x20];
    /* 0x21C */ f32 unk_21C;
    /* 0x220 */ u8 pad_220[0x120];
    /* 0x340 */ f32 unk_340[4];
    /* 0x350 */ f32 unk_350;
    /* 0x354 */ f32 unk_354;
    /* 0x358 */ s32 unk_358;
    /* 0x35C */ u8 pad_35C[0x4];
    /* 0x360 */ s16 unk_360;
    /* 0x362 */ s16 unk_362;
    /* 0x364 */ s16 unk_364;
    /* 0x366 */ s16 unk_366;
    /* 0x368 */ void *unk_368;
    /* 0x36C */ u8 pad_36C[0x8];
    /* 0x374 */ void *unk_374;
} MutantSquirrelVars;

extern int g_current_map_index MACRO_ADDR;
extern u8 g_moby_group_flags[];
extern float g_squirrel_speed_limit_a __attribute__((sda));
extern float g_squirrel_speed_limit_b __attribute__((sda));
extern float g_squirrel_vec[4] __attribute__((sda));
extern void guard_creature_update(u8 *);
extern void joint_slots_reset_advance(u8 *);
extern int flag_set_second_pending(u8 *);
extern void moby_set_state(u8 *,int,int);
extern void anim_start_blended(u8 *,int,int,int);
extern void moby_set_controller_speed_limits(u8 *,float,float,float,float);
extern int math_random_int_range(int,int);
extern int moby_dispatch_action_by_kind(u8 *,void *);
extern void FastVecSub(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern void moby_queue_hit(u8 *,u8 *,int,void *,void *,float);
extern void SetDeathBits(u8 *,int,int);
extern void part_queue_moby_for_glow(u8 *,int,int);
extern void DeleteMoby(u8 *);
extern float math_random_angle(void);
extern float math_random_float_range(float,float);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecAdd(void *,void *,void *);
extern int moby_l01_turn_toward_target(u8 *,void *);
extern int math_random_int_below(int);
extern float fast_arc_tan(float,float);
extern int moby_step_controller(u8 *,void *,float);
extern void squirrel_alert_group(u8 *);
extern void StepAngleTowardTarget(void *,int,float,float);
extern float moby_get_anim_value(u8 *);
extern int coll_test_hit_at_bone(u8 *,int,int,int,int,int,float,float,float);
extern int moby_step_at_own_position(u8 *);
extern void matrix_mul_vec3(void *,void *,void *);
extern void sub_object_start_move(void *,void *,void *,int);
/* Updates a Mutant Test-Squirrel. It idles and wanders, walks to an object, picks it up and
   throws it. */
void mutant_squirrel_update(Moby *moby) {
    MutantSquirrelVars *vars=moby->pvars;
    float temp[4] __attribute__((aligned(16)));
    float angle, speed;
    guard_creature_update(moby);
    switch(moby->behavior) {
    case 5: {

        if(flag_set_second_pending(moby)) {
            moby->flags|=MOBY_HIDDEN;
            moby->collision=0;
            moby->in_view=0;

        }
        if(g_moby_group_flags[moby->mission+(g_current_map_index<<4)]&0x80) {
            if(vars->unk_13C==-1) {
                moby_set_state(moby,1,0);
                if(moby->next_seq) anim_start_blended(moby,0,0,0);
            } else {
                moby_set_state(moby,9,4);
                if(moby->next_seq!=14) anim_start_blended(moby,14,0,0);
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
        if(flag_set_second_pending(moby)) moby_set_controller_speed_limits(moby,0.001111111138f,g_squirrel_speed_limit_a*0.0166666675359f,0.0008726647356525064f,0.104719772935f);
        if(vars->unk_364==1) {
            moby_set_state(moby,5,2);
            if(moby->next_seq!=2) anim_start_blended(moby,2,0,10);
        } else if(vars->unk_366) {
            moby_set_state(moby,3,1);
            if(moby->next_seq!=3) anim_start_blended(moby,3,0,20);
            vars->unk_366=0;
            if(vars->unk_360<300) vars->unk_360=math_random_int_range(480,600);
        }
        break;
    case 1:
        if(flag_set_second_pending(moby)) moby_set_controller_speed_limits(moby,0.003333333414f,g_squirrel_speed_limit_b*0.0166666675359f,0.0017453294713050127f,0.20943954587f);
        if(vars->unk_364==1) {
            moby_set_state(moby,6,2);
            if(moby->next_seq!=7) anim_start_blended(moby,7,0,10);
        } else if(!vars->unk_360) {
            moby_set_state(moby,1,0);
            if(moby->next_seq) anim_start_blended(moby,0,0,20);
        }
        break;
    case 2:
        if(flag_set_second_pending(moby)) moby_set_controller_speed_limits(moby,0.003333333414f,g_squirrel_speed_limit_b*0.0166666675359f,0.0017453294713050127f,0.20943954587f);
        if(vars->unk_364!=1) {
            moby_set_state(moby,3,1);
            if(moby->next_seq!=3) anim_start_blended(moby,3,0,20);
            vars->unk_360=math_random_int_range(580,600);
        }
        break;
    case 3: {
        int hit; Moby *target;
        hit=moby_dispatch_action_by_kind(moby,(u8 *)vars+0x60);
        target=vars->target;
        if(target && target->oclass==0xFAB /* moby class 4011 */) {
            FastVecSub(temp,moby->position,target->position);
            vec_scale_to_length(temp,temp,1.0f);
            moby_queue_hit(moby,g_hero.moby,0x10000,((u8 *)vars->target)+0x10,temp,50.0f);
        }
        if(hit&1) {
            SetDeathBits(moby,0,3);
            qcopy(temp,moby->position);
            temp[2]+=0.25f;
            part_queue_moby_for_glow(moby,0,0);
            DeleteMoby(moby);
            return;
        }
        if(hit&2) {
            if(vars->unk_364==1) {
                moby_set_state(moby,6,2);
                if(moby->next_seq!=7) anim_start_blended(moby,7,0,20);
            } else {
                moby_set_state(moby,3,1);
                if(moby->next_seq!=3) anim_start_blended(moby,3,0,20);
                vars->unk_360=math_random_int_range(580,600);
            }
        }
        break; }
    case 4:
        if(flag_set_second_pending(moby)) moby_set_controller_speed_limits(moby,0.004444444552f,g_squirrel_speed_limit_b*0.0166666675359f,0.0034906589426100254f,0.20943954587f);
        break;
    }
    switch(moby->state) {
    case 1:
        if(!vars->unk_362) {
            moby_set_state(moby,2,-1);
            angle=math_random_angle();
            speed=math_random_float_range(3.0f,5.0f);
            vars->unk_350=FastCos(angle)*speed;
            vars->unk_354=FastSin(angle)*speed;
            vars->unk_358=0;
            FastVecAdd(&vars->unk_350,&vars->unk_350,vars->unk_340);
            if(moby->next_seq!=15) anim_start_blended(moby,15,0,10);
        }
        moby_step_at_own_position(moby);
        break;
    case 2: {
        int hit;
        hit=moby_l01_turn_toward_target(moby,&vars->unk_350);
        if((moby->state_time>=31 && (hit&0x80)) || moby->state_time>=601) {
            moby_set_state(moby,1,-1);
            vars->unk_362=math_random_int_range(300,500);
            if(moby->next_seq!=math_random_int_below(2)) anim_start_blended(moby,math_random_int_below(2),0,20);
        }
        break; }
    case 3: moby_step_at_own_position(moby); break;
    case 5: {
        u8 *position=moby->position;
        Moby *target=vars->unk_368;
        int anim_flags;
        angle=fast_arc_tan(g_hero.motion.pos[0]-target->position[0],g_hero.motion.pos[1]-target->position[1]);
        moby_step_controller(moby,position,angle);
        anim_flags=moby->anim_flags;
        anim_flags&=2;
        if(anim_flags) {
            moby_set_state(moby,6,-1);
            if(moby->next_seq!=7) anim_start_blended(moby,7,0,20);
        } else {
            anim_flags=moby->state_time;
            if(anim_flags==20) squirrel_alert_group(moby);
        }
        break; }
    case 6:
        if(moby_l01_turn_toward_target(moby,((u8 *)vars->unk_368)+0x10)&0x80) {
            moby_set_state(moby,7,-1);
            if(moby->next_seq!=8) anim_start_blended(moby,8,0,20);
        }
        break;
    case 7:
        if(moby->anim_flags&MOBY_ANIM_ENDED) {
            moby_set_state(moby,6,-1);
            if(moby->next_seq!=7) anim_start_blended(moby,7,0,10);
        } else {
            float anim_time;
            u8 *yaw_field=&moby->rot[2];
            Moby *target=vars->unk_368;
            angle=fast_arc_tan(target->position[0]-moby->position[0],target->position[1]-moby->position[1]);
            StepAngleTowardTarget(yaw_field,0,angle,0.058177649974823f);
            anim_time=moby_get_anim_value(moby);
            if(12.0f<=anim_time && anim_time<=14.0f) coll_test_hit_at_bone(moby,2,1,0,1,0,0.25f,((u8 *)vars)[0x34],1.0f);
            moby_step_at_own_position(moby);
        }
        break;
    case 10: {
        u8 *position=moby->position;
        Moby *target=vars->unk_374;
        angle=fast_arc_tan(target->position[0]-moby->position[0],target->position[1]-moby->position[1]);
        moby_step_controller(moby,position,angle);
        if(moby->next_seq==5 && moby->position[2]<vars->unk_340[2]+vars->unk_1F8*10.0f) anim_start_blended(moby,6,0,10);
        if(moby->next_seq==6 && (moby->anim_flags&MOBY_ANIM_ENDED)) {
            moby_set_state(moby,11,-1);
            if(moby->next_seq!=7) anim_start_blended(moby,7,0,20);
        }
        break; }
    case 11:
        moby_l01_turn_toward_target(moby,((u8 *)vars->unk_374)+0x10);
        if(vars->unk_21C<2.0f) {
            moby_set_state(moby,12,-1);
            if(moby->next_seq!=8) anim_start_blended(moby,8,0,20);
        }
        break;
    case 12: {
        float anim_time;
        if(vars->unk_374) {
            moby_l01_turn_toward_target(moby,((u8 *)vars->unk_374)+0x10);
            anim_time=moby_get_anim_value(moby);
            if(11.0f<=anim_time) {
                int release=1;
                matrix_mul_vec3(temp,g_squirrel_vec,moby->rot_rows);
                FastVecAdd(temp,temp,moby->position);
                if(!(14.0f<=anim_time)) release=0;
                sub_object_start_move(vars->unk_374,temp,moby->rot,release);
                if(release) *(int *)&vars->unk_374=0;
            }
        }
        if(moby->anim_flags&MOBY_ANIM_ENDED) {
            moby_set_state(moby,13,-1);
            if(moby->next_seq!=9) anim_start_blended(moby,9,0,10);
        }
        break; }
    case 13:
        if(moby->anim_flags&MOBY_ANIM_ENDED) {
            moby_set_state(moby,1,0);
            if(moby->next_seq) anim_start_blended(moby,0,0,10);
        }
        break;
    }
    joint_slots_reset_advance(moby);
}
