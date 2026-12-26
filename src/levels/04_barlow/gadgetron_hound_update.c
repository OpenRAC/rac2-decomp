/* Barlow object state and movement update. The object pool entries are 0x100
 * bytes; the array declaration preserves the measured small-data and absolute
 * references to its base. Integer and FP arguments to func_002A7CA0 retain their
 * order within each EE register bank.
 */
#include "common.h"
#include "pvars/gadgetron_hound.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int g_barlow_state_flags[];
extern int g_current_map_index __attribute__((sda));
extern char *g_moby_l04_pool[] __attribute__((sda));
extern float g_hound_chase_range __attribute__((sda)), g_hound_move_speed __attribute__((sda));
extern void barlow_enemy_update_common(char *);
extern void moby_set_state(void *,int,int);
extern void anim_start_blended(void *,int,int,int);
extern void anim_start_immediate(char *,int,int);
extern int fast_dec_word_timer(int *);
extern int FastDecTimer(short *);
extern int math_random_int_below(int);
extern int math_random_int_range(int,int);
extern float math_random_float_range(float,float);
extern int FloatToInt(float);
extern unsigned int moby_dispatch_action_by_kind(void *,void *);
extern void SetDeathBits(void *,int,int);
extern void part_queue_moby_for_glow(void *,int,int);
extern float ApproachValue(float *,float,float);
extern void moby_wander_around_home_point(void *,void *,float,float);
extern float fast_arc_tan(float,float);
extern float FastAddRotations(float,float);
extern float MobySpringTurn(void *,float,float *,float,float,float);
extern float vec_distance_xy(void *,void *);
extern int math_is_value_within_step(char *,float);
extern int PlayMobySound(int,int,char *);
extern int coll_test_hit_at_bone(float,float,float,void *,int,int,int,int,int);
extern float FastCos(float), FastSin(float);
extern void add_vectors(void *,void *,void *);
extern int object_pull_toward_hero(char *);
extern void barlow_enemy_update_movement(char *);
extern void enemy_turn_toward_hero(u8 *);
extern void DeleteMoby(void *);

