#include "names.h"
/* func_PAL_L04_00451F20, the PAL copy of func_L04_0044C598: the same C at 50 Hz. Timers and rates
 * are rescaled, and the three random waits go from x*60 to (x*300+2)/6 frames.
 */
/* Barlow moby state and movement update. The moby pool entries are 0x100
 * bytes; the array declaration preserves the measured small-data and absolute
 * references to its base. Integer and FP arguments to func_002A7CA0 retain their
 * order within each EE register bank.
 */
#include "common.h"
#include "structs/vector.h"
#include "structs/moby.h"

extern int g_barlow_state_flags[];
extern int g_current_map_index __attribute__((sda));
extern char *g_moby_l04_pool[] __attribute__((sda));
extern float g_hound_chase_range __attribute__((sda)), g_hound_move_speed __attribute__((sda));
extern void barlow_enemy_update_common_pal(char *);
extern void moby_set_state(void *,int,int);
extern void anim_start_blended_pal(void *,int,int,int);
extern void anim_start_immediate(char *,int,int);
extern int fast_dec_word_timer(int *);
extern int FastDecTimer(short *);
extern int math_random_int_below(int);
extern int math_random_int_range(int,int);
extern float math_random_float_range(float,float);
extern int FloatToInt(float);
extern unsigned int moby_dispatch_action_by_kind(void *,void *);
extern void SetDeathBits_pal(void *,int,int);
extern void part_queue_moby_for_glow(void *,int,int);
extern float ApproachValue(float *,float,float);
extern void moby_wander_around_home_point_pal(void *,void *,float,float);
extern float fast_arc_tan(float,float);
extern float FastAddRotations(float,float);
extern float MobySpringTurn(void *,float,float *,float,float,float);
extern float vec_distance_xy(void *,void *);
extern int math_is_value_within_step_pal(char *,float);
extern int PlayMobySound(int,int,char *);
extern int coll_test_hit_at_bone(float,float,float,void *,int,int,int,int,int);
extern float FastCos(float), FastSin(float);
extern void add_vectors(void *,void *,void *);
extern int object_pull_toward_hero_pal(char *);
extern void barlow_enemy_update_movement_pal(char *);
extern void enemy_turn_toward_hero(u8 *);
extern void DeleteMoby(void *);

