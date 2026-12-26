#include "common.h"
#include "pvars/spinning_marker.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
typedef struct { int a,b,c,d; } __attribute__((aligned(16))) Quad16;
typedef struct { Quad16 vector; int owner,flags; unsigned char enabled,kind; unsigned short id; float distance; int active; } CollisionRequest;
typedef struct { VecQuad position,offset; CollisionRequest request; VecQuad direction; } MarkerWorkspace;
extern float math_random_angle(void);
extern void moby_set_state(unsigned char *,int,int);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern int coll_test_point(void *,int,void *,float);
extern void make_hit_descriptor(char *,int,int,float,Quad16 *);
extern void hero_record_play_counters(void);
extern void scale_vector(void *,void *,float);
extern float FastAddRotations(float,float);
extern float math_random_signed_float_range(float,float);
extern void gfx_add_draw_callback_first(void (*)(void *),void *);
extern void gfx_draw_pulsing_glow_strip(void *);
extern float ApproachValue(float *,float,float);
extern int g_current_map_index;

extern char *g_hit_l13_result NOT_SDA;
extern Quad16 g_default_l13_effect_vector MACRO_ADDR;
extern float g_marker_rotation_speed __attribute__((sda));
extern float g_marker_l13_rise_speed __attribute__((sda));
extern float g_marker_value_speed __attribute__((sda));
/* Updates a floating marker the player can target. It spins, glows, and reacts when the player aims at it or touches it. */
void targetable_marker_update(Moby *moby)
{
    MarkerWorkspace work;
    SpinningMarkerVars *vars=moby->pvars;
    float value;
    int i;
    switch (moby->state) { case 1: goto active; case 0: break; case 2: default: goto common; }

        vars->has_started=1.0f;
        vars->angle=math_random_angle();
        vars->unk_08=0.5f;
        vars->unk_04=0.0f;
        vars->has_started=1.0f;
        for(i=3;i>=0;i--) ((float *)vars)[i+4]=1.0f;
        moby->update_dist=0xff;
        moby_set_state((unsigned char *)moby,1,-1);
        moby->in_view=0;
        moby->flags|=MOBY_HIDDEN;
    goto common;
active:
    if (g_current_map_index==16) {

        qcopy(&work.position,g_hero.motion.pos);
        vec_scale_to_length(&work.offset,g_hero.moby->rot_rows[2],0.75f);
        FastVecAdd(&work.position,&work.position,&work.offset);
        if (coll_test_point(&work.position,0,g_hero.moby,0.5f)!=0 && g_hit_l13_result!=0 && g_hit_l13_result==moby) {
            make_hit_descriptor((char *)&work.request,(int)moby,1,100.0f,&g_default_l13_effect_vector);
            work.request.id=(u16)moby->oclass;
            hero_record_play_counters();
        }
        if (g_hero.ground_moby!=0 && g_hero.ground_moby==moby && g_hero.grounded_frames!=0) {
            ((float *)&work.direction)[0]=0.0f;
            ((float *)&work.direction)[1]=1.0f;
            ((float *)&work.direction)[2]=0.0f;
            ((float *)&work.direction)[3]=1.0f;
            vec_scale_to_length(&work.direction,&work.direction,10.0f);
            make_hit_descriptor((char *)&work.request,(int)moby,1,10.0f,(Quad16 *)&work.direction);
            work.request.id=(u16)moby->oclass;
            hero_record_play_counters();
        }
    }
common:
    if (vars->has_started!=0.0f) {
        scale_vector(&work.position,moby,0.0009765625f);
        vars->angle=FastAddRotations(vars->angle,g_marker_rotation_speed*0.0002908882452f);
        vars->height+=(g_marker_l13_rise_speed+math_random_signed_float_range(0.25f,0.5f))*0.016666668f;
        if (vars->height>1.0f) vars->height-=1.0f;
        for(i=1;i<=2;i++) {
            value=((float *)vars)[i]+g_marker_value_speed*0.016666668f;
            ((float *)vars)[i]=value;
            if(value>1.0f) ((float *)vars)[i]=value-1.0f;
        }
        gfx_add_draw_callback_first(gfx_draw_pulsing_glow_strip,moby);
        ApproachValue(vars,1.0f,0.008333333768f);
    }
}
