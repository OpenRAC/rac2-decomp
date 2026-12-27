#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/world_quad.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DrawSegmentedBeamsVars {
    /* 0x00 */ u8 pad_00[0x8C];
    /* 0x8C */ f32 unk_8C;
} DrawSegmentedBeamsVars;

typedef struct { VecQuad start,next,ray,firstSide,secondSide,step; WorldQuad packet; VecQuad scratch; } BeamWorkspace;
extern VecQuad g_beam_start_points[11],g_beam_end_points[11];
extern CameraSystem g_camera_l18;
extern float g_beam_uv_v_coords[] MACRO_ADDR;
extern float g_beam_uv_table_l18[4][2] __attribute__((sda));
extern unsigned int g_beam_source_color __attribute__((sda)),g_beam_end_color __attribute__((sda));
extern float g_beam_uv_scroll_step __attribute__((sda));
extern float g_beam_alpha_range[] __attribute__((sda));
extern float g_beam_first_side_length __attribute__((sda)),g_beam_second_side_length __attribute__((sda)),g_beam_segment_count __attribute__((sda));
/* Gives the two outer vertices of the beam's first or last segment the
 * alpha-free colour, which fades both ends of the beam out. */
static __inline__ void BeamFadeEnds(WorldQuad *packet,unsigned int rgb,const int *segment)
{
    if(*segment==0) {
        packet->colors[0]=rgb;
        packet->colors[1]=rgb;
    } else if((float)*segment==g_beam_segment_count-1.0f) {
        packet->colors[2]=rgb;
        packet->colors[3]=rgb;
    }
}
/* Draws a set of jagged glowing beams that slide along their length and fade at both ends. */
void DrawSegmentedBeams(Moby *object)
{
    BeamWorkspace local;
    DrawSegmentedBeamsVars *state=object->pvars;
    unsigned int faded,rgb,endColor;
    float alpha;
    unsigned int alphaByte,sourceColor;
    int beam,i;
    for(beam=0;beam<11;beam++) {
        qcopy(&local.start,&g_beam_start_points[beam]);
        FastVecSub(&local.step,&g_beam_end_points[beam],&local.start);
        FastVecScale(&local.step,&local.step,1.0f/g_beam_segment_count);
        FastVecAdd(&local.next,&local.start,&local.step);
        alpha=math_random_float_range(g_beam_alpha_range[0],g_beam_alpha_range[1]);
        sourceColor=g_beam_source_color;
        alphaByte=sourceColor>>24;
        faded=sourceColor&0xffffff;
        faded|=(unsigned int)(int)(alpha*(float)(int)alphaByte)<<24;
        {
        int segment;
        for(segment=0;(float)segment<g_beam_segment_count;) {
            rgb=faded&0xffffff;
            FastVecSub(&local.ray,&local.start,&local.next);
            FastVecSub(&local.firstSide,&local.start,(char *)g_camera_l18.pos);
            FastVecSub(&local.secondSide,&local.next,(char *)g_camera_l18.pos);
            FastVecCross(&local.firstSide,&local.firstSide,&local.ray);
            FastVecCross(&local.secondSide,&local.secondSide,&local.ray);
            vec_scale_to_length(&local.firstSide,&local.firstSide,g_beam_first_side_length);
            vec_scale_to_length(&local.secondSide,&local.secondSide,g_beam_first_side_length);
            gfx_init_quad_packet_state(local.packet.corners[0],0x17,1,0x80);
            local.packet.colors[3]=faded;
            local.packet.colors[2]=faded;
            local.packet.colors[1]=faded;
            local.packet.colors[0]=faded;
            {
            int index=segment;
            BeamFadeEnds(&local.packet,rgb,&segment);
            for(i=0;i<4;i++) {
                local.packet.uv[i][0]=g_beam_uv_table_l18[i][0]+state->unk_8C;
                local.packet.uv[i][1]=g_beam_uv_v_coords[i*2];
            }
            FastVecSub(&local.scratch,&local.start,&local.firstSide);
            *(VecQuad *)local.packet.corners[0]=local.scratch;
            FastVecAdd(&local.scratch,&local.start,&local.firstSide);
            *(VecQuad *)local.packet.corners[1]=local.scratch;
            FastVecSub(&local.scratch,&local.next,&local.secondSide);
            *(VecQuad *)local.packet.corners[2]=local.scratch;
            FastVecAdd(&local.scratch,&local.next,&local.secondSide);
            *(VecQuad *)local.packet.corners[3]=local.scratch;
            draw_world_quad(local.packet.corners[0],0,0);
            vec_scale_to_length(&local.firstSide,&local.firstSide,g_beam_second_side_length);
            vec_scale_to_length(&local.secondSide,&local.secondSide,g_beam_second_side_length);
            FastVecSub(&local.scratch,&local.start,&local.firstSide);
            *(VecQuad *)local.packet.corners[0]=local.scratch;
            FastVecAdd(&local.scratch,&local.start,&local.firstSide);
            *(VecQuad *)local.packet.corners[1]=local.scratch;
            FastVecSub(&local.scratch,&local.next,&local.secondSide);
            *(VecQuad *)local.packet.corners[2]=local.scratch;
            FastVecAdd(&local.scratch,&local.next,&local.secondSide);
            *(VecQuad *)local.packet.corners[3]=local.scratch;
            gfx_init_quad_packet_state(local.packet.corners[0],0x2b,1,0x80);
            endColor=g_beam_end_color;
            local.packet.colors[3]=endColor;
            local.packet.colors[2]=endColor;
            local.packet.colors[1]=endColor;
            local.packet.colors[0]=endColor;
            if(segment==0) {
                local.packet.colors[0]=endColor&0xffffff;
                local.packet.colors[1]=endColor&0xffffff;
            } else if((float)segment==g_beam_segment_count-1.0f) {
                local.packet.colors[2]=endColor&0xffffff;
                local.packet.colors[3]=endColor&0xffffff;
            }
            segment=index+1;
            }
            draw_world_quad(local.packet.corners[0],0,0);
            qcopy(&local.start,&local.next);
            FastVecAdd(&local.next,&local.next,&local.step);
        }
        }
    }
    state->unk_8C+=g_beam_uv_scroll_step;
    if(state->unk_8C>1.0f) state->unk_8C-=2.0f;
    if(state->unk_8C<-1.0f) state->unk_8C+=2.0f;
}
