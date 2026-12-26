#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/collision.h"
#include "game/hero.h"
#include "globals/swamp_patrol_positions.h"
#include "structs/collision.h"
/* mutant_swamp_beast_update_pal, the PAL copy of mutant_swamp_beast_update: a creature's per-frame state machine on object[0x95] (idle, waiting, airborne
 * leap, pursuit, attack, dispatch, removal), followed by the head-tracking ease of the angles at
 * +0xF4/+0xF0, each clamped to 40 degrees; same template as muckdweller_update.
 * Its own unit: it needs -G8 ($gp reads) and -fno-expensive-optimizations, which keeps constant
 * call arguments out of pseudos (preserve_subexpressions_p), so they are rematerialised per call.
 * Reading the state words by index marks them as aggregate elements (MEM_IN_STRUCT_P), which lets
 * the scheduler move the 0x380 index read above the stack store of the leave weave, as retail does.
 */
#include "pvars/oozla_swamp_beast.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

typedef struct {
    VecQuad previous_position, delta, target;
    VecQuad rotation[4], inverse[4], object_inverse[4];
} MotionWorkspace;
/* The dispatcher context is opaque here; its payload extent is not established. */
typedef struct DispatchContext DispatchContext;
typedef unsigned long DispatchFlags;

extern void swamp_beast_update_awareness_pal(u8 *);
extern void swamp_beast_init_state_pal(u8 *);
extern void anim_start_blended_pal(u8 *,int,int,int);
extern void swamp_beast_move_pal(u8 *,void *);
extern int swamp_beast_move_with_speed_pal(u8 *,void *,float *);
extern void swamp_beast_find_best_patrol_position(u8 *,void *);
extern void MobySpringTurn(void *,float,float,float,float,void *);
extern void part_spawn_surface_particles(char *,int,float);
extern int moby_step_at_own_position_pal(char *);
extern int moby_step_at_own_position_factor_pal(u8 *,float);
extern int swamp_beast_claim_group_slot(u8 *);
extern void swamp_beast_release_group_slot(u8 *);
extern float math_approach_target_with_direction_mode(void *,float,float,float,float,void *,int);
extern int coll_test_hit_at_bone(float,float,float,void *,int,int,int,int,int);
extern void swamp_beast_spawn_bubbles_pal(u8 *);
extern void swamp_beast_alert_group(u8 *);
extern void SetDeathBits_pal(u8 *,int,int);
/* Called with a null callback; a callback would receive the object. */
extern void swamp_beast_update_timers_pal(u8 *);
/* Mixed absolute/GP reads of the same mutable frame counter. */
extern int g_oozla_intro_stage MACRO_ADDR;
extern int g_swamp_beast_anim_blend_frames __attribute__((sda));
extern u8 *g_moby_l01_table __attribute__((sda));
extern SwampPatrolPositions *g_swamp_patrol_positions MACRO_ADDR;
extern CollisionHit g_collision_l01_hit;
extern u8 g_monster_vector_template[] MACRO_ADDR;

#define STATE_INT(o) (((int *)state)[(o)/4])
#define STATE_UINT(o) (((unsigned int *)state)[(o)/4])
#define STATE_FLOAT(o) (((float *)state)[(o)/4])
#define STATE_POINTER(o) (((u8 **)state)[(o)/4])

