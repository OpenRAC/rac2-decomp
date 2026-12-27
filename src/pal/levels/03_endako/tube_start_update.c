#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/cuboid.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/camera.h"
#include "game/render.h"
/* tube_start_update_pal, the PAL copy of tube_start_update: the same C, where the 60 Hz timers
   and rates become their 50 Hz values (0x27A9 becomes 0x12FB), and the particle life is scaled
   by 5/6. -g gives the division its line label, which is what keeps retail's two nops. */
#include "structs/pad.h"
#include "pvars/tube.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern int coll_sweep_from_object(void *, void *, int, int, int, int, float, float, float);
extern void *part_spawn_hero_relative(void *, void *, int, float, unsigned char, unsigned char, int);
extern void tube_start_draw_effect(void *);
extern unsigned char g_tube_start_flags[];
extern Cuboid *g_cuboids_l03 MACRO_ADDR;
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
    int red,green,blue;
    TubeVars *state = actor->pvars;
    int i, countdown, color, life, random, tint, tintB, tintG;
    float one;
    int packedGreen, packedBlue;
    unsigned int timer, oldTimer;
    unsigned char lifeByte;
    float angle, scale, alpha, speed, step, rate, life_float;
    char *basis_row, *scale_factor, *scalePtr, *velocityPtr;
    switch (actor->state) {
    case 0:
        get_moby_color(actor,&red,&green,&blue);
        packedGreen = (green << 8) | 0x80000000;
        packedBlue = (blue << 16) | packedGreen;
        state->glow_color = packedBlue | red;
        if (state->needs_group_flag && !g_tube_start_flags[0]) {
            actor->collision=0;
            actor->flags=(actor->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;
            moby_set_state(actor,5,-1);
            actor->update_dist=255;
        } else moby_set_state(actor,1,-1);
        break;
    case 1:
        if (g_hero.ground_moby==actor && g_hero.grounded_frames
            && vec_distance_xy(actor->position,g_hero.motion.pos)<2.0f) {
            TryClaimNotice(8,TEXT_ACTIVATE_TRANSLOCATOR,1);
            if (hero_is_allowed_for_mode(8) && (g_pad_state.pressed&PAD_TRIANGLE)) {
                PlayMobySound(0,0,actor);
                angle=FastAddRotations(actor->rot[2],(PI / 2));
                hero_start_target_state(actor->position,0,angle);
                coll_sweep_from_object(actor, actor->position, 0x10000, 0, 1, 0, 2.5f, 100.0f, 1.0f);
                moby_set_state(actor,2,-1);
            }
        } else if (moby_is_switched_on(actor)) {
            moby_set_state(actor,5,-1);
            actor->collision=0;
            actor->flags=(actor->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;
        }
        break;
    case 2:
        g_hero.item_select_blocked=1;
        if (hero_get_target_state_kind()==2) {
            moby_set_state(actor,3,-1);
            hero_set_move_state_l03(HERO_STATE_STAND_STILL,1);
        } else {
            timer = actor->state_time;
            oldTimer = timer++;
            actor->state_time = timer;
            if (oldTimer < 0x97) break;
            FastVecSub(pos,g_hero.motion.pos,actor->position);
            if (FastVecDot(pos,g_hero.motion.velocity)<0.0f) qzero(g_hero.motion.velocity);
            if (actor->state_time>=0x12D) {
                moby_set_state(actor,1,-1);
                hero_start_loader_state(0);
            }
        }
        break;
    case 3:
        if (moby_enters_state(actor)) { state->hero_blend=0; actor->update_dist=255; }
        actor->state_time++;
        g_hero.item_select_blocked=1;
        ApproachValue(&state->hero_blend,DEG(90),PAL_SPEED(PER_SEC(DEG(360))));
        g_hero.scale_sequence_step=1;
        g_hero.body_scale[0]=g_hero.body_scale[1]=1.0f-FastSin(state->hero_blend);
        g_hero.body_scale[2]=2.0f-FastCos(state->hero_blend);
        if (actor->state_time==0x28) {
            qcopy(pos,g_cuboids_l03[state->exit_index].position);
            pos[2]=coll_probe_ground_height_below(pos,0,0.5f);
            qcopy(rot,g_cuboids_l03[state->exit_index].rotation);
            hero_reset_position_and_direction(pos,rot,0,1);
            if (state->camera!=-1) cam_reset_entry(state->camera);
            moby_set_state(actor,4,-1);
        }
        break;
    case 4:
        if (moby_enters_state(actor) && state->sets_group_flag) g_tube_start_flags[0]=1;
        ApproachValue(&state->hero_blend,0.0f,PAL_SPEED(PER_SEC(DEG(360))));
        g_hero.scale_sequence_step=1;
        g_hero.body_scale[0]=g_hero.body_scale[1]=1.0f-FastSin(state->hero_blend);
        g_hero.body_scale[2]=2.0f-FastCos(state->hero_blend);
        g_hero.item_select_blocked=1;
        if (state->hero_blend<=0.0f) {
            actor->update_dist=actor->draw_dist;
            g_hero.item_select_blocked=0;
            moby_set_state(actor,1,-1);
        }
        break;
    case 5:
        if ((!state->needs_group_flag && !moby_is_switched_on(actor)) || (state->needs_group_flag && g_tube_start_flags[0])) {
            moby_set_state(actor,6,-1);
            actor->flags|=MOBY_OWN_MATRIX;
            basis_row=actor->rot_rows; scale_factor=&state->first_amount;
            for (countdown=2;countdown>=0;countdown--) {
                *(float *)scale_factor=0.02f;
                state->blend=0;
                vec_scale_to_length(basis_row,basis_row,*(float *)scale_factor); basis_row+=0x10; scale_factor+=4;
            }
            actor->flags=(actor->flags&~(MOBY_HIDDEN | MOBY_NO_ANIM))|0x1000;
            actor->collision=actor->pclass->collision;
        }
        break;
    case 6:
        step=g_tube_start_step*PAL_ACCEL(PER_SEC_SQ(1));
        rate=g_tube_start_rate*PAL_SPEED(PER_SEC(1));
        if (moby_enters_state(actor)) PlayMobySound(1,0,actor);
        scale_factor=&state->first_amount;
        one=1.0f;
        i=0; basis_row=actor->rot_rows; velocityPtr=state->velocity; scalePtr=scale_factor;
        for (;i<3;i++,basis_row+=16,velocityPtr+=4,scalePtr+=4,scale_factor+=4) {
            if (*(float *)scale_factor<one && (!i || *(float *)(scale_factor + (-4))>g_tube_start_scale_threshold)) {
                math_step_value_toward_target(scalePtr,velocityPtr,1.0f,step,step,rate);
                if (*(float *)scale_factor>one) *(float *)scale_factor=one;
                vec_scale_to_length(basis_row,basis_row,*(float *)scale_factor);
            }
        }
        if (state->first_amount>=1.0f && state->second_amount>=1.0f && state->third_amount>=1.0f) moby_set_state(actor,1,-1);
        tint=FastTweenColor(g_tube_start_tint_color,state->glow_color,state->third_amount);
        tintB=(tint>>16)&255;
        tintG=(tint>>8)&255;
        set_moby_color(actor,tint&255,tintG,tintB);
        break;
    }
    if (actor->state<5) {
        state->spin=FastAddRotations(state->spin,g_tube_start_spin_rate*PAL_SPEED(DEG_PER_SEC(1)));
        if (*(float *)&state->blend<1.0f) ApproachValue(&state->blend,1.0f,PAL_SPEED(PER_SEC(2)));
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
            life = PAL_FRAMES(life);
            vec_clear_128(rot);
            life_float=IntToFloat(life);
            lifeByte = life;
            rot[2]=speed/life_float;
            random=math_random_int_below(255);
            part_spawn_hero_relative(pos,rot,color,alpha,lifeByte,random&255,0);
        }
        gfx_add_draw_callback_first(tube_start_draw_effect,actor);
    }
}
