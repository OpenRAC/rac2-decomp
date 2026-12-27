#include "common.h"
#include "structs/gs_packet.h"
#include "pvars/guided_rocket.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "structs/world_quad.h"

#include "structs/moby.h"
#include "structs/vector.h"

/* Draws the trail strip along the owner table path, fading the alpha near the end of its life. */
void rocket_draw_ribbon_strip_pal(void *self,int color,int alpha)
{
    WorldQuad packet;
    VecQuad direction,side;
    Moby *object=self;
    GuidedRocketVars *state=object->pvars;
    VecQuad **table;
    int index;
    float fraction,uv_step,width;
    table=(VecQuad **)level_get_slot_body(state->key,state->slot_handle);
    if(!table) { effect_slot_free(state->effect_slot); DeleteMoby(object); return; }
    if(state->trail_length<3) return;
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    gfx_init_quad_packet_state(packet.corners[0],11,1,128);
    packet.uv[0][0]=0; packet.uv[0][1]=0;
    packet.uv[1][0]=0; packet.uv[1][1]=1;
    packet.uv[2][0]=0.5f; packet.uv[2][1]=0;
    packet.uv[3][0]=0.5f; packet.uv[3][1]=1;
    if(state->timer>233) {
        fraction=IntToFloat(250-state->timer); fraction/=IntToFloat(17);
        alpha=FloatToInt(IntToFloat(alpha)*fraction);
    }
    packet.colors[3]=color|alpha<<24; packet.colors[2]=color|alpha<<24; packet.colors[1]=color|alpha<<24; packet.colors[0]=color|alpha<<24;
    width=0.5f; if(!((int)state->bounces_left)) width=0.25f;
    FastVecSub(&direction,object->position,table[state->trail_index]);
    FastVecCross(&side,&direction,object->rot_rows[2]); vec_scale_to_length(&side,&side,width);
    FastVecAdd(packet.corners,object->position,&side); FastVecSub(packet.corners[1],object->position,&side);
    uv_step=0.5f/IntToFloat(state->trail_length-2);
    for(index=0;index<state->trail_length;index++) {
        if(index>0) FastVecSub(&direction,&table[state->trail_index][index-1],table[state->trail_index]+index);
        FastVecCross(&side,&direction,object->rot_rows[2]); vec_scale_to_length(&side,&side,width);
        FastVecAdd(packet.corners[2],table[state->trail_index]+index,&side);
        FastVecSub(packet.corners[3],table[state->trail_index]+index,&side);
        draw_world_quad(&packet,0,0);
        vec_copy(packet.corners[0], packet.corners[2]); vec_copy(packet.corners[1], packet.corners[3]);
        packet.uv[0][0]=packet.uv[2][0]; packet.uv[1][0]=packet.uv[3][0];
        packet.uv[2][0]+=uv_step; packet.uv[3][0]+=uv_step;
    }
}
