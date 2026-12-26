#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TubeVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0xC];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
} TubeVars;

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


/* Per-frame update of moby class 2437 (Tube Start): lets the player step in, shoots them along the tube and lights up its glow while it is active. */
void tube_start_update(Moby *actor)
{
    float pos[4], rot[4];
    int red,green,blue;
    TubeVars *state = actor->pvars;
    int i, countdown, color, life, random, tint, tintB, tintG;
    float one;
    int packedGreen, packedBlue;
    unsigned int timer, oldTimer;
    unsigned char lifeByte;
    float angle, scale, alpha, speed, step, rate;
    char *basis_row, *scale_factor, *scalePtr, *velocityPtr;
    switch (actor->state) {
    case 0:
        get_moby_color(actor,&red,&green,&blue);
        packedGreen = (green << 8) | 0x80000000;
        packedBlue = (blue << 16) | packedGreen;
        state->unk_20 = packedBlue | red;
        if (state->unk_08 && !g_tube_start_flags[0]) {
            actor->collision=0;
            actor->flags=(actor->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;
            moby_set_state(actor,5,-1);
            actor->update_dist=255;
        } else moby_set_state(actor,1,-1);
        break;
    case 1:
        if (g_hero.ground_moby==actor && g_hero.grounded_frames
            && vec_distance_xy(actor->position,(&g_hero.motion))<2.0f) {
            TryClaimNotice(8,0x27A9,1);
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
            actor->flags=(actor->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;
        }
        break;
    case 2:
        g_hero.item_select_blocked=1;
        if (hero_get_target_state_kind()==2) {
            moby_set_state(actor,3,-1);
            hero_l03_set_move_state(HERO_STATE_STAND_STILL,1);
        } else {
            timer = actor->state_time;
            oldTimer = timer++;
            actor->state_time = timer;
            if (oldTimer < 0xB5) break;
            FastVecSub(pos,(&g_hero.motion),actor->position);
            if (FastVecDot(pos,(g_hero.motion.velocity))<0.0f) qzero((g_hero.motion.velocity));
            if (actor->state_time>=0x169) {
                moby_set_state(actor,1,-1);
                hero_start_loader_state(0);
            }
        }
        break;
    case 3:
        if (flag_set_first_pending(actor)) { state->unk_1C=0; actor->update_dist=255; }
        actor->state_time++;
        g_hero.item_select_blocked=1;
        ApproachValue(&state->unk_1C,1.57079649f,0.104719773f);
        g_hero.scale_sequence_step=1;
        *(float *)((char *)&g_hero + 0x2020)=*(float *)((char *)&g_hero + 0x2024)=1.0f-FastSin(state->unk_1C);
        *(float *)((char *)&g_hero + 0x2028)=2.0f-FastCos(state->unk_1C);
        if (actor->state_time==0x30) {
            qcopy(pos,g_linked_effect_records+state->unk_00*128+0x30);
            pos[2]=coll_probe_ground_height_below(pos,0,0.5f);
            qcopy(rot,g_linked_effect_records+state->unk_00*128+0x70);
            hero_reset_position_and_direction(pos,rot,0,1);
            if (state->unk_10!=-1) cam_reset_entry(state->unk_10);
            moby_set_state(actor,4,-1);
        }
        break;
    case 4:
        if (flag_set_first_pending(actor) && state->unk_0C) g_tube_start_flags[0]=1;
        ApproachValue(&state->unk_1C,0.0f,0.104719773f);
        g_hero.scale_sequence_step=1;
        *(float *)((char *)&g_hero + 0x2020)=*(float *)((char *)&g_hero + 0x2024)=1.0f-FastSin(state->unk_1C);
        *(float *)((char *)&g_hero + 0x2028)=2.0f-FastCos(state->unk_1C);
        g_hero.item_select_blocked=1;
        if (state->unk_1C<=0.0f) {
            actor->update_dist=*(unsigned char *)&actor->draw_dist;
            g_hero.item_select_blocked=0;
            moby_set_state(actor,1,-1);
        }
        break;
    case 5:
        if ((!state->unk_08 && !flag_is_third_pending_set(actor)) || (state->unk_08 && g_tube_start_flags[0])) {
            moby_set_state(actor,6,-1);
            actor->flags|=MOBY_OWN_MATRIX;
            basis_row=actor->rot_rows; scale_factor=&state->unk_34;
            for (countdown=2;countdown>=0;countdown--) {
                *(float *)(scale_factor + 0)=0.02f;
                state->unk_18=0;
                vec_scale_to_length(basis_row,basis_row,*(float *)(scale_factor + 0)); basis_row+=0x10; scale_factor+=4;
            }
            actor->flags=(actor->flags&~(MOBY_HIDDEN | MOBY_NO_ANIM))|0x1000;
            actor->collision=actor->pclass->collision;
        }
        break;
    case 6:
        step=g_tube_start_step*0.000277777785f;
        rate=g_tube_start_rate*0.0166666675f;
        if (flag_set_first_pending(actor)) PlayMobySound(1,0,actor);
        scale_factor=&state->unk_34;
        one=1.0f;
        i=0; basis_row=actor->rot_rows; velocityPtr=(char *)state+0x24; scalePtr=scale_factor;
        for (;i<3;i++,basis_row+=16,velocityPtr+=4,scalePtr+=4,scale_factor+=4) {
            if (*(float *)(scale_factor + 0)<one && (!i || *(float *)(scale_factor + (-4))>g_tube_start_scale_threshold)) {
                math_step_value_toward_target(scalePtr,velocityPtr,1.0f,step,step,rate);
                if (*(float *)(scale_factor + 0)>one) *(float *)(scale_factor + 0)=one;
                vec_scale_to_length(basis_row,basis_row,*(float *)(scale_factor + 0));
            }
        }
        if (state->unk_34>=1.0f && state->unk_38>=1.0f && state->unk_3C>=1.0f) moby_set_state(actor,1,-1);
        tint=FastTweenColor(g_tube_start_tint_color,state->unk_20,state->unk_3C);
        tintB=(tint>>16)&255;
        tintG=(tint>>8)&255;
        set_moby_color(actor,tint&255,tintG,tintB);
        break;
    }
    if (actor->state<5) {
        state->unk_30=FastAddRotations(state->unk_30,g_tube_start_spin_rate*0.000290888245f);
        if (*(float *)&state->unk_18<1.0f) ApproachValue(&state->unk_18,1.0f,0.0333333351f);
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
            lifeByte = life;
            vec_clear_128(rot);
            rot[2]=speed/IntToFloat(life);
            random=math_random_int_below(255);
            part_spawn_hero_relative(pos,rot,color,alpha,lifeByte,random&255,0);
        }
        gfx_add_draw_callback_first(tube_start_draw_effect,actor);
    }
}
