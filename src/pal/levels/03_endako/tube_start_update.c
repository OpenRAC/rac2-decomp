#include "names.h"
/* func_PAL_L03_003CF460, the PAL copy of func_L03_003CB398: the same C, where the 60 Hz timers
   and rates become their 50 Hz values (0x27A9 becomes 0x12FB), and the particle life is scaled
   by 5/6. -g gives the division its line label, which is what keeps retail's two nops. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern void get_moby_color(void *, int *, int *, int *);
extern void moby_set_state(void *, int, int);
extern float vec_distance_xy(void *, void *);
extern int TryClaimNotice(int, int, int);
extern int hero_is_allowed_for_mode(int);
extern int PlayMobySound(int, int, void *);
extern float FastAddRotations(float, float);
extern void hero_start_target_state(void *, int, float);
extern int coll_sweep_from_object(void *, void *, int, int, int, int, float, float, float);
extern int flag_is_third_pending_set(void *);
extern int hero_get_target_state_kind(void);
extern s32 hero_l03_set_move_state(int, int);
extern void FastVecSub(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern void hero_start_loader_state(int);
extern int flag_set_first_pending(void *);
extern float ApproachValue(void *, float, float);
extern float FastSin(float);
extern float FastCos(float);
extern float coll_probe_ground_height_below(void *, int, float);
extern void hero_reset_position_and_direction(void *, void *, int, int);
extern void cam_reset_entry(int);
extern void vec_scale_to_length(void *, void *, float);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern int FastTweenColor(int, int, float);
extern void set_moby_color(void *, int, int, int);
extern int math_random_int_below(int);
extern float math_random_angle(void);
extern float math_random_float_range(float, float);
extern int math_random_int_range(int, int);
extern void vec_clear_128(void *);
extern float IntToFloat(int);
extern void FastVecAdd(void *, void *, void *);
extern void *part_spawn_hero_relative(void *, void *, int, float, unsigned char, unsigned char, int);
extern void gfx_add_draw_callback_first(void (*)(void *), void *);
extern void tube_start_draw_effect(void *);
extern unsigned char g_tube_start_flags[];
extern int g_pad_held_flags[];
extern char *g_linked_effect_records MACRO_ADDR;
extern float g_tube_start_spin_rate __attribute__((sda));
extern float g_tube_start_alpha_min __attribute__((sda));
extern float g_tube_start_alpha_max;
/* One 8-byte colour pair: retail loads the first word through $gp and the second as a bare
   symbol plus offset, which the compiler treats as a two-instruction load. */
extern int g_tube_start_color_pair[2];
extern int D_L03_001B03F0_0 SDATA(D_L03_001B03F0);
extern int g_tube_start_tint_color __attribute__((sda));
extern float g_tube_start_rate __attribute__((sda));
extern float g_tube_start_step __attribute__((sda));
extern float g_tube_start_scale_threshold __attribute__((sda));


/* Tube start update: sets up the entry, lets Ratchet use it, shrinks him into the tube and out the
   other end, and spawns sparkle particles while it is idle (PAL: 50 Hz timings). */
