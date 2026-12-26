#include "include_asm.h"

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
extern void hero_record_play_counters_pal(void);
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

/* Runs a glowing marker that spins and pulses, and reports when the player or a shot touches it (PAL: 50 Hz rates). */
void spinning_marker_update_pal(Moby *object)
{
    MarkerWorkspace local;
    SpinningMarkerVars *state=object->pvars;
    float value;
    int i;
    switch (object->state) { case 1: goto active; case 0: break; case 2: default: goto common; }

        state->has_started=1.0f;
        state->angle=math_random_angle();
        state->unk_08=0.5f;
        state->unk_04=0.0f;
        state->has_started=1.0f;
        for(i=3;i>=0;i--) ((float *)state)[i+4]=1.0f;
        object->update_dist=0xff;
        moby_set_state((unsigned char *)object,1,-1);
        object->in_view=0;
        object->flags|=MOBY_HIDDEN;
    goto common;
active:
    if (g_current_map_index==16) {

        qcopy(&local.position,g_hero.motion.pos);
        vec_scale_to_length(&local.offset,g_hero.moby->rot_rows[2],0.75f);
        FastVecAdd(&local.position,&local.position,&local.offset);
        if (coll_test_point(&local.position,0,g_hero.moby,0.5f)!=0 && g_hit_l13_result!=0 && g_hit_l13_result==object) {
            make_hit_descriptor((char *)&local.request,(int)object,1,100.0f,&g_default_l13_effect_vector);
            local.request.id=(u16)object->oclass;
            hero_record_play_counters_pal();
        }
        if (g_hero.ground_moby!=0 && g_hero.ground_moby==object && g_hero.grounded_frames!=0) {
            ((float *)&local.direction)[0]=0.0f;
            ((float *)&local.direction)[1]=1.0f;
            ((float *)&local.direction)[2]=0.0f;
            ((float *)&local.direction)[3]=1.0f;
            vec_scale_to_length(&local.direction,&local.direction,10.0f);
            make_hit_descriptor((char *)&local.request,(int)object,1,10.0f,(Quad16 *)&local.direction);
            local.request.id=(u16)object->oclass;
            hero_record_play_counters_pal();
        }
    }
common:
    if (state->has_started!=0.0f) {
        scale_vector(&local.position,object,0.0009765625f);
        state->angle=FastAddRotations(state->angle,g_marker_rotation_speed*0.0003490659f);
        state->height+=(g_marker_l13_rise_speed+math_random_signed_float_range(0.25f,0.5f))*0.020000001f;
        if (state->height>1.0f) state->height-=1.0f;
        for(i=1;i<=2;i++) {
            value=((float *)state)[i]+g_marker_value_speed*0.020000001f;
            ((float *)state)[i]=value;
            if(value>1.0f) ((float *)state)[i]=value-1.0f;
        }
        gfx_add_draw_callback_first(gfx_draw_pulsing_glow_strip,object);
        ApproachValue(state,1.0f,0.010000001f);
    }
}
