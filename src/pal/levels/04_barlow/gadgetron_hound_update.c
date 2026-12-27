#include "common.h"
#include "structs/level_chunks.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/particles.h"
#include "game/audio.h"
#include "game/gameplay.h"
/* gadgetron_hound_update_pal, the PAL copy of gadgetron_hound_update: the same C at 50 Hz. Timers and rates
 * are rescaled, and the three random waits go from x*60 to (x*300+2)/6 frames.
 */
/* Barlow moby state and movement update. The moby pool entries are 0x100
 * bytes; the array declaration preserves the measured small-data and absolute
 * references to its base. Integer and FP arguments to MobySpringTurn retain their
 * order within each EE register bank.
 */
#include "moby_classes.h"
#include "enums/level.h"
#include "pvars/gadgetron_hound.h"
#include "structs/vector.h"
#include "structs/moby.h"

extern LevelChunks g_level_chunks_l04;
extern int g_current_map_index __attribute__((sda));
extern Moby *g_moby_pool_start_l04[] __attribute__((sda));
extern float g_hound_chase_range __attribute__((sda)), g_hound_move_speed __attribute__((sda));
extern void barlow_enemy_update_common_pal(char *);
extern void anim_start_blended_pal(void *,int,int,int);
extern void SetDeathBits_pal(void *,int,int);
extern void moby_wander_around_home_point_pal(void *,void *,float,float);
extern float MobySpringTurn(void *,float,float *,float,float,float);
extern int moby_anim_passes_pal(char *,float);
extern int coll_test_hit_at_bone(float,float,float,void *,int,int,int,int,int);
extern int object_pull_toward_hero_pal(char *);
extern void barlow_enemy_update_movement_pal(char *);
extern void enemy_turn_toward_hero(u8 *);

