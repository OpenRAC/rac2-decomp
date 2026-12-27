#include "common.h"
#include "structs/moby.h"
#include "pvars/arachnoid.h"
#include "structs/vector.h"
#include "vector_math.h"


extern f32 g_joba_beam_center_length __attribute__((sda));


/* Swings the points of each of the two beam arms around toward their target angles, around the object. */
void arachnoid_swing_beams(Moby *moby) {
    ArachnoidVars *vars = moby->pvars;
    f32 center[4];
    s32 i, k, next;

    for (i = 0; i < 2; i = next) {
        WobbleCurve *beam = &vars->beams[i];
        WobbleCurve *row;

        vec_clear_128((VecQuad *)center);
        if ((s16)vars->beam_state[i] != ARACHNOID_BEAM_READY) {
            vec_scale_to_length(center, moby->rot_rows[2], g_joba_beam_center_length);
        }
        next = i + 1;
        row = beam;
        for (k = 1; k >= 0; k--) {
            row->bend_angle[0][0] = FastAddRotations(row->bend_angle[0][0], row->bend_turn[0][0]);
            row->bend_angle[0][1] = FastAddRotations(row->bend_angle[0][1], row->bend_turn[0][1]);
            row->bend_angle[0][2] = FastAddRotations(row->bend_angle[0][2], row->bend_turn[0][2]);
            row->bend[0][0] = center[0] + FastCos(row->bend_angle[0][0]) * row->bend_size[0][0];
            row->bend[0][1] = center[1] + FastSin(row->bend_angle[0][1]) * row->bend_size[0][1];
            row->bend[0][2] = center[2] - FastSin(row->bend_angle[0][2]) * row->bend_size[0][2];
            row = (WobbleCurve *)row->end; /* the same fields for the other end */
        }
    }
}
