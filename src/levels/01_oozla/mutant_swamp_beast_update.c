#include "names.h"
/* func_L01_003B5878: a creature's per-frame state machine on object[0x95] (idle, waiting, airborne
 * leap, pursuit, attack, dispatch, removal), followed by the head-tracking ease of the angles at
 * +0xF4/+0xF0, each clamped to 40 degrees; same template as func_L01_003DAE58.
 * Its own unit: it needs -G8 ($gp reads) and -fno-expensive-optimizations, which keeps constant
 * call arguments out of pseudos (preserve_subexpressions_p), so they are rematerialised per call.
 * Reading the state words by index marks them as aggregate elements (MEM_IN_STRUCT_P), which lets
 * the scheduler move the 0x380 index read above the stack store of the leave weave, as retail does.
 */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MutantSwampVars {
    /* 0x00 */ u8 pad_00[0x160];
    /* 0x160 */ f32 unk_160[4];
    /* 0x170 */ u8 pad_170[0x30];
    /* 0x1A0 */ u64 unk_1A0;
    /* 0x1A8 */ u8 pad_1A8[0x58];
    /* 0x200 */ f32 unk_200[4];
    /* 0x210 */ u8 pad_210[0x20];
    /* 0x230 */ f32 unk_230[4];
    /* 0x240 */ u8 pad_240[0x90];
    /* 0x2D0 */ f32 unk_2D0[4];
    /* 0x2E0 */ f32 unk_2E0[4];
    /* 0x2F0 */ f32 unk_2F0[4];
    /* 0x300 */ u8 pad_300[0x3C];
    /* 0x33C */ void *unk_33C;
    /* 0x340 */ u8 pad_340[0x2C];
    /* 0x36C */ void *unk_36C;
    /* 0x370 */ void *unk_370;
} MutantSwampVars;

typedef int Quadword __attribute__((mode(TI)));
typedef struct {
    Quadword previous_position, delta, target;
    Quadword rotation[4], inverse[4], object_inverse[4];
} MotionWorkspace;
/* The dispatcher context is opaque here; its payload extent is not established. */
typedef struct DispatchContext DispatchContext;
typedef unsigned long DispatchFlags;

extern void swamp_beast_update_awareness(u8 *);
extern void swamp_beast_init_state(u8 *);
extern float ApproachValue(float *,float,float);
extern int fast_dec_word_timer(int *);
extern int math_random_int_range(int,int);
extern int math_random_int_below(int);
extern void anim_start_blended(u8 *,int,int,int);
extern void moby_set_state(u8 *,int,int);
extern void swamp_beast_move(u8 *,void *);
extern int swamp_beast_move_with_speed(u8 *,void *,float *);
extern void swamp_beast_find_best_patrol_position(u8 *,void *);
extern void FastVecSub(void *,void *,void *);
extern void FastVecAdd(void *,void *,void *);
extern float FastVecLength(void *);
extern void vec_scale_to_length(void *,void *,float);
extern float weapon_compute_shot_launch_speed(void *,void *,float *,float,float);
extern int PlayMobySound(int,int,char *);
extern float moby_get_anim_value(char *);
extern float fast_arc_tan(float,float);
extern void MobySpringTurn(void *,float,float,float,float,void *);
extern float math_fabs(float);
extern int coll_check_object_inside_polygon(unsigned char *);
extern int func_001163B0(void);
extern void part_spawn_surface_particles(char *,int,float);
extern int moby_step_at_own_position(char *);
extern int moby_step_at_own_position_factor(u8 *,float);
extern float IntToFloat(int);
extern float math_wrap_angle_to_pi(float);
extern float FastSin(float);
extern float vec_distance_xy(void *,void *);
extern float FastDiffRots(float,float);
extern int swamp_beast_claim_group_slot(u8 *);
extern void swamp_beast_release_group_slot(u8 *);
extern float math_approach_target_with_direction_mode(void *,float,float,float,float,void *,int);
extern int coll_test_hit_at_bone(float,float,float,void *,int,int,int,int,int);
extern DispatchFlags moby_dispatch_action_by_kind(void *,DispatchContext *);
extern void DeleteMoby(void *);
extern void swamp_beast_spawn_bubbles(u8 *);
extern int GetCollHitMaterial(void);
extern void swamp_beast_alert_group(u8 *);
extern void SetDeathBits(u8 *,int,int);
/* Called with a null callback; a callback would receive the object. */
extern void part_queue_moby_for_glow(u8 *,int,void (*)(u8 *));
extern void euler_to_matrix(void *,void *);
extern void matrix_from_basis_rows(void *,void *);
extern int level_has_pending_inner_flag(char *);
extern void matrix_mul_vec3(void *,void *,void *);
extern void swamp_beast_update_timers(u8 *);
typedef struct { u8 prefix[0x18]; u8 *object; } CollisionQueryPrefix;
/* Mixed absolute/GP reads of the same mutable frame counter. */
extern int g_oozla_intro_stage MACRO_ADDR;
extern int g_swamp_beast_anim_blend_frames __attribute__((sda));
extern u8 *g_moby_l01_table __attribute__((sda));
/* 128-byte destination records with a 16-byte position at +0x30. */
typedef struct { u8 prefix[0x30]; float position[4]; u8 rest[0x40]; } DestinationRecord;
extern DestinationRecord *g_swamp_patrol_positions MACRO_ADDR;
extern u8 g_collision_l01_hit[];
#define COLLISION_QUERY ((CollisionQueryPrefix *)D_L01_001BF900)
extern u8 g_monster_vector_template[] MACRO_ADDR;