/* Per-frame update for the Gadgetron Hound of Cuddly Death (moby class 4022): picks between idling, wandering, turning and attacking, falls back if it drops too low, and runs the shared enemy helpers (PAL: 50 Hz timings). */
void gadgetron_hound_update_pal(Moby *object)
{
    GadgetronHoundVars *vars;
    Moby *other;
    union { VecQuad q; float f[4]; } movement, position;
    unsigned int flags;
    int kind, choice, state;
    float delay;
    if (g_level_chunks_l04.current) return;
    vars=object->pvars;
    barlow_enemy_update_common_pal(object);
    kind=(u8)object->behavior;
    switch(kind) {
    case 0:
        if(vars->linked_moby==-1 || vars->linked_moby_2==-1 || (other=&g_moby_pool_start_l04[0][vars->linked_moby_2])==object ||
            !other || other->state==254 || other->state==253) {
            fast_dec_word_timer((int *)(&vars->timer_31C));
            if(vars->aim.found==1) {
                if(vars->linked_moby!=-1) {
                    Moby *pool=(Moby *)g_moby_pool_start_l04[0];
                    object->flags&=~(MOBY_HIDDEN | MOBY_NO_ANIM);
                    object->collision=object->pclass->collision;
                    if(pool[vars->linked_moby].oclass==MOBY_CLASS_FALLING_OBJECT) {
                        moby_set_state(object,HOUND_RIDES,3); anim_start_immediate(object,7,0);
                        object->rot[2]=g_moby_pool_start_l04[0][vars->linked_moby].rot[2];
                        vars->linked_moby=-1;
                        break;
                    }
                    vars->linked_moby=-1;
                    moby_set_state(object,HOUND_CIRCLES,2);
                    if(object->next_seq!=7) anim_start_blended_pal(object,7,0,12);
                } else {
                    if(math_random_int_below(9)==0) {
                        if(math_random_int_below(2)!=0) {
                            moby_set_state(object,HOUND_IS_THROWN,2);
                            if(object->next_seq!=3) anim_start_blended_pal(object,3,0,12);
                            if(math_random_int_below(2)==1 && object->next_seq!=4) anim_start_blended_pal(object,4,0,12);
                        } else {
                            moby_set_state(object,HOUND_CIRCLES,2);
                            if(object->next_seq!=7) anim_start_blended_pal(object,7,0,12);
                        }
                    }
                }
                object->flags&=~(MOBY_HIDDEN | MOBY_NO_ANIM);
                object->collision=object->pclass->collision;
            } else if(vars->was_hit!=0) {
                moby_set_state(object,HOUND_ROAMS_ALERT,1);
                vars->was_hit=0;
                vars->bark_delay=FloatToInt((math_random_float_range(vars->bark_period*0.8f,vars->bark_period*1.2f)*300.0f+2.0f)*0.16666667f);
                vars->jump_delay=0;
            }
        }

        break;
    case 1:
        if(vars->aim.found==1) {
            moby_set_state(object,HOUND_CIRCLES,2);
            if(object->next_seq!=7) anim_start_blended_pal(object,7,0,12);
        } else if(vars->bark_delay==0) {
            moby_set_state(object,HOUND_ROAMS,0);
            if(object->next_seq!=2) anim_start_blended_pal(object,2,0,10);
        }

        break;
    case 2:
        if(vars->aim.found!=1 && math_random_int_below(19)==0) {
            moby_set_state(object,HOUND_ROAMS_ALERT,1);
            vars->bark_delay=FloatToInt((math_random_float_range(vars->bark_period*0.8f,vars->bark_period*1.2f)*300.0f+2.0f)*0.16666667f);
            vars->jump_delay=0;
        }

        break;
    case 3:
        if(object->state!=HOUND_RIDES) {
        flags=moby_update_hit_reaction(object,&vars->reaction.fade.timer);
        if(flags&1) { vars->reaction.flags=0; SetDeathBits_pal(object,0,3); part_queue_moby_for_glow(object,0,0); return; }
        if(flags&2) {
            if(vars->aim.found==1) {
                moby_set_state(object,HOUND_CIRCLES,2);
                if(object->next_seq!=7) anim_start_blended_pal(object,7,0,12);
            } else {
                moby_set_state(object,HOUND_ROAMS_ALERT,1);
                vars->bark_delay=FloatToInt((math_random_float_range(vars->bark_period*0.8f,vars->bark_period*1.2f)*300.0f+2.0f)*0.16666667f);
                vars->jump_delay=math_random_int_range(100,583);
            }
        }

        }
        break;
    }
    if(object->position[2]-vars->hero_position[2]>10.0f || object->position[2]<10.0f) {
        vars->reaction.flags=0; qzero(object->rot);
        SetDeathBits_pal(object,0,3); DeleteMoby(object); return;
    }
    if(object->position[2]<75.0f && g_current_map_index==LEVEL_JOBA) {
        vars->reaction.flags=0; qzero(object->rot);
        SetDeathBits_pal(object,0,3); DeleteMoby(object); return;
    }
    state=(u8)object->state;
    switch(state) {
    case 1:
        FastDecTimer((short *)&vars->jump_delay);
        if(object->next_seq==0 && vars->jump_delay) anim_start_blended_pal(object,7,0,12);
        if (vars->jump_delay>=18)
            ApproachValue((float *)(&vars->wander.speed),g_hound_move_speed*PAL_SPEED(PER_SEC(1)),PAL_ACCEL(PER_SEC_SQ(7)));
        else
            ApproachValue((float *)(&vars->wander.speed),0.0f,PAL_ACCEL(PER_SEC_SQ(7)));
        if(object->next_seq==7) {
            object->anim_speed=0.8f;
            if(vars->jump_delay==0) {
                if(object->next_seq!=math_random_int_below(3)) {
                    choice=math_random_int_below(3)+(0);
                    anim_start_blended_pal(object,choice,0,10);
                }
            }
            moby_wander_around_home_point_pal(object,&vars->wander,0.35f,0.25f);
        } else if(((u8)object->next_seq<=2) && (object->anim_flags&2)) {
            vars->jump_delay=math_random_int_range(100,417);
            if(object->next_seq!=7) anim_start_blended_pal(object,7,0,10);
        }
        break;
    case 2:
        FastDecTimer((short *)&vars->jump_delay);
        if(object->next_seq==0 && vars->jump_delay) anim_start_blended_pal(object,7,0,12);
        if (vars->jump_delay>=18)
            ApproachValue((float *)(&vars->wander.speed),g_hound_move_speed*PAL_SPEED(PER_SEC(1)),PAL_ACCEL(PER_SEC_SQ(7)));
        else
            ApproachValue((float *)(&vars->wander.speed),0.0f,PAL_ACCEL(PER_SEC_SQ(7)));
        if(object->next_seq==7) {
            object->anim_speed=0.8f;
            if(vars->jump_delay==0) {
                if(object->next_seq!=math_random_int_below(2)+5) {
                    choice=math_random_int_below(2)+(5);
                    anim_start_blended_pal(object,choice,0,10);
                }
            }
            moby_wander_around_home_point_pal(object,&vars->wander,0.35f,0.25f);
        } else if(((u8)(object->next_seq-5)<2) && (object->anim_flags&2)) {
            vars->jump_delay=math_random_int_range(100,417);
            if(object->next_seq!=7) anim_start_blended_pal(object,7,0,10);
        }
        object->anim_speed=1.0f;
        break;
    case 4:
        object->anim_speed=1.0f;
        if(vec_distance_xy(object->position,vars->aim.position)<=g_hound_chase_range) {
            moby_set_state(object,HOUND_JUMPS_AT_PLAYER,2);
            if(object->next_seq!=8) anim_start_blended_pal(object,8,2,5);
            vars->delay=0.0f;
        } else if(fast_dec_word_timer((int *)&vars->look_delay)) {
            delay=math_random_float_range(DEG_PER_SEC(900),DEG(30));
            if(math_random_int_below(2)==0) delay=-delay;
            vars->delay=delay;
            vars->look_delay=math_random_int_range(37,50);
        }
        break;
    case 5:
        if(object->seq!=8) break;
        if(moby_anim_passes_pal(object,8.0f)) PlayMobySound(3,0,object);
        if(object->seq!=8) break;
        if(moby_anim_passes_pal(object,10.0f)) {
            coll_test_hit_at_bone(0.75f,vars->damage,1.0f,object,0,0x4000001,0,1,0);
            break;
        }
        if(object->seq!=8) break;
        if((object->anim_flags&2) && vec_distance_xy(object->position,vars->aim.position)>g_hound_chase_range) {
            moby_set_state(object,HOUND_CIRCLES,2);
            if(object->next_seq!=7) anim_start_blended_pal(object,7,0,5);
        }
        break;
    case 7:
        movement.f[0]=FastCos(object->rot[2])*PAL_SPEED(PER_SEC(1))*(vars->speed_bonus+vars->speed_bonus);
        movement.f[1]=FastSin(object->rot[2])*PAL_SPEED(PER_SEC(1))*(vars->speed_bonus+vars->speed_bonus);
        movement.f[2]=0.0f;
        add_vectors(&position,object->position,&movement);
        if(vec_distance_xy(object->position,vars->hero_position)>6.0f) moby_set_state(object,HOUND_CIRCLES,2);
        break;
    case 3:
        delay=fast_arc_tan(vars->aim.position[0]-object->position[0],vars->aim.position[1]-object->position[1]);
        delay=FastAddRotations(delay,vars->delay);
        MobySpringTurn(object,delay,(float *)(&vars->turn_velocity),0.05f,0.3f,PAL_SPEED(PER_SEC(DEG(360))));
        if(object->anim_flags&2) {
            moby_set_state(object,HOUND_CIRCLES,-1);
            if(object->next_seq!=7) anim_start_blended_pal(object,7,0,12);
        }
        break;
    case 8:
        if(object_pull_toward_hero_pal(object)) {
            SetDeathBits_pal(object,0,3); DeleteMoby(object); return;
        }
        break;
    }
    if((unsigned)((u8)object->state-7)>1) barlow_enemy_update_movement_pal(object);
    enemy_turn_toward_hero((u8 *)object);
    return;
}
