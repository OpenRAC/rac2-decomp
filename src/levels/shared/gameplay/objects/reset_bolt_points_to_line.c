#include "common.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "pvars/ribbon_trail_points.h"

/* One bolt's row of the level's vertex table (640 bytes). */
typedef struct { Vec4A core[20]; Vec4A wave[20]; } BoltBuffer;

/* The bolt's state record (object + 0x68). */

extern int g_lightning_point_count __attribute__((sda));
extern int g_lightning_rebuild_flag __attribute__((sda));
extern float g_lightning_bolt_length __attribute__((sda));
extern float g_lightning_start_angle __attribute__((sda));
extern float g_lightning_horizontal_phase_l11 __attribute__((sda));
extern float g_lightning_vertical_angle __attribute__((sda));
extern BoltBuffer g_ribbon_row_table[];

/* When the bolt's reset flag is set: lays the row's core points on the straight line
 * from start towards end, one step apart, and clears the jitter and wave phases. */
void ResetBoltPointsToLine(Moby *object)
{
    Vec4A delta, step;
    RibbonTrailPointsVars *state = object->pvars;
    Vec4A *prev;
    int i;

    if (g_lightning_rebuild_flag) {
        g_lightning_rebuild_flag = 0;
        FastVecSub(&delta, &state->last_position, state->position);
        vec_scale_to_length(&step, &delta, g_lightning_bolt_length / (float)g_lightning_point_count);
        qcopy_nc(&g_ribbon_row_table[state->row].core[0], state->position);
        for (i = 1; i < g_lightning_point_count; i++) {
            /* Previous point: the row's points from index -1. */
            prev = &g_ribbon_row_table[state->row].core[-1];
            FastVecAdd(&g_ribbon_row_table[state->row].core[i], &prev[i], &step);
        }
        g_lightning_start_angle = 0.0f;
        g_lightning_horizontal_phase_l11 = 0.0f;
        g_lightning_vertical_angle = 0.0f;
    }
}