void tube_start_update_pal(Moby *actor)
{
    float pos[4], rot[4];
    int r,g,b;
    char *state = actor->pvars;
    int i, countdown, color, life, random, tint, tint_b, tint_g;
    float one;
    int packed_green, packed_blue;
    unsigned int timer, old_timer;
    unsigned char life_byte;
    float angle, scale, alpha, speed, step, rate, life_float;
    char *p, *q, *scale_ptr, *velocity_ptr;
    switch (actor->state) {
    case 0:
        get_moby_color(actor,&r,&g,&b);
        packed_green = (g << 8) | 0x80000000;
        packed_blue = (b << 16) | packed_green;
        *(int *)(state + 0x20) = packed_blue | r;
        if (*(int *)(state + 8) && !g_tube_start_flags[0]) {
            actor->collision=0;
            actor->flags=(actor->flags|0x41)&0xEFFF;
            moby_set_state(actor,5,-1);
            actor->update_dist=255;
        } else moby_set_state(actor,1,-1);
        break;
    case 1:
        if (g_hero.ground_moby==actor && g_hero.grounded_frames
            && vec_distance_xy(actor->position,(&g_hero.motion))<2.0f) {
            TryClaimNotice(8,0x12FB,1);
            if (hero_is_allowed_for_mode(8) && (g_pad_held_flags[0]&0x10)) {
                PlayMobySound(0,0,actor);
                angle=FastAddRotations(actor->rot[2],1.57079637f);
                hero_start_target_state(actor->position,0,angle);
                coll_sweep_from_object(actor,actor->position,0x10000,0,1,0,2.5f,100.0f,1.0f);
                moby_set_state(actor,2,-1);
            }
        } else if (flag_is_third_pending_set(actor)) {
            moby_set_state(actor,5,-1);
            actor->collision=0;
            actor->flags=(actor->flags|0x41)&0xEFFF;
        }
        break;
    case 2:
        g_hero.item_select_blocked=1;
        if (hero_get_target_state_kind()==2) {
            moby_set_state(actor,3,-1);
            hero_l03_set_move_state(HERO_STATE_STAND_STILL,1);
        } else {
            timer = actor->state_time;
            old_timer = timer++;
            actor->state_time = timer;
            if (old_timer < 0x97) break;
            FastVecSub(pos,(&g_hero.motion),actor->position);
            if (FastVecDot(pos,(g_hero.motion.velocity))<0.0f) qzero((g_hero.motion.velocity));
            if (actor->state_time>=0x12D) {
                moby_set_state(actor,1,-1);
                hero_start_loader_state(0);
            }
        }
        break;
    case 3:
        if (flag_set_first_pending(actor)) { *(int *)(state + 0x1C)=0; actor->update_dist=255; }
        (actor->state_time)++;
        g_hero.item_select_blocked=1;
        ApproachValue(state+0x1C,1.57079649f,0.12566373f);
        g_hero.scale_sequence_step=1;
        *(float *)((char *)&g_hero + 0x2020)=*(float *)((char *)&g_hero + 0x2024)=1.0f-FastSin(*(float *)(state + 0x1C));
        *(float *)((char *)&g_hero + 0x2028)=2.0f-FastCos(*(float *)(state + 0x1C));
        if (actor->state_time==0x28) {
            qcopy(pos,g_linked_effect_records+*(int *)(state + 0)*128+0x30);
            pos[2]=coll_probe_ground_height_below(pos,0,0.5f);
            qcopy(rot,g_linked_effect_records+*(int *)(state + 0)*128+0x70);
            hero_reset_position_and_direction(pos,rot,0,1);
            if (*(int *)(state + 0x10)!=-1) cam_reset_entry(*(int *)(state + 0x10));
            moby_set_state(actor,4,-1);
        }
        break;
    case 4:
        if (flag_set_first_pending(actor) && *(int *)(state + 0xC)) g_tube_start_flags[0]=1;
        ApproachValue(state+0x1C,0.0f,0.12566373f);
        g_hero.scale_sequence_step=1;
        *(float *)((char *)&g_hero + 0x2020)=*(float *)((char *)&g_hero + 0x2024)=1.0f-FastSin(*(float *)(state + 0x1C));
        *(float *)((char *)&g_hero + 0x2028)=2.0f-FastCos(*(float *)(state + 0x1C));
        g_hero.item_select_blocked=1;
        if (*(float *)(state + 0x1C)<=0.0f) {
            actor->update_dist=*(unsigned char *)&actor->draw_dist;
            g_hero.item_select_blocked=0;
            moby_set_state(actor,1,-1);
        }
        break;
    case 5:
        if ((!*(int *)(state + 8) && !flag_is_third_pending_set(actor)) || (*(int *)(state + 8) && g_tube_start_flags[0])) {
            moby_set_state(actor,6,-1);
            actor->flags|=0x100;
            p=((char *)actor->rot_rows); q=state+0x34;
            for (countdown=2;countdown>=0;countdown--) {
                *(float *)(q + 0)=0.02f;
                *(int *)(state + 0x18)=0;
                vec_scale_to_length(p,p,*(float *)(q + 0)); p+=0x10; q+=4;
            }
            actor->flags=(actor->flags&0xFFBE)|0x1000;
            actor->collision=*(int *)((char *)actor->pclass + 0x10);
        }
        break;
    case 6:
        step=g_tube_start_step*0.00040000002f;
        rate=g_tube_start_rate*0.020000001f;
        if (flag_set_first_pending(actor)) PlayMobySound(1,0,actor);
        q=state+0x34;
        one=1.0f;
        i=0; p=((char *)actor->rot_rows); velocity_ptr=state+0x24; scale_ptr=q;
        for (;i<3;i++,p+=16,velocity_ptr+=4,scale_ptr+=4,q+=4) {
            if (*(float *)(q + 0)<one && (!i || *(float *)(q + (-4))>g_tube_start_scale_threshold)) {
                math_step_value_toward_target(scale_ptr,velocity_ptr,1.0f,step,step,rate);
                if (*(float *)(q + 0)>one) *(float *)(q + 0)=one;
                vec_scale_to_length(p,p,*(float *)(q + 0));
            }
        }
        if (*(float *)(state + 0x34)>=1.0f && *(float *)(state + 0x38)>=1.0f && *(float *)(state + 0x3C)>=1.0f) moby_set_state(actor,1,-1);
        tint=FastTweenColor(g_tube_start_tint_color,*(int *)(state + 0x20),*(float *)(state + 0x3C));
        tint_b=(tint>>16)&255;
        tint_g=(tint>>8)&255;
        set_moby_color(actor,tint&255,tint_g,tint_b);
        break;
    }
    if (actor->state<5) {
        *(float *)(state + 0x30)=FastAddRotations(*(float *)(state + 0x30),g_tube_start_spin_rate*0.0003490659f);
        if (*(float *)(state + 0x18)<1.0f) ApproachValue(state+0x18,1.0f,0.040000003f);
        if (math_random_int_below(2)) {
            angle=math_random_angle();
            pos[0]=FastCos(angle)*0.85f;
            pos[1]=FastSin(angle)*0.85f;
            pos[2]=0;
            FastVecAdd(pos,pos,actor->position);
            pos[2]+=0.1f;
            alpha=math_random_float_range(g_tube_start_alpha_min,g_tube_start_alpha_max);
            scale=math_random_float_range(0,1);
            color=FastTweenColor(D_L03_001B03F0_0,g_tube_start_color_pair[1],scale);
            speed=math_random_float_range(2,3);
            life=math_random_int_range(60,180);
            life = (life * 5 + 2) / 6;
            vec_clear_128(rot);
            life_float=IntToFloat(life);
            life_byte = life;
            rot[2]=speed/life_float;
            random=math_random_int_below(255);
            part_spawn_hero_relative(pos,rot,color,alpha,life_byte,random&255,0);
        }
        gfx_add_draw_callback_first(tube_start_draw_effect,actor);
    }
}
