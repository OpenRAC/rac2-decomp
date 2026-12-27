#include "common.h"
#include "structs/cuboid.h"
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
#include "pal_frames.h"

#define COLLISION_QUERY ((CollisionQueryPrefix *)&D_L01_001BF900)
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
extern int g_level_frame_count_l01 MACRO_ADDR;
extern int g_swamp_beast_anim_blend_frames __attribute__((sda));
extern Moby *g_moby_pool_start_l01 __attribute__((sda));
extern Cuboid *g_cuboids_l01 MACRO_ADDR;
extern CollisionHit g_collision_hit_l01;
extern u8 g_monster_vector_template[] MACRO_ADDR;

#define STATE_INT(o) (((int *)state)[(o)/4])
#define STATE_UINT(o) (((unsigned int *)state)[(o)/4])
#define STATE_FLOAT(o) (((float *)state)[(o)/4])
#define STATE_POINTER(o) (((u8 **)state)[(o)/4])

/* Updates this creature's idle, pursuit, airborne, attack and recovery phases. */
void mutant_swamp_beast_update_pal(Moby *object)
{
    MotionWorkspace local;
    float duration, weave, straight, pursuit;
    OozlaSwampBeastVars *state;
    float speed,frame,angle,pitch,yaw;
    int animation,first,i;
    unsigned int phase,action;
    /* Preserve the full dispatcher return while testing its two low status bits. */
    DispatchFlags flags;

    qcopy(&local.previous_position, object->position);
    state=object->pvars;
    if (object->behavior) swamp_beast_update_awareness_pal(object);
    phase=object->behavior;
    switch (phase) {
    case 0:
            swamp_beast_init_state_pal(object);
            goto phase_done;

    case 1:
            switch (object->state) {
            case 0:
                if (STATE_INT(0x32C)>=18)
                    ApproachValue((float *)&state->movement_step,PAL_SPEED(PER_SEC(2)),PAL_ACCEL(PER_SEC_SQ(4)));
                else ApproachValue((float *)&state->movement_step,0.0f,PAL_ACCEL(PER_SEC_SQ(4)));
                if (fast_dec_word_timer((int *)&state->handle)) {
                    if (object->next_seq!=4) anim_start_blended_pal(object,4,0,math_random_int_range(18,24));
                    moby_set_state(object,1,-1);
                }
                if (STATE_INT(0x308)!=-1) swamp_beast_move_pal(object,state->home);
                break;
            case 1:
                if (object->anim_flags&2) {
                    STATE_INT(0x32C)=math_random_int_range(100,333);
                    if (object->next_seq!=4) anim_start_blended_pal(object,4,0,math_random_int_range(20,30));
                    moby_set_state(object,0,-1);
                }
                break;
            case 2:
                qcopy(state->patrol_goal, state->goal);
                break;
            case 3:
                if (fast_dec_word_timer((int *)(&state->timer_360))) {
                    swamp_beast_find_best_patrol_position(object,&local.target);
                    FastVecSub(&local.delta,&local.target,object->position);
                    if (FastVecLength(&local.delta)*PER_SEC(2) < PAL_SPEED(PER_SEC(8)))
                        speed=FastVecLength(&local.delta)*PER_SEC(2);
                    else speed=PAL_SPEED(PER_SEC(8));
                    vec_scale_to_length(&local.delta,&local.delta,speed);
                    duration=0.0f;
                    ((float *)&local.delta)[2]=weapon_compute_shot_launch_speed(object->position,&local.target,&duration,speed,-PAL_ACCEL(0.005f));
                    qcopy(state->last_step, &local.delta);
                    qcopy(state->patrol_goal, &local.target);
                    PlayMobySound(5,0,object);
                    if (object->next_seq!=3) anim_start_blended_pal(object,3,0,10);
                    if (duration>0.0f) object->anim_speed=38.0f/duration;
                    moby_set_state(object,1,SWAMP_BEAST_JUMPS_OUT);
                }
                break;
            }
            if (object->state!=3 && STATE_INT(0x310)!=-1 && object->behavior==1) {
                STATE_UINT(0x398)=STATE_UINT(0x390);
                STATE_INT(0x39C)=0;
                if (STATE_INT(0x244)==1 || STATE_INT(0x330)) {
                    object->position[2]=STATE_FLOAT(0x34C);
                    STATE_INT(0x39C)=0;
                    STATE_UINT(0x398)=STATE_UINT(0x390);
                    moby_set_state(object,3,1);
                }
            }
            goto phase_done;

    case 2:
            if (object->seq!=3) goto phase_done;
            frame=moby_get_anim_value(object);
            if (!(frame>5.0f)) goto phase_done;
            FastVecAdd(object->position,object->position,state->last_step);
            angle=fast_arc_tan(STATE_FLOAT(0x2E0)-object->position[0],STATE_FLOAT(0x2E4)-object->position[1]);
            MobySpringTurn(object,angle,STATE_FLOAT(0x124)*10.0f,STATE_FLOAT(0x134)*10.0f,STATE_FLOAT(0x12C)*10.0f,
                          &state->move.turn_velocity);
            STATE_FLOAT(0x2F8)-=PAL_ACCEL(0.005f);
            if (!(STATE_FLOAT(0x2F8)<0.0f)) goto phase_done;
            if (!(math_fabs(object->position[2]-STATE_FLOAT(0x2E8)) < -STATE_FLOAT(0x2F8))) goto phase_done;
            object->collision=object->pclass->collision;
            STATE_UINT(0x14C)=STATE_UINT(0x30C);
            qcopy(state->home, object->position);
            object->command=1;
            STATE_INT(0x330)=PAL_FRAMES(240);
            coll_check_object_inside_polygon(object);
            if (object->next_seq!=8) anim_start_blended_pal(object,8,0,10);
            goto finish_attack;

    case 3:
            action=object->state;
            switch (action) {
            case 0:
                if (STATE_INT(0x32C)>=18)
                    ApproachValue((float *)&state->movement_step,PAL_SPEED(PER_SEC(2)),PAL_ACCEL(PER_SEC_SQ(4)));
                else ApproachValue((float *)&state->movement_step,0.0f,PAL_ACCEL(PER_SEC_SQ(4)));
                if (fast_dec_word_timer((int *)&state->handle)) {
                    if (!object->command) {
                        STATE_INT(0x32C)=PAL_FRAMES(180);
                        animation=object->next_seq;
                        if (animation!=(rand()&1)) {
                            animation=rand()&1;
                            first=math_random_int_range(30,40);
                            anim_start_blended_pal(object,animation,0,first);
                        }
                    } else {
                        STATE_INT(0x32C)=PAL_FRAMES(120);
                        animation=object->next_seq;
                        if (animation!=(rand()&1)+6)
                            anim_start_blended_pal(object,(rand()&1)+6,0,math_random_int_range(30,40));
                    }
                    moby_set_state(object,1,-1);
                }
                swamp_beast_move_pal(object,state->home);
                part_spawn_surface_particles(object,1,-1.0f);
                break;
            case 1:
                if (!math_random_int_below(7)) moby_step_at_own_position_pal(object);
                if (fast_dec_word_timer((int *)&state->handle) && (object->anim_flags&2)) {
                    STATE_INT(0x32C)=math_random_int_range(100,333);
                    animation=19;
                    if ((u16)object->uid&1) animation=8;
                    anim_start_blended_pal(object,animation,0,math_random_int_range(25,35));
                    moby_set_state(object,0,-1);
                }
                break;
            case 2:
                weave=FastSin(math_wrap_angle_to_pi(IntToFloat(g_level_frame_count_l01)*0.013962637f))*DEG(50);
                if (vec_distance_xy(object->position,state->aim.position)<4.75f) weave=0.0f;
                swamp_beast_move_with_speed_pal(object,state->patrol_goal,&weave);
                part_spawn_surface_particles(object,1,-1.0f);
                if (vec_distance_xy(object->position,STATE_POINTER(0x240)+0x10)<3.75f) {
                    if (math_fabs(object->position[2]-*(float *)(STATE_POINTER(0x240)+0x18))<0.5f) {
                        angle=fast_arc_tan(*(float *)(STATE_POINTER(0x240)+0x10)-object->position[0],*(float *)(STATE_POINTER(0x240)+0x14)-object->position[1]);
                        if (FastDiffRots(object->rot[2],angle)<DEG(10)) {
                            qzero(state->move.velocity);
                            state->touches_hero=0;
                            if (object->next_seq!=10) anim_start_blended_pal(object,10,g_swamp_beast_anim_blend_frames,math_random_int_range(16,22));
                            moby_set_state(object,1,SWAMP_BEAST_HITS);
                        }
                    }
                }
                break;
            case 4:
                {
                    int destination=STATE_INT(0x310);
                    straight=0.0f;
                    if (destination==-1) swamp_beast_move_with_speed_pal(object,state->goal,&straight);
                    else swamp_beast_move_with_speed_pal(object,g_cuboids_l01[destination].position,&straight);
                }
                part_spawn_surface_particles(object,1,-1.0f);
                if ((object->anim_flags&2) && (*(u64 *)&state->move.ground_height&0x18000000000ULL)!=0x10000000000ULL) {
                    animation=object->next_seq;
                    if (animation!=(rand()&1)) {
                        animation=rand()&1;
                        first=math_random_int_range(30,40);
                        anim_start_blended_pal(object,animation,0,first);
                    }
                    moby_set_state(object,1,-1);
                }
                break;
            case 6:
                STATE_UINT(0x398)=STATE_UINT(0x390);
                STATE_FLOAT(0x39C)=STATE_FLOAT(0x388);
                swamp_beast_move_pal(object,state->home);
                part_spawn_surface_particles((char *)object,1,-1.0f);
                if (STATE_INT(0x244)==1 && (STATE_INT(0x38C)==-1 ||
                    g_moby_pool_start_l01[STATE_INT(0x38C)].command)) moby_set_state(object,7,-1);
                break;
            case 7:
                pursuit=FastSin(math_wrap_angle_to_pi(IntToFloat(g_level_frame_count_l01)*0.013962637f))*DEG(50);
                qcopy(state->patrol_goal, g_cuboids_l01[STATE_INT(0x380)].position);
                swamp_beast_move_with_speed_pal(object,state->patrol_goal,&pursuit);
                part_spawn_surface_particles((char *)object,1,-1.0f);
                if ((STATE_UINT(0x1A4)&0x80) && !object->in_view) {
                    DeleteMoby(object);
                    return;
                }
            }
            if (object->behavior!=SWAMP_BEAST_IS_ON_LAND) goto mirror_hero;
            if (object->state==4) goto mirror_hero;
            if (object->state==7) goto mirror_hero;
            if (object->state==6) goto mirror_hero;
            STATE_UINT(0x398)=STATE_UINT(0x394);
            STATE_FLOAT(0x39C)=STATE_FLOAT(0x388);
            if (STATE_INT(0x244)!=1 && !STATE_INT(0x330)) goto cancel_pursuit;
            {
                if (object->group!=255 && *((int *)state->next_stage)!=object->uid &&
                    *((int *)state->group_leader)!=object->uid) goto cancel_pursuit;
                if (!(math_fabs(object->position[2]-*(float *)(STATE_POINTER(0x240)+0x18))<1.0f)) goto cancel_pursuit;
                STATE_INT(0x330)=PAL_FRAMES(240);
                object->command=1;
                STATE_UINT(0x14C)=STATE_UINT(0x30C);
                if (object->state==2) goto copy_pursuit_target;
                if (object->group!=255 && *((int *)state->group_count)>1) goto pursuit_distance;
                if (STATE_INT(0x334)) goto pursuit_distance;
                if (!(vec_distance_xy(object->position,STATE_POINTER(0x240)+0x10)<14.0f)) goto pursuit_distance;
                qcopy(state->patrol_goal, STATE_POINTER(0x240)+0x10);
                animation=19;
                if ((u16)object->uid&1) animation=8;
                anim_start_blended_pal(object,animation,0,math_random_int_range(20,30));
                swamp_beast_claim_group_slot(object);
                moby_set_state(object,2,-1);
                goto pursuit_distance;
            }
        copy_pursuit_target:
            qcopy(state->patrol_goal, STATE_POINTER(0x240)+0x10);
            goto pursuit_distance;
        cancel_pursuit:
            if (object->state==2) {
                swamp_beast_release_group_slot(object);
                object->command=0;
                animation=object->next_seq;
                if (animation!=(rand()&1)) {
                    animation=rand()&1;
                    first=math_random_int_range(30,40);
                    anim_start_blended_pal(object,animation,0,first);
                }
                moby_set_state(object,1,-1);
            }
            goto pursuit_distance;
        mirror_hero:
            if (STATE_POINTER(0x240)==g_hero.moby)
                qcopy(state->patrol_goal, g_hero.motion.pos);
        pursuit_distance:
            if (vec_distance_xy(object->position,STATE_POINTER(0x240)+0x10)<3.5f) {
                if (math_fabs(object->position[2]-*(float *)(STATE_POINTER(0x240)+0x18))<0.5f) {
                    angle=fast_arc_tan(*(float *)(STATE_POINTER(0x240)+0x10)-object->position[0],*(float *)(STATE_POINTER(0x240)+0x14)-object->position[1]);
                    if (FastDiffRots(object->rot[2],angle)<DEG(30)) {
                        qzero(state->move.velocity);
                        state->touches_hero=0;
                        if (object->next_seq!=10) anim_start_blended_pal(object,10,g_swamp_beast_anim_blend_frames,math_random_int_range(8,12));
                        moby_set_state(object,1,SWAMP_BEAST_HITS);
                    } else {
                        float *heading=&object->rot[2];
                        angle=fast_arc_tan(*(float *)(STATE_POINTER(0x240)+0x10)-object->position[0],*(float *)(STATE_POINTER(0x240)+0x14)-object->position[1]);
                        math_approach_target_with_direction_mode(heading,angle,STATE_FLOAT(0x124),STATE_FLOAT(0x128),STATE_FLOAT(0x12C),&state->move.turn_velocity,0);
                    }
                }
            }
            goto phase_done;

    case 4:
            if (STATE_POINTER(0x240)) {
                if (!math_random_int_below(7)) {
                    angle=fast_arc_tan(*(float *)(STATE_POINTER(0x240)+0x10)-object->position[0],*(float *)(STATE_POINTER(0x240)+0x14)-object->position[1]);
                    moby_step_at_own_position_factor_pal(object,angle);
                } else {
                    float *heading=&object->rot[2];
                    angle=fast_arc_tan(*(float *)(STATE_POINTER(0x240)+0x10)-object->position[0],*(float *)(STATE_POINTER(0x240)+0x14)-object->position[1]);
                    math_approach_target_with_direction_mode(heading,angle,STATE_FLOAT(0x124),STATE_FLOAT(0x128),STATE_FLOAT(0x12C),&state->move.turn_velocity,0);
                }
            } else if (!math_random_int_below(7)) moby_step_at_own_position_pal(object);
            frame=moby_get_anim_value(object);
            if (object->seq==10 && frame>=18.0f && frame<=25.0f) {
                for (i=0;i<5;i++) {
                    if (coll_test_hit_at_bone(0.5f,(float)state->info.damage,1.0f,object,i,0x4000001,0,1,0) &&
                        g_collision_hit_l01.moby==g_hero.moby) state->touches_hero=1;
                }
            }
            if (!(frame>30.0f) && (object->seq==10 || object->next_seq==10)) goto phase_done;
            if (state->touches_hero) {
                STATE_INT(0x334)=PAL_FRAMES(100);
                if (object->next_seq!=11) anim_start_blended_pal(object,11,0,math_random_int_range(25,30));
            } else {
                STATE_INT(0x334)=PAL_FRAMES(40);
                if (object->next_seq!=8) anim_start_blended_pal(object,8,0,math_random_int_range(25,30));
            }
            state->touches_hero=0;
            swamp_beast_release_group_slot(object);
        finish_attack:
            STATE_UINT(0x398)=STATE_UINT(0x394);
            STATE_FLOAT(0x39C)=STATE_FLOAT(0x388);
            moby_set_state(object,1,SWAMP_BEAST_IS_ON_LAND);
            goto phase_done;

    case 5:
            flags=moby_dispatch_action_by_kind(object,(DispatchContext *)&state->reaction.fade.timer);
            if ((flags&1UL)==1UL) moby_set_state(object,0,SWAMP_BEAST_DIES);
            else if ((flags&2UL)==2UL) {
                object->collision=object->pclass->collision;
                swamp_beast_spawn_bubbles_pal(object);
                swamp_beast_release_group_slot(object);
                if (GetCollHitMaterial()==3) {
                    if (object->next_seq!=4) anim_start_blended_pal(object,4,0,110);
                    moby_set_state(object,0,SWAMP_BEAST_SINKS);
                } else {
                    STATE_INT(0x384)=-1;
                    STATE_UINT(0x398)=STATE_UINT(0x394);
                    STATE_FLOAT(0x39C)=STATE_FLOAT(0x388);
                    animation=19;
                    if ((u16)object->uid&1) animation=8;
                    anim_start_blended_pal(object,animation,0,math_random_int_range(18,24));
                    if (!coll_check_object_inside_polygon(object)) moby_set_state(object,4,SWAMP_BEAST_IS_ON_LAND);
                    else moby_set_state(object,1,SWAMP_BEAST_IS_ON_LAND);
                }
            }
            goto phase_done;

    case 6:
    case 7:
            swamp_beast_alert_group(object);
            SetDeathBits_pal(object,0,3);
            swamp_beast_spawn_bubbles_pal(object);
            part_spawn_surface_particles(object,5,-1.0f);
            swamp_beast_release_group_slot(object);
            part_queue_moby_for_glow(object,0,0);

    default:
        phase_done:
            if ((unsigned int)(object->behavior-3)<2) {
                local.target=0;
                ((float *)&local.target)[2]=object->rot[2];
                local.delta=local.target;
                euler_to_matrix(local.rotation,&local.delta);
                matrix_from_basis_rows(local.inverse,local.rotation);
                matrix_from_basis_rows(local.object_inverse,object->rot_rows);
                {
                    VecQuad *v;
                    u8 *target = STATE_POINTER(0x198);

                    if (target && !level_has_pending_inner_flag(target)) {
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
                math_approach_target_with_direction_mode(&object->rot[1],yaw,PAL_ACCEL(DEG_PER_SEC(6)),PAL_ACCEL(DEG_PER_SEC(6)),PAL_SPEED(PER_SEC(DEG(360))),&state->pitch_velocity,0);
                math_approach_target_with_direction_mode(object->rot,pitch,PAL_ACCEL(DEG_PER_SEC(6)),PAL_ACCEL(DEG_PER_SEC(6)),PAL_SPEED(PER_SEC(DEG(360))),&state->yaw_velocity,0);
            }
            swamp_beast_update_timers_pal(object);
    }
}