/* Per-frame update for the Gadgetron Hound of Cuddly Death (moby class 4022): picks between idling, wandering, turning and attacking, falls back if it drops too low, and runs the shared enemy helpers. */
void gadgetron_hound_update(Moby *object)
{
    GadgetronHoundVars *vars;
    u8 *other;
    union { VecQuad q; float f[4]; } movement, position;
    unsigned int flags;
    int kind, choice, state;
    float delay;
    if (g_barlow_state_flags[0]) return;
    vars=object->pvars;
    barlow_enemy_update_common(object);
    kind=(u8)object->behavior;
    switch(kind) {
    case 0:
        if(vars->linked_moby==-1 || vars->linked_moby_2==-1 || (other=(u8 *)g_moby_l04_pool[0]+vars->linked_moby_2*256)==object ||
            !other || other[0x20]==254 || other[0x20]==253) {
            fast_dec_word_timer((int *)(&vars->timer_31C));
            if(vars->aim.found==1) {
                if(vars->linked_moby!=-1) {
                    Moby *pool=(Moby *)g_moby_l04_pool[0];
                    object->flags&=0xffbe;
                    object->collision=object->pclass->collision;
                    if(pool[vars->linked_moby].oclass==0x929 /* moby class 2345 */) {
                        moby_set_state(object,7,3); anim_start_immediate(object,7,0);
                        object->rot[2]=*(float *)((u8 *)(g_moby_l04_pool[0]+vars->linked_moby*256) + 0xf8);
                        vars->linked_moby=-1;
                        break;
                    }
                    vars->linked_moby=-1;
                    moby_set_state(object,4,2);
                    if(object->next_seq!=7) anim_start_blended(object,7,0,14);
                } else {
                    if(math_random_int_below(9)==0) {
                        if(math_random_int_below(2)!=0) {
                            moby_set_state(object,3,2);
                            if(object->next_seq!=3) anim_start_blended(object,3,0,14);
                            if(math_random_int_below(2)==1 && object->next_seq!=4) anim_start_blended(object,4,0,14);
                        } else {
                            moby_set_state(object,4,2);
                            if(object->next_seq!=7) anim_start_blended(object,7,0,14);
                        }
                    }
                }
                object->flags&=0xffbe;
                object->collision=object->pclass->collision;
            } else if(vars->was_hit!=0) {
                moby_set_state(object,2,1);
                vars->was_hit=0;
                vars->bark_delay=FloatToInt(math_random_float_range(vars->bark_period*0.8f,vars->bark_period*1.2f)*60.0f);
                vars->jump_delay=0;
            }
        }

        break;
    case 1:
        if(vars->aim.found==1) {
            moby_set_state(object,4,2);
            if(object->next_seq!=7) anim_start_blended(object,7,0,14);
        } else if(vars->bark_delay==0) {
            moby_set_state(object,1,0);
            if(object->next_seq!=2) anim_start_blended(object,2,0,12);
        }

        break;
    case 2:
        if(vars->aim.found!=1 && math_random_int_below(19)==0) {
            moby_set_state(object,2,1);
            vars->bark_delay=FloatToInt(math_random_float_range(vars->bark_period*0.8f,vars->bark_period*1.2f)*60.0f);
            vars->jump_delay=0;
        }

        break;
    case 3:
        if(object->state!=7) {
        flags=moby_dispatch_action_by_kind(object,&vars->reaction.fade.timer);
        if(flags&1) { vars->reaction.flags=0; SetDeathBits(object,0,3); part_queue_moby_for_glow(object,0,0); return; }
        if(flags&2) {
            if(vars->aim.found==1) {
                moby_set_state(object,4,2);
                if(object->next_seq!=7) anim_start_blended(object,7,0,14);
            } else {
                moby_set_state(object,2,1);
                vars->bark_delay=FloatToInt(math_random_float_range(vars->bark_period*0.8f,vars->bark_period*1.2f)*60.0f);
                vars->jump_delay=math_random_int_range(120,700);
            }
        }

        }
        break;
    }
    if(object->position[2]-vars->hero_position[2]>10.0f || object->position[2]<10.0f) {
        vars->reaction.flags=0; qzero(object->rot);
        SetDeathBits(object,0,3); DeleteMoby(object); return;
    }
    if(object->position[2]<75.0f && g_current_map_index==11) {
        vars->reaction.flags=0; qzero(object->rot);
        SetDeathBits(object,0,3); DeleteMoby(object); return;
    }
    state=(u8)object->state;
    switch(state) {
    case 1:
        FastDecTimer((short *)&vars->jump_delay);
        if(object->next_seq==0 && vars->jump_delay) anim_start_blended(object,7,0,14);
        if (vars->jump_delay>=21)
            ApproachValue((float *)(&vars->wander.speed),g_hound_move_speed*0.01666666753590107f,0.0019444444915279746f);
        else
            ApproachValue((float *)(&vars->wander.speed),0.0f,0.0019444444915279746f);
        if(object->next_seq==7) {
            object->anim_speed=0.8f;
            if(vars->jump_delay==0) {
                if(object->next_seq!=math_random_int_below(3)) {
                    choice=math_random_int_below(3)+(0);
                    anim_start_blended(object,choice,0,12);
                }
            }
            moby_wander_around_home_point(object,&vars->wander,0.35f,0.25f);
        } else if(((u8)object->next_seq<=2) && (object->anim_flags&2)) {
            vars->jump_delay=math_random_int_range(120,500);
            if(object->next_seq!=7) anim_start_blended(object,7,0,12);
        }
        break;
    case 2:
        FastDecTimer((short *)&vars->jump_delay);
        if(object->next_seq==0 && vars->jump_delay) anim_start_blended(object,7,0,14);
        if (vars->jump_delay>=21)
            ApproachValue((float *)(&vars->wander.speed),g_hound_move_speed*0.01666666753590107f,0.0019444444915279746f);
        else
            ApproachValue((float *)(&vars->wander.speed),0.0f,0.0019444444915279746f);
        if(object->next_seq==7) {
            object->anim_speed=0.8f;
            if(vars->jump_delay==0) {
                if(object->next_seq!=math_random_int_below(2)+5) {
                    choice=math_random_int_below(2)+(5);
                    anim_start_blended(object,choice,0,12);
                }
            }
            moby_wander_around_home_point(object,&vars->wander,0.35f,0.25f);
        } else if(((u8)(object->next_seq-5)<2) && (object->anim_flags&2)) {
            vars->jump_delay=math_random_int_range(120,500);
            if(object->next_seq!=7) anim_start_blended(object,7,0,12);
        }
        object->anim_speed=1.0f;
        break;
    case 4:
        object->anim_speed=1.0f;
        if(vec_distance_xy(object->position,vars->aim.position)<=g_hound_chase_range) {
            moby_set_state(object,5,2);
            if(object->next_seq!=8) anim_start_blended(object,8,2,6);
            vars->delay=0.0f;
        } else if(fast_dec_word_timer((int *)&vars->look_delay)) {
            delay=math_random_float_range(0.2617994248867035f,0.523598849773407f);
            if(math_random_int_below(2)==0) delay=-delay;
            vars->delay=delay;
            vars->look_delay=math_random_int_range(45,60);
        }
        break;
    case 5:
        if(object->seq!=8) break;
        if(math_is_value_within_step(object,8.0f)) PlayMobySound(3,0,object);
        if(object->seq!=8) break;
        if(math_is_value_within_step(object,10.0f)) {
            coll_test_hit_at_bone(0.75f,vars->damage,1.0f,object,0,0x4000001,0,1,0);
            break;
        }
        if(object->seq!=8) break;
        if((object->anim_flags&2) && vec_distance_xy(object->position,vars->aim.position)>g_hound_chase_range) {
            moby_set_state(object,4,2);
            if(object->next_seq!=7) anim_start_blended(object,7,0,6);
        }
        break;
    case 7:
        movement.f[0]=FastCos(object->rot[2])*0.01666666753590107f*(vars->speed_bonus+vars->speed_bonus);
        movement.f[1]=FastSin(object->rot[2])*0.01666666753590107f*(vars->speed_bonus+vars->speed_bonus);
        movement.f[2]=0.0f;
        add_vectors(&position,object->position,&movement);
        if(vec_distance_xy(object->position,vars->hero_position)>6.0f) moby_set_state(object,4,2);
        break;
    case 3:
        delay=fast_arc_tan(vars->aim.position[0]-object->position[0],vars->aim.position[1]-object->position[1]);
        delay=FastAddRotations(delay,vars->delay);
        MobySpringTurn(object,delay,(float *)(&vars->turn_velocity),0.05f,0.3f,0.10471977293491364f);
        if(object->anim_flags&2) {
            moby_set_state(object,4,-1);
            if(object->next_seq!=7) anim_start_blended(object,7,0,15);
        }
        break;
    case 8:
        if(object_pull_toward_hero(object)) {
            SetDeathBits(object,0,3); DeleteMoby(object); return;
        }
        break;
    }
    if((unsigned)((u8)object->state-7)>1) barlow_enemy_update_movement(object);
    enemy_turn_toward_hero((u8 *)object);
    return;
}
