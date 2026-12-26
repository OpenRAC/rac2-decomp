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
typedef struct { u8 pad[0x70]; long f70,f78,f80,f88; } QuadPacket;
typedef union { QuadPacket raw; WorldQuad view; } StripPacket;

/* Draws the trail strip along the owner table path, fading the alpha near the end of its life. */
void rocket_draw_ribbon_strip_pal(void *self,int color,int alpha)
{
    StripPacket packet;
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
    gfx_init_quad_packet_state(&packet.raw,11,1,128);
    packet.view.uv[0][0]=0; packet.view.uv[0][1]=0;
    packet.view.uv[1][0]=0; packet.view.uv[1][1]=1;
    packet.view.uv[2][0]=0.5f; packet.view.uv[2][1]=0;
    packet.view.uv[3][0]=0.5f; packet.view.uv[3][1]=1;
    if(state->timer>233) {
        fraction=IntToFloat(250-state->timer); fraction/=IntToFloat(17);
        alpha=FloatToInt(IntToFloat(alpha)*fraction);
    }
    packet.view.colors[3]=color|alpha<<24; packet.view.colors[2]=color|alpha<<24; packet.view.colors[1]=color|alpha<<24; packet.view.colors[0]=color|alpha<<24;
    width=0.5f; if(!((int)state->bounces_left)) width=0.25f;
    FastVecSub(&direction,object->position,table[state->trail_index]);
    FastVecCross(&side,&direction,object->rot_rows[2]); vec_scale_to_length(&side,&side,width);
    FastVecAdd(packet.view.corners,object->position,&side); FastVecSub(packet.view.corners[1],object->position,&side);
    uv_step=0.5f/IntToFloat(state->trail_length-2);
    for(index=0;index<state->trail_length;index++) {
        if(index>0) FastVecSub(&direction,&table[state->trail_index][index-1],table[state->trail_index]+index);
        FastVecCross(&side,&direction,object->rot_rows[2]); vec_scale_to_length(&side,&side,width);
        FastVecAdd(packet.view.corners[2],table[state->trail_index]+index,&side);
        FastVecSub(packet.view.corners[3],table[state->trail_index]+index,&side);
        draw_world_quad(&packet,0,0);
        *(VecQuad *)packet.view.corners[0]=*(VecQuad *)packet.view.corners[2]; *(VecQuad *)packet.view.corners[1]=*(VecQuad *)packet.view.corners[3];
        packet.view.uv[0][0]=packet.view.uv[2][0]; packet.view.uv[1][0]=packet.view.uv[3][0];
        packet.view.uv[2][0]+=uv_step; packet.view.uv[3][0]+=uv_step;
    }
}
