#include "common.h"
#include "structs/vector.h"
#include "structs/world_quad.h"
#include "game/render.h"
#include "vector_math.h"

/* gfx_draw_curved_path_segments is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give retail's grouped `lq`/`sq`
   with register addresses and keep the instructions around the copy on their own side of it;
   -g gives the two nops retail has before its `div.s` (a -g unit's line labels). */



extern int g_blade_trail_count __attribute__((sda));

extern int g_curved_path_edge_color_end __attribute__((sda));

extern int g_curved_path_edge_color_start __attribute__((sda));

extern VecQuad g_curve_tangent_rows[];

extern VecQuad g_curve_point_rows[];


/* Draws a curved path as a chain of short segments, using the saved point and tangent tables. */
void gfx_draw_curved_path_segments(void) {
    WorldQuad segment;
    int i;
    int previousValue;
    float step;
    float fraction;
    int edgeValue;
    VecQuad *pointRows;
    VecQuad *tangentRows;

    if (g_blade_trail_count >= 2) {
        gfx_init_quad_packet_state(&segment, 0x2B, 1, 0x80);
        segment.uv[0][0] = 0;
        segment.uv[0][1] = 0;
        segment.uv[1][0] = 0;
        segment.uv[1][1] = 1.0f;
        segment.uv[2][0] = 1.0f;
        segment.uv[2][1] = 0;
        segment.uv[3][0] = 1.0f;
        segment.uv[3][1] = 1.0f;
        previousValue = 0;
        step = 1.0f / IntToFloat(g_blade_trail_count - 1);
        for (i = 0; i < g_blade_trail_count - 1; i++) {
            pointRows = g_curve_point_rows;
            tangentRows = g_curve_tangent_rows;
            *(VecQuad *)&segment.corners[0][0] = pointRows[i];
            *(VecQuad *)&segment.corners[1][0] = tangentRows[i];
            *(VecQuad *)&segment.corners[2][0] = pointRows[i + 1];
            *(VecQuad *)&segment.corners[3][0] = tangentRows[i + 1];
            fraction = IntToFloat(i) * step;
            edgeValue = FastTweenColor(g_curved_path_edge_color_start, g_curved_path_edge_color_end, fraction * fraction);
            segment.colors[1] = previousValue;
            segment.colors[0] = previousValue;
            segment.colors[3] = edgeValue;
            segment.colors[2] = edgeValue;
            previousValue = edgeValue;
            draw_world_quad(&segment, 0, 0);
        }
    }
}