/* Updates this creature's idle, pursuit, airborne, attack and recovery phases. */
void mutant_swamp_beast_update_pal(Moby *moby)
{
    MotionWorkspace local;
    float duration, weave, straight, pursuit;
    OozlaSwampBeastVars *state;
    float speed,frame,angle,pitch,yaw;
    int animation,blend_frames,i;
    unsigned int phase,action;
    /* Preserve the full dispatcher return while testing its two low status bits. */
    DispatchFlags flags;

    qcopy(&local.previous_position, moby->position);
    state=moby->pvars;
    if (moby->behavior) swamp_beast_update_awareness_pal(moby);
    phase=moby->behavior;
    switch (phase) {
    case 0:
            swamp_beast_init_state_pal(moby);
            goto phase_done;

    case 1:
            switch (moby->state) {
            case 0:
                if (STATE_INT(0x32C)>=18)
                    ApproachValue((float *)&state->movement_step,PAL_SPEED(PER_SEC(2)),PAL_ACCEL(PER_SEC_SQ(4)));
                else ApproachValue((float *)&state->movement_step,0.0f,PAL_ACCEL(PER_SEC_SQ(4)));
                if (fast_dec_word_timer((int *)&state->handle)) {
                    if (moby->next_seq!=4) anim_start_blended_pal(moby,4,0,math_random_int_range(18,24));
                    moby_set_state(moby,1,-1);
                }
                if (STATE_INT(0x308)!=-1) swamp_beast_move_pal(moby,state->home);
                break;
            case 1:
                if (moby->anim_flags&MOBY_ANIM_ENDED) {
                    STATE_INT(0x32C)=math_random_int_range(100,333);
                    if (moby->next_seq!=4) anim_start_blended_pal(moby,4,0,math_random_int_range(20,30));
                    moby_set_state(moby,0,-1);
                }
                break;
            case 2:
                qcopy(state->patrol_goal, state->goal);
                break;
            case 3:
                if (fast_dec_word_timer((int *)(&state->timer_360))) {
                    swamp_beast_find_best_patrol_position(moby,&local.target);
                    FastVecSub(&local.delta,&local.target,moby->position);
                    if (FastVecLength(&local.delta)*PER_SEC(2) < PAL_SPEED(PER_SEC(8)))
                        speed=FastVecLength(&local.delta)*PER_SEC(2);
                    else speed=PAL_SPEED(PER_SEC(8));
                    vec_scale_to_length(&local.delta,&local.delta,speed);
                    duration=0.0f;
                    ((float *)&local.delta)[2]=weapon_compute_shot_launch_speed(moby->position,&local.target,&duration,speed,-PAL_ACCEL(0.005f));
                    qcopy(state->last_step, &local.delta);
                    qcopy(state->patrol_goal, &local.target);
                    PlayMobySound(5,0,(char *)moby);
                    if (moby->next_seq!=3) anim_start_blended_pal(moby,3,0,10);
                    if (duration>0.0f) moby->anim_speed=38.0f/duration;
                    moby_set_state(moby,1,2);
                }
                break;
            }
            if (moby->state!=3 && STATE_INT(0x310)!=-1 && moby->behavior==1) {
                STATE_UINT(0x398)=STATE_UINT(0x390);
                STATE_INT(0x39C)=0;
                if (STATE_INT(0x244)==1 || STATE_INT(0x330)) {
                    moby->position[2]=STATE_FLOAT(0x34C);
                    STATE_INT(0x39C)=0;
                    STATE_UINT(0x398)=STATE_UINT(0x390);
                    moby_set_state(moby,3,1);
                }
            }
            goto phase_done;

    case 2:
            if (moby->seq!=3) goto phase_done;
            frame=moby_get_anim_value((char *)moby);
            if (!(frame>5.0f)) goto phase_done;
            FastVecAdd(moby->position,moby->position,state->last_step);
            angle=fast_arc_tan(STATE_FLOAT(0x2E0)-moby->position[0],STATE_FLOAT(0x2E4)-moby->position[1]);
            MobySpringTurn(moby,angle,STATE_FLOAT(0x124)*10.0f,STATE_FLOAT(0x134)*10.0f,STATE_FLOAT(0x12C)*10.0f,
                          &state->move.turn_velocity);
            STATE_FLOAT(0x2F8)-=PAL_ACCEL(0.005f);
            if (!(STATE_FLOAT(0x2F8)<0.0f)) goto phase_done;
            if (!(math_fabs(moby->position[2]-STATE_FLOAT(0x2E8)) < -STATE_FLOAT(0x2F8))) goto phase_done;
            moby->collision=moby->pclass->collision;
            STATE_UINT(0x14C)=STATE_UINT(0x30C);
            qcopy(state->home, moby->position);
            moby->command=1;
            STATE_INT(0x330)=200;
            coll_check_object_inside_polygon(moby);
            if (moby->next_seq!=8) anim_start_blended_pal(moby,8,0,10);
            goto finish_attack;

    case 3:
            action=moby->state;
            switch (action) {
            case 0:
                if (STATE_INT(0x32C)>=18)
                    ApproachValue((float *)&state->movement_step,PAL_SPEED(PER_SEC(2)),PAL_ACCEL(PER_SEC_SQ(4)));
                else ApproachValue((float *)&state->movement_step,0.0f,PAL_ACCEL(PER_SEC_SQ(4)));
                if (fast_dec_word_timer((int *)&state->handle)) {
                    if (!moby->command) {
                        STATE_INT(0x32C)=150;
                        animation=moby->next_seq;
                        if (animation!=(rand()&1)) {
                            animation=rand()&1;
                            blend_frames=math_random_int_range(30,40);
                            anim_start_blended_pal(moby,animation,0,blend_frames);
                        }
                    } else {
                        STATE_INT(0x32C)=100;
                        animation=moby->next_seq;
                        if (animation!=(rand()&1)+6)
                            anim_start_blended_pal(moby,(rand()&1)+6,0,math_random_int_range(30,40));
                    }
                    moby_set_state(moby,1,-1);
                }
                swamp_beast_move_pal(moby,state->home);
                part_spawn_surface_particles((char *)moby,1,-1.0f);
                break;
            case 1:
                if (!math_random_int_below(7)) moby_step_at_own_position_pal((char *)moby);
                if (fast_dec_word_timer((int *)&state->handle) && (moby->anim_flags&MOBY_ANIM_ENDED)) {
                    STATE_INT(0x32C)=math_random_int_range(100,333);
                    animation=19;
                    if ((u16)moby->uid&1) animation=8;
                    anim_start_blended_pal(moby,animation,0,math_random_int_range(25,35));
                    moby_set_state(moby,0,-1);
                }
                break;
            case 2:
                weave=FastSin(math_wrap_angle_to_pi(IntToFloat(g_oozla_intro_stage)*0.013962637f))*DEG(50);
                if (vec_distance_xy(moby->position,state->aim.position)<4.75f) weave=0.0f;
                swamp_beast_move_with_speed_pal(moby,state->patrol_goal,&weave);
                part_spawn_surface_particles((char *)moby,1,-1.0f);
                if (vec_distance_xy(moby->position,STATE_POINTER(0x240)+0x10)<3.75f) {
                    if (math_fabs(moby->position[2]-*(float *)(STATE_POINTER(0x240)+0x18))<0.5f) {
                        angle=fast_arc_tan(*(float *)(STATE_POINTER(0x240)+0x10)-moby->position[0],*(float *)(STATE_POINTER(0x240)+0x14)-moby->position[1]);
                        if (FastDiffRots(moby->rot[2],angle)<DEG(10)) {
                            qzero(state->move.velocity);
                            state->touches_hero=0;
                            if (moby->next_seq!=10) anim_start_blended_pal(moby,10,g_swamp_beast_anim_blend_frames,math_random_int_range(16,22));
                            moby_set_state(moby,1,4);
                        }
                    }
                }
                break;
            case 4:
                {
                    int destination=STATE_INT(0x310);
                    straight=0.0f;
                    if (destination==-1) swamp_beast_move_with_speed_pal(moby,state->goal,&straight);
                    else swamp_beast_move_with_speed_pal(moby,g_swamp_patrol_positions[destination].position,&straight);
                }
                part_spawn_surface_particles((char *)moby,1,-1.0f);
                if ((moby->anim_flags&MOBY_ANIM_ENDED) && (*(u64 *)&state->move.ground_height&0x18000000000ULL)!=0x10000000000ULL) {
                    animation=moby->next_seq;
                    if (animation!=(rand()&1)) {
                        animation=rand()&1;
                        blend_frames=math_random_int_range(30,40);
                        anim_start_blended_pal(moby,animation,0,blend_frames);
                    }
                    moby_set_state(moby,1,-1);
                }
                break;
            case 6:
                STATE_UINT(0x398)=STATE_UINT(0x390);
                STATE_FLOAT(0x39C)=STATE_FLOAT(0x388);
                swamp_beast_move_pal(moby,state->home);
                part_spawn_surface_particles((char *)moby,1,-1.0f);
                if (STATE_INT(0x244)==1 && (STATE_INT(0x38C)==-1 ||
                    g_moby_l01_table[STATE_INT(0x38C)*256+0xBC])) moby_set_state(moby,7,-1);
                break;
            case 7:
                pursuit=FastSin(math_wrap_angle_to_pi(IntToFloat(g_oozla_intro_stage)*0.013962637f))*DEG(50);
                qcopy(state->patrol_goal, g_swamp_patrol_positions[STATE_INT(0x380)].position);
                swamp_beast_move_with_speed_pal(moby,state->patrol_goal,&pursuit);
                part_spawn_surface_particles((char *)moby,1,-1.0f);
                if ((STATE_UINT(0x1A4)&0x80) && !moby->in_view) {
                    DeleteMoby(moby);
                    return;
                }
            }
            if (moby->behavior!=3) goto mirror_hero;
            if (moby->state==4) goto mirror_hero;
            if (moby->state==7) goto mirror_hero;
            if (moby->state==6) goto mirror_hero;
            STATE_UINT(0x398)=STATE_UINT(0x394);
            STATE_FLOAT(0x39C)=STATE_FLOAT(0x388);
            if (STATE_INT(0x244)!=1 && !STATE_INT(0x330)) goto cancel_pursuit;
            {
                if (moby->group!=MOBY_NO_GROUP && *((int *)state->next_stage)!=moby->uid &&
                    *((int *)state->group_leader)!=moby->uid) goto cancel_pursuit;
                if (!(math_fabs(moby->position[2]-*(float *)(STATE_POINTER(0x240)+0x18))<1.0f)) goto cancel_pursuit;
                STATE_INT(0x330)=200;
                moby->command=1;
                STATE_UINT(0x14C)=STATE_UINT(0x30C);
                if (moby->state==2) goto copy_pursuit_target;
                if (moby->group!=MOBY_NO_GROUP && *((int *)state->group_count)>1) goto pursuit_distance;
                if (STATE_INT(0x334)) goto pursuit_distance;
                if (!(vec_distance_xy(moby->position,STATE_POINTER(0x240)+0x10)<14.0f)) goto pursuit_distance;
                qcopy(state->patrol_goal, STATE_POINTER(0x240)+0x10);
                animation=19;
                if ((u16)moby->uid&1) animation=8;
                anim_start_blended_pal(moby,animation,0,math_random_int_range(20,30));
                swamp_beast_claim_group_slot(moby);
                moby_set_state(moby,2,-1);
                goto pursuit_distance;
            }
        copy_pursuit_target:
            qcopy(state->patrol_goal, STATE_POINTER(0x240)+0x10);
            goto pursuit_distance;
        cancel_pursuit:
            if (moby->state==2) {
                swamp_beast_release_group_slot(moby);
                moby->command=0;
                animation=moby->next_seq;
                if (animation!=(rand()&1)) {
                    animation=rand()&1;
                    blend_frames=math_random_int_range(30,40);
                    anim_start_blended_pal(moby,animation,0,blend_frames);
                }
                moby_set_state(moby,1,-1);
            }
            goto pursuit_distance;
        mirror_hero:
            if (STATE_POINTER(0x240)==g_hero.moby)
                qcopy(state->patrol_goal, g_hero.motion.pos);
        pursuit_distance:
            if (vec_distance_xy(moby->position,STATE_POINTER(0x240)+0x10)<3.5f) {
                if (math_fabs(moby->position[2]-*(float *)(STATE_POINTER(0x240)+0x18))<0.5f) {
                    angle=fast_arc_tan(*(float *)(STATE_POINTER(0x240)+0x10)-moby->position[0],*(float *)(STATE_POINTER(0x240)+0x14)-moby->position[1]);
                    if (FastDiffRots(moby->rot[2],angle)<DEG(30)) {
                        qzero(state->move.velocity);
                        state->touches_hero=0;
                        if (moby->next_seq!=10) anim_start_blended_pal(moby,10,g_swamp_beast_anim_blend_frames,math_random_int_range(8,12));
                        moby_set_state(moby,1,4);
                    } else {
                        float *heading=&moby->rot[2];
                        angle=fast_arc_tan(*(float *)(STATE_POINTER(0x240)+0x10)-moby->position[0],*(float *)(STATE_POINTER(0x240)+0x14)-moby->position[1]);
                        math_approach_target_with_direction_mode(heading,angle,STATE_FLOAT(0x124),STATE_FLOAT(0x128),STATE_FLOAT(0x12C),&state->move.turn_velocity,0);
                    }
                }
            }
            goto phase_done;

    case 4:
            if (STATE_POINTER(0x240)) {
                if (!math_random_int_below(7)) {
                    angle=fast_arc_tan(*(float *)(STATE_POINTER(0x240)+0x10)-moby->position[0],*(float *)(STATE_POINTER(0x240)+0x14)-moby->position[1]);
                    moby_step_at_own_position_factor_pal(moby,angle);
                } else {
                    float *heading=&moby->rot[2];
                    angle=fast_arc_tan(*(float *)(STATE_POINTER(0x240)+0x10)-moby->position[0],*(float *)(STATE_POINTER(0x240)+0x14)-moby->position[1]);
                    math_approach_target_with_direction_mode(heading,angle,STATE_FLOAT(0x124),STATE_FLOAT(0x128),STATE_FLOAT(0x12C),&state->move.turn_velocity,0);
                }
            } else if (!math_random_int_below(7)) moby_step_at_own_position_pal((char *)moby);
            frame=moby_get_anim_value((char *)moby);
            if (moby->seq==10 && frame>=18.0f && frame<=25.0f) {
                for (i=0;i<5;i++) {
                    if (coll_test_hit_at_bone(0.5f,(float)state->info.damage,1.0f,moby,i,0x4000001,0,1,0) &&
                        g_collision_l01_hit.moby==g_hero.moby) state->touches_hero=1;
                }
            }
            if (!(frame>30.0f) && (moby->seq==10 || moby->next_seq==10)) goto phase_done;
            if (state->touches_hero) {
                STATE_INT(0x334)=83;
                if (moby->next_seq!=11) anim_start_blended_pal(moby,11,0,math_random_int_range(25,30));
            } else {
                STATE_INT(0x334)=33;
                if (moby->next_seq!=8) anim_start_blended_pal(moby,8,0,math_random_int_range(25,30));
            }
            state->touches_hero=0;
            swamp_beast_release_group_slot(moby);
        finish_attack:
            STATE_UINT(0x398)=STATE_UINT(0x394);
            STATE_FLOAT(0x39C)=STATE_FLOAT(0x388);
            moby_set_state(moby,1,3);
            goto phase_done;

    case 5:
            flags=moby_dispatch_action_by_kind(moby,(DispatchContext *)&state->reaction.fade.timer);
            if ((flags&1UL)==1UL) moby_set_state(moby,0,7);
            else if ((flags&2UL)==2UL) {
                moby->collision=moby->pclass->collision;
                swamp_beast_spawn_bubbles_pal(moby);
                swamp_beast_release_group_slot(moby);
                if (GetCollHitMaterial()==3) {
                    if (moby->next_seq!=4) anim_start_blended_pal(moby,4,0,110);
                    moby_set_state(moby,0,6);
                } else {
                    STATE_INT(0x384)=-1;
                    STATE_UINT(0x398)=STATE_UINT(0x394);
                    STATE_FLOAT(0x39C)=STATE_FLOAT(0x388);
                    animation=19;
                    if ((u16)moby->uid&1) animation=8;
                    anim_start_blended_pal(moby,animation,0,math_random_int_range(18,24));
                    if (!coll_check_object_inside_polygon(moby)) moby_set_state(moby,4,3);
                    else moby_set_state(moby,1,3);
                }
            }
            goto phase_done;

    case 6:
    case 7:
            swamp_beast_alert_group(moby);
            SetDeathBits_pal(moby,0,3);
            swamp_beast_spawn_bubbles_pal(moby);
            part_spawn_surface_particles((char *)moby,5,-1.0f);
            swamp_beast_release_group_slot(moby);
            part_queue_moby_for_glow(moby,0,0);

    default:
        phase_done:
            if ((unsigned int)(moby->behavior-3)<2) {
                local.target=0;
                ((float *)&local.target)[2]=moby->rot[2];
                local.delta=local.target;
                euler_to_matrix(local.rotation,&local.delta);
                matrix_from_basis_rows(local.inverse,local.rotation);
                matrix_from_basis_rows(local.object_inverse,moby->rot_rows);
                {
                    VecQuad *v;
                    u8 *target = STATE_POINTER(0x198);

                    if (target && !level_has_pending_inner_flag((char *)target)) {
                        v = &local.target;
                        qcopy(v, g_monster_vector_template);
                    } else
                        vec_scale_to_length(&local.target,state->move.ground_normal,1.0f);
                    v = &local.target;
                    matrix_mul_vec3(v,v,local.inverse);
                }
                yaw=fast_arc_tan(((float *)&local.target)[2],((float *)&local.target)[0]);
                pitch=-fast_arc_tan(((float *)&local.target)[2],((float *)&local.target)[1]);
                if (yaw>DEG(40)) yaw=DEG(40);
                else if (yaw<-DEG(40)) yaw=-DEG(40);
                if (pitch>DEG(40)) pitch=DEG(40);
                else if (pitch<-DEG(40)) pitch=-DEG(40);
                math_approach_target_with_direction_mode(&moby->rot[1],yaw,PAL_ACCEL(DEG_PER_SEC(6)),PAL_ACCEL(DEG_PER_SEC(6)),PAL_SPEED(PER_SEC(DEG(360))),&state->pitch_velocity,0);
                math_approach_target_with_direction_mode(moby->rot,pitch,PAL_ACCEL(DEG_PER_SEC(6)),PAL_ACCEL(DEG_PER_SEC(6)),PAL_SPEED(PER_SEC(DEG(360))),&state->yaw_velocity,0);
            }
            swamp_beast_update_timers_pal(moby);
    }
}
