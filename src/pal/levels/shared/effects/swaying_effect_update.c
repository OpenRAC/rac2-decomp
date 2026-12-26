#include "names.h"
/* func_PAL_L06_00468CA0, the PAL copy of func_L06_004638F0: the same C, where scale func_002A7820(20,40). */
#include "common.h"
#include "pvars/swaying_effect.h"
#include "structs/moby.h"

extern void gfx_add_draw_callback_first(void *,void *);
extern void moby_set_state(void *,int,int);
extern int fast_dec_word_timer(int *);
extern void DeleteMoby(void *);
extern float math_fabs(float);
extern float fast_arc_tan(float,float);
extern int flag_set_first_pending(void *);
extern int math_random_int_range(int,int);
extern void add_vectors(void *,void *,void *);
extern void scale_vector_xyz_in_place(void *,void *,float);
extern void FastVecScale(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern float coll_probe_ground_height_below(void *,int,float);
extern float math_wrap_angle_to_pi(float);
extern float FastSin(float);
extern float square_root(float);
extern float math_random_float_range(float,float);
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
        moby->rot[1]=3.1415927f;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        if(flag_set_first_pending(moby)) vars->timer=(((int)(math_random_int_range(20,40)) * 5 + 2) / 6);
        add_vectors(tmp,moby->position,vars->velocity);
        scale_vector_xyz_in_place(tmp,vars->velocity,0.90400004f);
        if(fast_dec_word_timer((int *)&vars->timer)) {
            FastVecScale(tmp,vars->direction,-vars->height);
            FastVecAdd(vars,tmp,moby->position);
            vars->z-=vars->height*0.5f;
            vars->sway_time=3.1415927f/(vars->sway_speed+vars->sway_speed);
            vars->tilt=1.5707965f;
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
            moby->rot[1]=-(vars->tilt*wave+1.5707965f);
            FastVecScale(tmp,g_sway_direction_vec,offset);
        }
        FastVecAdd(moby->position,tmp,vars);
        FastVecScale(tmp,vars->direction,bend);
        FastVecAdd(moby->position,tmp,moby->position);
        if(math_fabs(phase)<0.1f) vars->tilt=math_random_float_range(30.0f,60.0f)*0.017453294f;
        if(moby->position[2]<vars->floor_z || fast_dec_word_timer((int *)&vars->timer)) moby_set_state(moby,3,-1);
        break;
    case 3:
        if(flag_set_first_pending(moby)) vars->timer=50;
        moby->rot[1]=(moby->rot[1]+1.5707964f)*0.94f-1.5707964f;
        moby->alpha=(int)((float)vars->timer*1.5999999f);
        if(fast_dec_word_timer((int *)&vars->timer)) {DeleteMoby(moby);return;}
        break;
    }
    vars->sway_time+=1.0f;
}

