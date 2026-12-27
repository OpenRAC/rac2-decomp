#include "common.h"
#include "pal_units.h"
#include "structs/vector.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "structs/moby.h"

/* tilting_platform_update_pal, the PAL copy of tilting_platform_update: the same C at 50 Hz. It has a unit of its own: it needs -G8 for its $gp tuning values and -g,
   which gives the nop pairs retail has before each division, and its jump table is this
   unit's only .rodata. */

/* The tuning value the first rate divides by is read-only here: as const its load carries no
   anti-dependences on the flag stores, so sched1 issues it after the 360.0f numerator, which
   lengthens that constant's life and leaves $f20 to the scale constant, as in retail. */
extern const float g_tilt_platform_period __attribute__((sda));
extern float g_tilt_platform_amplitude __attribute__((sda));
extern float g_tilt_platform_sway_amp __attribute__((sda));
extern float g_tilt_platform_sway_period __attribute__((sda));
extern float g_tilt_platform_tilt_period __attribute__((sda));
extern float g_tilt_platform_hold_seconds __attribute__((sda));
extern float g_tilt_platform_tilt_seconds __attribute__((sda));
extern float g_tilt_platform_return_seconds __attribute__((sda));
extern float g_tilt_platform_scale_a __attribute__((sda));
extern float g_tilt_platform_drop_height __attribute__((sda));
typedef struct {
    u8 pad00[0x3e];
    u16 flags3e;
    u8 pad40[0x4c];
    int flags8c;
    Vec4 origin;
    float angle_a, angle_b, sway_angle_a, sway_angle_b;
    int b0, b4, b8;
} UpdateState;
/* Tilting platform (PAL: 50 Hz timings): bobs and sways, and once the player stands on it,
   shakes, then tilts over and drops away, and finally swings back to its place. */
