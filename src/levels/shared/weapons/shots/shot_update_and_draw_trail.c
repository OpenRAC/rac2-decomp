#include "common.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/moby.h"
#include "game/math.h"
/* Trail history: refresh, shift and redraw the per-bank history of 16-byte points.
   The shift loop runs over its own base pointer so loop strength reduction
   produces the offset-plus-base pointers; alpha and glow are set after the count test. */
#include "structs/moby.h"
#include "pvars/homing_missile.h"
#include "structs/vector.h"
extern void DrawFadingDualRibbon(VecQuad *,int,int,int,unsigned int,unsigned int,float,float,float);
extern float g_shot_trail_scroll_offset __attribute__((sda));
/* Updates and draws the glowing ribbon trail of a shot, fading it out when the shot has ended. */
void shot_update_and_draw_trail(void *self)
{
    Moby *object=self;
    HomingMissileVars *vars=object->pvars;
    VecQuad **table,*history;
    int bank=vars->ribbon,index,count,n,firstCount,alpha,glow;
    unsigned int color,edge;
    float fraction;
    table=(VecQuad **)level_get_slot_body(vars->slot_class,vars->slot_index);
    if(!table) { effect_slot_free(vars->effect_slot); DeleteMoby(object); return; }
    for(index=0;index<vars->trail_length;index++) vec_transform_or_copy(table[bank]+index,table[bank]+index);
    if(object->state==0) {
        vars->trail_length+=1;
        if(vars->trail_length>=40) vars->trail_length=40;
        n=vars->trail_length-1;
        if(n>0) { VecQuad *h=table[bank]; for(;n>0;n--) h[n]=h[n-1]; }
        history=table[bank]; *history=*(VecQuad *)object->position; ((float *)history)[3]=0.05f;
    }
    g_shot_trail_scroll_offset-=0.1f;
    if(g_shot_trail_scroll_offset<=-7.0f) g_shot_trail_scroll_offset+=7.0f;
    count=vars->trail_length; if(count<2) return;
    firstCount=20; if(count<=19) firstCount=count;
    alpha=255; glow=64;
    if(object->state==1) {
        fraction=IntToFloat(vars->timer); fraction/=IntToFloat(6);
        alpha=FloatToInt(IntToFloat(255)*fraction);
        glow=FloatToInt(IntToFloat(64)*fraction);
    }
    color=((unsigned int)alpha<<24)|0xffffff; edge=((unsigned int)glow<<24)|0x2020ff;
    DrawFadingDualRibbon(table[bank],23,14,firstCount,color,edge,0.0f,4.0f,g_shot_trail_scroll_offset);
    if(vars->trail_length>20) DrawFadingDualRibbon(table[bank],23,14,vars->trail_length,color,edge,0.0f,4.0f,g_shot_trail_scroll_offset);
}
