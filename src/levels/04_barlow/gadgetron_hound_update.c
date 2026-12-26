/* Barlow object state and movement update. The object pool entries are 0x100
 * bytes; the array declaration preserves the measured small-data and absolute
 * references to its base. Integer and FP arguments to func_002A7CA0 retain their
 * order within each EE register bank.
 */
#include "common.h"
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
    char *vars;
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
        if(*(int *)((u8 *)vars + 0x328)==-1 || *(int *)((u8 *)vars + 0x32c)==-1 || (other=(u8 *)g_moby_l04_pool[0]+*(int *)((u8 *)vars + 0x32c)*256)==object ||
            !other || other[0x20]==254 || other[0x20]==253) {
            fast_dec_word_timer((int *)(vars+0x31c));
            if(*(int *)((u8 *)vars + 0x254)==1) {
                if(*(int *)((u8 *)vars + 0x328)!=-1) {
                    Moby *pool=(Moby *)g_moby_l04_pool[0];
                    object->flags&=0xffbe;
                    object->collision=*(int *)((u8 *)(char *)object->pclass + 0x10);
                    if(pool[*(int *)((u8 *)vars + 0x328)].oclass==0x929 /* moby class 2345 */) {
                        moby_set_state(object,7,3); anim_start_immediate(object,7,0);
                        object->rot[2]=*(float *)((u8 *)(g_moby_l04_pool[0]+*(int *)((u8 *)vars + 0x328)*256) + 0xf8);
                        *(int *)((u8 *)vars + 0x328)=-1;
                        goto heightCheck;
                    }
                    *(int *)((u8 *)vars + 0x328)=-1;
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
                object->collision=*(int *)((u8 *)(char *)object->pclass + 0x10);
            } else if(*(short *)((u8 *)vars + 0x306)!=0) {
                moby_set_state(object,2,1);
                *(short *)((u8 *)vars + 0x306)=0;
                *(int *)((u8 *)vars + 0x2fc)=FloatToInt(math_random_float_range(*(float *)((u8 *)vars + 0x2f8)*0.8f,*(float *)((u8 *)vars + 0x2f8)*1.2f)*60.0f);
                *(short *)((u8 *)vars + 0x300)=0;
            }
        }

        break;
    case 1:
        if(*(int *)((u8 *)vars + 0x254)==1) {
            moby_set_state(object,4,2);
            if(object->next_seq!=7) anim_start_blended(object,7,0,14);
        } else if(*(int *)((u8 *)vars + 0x2fc)==0) {
            moby_set_state(object,1,0);
            if(object->next_seq!=2) anim_start_blended(object,2,0,12);
        }

        break;
    case 2:
        if(*(int *)((u8 *)vars + 0x254)!=1 && math_random_int_below(19)==0) {
            moby_set_state(object,2,1);
            *(int *)((u8 *)vars + 0x2fc)=FloatToInt(math_random_float_range(*(float *)((u8 *)vars + 0x2f8)*0.8f,*(float *)((u8 *)vars + 0x2f8)*1.2f)*60.0f);
            *(short *)((u8 *)vars + 0x300)=0;
        }

        break;
    case 3:
        if(object->state!=7) {
        flags=moby_dispatch_action_by_kind(object,vars+0x60);
        if(flags&1) { *(short *)((u8 *)vars + 0x98)=0; SetDeathBits(object,0,3); part_queue_moby_for_glow(object,0,0); return; }
        if(flags&2) {
            if(*(int *)((u8 *)vars + 0x254)==1) {
                moby_set_state(object,4,2);
                if(object->next_seq!=7) anim_start_blended(object,7,0,14);
            } else {
                moby_set_state(object,2,1);
                *(int *)((u8 *)vars + 0x2fc)=FloatToInt(math_random_float_range(*(float *)((u8 *)vars + 0x2f8)*0.8f,*(float *)((u8 *)vars + 0x2f8)*1.2f)*60.0f);
                *(short *)((u8 *)vars + 0x300)=math_random_int_range(120,700);
            }
        }

        }
        break;
    }
