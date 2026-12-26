#include "common.h"
#include "units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/render.h"
#include "game/collision.h"
/* swaying_effect_update_pal, the PAL copy of swaying_effect_update: the same C, where scale math_random_int_range(20,40). */
#include "pvars/swaying_effect.h"
#include "structs/moby.h"

extern void scale_vector_xyz_in_place(void *,void *,float);
extern void gfx_draw_double_layer_quad(char *);
extern float g_sway_direction_vec[4] __attribute__((sda));
/* Updates a swaying effect moby (class 4535): it sways along an arc, then shrinks away and is removed (PAL: 50 Hz timings). */
void swaying_effect_update_pal(Moby *moby) {
    SwayingEffectVars *vars = moby->pvars;
    float tmp[4];
    float phase, wave, bend, height;
    if ((unsigned char)moby->state) gfx_add_draw_callback_first(gfx_draw_double_layer_quad,moby);
    switch ((unsigned char)moby->state) {
    case 0:
        moby->flags |= 0x800;
        moby->rot[2]=fast_arc_tan(vars->velocity[0],vars->velocity[1]);
        moby->rot[1]=PI;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        if(flag_set_first_pending(moby)) vars->timer=PAL_FRAMES(math_random_int_range(20,40));
        add_vectors(tmp,moby->position,vars->velocity);
        scale_vector_xyz_in_place(tmp,vars->velocity,0.90400004f);
        if(fast_dec_word_timer((int *)&vars->timer)) {
            FastVecScale(tmp,vars->direction,-vars->height);
            FastVecAdd(vars,tmp,moby->position);
            vars->z-=vars->height*0.5f;
            vars->sway_time=PI/(vars->sway_speed+vars->sway_speed);
            vars->tilt=DEG(90);
            moby_set_state(moby,2,-1);
        }
        break;
    case 2:
        if(flag_set_first_pending(moby)) {
            vars->timer=750;
            vars->floor_z=coll_probe_ground_height_below(moby->position,0,0.5f)+0.1f;
        }
        vars->z-=vars->fall_speed;
        phase=math_wrap_angle_to_pi(vars->sway_time*vars->sway_speed);
        wave=FastSin(phase);
        height=vars->height;
        {
            float offset;
            bend=wave*3.0f;
            bend=height*(wave>=0.0f ? square_root(wave)+bend : bend-square_root(-wave))*0.25f;
            offset=vars->height*wave*wave*0.6366197f*vars->tilt*0.5f;
            moby->rot[1]=-(vars->tilt*wave+DEG(90));
            FastVecScale(tmp,g_sway_direction_vec,offset);
        }
        FastVecAdd(moby->position,tmp,vars);
        FastVecScale(tmp,vars->direction,bend);
        FastVecAdd(moby->position,tmp,moby->position);
        if(math_fabs(phase)<0.1f) vars->tilt=math_random_float_range(30.0f,60.0f)*DEG(1);
        if(moby->position[2]<vars->floor_z || fast_dec_word_timer((int *)&vars->timer)) moby_set_state(moby,3,-1);
        break;
    case 3:
        if(flag_set_first_pending(moby)) vars->timer=50;
        moby->rot[1]=(moby->rot[1]+(PI / 2))*0.94f-(PI / 2);
        moby->alpha=(int)((float)vars->timer*1.5999999f);
        if(fast_dec_word_timer((int *)&vars->timer)) {DeleteMoby(moby);return;}
        break;
    }
    vars->sway_time+=1.0f;
}