void tilting_platform_update_pal(Moby *moby)
{
    float old_position[4] __attribute__((aligned(16)));
    float displacement[4] __attribute__((aligned(16)));
    float old_rotation[4] __attribute__((aligned(16)));
    float saved_rotation[4] __attribute__((aligned(16)));
    UpdateState *state;
    float wave_degrees_per_second;
    float degrees_to_radians_per_frame = PAL_SPEED(DEG_PER_SEC(1));
    wave_degrees_per_second=360.0f/g_tilt_platform_period;
    *(VecQuad *)old_position=(VecQuad)*(VecQuad *)moby->position;
    *(VecQuad *)old_rotation=(VecQuad)*(VecQuad *)moby->rot;
    state=moby->pvars;
    state->flags8c|=1;
    state->flags3e|=8;
    moby->flags|=MOBY_HAS_BLOCKS;
    moby_bob(moby,&state->angle_a,&state->angle_b,g_tilt_platform_amplitude,wave_degrees_per_second*degrees_to_radians_per_frame,-1.0f);
    moby_wobble(moby,&state->sway_angle_a,&state->sway_angle_b,g_tilt_platform_sway_amp,(360.0f/g_tilt_platform_sway_period)*degrees_to_radians_per_frame,(360.0f/g_tilt_platform_tilt_period)*degrees_to_radians_per_frame);
    switch(moby->state) {
    case 0:
        state->origin.q=*(VecQuad *)old_position;
        moby->state=1;
        break;
    case 1:
        if(hero_is_current_selected_id(moby)) {
            moby_set_state(moby,2,-1);
            state->b0=FloatToInt((g_tilt_platform_hold_seconds*300.0f+2.0f)*0.16666667f);
        }
        break;
    case 2: {
        float progress;
        if(moby_enters_state(moby))PlayMobySound(0,0,moby);
        if(state->b0==50)PlayMobySound(0,0,moby);
        if(fast_dec_word_timer(&state->b0)) {
            state->b4=FloatToInt((g_tilt_platform_tilt_seconds*300.0f+2.0f)*0.16666667f);
            moby->state=3;
        } else {
            saved_rotation[0]=FastSin(math_wrap_angle_to_pi(IntToFloat(state->b0)*0.75f))*DEG(1);
            saved_rotation[1]=FastCos(math_wrap_angle_to_pi(IntToFloat(state->b0)*0.89f))*DEG(1);
            if((float)state->b4>(g_tilt_platform_hold_seconds*300.0f+2.0f)*0.16666667f-25.0f) {
                progress=IntToFloat(state->b0)/((g_tilt_platform_hold_seconds*300.0f+2.0f)*0.16666667f-25.333334f);
                moby->rot[0]=moby->rot[0]*progress+saved_rotation[0]*(1.0f-progress);
                moby->rot[1]=moby->rot[1]*progress+saved_rotation[1]*(1.0f-progress);
            } else {
                moby->rot[1]=saved_rotation[1];
                moby->rot[0]=saved_rotation[0];
            }
        }
        break;
    }
    case 3: {
        float progress,radius,b,offset_x,offset_y;
        progress=IntToFloat(state->b4)/((g_tilt_platform_tilt_seconds*300.0f+2.0f)*0.16666667f);
        radius=(1.0f-progress)*g_tilt_platform_scale_a;
        moby->rot[1]=0;
        moby->rot[0]=(1.0f-progress)*DEG(90);
        offset_x=FastCos(FastAddRotations(DEG(90),moby->rot[2]));
        b=FastSin(moby->rot[0]);
        offset_x*=radius*b;
        moby->position[0]=offset_x;
        offset_y=FastSin(FastAddRotations(DEG(90),moby->rot[2]));
        b=FastSin(moby->rot[0]);
        offset_y*=radius*b;
        moby->position[1]=offset_y;
        moby->position[2]=0;
        moby->position[0]+=state->origin.f[0];
        offset_y+=state->origin.f[1];
        moby->position[1]=offset_y;
        radius*=FastCos(moby->rot[0]);
        moby->position[2]=state->origin.f[2]-radius;
        moby->position[2]-=FastCos(progress*DEG(90))*g_tilt_platform_drop_height;
        state->flags8c&=~1;
        state->flags3e&=~8;
        moby->flags&=~MOBY_HAS_BLOCKS;
        if(fast_dec_word_timer(&state->b4)) {
            moby->state=4;
            state->b8=FloatToInt((g_tilt_platform_return_seconds*300.0f+2.0f)*0.16666667f);
        }
        break;
    }
    case 4: {
        float progress,radius,b,c,offset_x,offset_y;
        progress=IntToFloat(state->b8)/((g_tilt_platform_return_seconds*300.0f+2.0f)*0.16666667f);
        *(VecQuad *)saved_rotation=(VecQuad)*(VecQuad *)moby->rot;
        c=1.0f-progress;
        radius=(1.0f-c)*g_tilt_platform_scale_a;
        moby->rot[0]=FastNormalizeAngle((saved_rotation[0]*c+c*DEG(270))+DEG(90));
        moby->rot[1]=saved_rotation[1]*c;
        offset_x=FastCos(FastAddRotations(DEG(90),moby->rot[2]));
        b=FastSin(moby->rot[0]);
        offset_x*=radius*b;
        moby->position[0]=offset_x;
        offset_y=FastSin(FastAddRotations(DEG(90),moby->rot[2]));
        b=FastSin(moby->rot[0]);
        offset_y*=radius*b;
        moby->position[1]=offset_y;
        moby->position[2]=0;
        moby->position[0]+=state->origin.f[0];
        offset_y+=state->origin.f[1];
        moby->position[1]=offset_y;
        radius*=FastCos(moby->rot[0]);
        moby->position[2]=state->origin.f[2]-radius;
        moby->position[2]-=FastCos(c*DEG(90))*g_tilt_platform_drop_height;
        state->flags8c&=~1;
        state->flags3e&=~8;
        moby->flags&=~MOBY_HAS_BLOCKS;
        if(fast_dec_word_timer(&state->b8)) {
            moby->state=1;
            {
                VecQuad home = (VecQuad)state->origin.q;
                vec_copy(moby->rot, saved_rotation);
                *(VecQuad *)moby->position=home;
            }
        }
        break;
    }
    }
    if(moby->state<3) {
        FastVecSub(displacement,moby->position,old_position);
        moby_ride_from_poses((u8 *)state+0x50,displacement,old_rotation,moby->rot);
    }
}