/* Per-frame update for the Gadgetron Hound of Cuddly Death (moby class 4022): picks between idling, wandering, turning and attacking, falls back if it drops too low, and runs the shared enemy helpers (PAL: 50 Hz timings). */
void gadgetron_hound_update_pal(Moby *moby)
{
    char *vars;
    u8 *other;
    union { VecQuad q; float f[4]; } movement, position;
    unsigned int flags;
    int kind, choice, state;
    float delay;
    if (g_barlow_state_flags[0]) return;
    vars=moby->pvars;
    barlow_enemy_update_common_pal(moby);
    kind=(u8)moby->behavior;
    switch(kind) {
    case 0:
        if(*(int *)((u8 *)vars + 0x328)==-1 || *(int *)((u8 *)vars + 0x32c)==-1 || (other=(u8 *)g_moby_l04_pool[0]+*(int *)((u8 *)vars + 0x32c)*256)==moby ||
            !other || other[0x20]==254 || other[0x20]==253) {
            fast_dec_word_timer((int *)(vars+0x31c));
            if(*(int *)((u8 *)vars + 0x254)==1) {
                if(*(int *)((u8 *)vars + 0x328)!=-1) {
                    Moby *pool=(Moby *)g_moby_l04_pool[0];
                    moby->flags&=0xffbe;
                    moby->collision=*(int *)((u8 *)(char *)moby->pclass + 0x10);
                    if(pool[*(int *)((u8 *)vars + 0x328)].oclass==0x929) {
                        moby_set_state(moby,7,3); anim_start_immediate(moby,7,0);
                        moby->rot[2]=*(float *)((u8 *)(g_moby_l04_pool[0]+*(int *)((u8 *)vars + 0x328)*256) + 0xf8);
                        *(int *)((u8 *)vars + 0x328)=-1;
                        goto heightCheck;
                    }
                    *(int *)((u8 *)vars + 0x328)=-1;
                    moby_set_state(moby,4,2);
                    if(moby->next_seq!=7) anim_start_blended_pal(moby,7,0,12);
                } else {
                    if(math_random_int_below(9)==0) {
                        if(math_random_int_below(2)!=0) {
                            moby_set_state(moby,3,2);
                            if(moby->next_seq!=3) anim_start_blended_pal(moby,3,0,12);
                            if(math_random_int_below(2)==1 && moby->next_seq!=4) anim_start_blended_pal(moby,4,0,12);
                        } else {
                            moby_set_state(moby,4,2);
                            if(moby->next_seq!=7) anim_start_blended_pal(moby,7,0,12);
                        }
                    }
                }
                moby->flags&=0xffbe;
                moby->collision=*(int *)((u8 *)(char *)moby->pclass + 0x10);
            } else if(*(short *)((u8 *)vars + 0x306)!=0) {
                moby_set_state(moby,2,1);
                *(short *)((u8 *)vars + 0x306)=0;
                *(int *)((u8 *)vars + 0x2fc)=FloatToInt((math_random_float_range(*(float *)((u8 *)vars + 0x2f8)*0.8f,*(float *)((u8 *)vars + 0x2f8)*1.2f)*300.0f+2.0f)*0.16666667f);
                *(short *)((u8 *)vars + 0x300)=0;
            }
        }

        break;
    case 1:
        if(*(int *)((u8 *)vars + 0x254)==1) {
            moby_set_state(moby,4,2);
            if(moby->next_seq!=7) anim_start_blended_pal(moby,7,0,12);
        } else if(*(int *)((u8 *)vars + 0x2fc)==0) {
            moby_set_state(moby,1,0);
            if(moby->next_seq!=2) anim_start_blended_pal(moby,2,0,10);
        }

        break;
    case 2:
        if(*(int *)((u8 *)vars + 0x254)!=1 && math_random_int_below(19)==0) {
            moby_set_state(moby,2,1);
            *(int *)((u8 *)vars + 0x2fc)=FloatToInt((math_random_float_range(*(float *)((u8 *)vars + 0x2f8)*0.8f,*(float *)((u8 *)vars + 0x2f8)*1.2f)*300.0f+2.0f)*0.16666667f);
            *(short *)((u8 *)vars + 0x300)=0;
        }

        break;
    case 3:
        if(moby->state!=7) {
        flags=moby_dispatch_action_by_kind(moby,vars+0x60);
        if(flags&1) { *(short *)((u8 *)vars + 0x98)=0; SetDeathBits_pal(moby,0,3); part_queue_moby_for_glow(moby,0,0); return; }
        if(flags&2) {
            if(*(int *)((u8 *)vars + 0x254)==1) {
                moby_set_state(moby,4,2);
                if(moby->next_seq!=7) anim_start_blended_pal(moby,7,0,12);
            } else {
                moby_set_state(moby,2,1);
                *(int *)((u8 *)vars + 0x2fc)=FloatToInt((math_random_float_range(*(float *)((u8 *)vars + 0x2f8)*0.8f,*(float *)((u8 *)vars + 0x2f8)*1.2f)*300.0f+2.0f)*0.16666667f);
                *(short *)((u8 *)vars + 0x300)=math_random_int_range(100,583);
            }
        }

        }
        break;
    }
heightCheck:
    if(moby->position[2]-*(float *)((u8 *)vars + 0x2e8)>10.0f || moby->position[2]<10.0f) {
        *(short *)((u8 *)vars + 0x98)=0; qzero(moby->rot);
        SetDeathBits_pal(moby,0,3); DeleteMoby(moby); return;
    }
    if(moby->position[2]<75.0f && g_current_map_index==11) {
        *(short *)((u8 *)vars + 0x98)=0; qzero(moby->rot);
        SetDeathBits_pal(moby,0,3); DeleteMoby(moby); return;
    }
    state=(u8)moby->state;
    switch(state) {
    case 1:
        FastDecTimer((short *)(vars+0x300));
        if(moby->next_seq==0 && *(short *)((u8 *)vars + 0x300)) anim_start_blended_pal(moby,7,0,12);
        if (*(short *)((u8 *)vars + 0x300)>=18)
            ApproachValue((float *)(vars+0x124),g_hound_move_speed*0.020000001f,0.0028000001f);
        else
            ApproachValue((float *)(vars+0x124),0.0f,0.0028000001f);
        if(moby->next_seq==7) {
            moby->anim_speed=0.8f;
            if(*(short *)((u8 *)vars + 0x300)==0) {
                if(moby->next_seq!=math_random_int_below(3)) {
                    choice=math_random_int_below(3)+(0);
                    anim_start_blended_pal(moby,choice,0,10);
                }
            }
            moby_wander_around_home_point_pal(moby,vars+0x110,0.35f,0.25f);
        } else if(((u8)moby->next_seq<=2) && (moby->anim_flags&2)) {
            *(short *)((u8 *)vars + 0x300)=math_random_int_range(100,417);
            if(moby->next_seq!=7) anim_start_blended_pal(moby,7,0,10);
        }
        break;
    case 2:
        FastDecTimer((short *)(vars+0x300));
        if(moby->next_seq==0 && *(short *)((u8 *)vars + 0x300)) anim_start_blended_pal(moby,7,0,12);
        if (*(short *)((u8 *)vars + 0x300)>=18)
            ApproachValue((float *)(vars+0x124),g_hound_move_speed*0.020000001f,0.0028000001f);
        else
            ApproachValue((float *)(vars+0x124),0.0f,0.0028000001f);
        if(moby->next_seq==7) {
            moby->anim_speed=0.8f;
            if(*(short *)((u8 *)vars + 0x300)==0) {
                if(moby->next_seq!=math_random_int_below(2)+5) {
                    choice=math_random_int_below(2)+(5);
                    anim_start_blended_pal(moby,choice,0,10);
                }
            }
            moby_wander_around_home_point_pal(moby,vars+0x110,0.35f,0.25f);
        } else if(((u8)(moby->next_seq-5)<2) && (moby->anim_flags&2)) {
            *(short *)((u8 *)vars + 0x300)=math_random_int_range(100,417);
            if(moby->next_seq!=7) anim_start_blended_pal(moby,7,0,10);
        }
        moby->anim_speed=1.0f;
        break;
    case 4:
        moby->anim_speed=1.0f;
        if(vec_distance_xy(moby->position,vars+0x240)<=g_hound_chase_range) {
            moby_set_state(moby,5,2);
            if(moby->next_seq!=8) anim_start_blended_pal(moby,8,2,5);
            *(float *)((u8 *)vars + 0x314)=0.0f;
        } else if(fast_dec_word_timer((int *)(vars+0x318))) {
            delay=math_random_float_range(0.2617994248867035f,0.523598849773407f);
            if(math_random_int_below(2)==0) delay=-delay;
            *(float *)((u8 *)vars + 0x314)=delay;
            *(int *)((u8 *)vars + 0x318)=math_random_int_range(37,50);
        }
        break;
    case 5:
        if(moby->seq!=8) break;
        if(math_is_value_within_step_pal(moby,8.0f)) PlayMobySound(3,0,moby);
        if(moby->seq!=8) break;
        if(math_is_value_within_step_pal(moby,10.0f)) {
            coll_test_hit_at_bone(0.75f,*(float *)((u8 *)vars + 0x330),1.0f,moby,0,0x4000001,0,1,0);
            break;
        }
        if(moby->seq!=8) break;
        if((moby->anim_flags&2) && vec_distance_xy(moby->position,vars+0x240)>g_hound_chase_range) {
            moby_set_state(moby,4,2);
            if(moby->next_seq!=7) anim_start_blended_pal(moby,7,0,5);
        }
        break;
    case 7:
        movement.f[0]=FastCos(moby->rot[2])*0.020000001f*(*(float *)((u8 *)vars + 0x30c)+*(float *)((u8 *)vars + 0x30c));
        movement.f[1]=FastSin(moby->rot[2])*0.020000001f*(*(float *)((u8 *)vars + 0x30c)+*(float *)((u8 *)vars + 0x30c));
        movement.f[2]=0.0f;
        add_vectors(&position,moby->position,&movement);
        if(vec_distance_xy(moby->position,vars+0x2e0)>6.0f) moby_set_state(moby,4,2);
        break;
    case 3:
        delay=fast_arc_tan(*(float *)((u8 *)vars + 0x240)-moby->position[0],*(float *)((u8 *)vars + 0x244)-moby->position[1]);
        delay=FastAddRotations(delay,*(float *)((u8 *)vars + 0x314));
        MobySpringTurn(moby,delay,(float *)(vars+0x310),0.05f,0.3f,0.12566373f);
        if(moby->anim_flags&2) {
            moby_set_state(moby,4,-1);
            if(moby->next_seq!=7) anim_start_blended_pal(moby,7,0,12);
        }
        break;
    case 8:
        if(object_pull_toward_hero_pal(moby)) {
            SetDeathBits_pal(moby,0,3); DeleteMoby(moby); return;
        }
        break;
    }
    if((unsigned)((u8)moby->state-7)>1) barlow_enemy_update_movement_pal(moby);
    enemy_turn_toward_hero((u8 *)moby);
    return;
}