heightCheck:
    if(object->position[2]-*(float *)((u8 *)vars + 0x2e8)>10.0f || object->position[2]<10.0f) {
        *(short *)((u8 *)vars + 0x98)=0; qzero(object->rot);
        SetDeathBits(object,0,3); DeleteMoby(object); return;
    }
    if(object->position[2]<75.0f && g_current_map_index==11) {
        *(short *)((u8 *)vars + 0x98)=0; qzero(object->rot);
        SetDeathBits(object,0,3); DeleteMoby(object); return;
    }
    state=(u8)object->state;
    switch(state) {
    case 1:
        FastDecTimer((short *)(vars+0x300));
        if(object->next_seq==0 && *(short *)((u8 *)vars + 0x300)) anim_start_blended(object,7,0,14);
        if (*(short *)((u8 *)vars + 0x300)>=21)
            ApproachValue((float *)(vars+0x124),g_hound_move_speed*0.01666666753590107f,0.0019444444915279746f);
        else
            ApproachValue((float *)(vars+0x124),0.0f,0.0019444444915279746f);
        if(object->next_seq==7) {
            object->anim_speed=0.8f;
            if(*(short *)((u8 *)vars + 0x300)==0) {
                if(object->next_seq!=math_random_int_below(3)) {
                    choice=math_random_int_below(3)+(0);
                    anim_start_blended(object,choice,0,12);
                }
            }
            moby_wander_around_home_point(object,vars+0x110,0.35f,0.25f);
        } else if(((u8)object->next_seq<=2) && (object->anim_flags&2)) {
            *(short *)((u8 *)vars + 0x300)=math_random_int_range(120,500);
            if(object->next_seq!=7) anim_start_blended(object,7,0,12);
        }
        break;
    case 2:
        FastDecTimer((short *)(vars+0x300));
        if(object->next_seq==0 && *(short *)((u8 *)vars + 0x300)) anim_start_blended(object,7,0,14);
        if (*(short *)((u8 *)vars + 0x300)>=21)
            ApproachValue((float *)(vars+0x124),g_hound_move_speed*0.01666666753590107f,0.0019444444915279746f);
        else
            ApproachValue((float *)(vars+0x124),0.0f,0.0019444444915279746f);
        if(object->next_seq==7) {
            object->anim_speed=0.8f;
            if(*(short *)((u8 *)vars + 0x300)==0) {
                if(object->next_seq!=math_random_int_below(2)+5) {
                    choice=math_random_int_below(2)+(5);
                    anim_start_blended(object,choice,0,12);
                }
            }
            moby_wander_around_home_point(object,vars+0x110,0.35f,0.25f);
        } else if(((u8)(object->next_seq-5)<2) && (object->anim_flags&2)) {
            *(short *)((u8 *)vars + 0x300)=math_random_int_range(120,500);
            if(object->next_seq!=7) anim_start_blended(object,7,0,12);
        }
        object->anim_speed=1.0f;
        break;
    case 4:
        object->anim_speed=1.0f;
        if(vec_distance_xy(object->position,vars+0x240)<=g_hound_chase_range) {
            moby_set_state(object,5,2);
            if(object->next_seq!=8) anim_start_blended(object,8,2,6);
            *(float *)((u8 *)vars + 0x314)=0.0f;
        } else if(fast_dec_word_timer((int *)(vars+0x318))) {
            delay=math_random_float_range(0.2617994248867035f,0.523598849773407f);
            if(math_random_int_below(2)==0) delay=-delay;
            *(float *)((u8 *)vars + 0x314)=delay;
            *(int *)((u8 *)vars + 0x318)=math_random_int_range(45,60);
        }
        break;
    case 5:
        if(object->seq!=8) break;
        if(math_is_value_within_step(object,8.0f)) PlayMobySound(3,0,object);
        if(object->seq!=8) break;
        if(math_is_value_within_step(object,10.0f)) {
            coll_test_hit_at_bone(0.75f,*(float *)((u8 *)vars + 0x330),1.0f,object,0,0x4000001,0,1,0);
            break;
        }
        if(object->seq!=8) break;
        if((object->anim_flags&2) && vec_distance_xy(object->position,vars+0x240)>g_hound_chase_range) {
            moby_set_state(object,4,2);
            if(object->next_seq!=7) anim_start_blended(object,7,0,6);
        }
        break;
    case 7:
        movement.f[0]=FastCos(object->rot[2])*0.01666666753590107f*(*(float *)((u8 *)vars + 0x30c)+*(float *)((u8 *)vars + 0x30c));
        movement.f[1]=FastSin(object->rot[2])*0.01666666753590107f*(*(float *)((u8 *)vars + 0x30c)+*(float *)((u8 *)vars + 0x30c));
        movement.f[2]=0.0f;
        add_vectors(&position,object->position,&movement);
        if(vec_distance_xy(object->position,vars+0x2e0)>6.0f) moby_set_state(object,4,2);
        break;
    case 3:
        delay=fast_arc_tan(*(float *)((u8 *)vars + 0x240)-object->position[0],*(float *)((u8 *)vars + 0x244)-object->position[1]);
        delay=FastAddRotations(delay,*(float *)((u8 *)vars + 0x314));
        MobySpringTurn(object,delay,(float *)(vars+0x310),0.05f,0.3f,0.10471977293491364f);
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