#define STATE_INT(o) (((int *)state)[(o)/4])
#define STATE_UINT(o) (((unsigned int *)state)[(o)/4])
#define STATE_FLOAT(o) (((float *)state)[(o)/4])
#define STATE_POINTER(o) (((u8 **)state)[(o)/4])

/* Updates this creature's idle, pursuit, airborne, attack and recovery phases. */
void mutant_swamp_beast_update(Moby *object)
{
    /* Label tables for the phase and pursuit-action dispatches. */
    static void *const phases[8]={&&phase_idle,&&phase_wait,&&phase_airborne,&&phase_pursuit,
                           &&phase_attack,&&phase_dispatch,&&phase_removed,&&phase_removed};
    static void *const actions[8]={&&pursuit_idle,&&pursuit_wait,&&pursuit_weave,&&pursuit_done,
                            &&pursuit_straight,&&pursuit_done,&&pursuit_group,&&pursuit_leave};
    MotionWorkspace local;
    float duration, weave, straight, pursuit;
    MutantSwampVars *state;
    float speed,frame,angle,pitch,yaw;
    int animation,first,i;
    unsigned int phase,action;
    /* Preserve the full dispatcher return while testing its two low status bits. */
    DispatchFlags flags;

    qcopy(&local.previous_position, object->position);
    state=object->pvars;
    if (object->behavior) swamp_beast_update_awareness(object);
    phase=object->behavior;
    if (phase<8) goto *phases[phase];
    goto phase_done;

phase_idle:
    swamp_beast_init_state(object);
    goto phase_done;

phase_wait:
    switch (object->state) {
    case 0:
        if (STATE_INT(0x32C)>=21)
            ApproachValue((float *)((u8 *)state+0x214),0.03333333507180214f,0.0011111111380159855f);
        else ApproachValue((float *)((u8 *)state+0x214),0.0f,0.0011111111380159855f);
        if (fast_dec_word_timer((int *)((u8 *)state+0x32C))) {
            if (object->next_seq!=4) anim_start_blended(object,4,0,math_random_int_range(18,24));
            moby_set_state(object,1,-1);
        }
        if (STATE_INT(0x308)!=-1) swamp_beast_move(object,state->unk_200);
        break;
    case 1:
        if (object->anim_flags&2) {
            STATE_INT(0x32C)=math_random_int_range(120,400);
            if (object->next_seq!=4) anim_start_blended(object,4,0,math_random_int_range(20,30));
            moby_set_state(object,0,-1);
        }
        break;
    case 2:
        qcopy(state->unk_2E0, state->unk_2D0);
        break;
    case 3:
        if (fast_dec_word_timer((int *)((u8 *)state+0x360))) {
            swamp_beast_find_best_patrol_position(object,&local.target);
            FastVecSub(&local.delta,&local.target,object->position);
            if (FastVecLength(&local.delta)*0.03333333507180214f < 0.13333334028720856f)
                speed=FastVecLength(&local.delta)*0.03333333507180214f;
            else speed=0.13333334028720856f;
            vec_scale_to_length(&local.delta,&local.delta,speed);
            duration=0.0f;
            ((float *)&local.delta)[2]=weapon_compute_shot_launch_speed(object->position,&local.target,&duration,speed,-0.004999999888241291f);
            qcopy(state->unk_2F0, &local.delta);
            qcopy(state->unk_2E0, &local.target);
            PlayMobySound(5,0,(char *)object);
            if (object->next_seq!=3) anim_start_blended(object,3,0,10);
            if (duration>0.0f) object->anim_speed=38.0f/duration;
            moby_set_state(object,1,2);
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

phase_airborne:
    if (object->seq!=3) goto phase_done;
    frame=moby_get_anim_value((char *)object);
    if (!(frame>5.0f)) goto phase_done;
    FastVecAdd(object->position,object->position,state->unk_2F0);
    angle=fast_arc_tan(STATE_FLOAT(0x2E0)-object->position[0],STATE_FLOAT(0x2E4)-object->position[1]);
    MobySpringTurn(object,angle,STATE_FLOAT(0x124)*10.0f,STATE_FLOAT(0x134)*10.0f,STATE_FLOAT(0x12C)*10.0f,
                  (u8 *)state+0x1C4);
    STATE_FLOAT(0x2F8)-=0.004999999888241291f;
    if (!(STATE_FLOAT(0x2F8)<0.0f)) goto phase_done;
    if (!(math_fabs(object->position[2]-STATE_FLOAT(0x2E8)) < -STATE_FLOAT(0x2F8))) goto phase_done;
    object->collision=object->pclass->collision;
    STATE_UINT(0x14C)=STATE_UINT(0x30C);
    qcopy(state->unk_200, object->position);
    object->unk_BC=1;
    STATE_INT(0x330)=240;
    coll_check_object_inside_polygon(object);
    if (object->next_seq!=8) anim_start_blended(object,8,0,10);
    goto finish_attack;

phase_pursuit:
    action=object->state;
    if (action<8) goto *actions[action];
    goto pursuit_done;
pursuit_idle:
    if (STATE_INT(0x32C)>=21)
        ApproachValue((float *)((u8 *)state+0x214),0.03333333507180214f,0.0011111111380159855f);
    else ApproachValue((float *)((u8 *)state+0x214),0.0f,0.0011111111380159855f);
    if (fast_dec_word_timer((int *)((u8 *)state+0x32C))) {
        if (!object->unk_BC) {
            STATE_INT(0x32C)=180;
            animation=object->next_seq;
            if (animation!=(func_001163B0()&1)) {
                animation=func_001163B0()&1;
                first=math_random_int_range(30,40);
                anim_start_blended(object,animation,0,first);
            }
        } else {
            STATE_INT(0x32C)=120;
            animation=object->next_seq;
            if (animation!=(func_001163B0()&1)+6)
                anim_start_blended(object,(func_001163B0()&1)+6,0,math_random_int_range(30,40));
        }
        moby_set_state(object,1,-1);
    }
    swamp_beast_move(object,state->unk_200);
    part_spawn_surface_particles((char *)object,1,-1.0f);
    goto pursuit_done;
pursuit_wait:
    if (!math_random_int_below(7)) moby_step_at_own_position((char *)object);
    if (fast_dec_word_timer((int *)((u8 *)state+0x32C)) && (object->anim_flags&2)) {
        STATE_INT(0x32C)=math_random_int_range(120,400);
        animation=19;
        if ((u16)object->uid&1) animation=8;
        anim_start_blended(object,animation,0,math_random_int_range(25,35));
        moby_set_state(object,0,-1);
    }
    goto pursuit_done;
pursuit_weave:
    weave=FastSin(math_wrap_angle_to_pi(IntToFloat(g_oozla_intro_stage)*0.01163553074002266f))*0.8726646900177002f;
    if (vec_distance_xy(object->position,state->unk_230)<4.75f) weave=0.0f;
    swamp_beast_move_with_speed(object,state->unk_2E0,&weave);
    part_spawn_surface_particles((char *)object,1,-1.0f);
    if (vec_distance_xy(object->position,STATE_POINTER(0x240)+0x10)<3.75f) {
        if (math_fabs(object->position[2]-*(float *)(STATE_POINTER(0x240)+0x18))<0.5f) {
            angle=fast_arc_tan(*(float *)(STATE_POINTER(0x240)+0x10)-object->position[0],*(float *)(STATE_POINTER(0x240)+0x14)-object->position[1]);
            if (FastDiffRots(object->rot[2],angle)<0.174532949924469f) {
                qzero((u8 *)state+0x1B0);
                ((u8 *)state)[0x35C]=0;
                if (object->next_seq!=10) anim_start_blended(object,10,g_swamp_beast_anim_blend_frames,math_random_int_range(16,22));
                moby_set_state(object,1,4);
            }
        }
    }
    goto pursuit_done;
pursuit_straight:
    {
        int destination=STATE_INT(0x310);
        straight=0.0f;
        if (destination==-1) swamp_beast_move_with_speed(object,state->unk_2D0,&straight);
        else swamp_beast_move_with_speed(object,g_swamp_patrol_positions[destination].position,&straight);
    }
    part_spawn_surface_particles((char *)object,1,-1.0f);
    if ((object->anim_flags&2) && (state->unk_1A0&0x18000000000ULL)!=0x10000000000ULL) {
        animation=object->next_seq;
        if (animation!=(func_001163B0()&1)) {
            animation=func_001163B0()&1;
            first=math_random_int_range(30,40);
            anim_start_blended(object,animation,0,first);
        }
        moby_set_state(object,1,-1);
    }
    goto pursuit_done;
pursuit_group:
    STATE_UINT(0x398)=STATE_UINT(0x390);
    STATE_FLOAT(0x39C)=STATE_FLOAT(0x388);
    swamp_beast_move(object,state->unk_200);
    part_spawn_surface_particles((char *)object,1,-1.0f);
    if (STATE_INT(0x244)==1 && (STATE_INT(0x38C)==-1 ||
        g_moby_l01_table[STATE_INT(0x38C)*256+0xBC])) moby_set_state(object,7,-1);
    goto pursuit_done;
pursuit_leave:
    pursuit=FastSin(math_wrap_angle_to_pi(IntToFloat(g_oozla_intro_stage)*0.01163553074002266f))*0.8726646900177002f;
    qcopy(state->unk_2E0, g_swamp_patrol_positions[STATE_INT(0x380)].position);
    swamp_beast_move_with_speed(object,state->unk_2E0,&pursuit);
    part_spawn_surface_particles((char *)object,1,-1.0f);
    if ((STATE_UINT(0x1A4)&0x80) && !object->in_view) {
        DeleteMoby(object);
        return;
    }

pursuit_done:
    if (object->behavior!=3) goto mirror_hero;
    if (object->state==4) goto mirror_hero;
    if (object->state==7) goto mirror_hero;
    if (object->state==6) goto mirror_hero;
    STATE_UINT(0x398)=STATE_UINT(0x394);
    STATE_FLOAT(0x39C)=STATE_FLOAT(0x388);
    if (STATE_INT(0x244)!=1 && !STATE_INT(0x330)) goto cancel_pursuit;
    {
        if (object->group!=255 && *((int *)state->unk_36C)!=object->uid &&
            *((int *)state->unk_370)!=object->uid) goto cancel_pursuit;
        if (!(math_fabs(object->position[2]-*(float *)(STATE_POINTER(0x240)+0x18))<1.0f)) goto cancel_pursuit;
        STATE_INT(0x330)=240;
        object->unk_BC=1;
        STATE_UINT(0x14C)=STATE_UINT(0x30C);
        if (object->state==2) goto copy_pursuit_target;
        if (object->group!=255 && *((int *)state->unk_33C)>1) goto pursuit_distance;
        if (STATE_INT(0x334)) goto pursuit_distance;
        if (!(vec_distance_xy(object->position,STATE_POINTER(0x240)+0x10)<14.0f)) goto pursuit_distance;
        qcopy(state->unk_2E0, STATE_POINTER(0x240)+0x10);
        animation=19;
        if ((u16)object->uid&1) animation=8;
        anim_start_blended(object,animation,0,math_random_int_range(20,30));
        swamp_beast_claim_group_slot(object);
        moby_set_state(object,2,-1);
        goto pursuit_distance;
    }
copy_pursuit_target:
    qcopy(state->unk_2E0, STATE_POINTER(0x240)+0x10);
    goto pursuit_distance;
cancel_pursuit:
    if (object->state==2) {
        swamp_beast_release_group_slot(object);
        object->unk_BC=0;
        animation=object->next_seq;
        if (animation!=(func_001163B0()&1)) {
            animation=func_001163B0()&1;
            first=math_random_int_range(30,40);
            anim_start_blended(object,animation,0,first);
        }
        moby_set_state(object,1,-1);
    }
    goto pursuit_distance;
mirror_hero:
    if (STATE_POINTER(0x240)==g_hero.moby)
        qcopy(state->unk_2E0, (&g_hero.motion));
pursuit_distance:
    if (vec_distance_xy(object->position,STATE_POINTER(0x240)+0x10)<3.5f) {
        if (math_fabs(object->position[2]-*(float *)(STATE_POINTER(0x240)+0x18))<0.5f) {
            angle=fast_arc_tan(*(float *)(STATE_POINTER(0x240)+0x10)-object->position[0],*(float *)(STATE_POINTER(0x240)+0x14)-object->position[1]);
            if (FastDiffRots(object->rot[2],angle)<0.523598849773407f) {
                qzero((u8 *)state+0x1B0);
                ((u8 *)state)[0x35C]=0;
                if (object->next_seq!=10) anim_start_blended(object,10,g_swamp_beast_anim_blend_frames,math_random_int_range(8,12));
                moby_set_state(object,1,4);
            } else {
                float *heading=&object->rot[2];
                angle=fast_arc_tan(*(float *)(STATE_POINTER(0x240)+0x10)-object->position[0],*(float *)(STATE_POINTER(0x240)+0x14)-object->position[1]);
                math_approach_target_with_direction_mode(heading,angle,STATE_FLOAT(0x124),STATE_FLOAT(0x128),STATE_FLOAT(0x12C),(u8 *)state+0x1C4,0);
            }
        }
    }
    goto phase_done;

phase_attack:
    if (STATE_POINTER(0x240)) {
        if (!math_random_int_below(7)) {
            angle=fast_arc_tan(*(float *)(STATE_POINTER(0x240)+0x10)-object->position[0],*(float *)(STATE_POINTER(0x240)+0x14)-object->position[1]);
            moby_step_at_own_position_factor(object,angle);
        } else {
            float *heading=&object->rot[2];
            angle=fast_arc_tan(*(float *)(STATE_POINTER(0x240)+0x10)-object->position[0],*(float *)(STATE_POINTER(0x240)+0x14)-object->position[1]);
            math_approach_target_with_direction_mode(heading,angle,STATE_FLOAT(0x124),STATE_FLOAT(0x128),STATE_FLOAT(0x12C),(u8 *)state+0x1C4,0);
        }
    } else if (!math_random_int_below(7)) moby_step_at_own_position((char *)object);
    frame=moby_get_anim_value((char *)object);
    if (object->seq==10 && frame>=18.0f && frame<=25.0f) {
        for (i=0;i<5;i++) {
            if (coll_test_hit_at_bone(0.5f,(float)((u8 *)state)[0x34],1.0f,object,i,0x4000001,0,1,0) &&
                COLLISION_QUERY->object==g_hero.moby) ((u8 *)state)[0x35C]=1;
        }
    }
    if (!(frame>30.0f) && (object->seq==10 || object->next_seq==10)) goto phase_done;
    if (((u8 *)state)[0x35C]) {
        STATE_INT(0x334)=100;
        if (object->next_seq!=11) anim_start_blended(object,11,0,math_random_int_range(25,30));
    } else {
        STATE_INT(0x334)=40;
        if (object->next_seq!=8) anim_start_blended(object,8,0,math_random_int_range(25,30));
    }
    ((u8 *)state)[0x35C]=0;
    swamp_beast_release_group_slot(object);
finish_attack:
    STATE_UINT(0x398)=STATE_UINT(0x394);
    STATE_FLOAT(0x39C)=STATE_FLOAT(0x388);
    moby_set_state(object,1,3);
    goto phase_done;

phase_dispatch:
    flags=moby_dispatch_action_by_kind(object,(DispatchContext *)((u8 *)state+0x60));
    if ((flags&1UL)==1UL) moby_set_state(object,0,7);
    else if ((flags&2UL)==2UL) {
        object->collision=object->pclass->collision;
        swamp_beast_spawn_bubbles(object);
        swamp_beast_release_group_slot(object);
        if (GetCollHitMaterial()==3) {
            if (object->next_seq!=4) anim_start_blended(object,4,0,110);
            moby_set_state(object,0,6);
        } else {
            STATE_INT(0x384)=-1;
            STATE_UINT(0x398)=STATE_UINT(0x394);
            STATE_FLOAT(0x39C)=STATE_FLOAT(0x388);
            animation=19;
            if ((u16)object->uid&1) animation=8;
            anim_start_blended(object,animation,0,math_random_int_range(18,24));
            if (!coll_check_object_inside_polygon(object)) moby_set_state(object,4,3);
            else moby_set_state(object,1,3);
        }
    }
    goto phase_done;

phase_removed:
    swamp_beast_alert_group(object);
    SetDeathBits(object,0,3);
    swamp_beast_spawn_bubbles(object);
    part_spawn_surface_particles((char *)object,5,-1.0f);
    swamp_beast_release_group_slot(object);
    part_queue_moby_for_glow(object,0,0);

phase_done:
    if ((unsigned int)(object->behavior-3)<2) {
        local.target=0;
        ((float *)&local.target)[2]=object->rot[2];
        local.delta=local.target;
        euler_to_matrix(local.rotation,&local.delta);
        matrix_from_basis_rows(local.inverse,local.rotation);
        matrix_from_basis_rows(local.object_inverse,object->rot_rows);
        {
            Quadword *v;
            u8 *target = STATE_POINTER(0x198);

            if (target && !level_has_pending_inner_flag((char *)target)) {
                v = &local.target;
                qcopy(v, g_monster_vector_template);
            } else
                vec_scale_to_length(&local.target,state->unk_160,1.0f);
            v = &local.target;
            matrix_mul_vec3(v,v,local.inverse);
        }
        yaw=fast_arc_tan(((float *)&local.target)[2],((float *)&local.target)[0]);
        pitch=-fast_arc_tan(((float *)&local.target)[2],((float *)&local.target)[1]);
        if (yaw>0.698131799697876f) yaw=0.698131799697876f;
        else if (yaw<-0.698131799697876f) yaw=-0.698131799697876f;
        if (pitch>0.698131799697876f) pitch=0.698131799697876f;
        else if (pitch<-0.698131799697876f) pitch=-0.698131799697876f;
        math_approach_target_with_direction_mode(&object->rot[1],yaw,0.0017453294713050127f,0.0017453294713050127f,0.10471977293491364f,(u8 *)state+0x358,0);
        math_approach_target_with_direction_mode(object->rot,pitch,0.0017453294713050127f,0.0017453294713050127f,0.10471977293491364f,(u8 *)state+0x354,0);
    }
    swamp_beast_update_timers(object);
}
