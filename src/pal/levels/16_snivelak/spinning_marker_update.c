#include "common.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "enums/level.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/render.h"
#include "globals/default_effect_vector.h"

extern void moby_set_state(struct Moby *moby, int new_state, int sub_state);

#include "pvars/spinning_marker.h"
#include "structs/moby.h"
#include "structs/hero.h"
typedef struct { VecQuad position,offset; HitInfo request; VecQuad direction; } MarkerWorkspace;
extern void make_hit_descriptor(char *,int,int,float,DefaultEffectVector *);
extern void hero_record_play_counters_pal(void);
extern void gfx_draw_pulsing_glow_strip(void *);
extern int g_current_map_index;
extern CollisionHit g_collision_hit_l13 NOT_SDA;
extern Vec4 g_zero_vector_l13 MACRO_ADDR;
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
    if (g_current_map_index==LEVEL_SNIVELAK) {

        qcopy(&local.position,g_hero.motion.pos);
        vec_scale_to_length(&local.offset,g_hero.moby->rot_rows[2],0.75f);
        FastVecAdd(&local.position,&local.position,&local.offset);
        if (coll_test_point(&local.position,0,g_hero.moby,0.5f)!=0 && (char *)g_collision_hit_l13.moby!=0 && (char *)g_collision_hit_l13.moby==object) {
            make_hit_descriptor((char *)&local.request,(int)object,1,100.0f,(DefaultEffectVector *)&g_zero_vector_l13);
            local.request.source_class=(u16)object->oclass;
            hero_record_play_counters_pal();
        }
        if (g_hero.ground_moby!=0 && g_hero.ground_moby==object && g_hero.grounded_frames!=0) {
            ((float *)&local.direction)[0]=0.0f;
            ((float *)&local.direction)[1]=1.0f;
            ((float *)&local.direction)[2]=0.0f;
            ((float *)&local.direction)[3]=1.0f;
            vec_scale_to_length(&local.direction,&local.direction,10.0f);
            make_hit_descriptor((char *)&local.request,(int)object,1,10.0f,(DefaultEffectVector *)&local.direction);
            local.request.source_class=(u16)object->oclass;
            hero_record_play_counters_pal();
        }
    }
common:
    if (state->has_started!=0.0f) {
        scale_vector(&local.position,object,0.0009765625f);
        state->angle=FastAddRotations(state->angle,g_marker_rotation_speed*PAL_SPEED(DEG_PER_SEC(1)));
        state->height+=(g_marker_l13_rise_speed+math_random_signed_float_range(0.25f,0.5f))*PAL_SPEED(PER_SEC(1));
        if (state->height>1.0f) state->height-=1.0f;
        for(i=1;i<=2;i++) {
            value=((float *)state)[i]+g_marker_value_speed*PAL_SPEED(PER_SEC(1));
            ((float *)state)[i]=value;
            if(value>1.0f) ((float *)state)[i]=value-1.0f;
        }
        gfx_add_draw_callback_first(gfx_draw_pulsing_glow_strip,object);
        ApproachValue(state,1.0f,PAL_SPEED(PER_SEC_SQ(30)));
    }
}
