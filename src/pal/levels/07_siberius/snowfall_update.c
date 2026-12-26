#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/collision.h"
/* snowfall_update_pal, the PAL copy of snowfall_update: the same C, where rename part_scatter_around_camera becomes part_scatter_around_camera_pal; rename part_spawn_snow becomes part_spawn_snow_pal; expr 0.055555556f becomes 0.020000001f; expr 0.027777778f becomes 0.010000001f; expr 0.13888888f becomes 0.050000004f; lit 4.0f becomes 4.8f. */

#include "enums/level.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "pvars/snowfall.h"

/* Mixed address forms are deliberate: retail loads these with lui+lw (MACRO_ADDR),
 * a split %hi/%lo pair (nosda) or $gp (sda/SDATA). */
extern int g_current_map_index MACRO_ADDR;
extern int g_frame_l07_counter MACRO_ADDR;
extern int g_cutscene_l07_active_flag __attribute__((nosda));
extern char *g_snowfall_moby __attribute__((sda));
extern char *g_snowfall_target_moby MACRO_ADDR;
extern float g_snowfall_side_min_table[] SDATA(D_L07_001AEC10);
extern float g_snowfall_side_max_table[] MACRO_ADDR;
extern Vec4f g_hero_position_block[];   /* hero position (hero + 0x140) */
extern float g_camera_l07_state[]; /* hero */
extern Vec4f g_snow_velocity_vec MACRO_ADDR;

extern void part_scatter_around_camera_pal(void *);
extern char *part_spawn_snow_pal(void *, void *, int, int);


typedef struct {
    float speed;
    float fall;
    int enabled;
    float scale;
    int group;
    char pad14[0x1C];
    Vec4f axisA;
    Vec4f axisB;
    Vec4f origin;
    Vec4f previous;
} Data;

/* Makes snow fall around the hero, with a stronger burst when the hero moves fast or is in a snow zone (PAL: 50 Hz timings). */
void snowfall_update_pal(Moby *moby) {
    Vec4f pos, vel, tmp_vec, point;
    SnowfallVars *data = moby->pvars;
    int j, i, k;
    float lo, hi;
    Vec4f *hero_pos;

    switch (moby->state) {
    case 0:
        moby->update_dist = 255;
        moby->flags |= 0x100;
        if (g_current_map_index == LEVEL_SIBERIUS && g_frame_l07_counter) {
            part_scatter_around_camera_pal(moby);
            moby_set_state(moby, 1, -1);
        }
        data->drift_speed = 1.5f;
        data->fall_speed = 2.5f;
        data->enabled = 1;
        g_snowfall_moby = (char *)moby;
        break;
    case 1:
        if (g_current_map_index == LEVEL_SIBERIUS && g_cutscene_l07_active_flag == 1) {
            moby_set_state(moby, 2, -1);
            break;
        }
        for (i = 0; i < math_random_int_below(2); i++) {
            math_random_planar_offset(&pos, 15.0f);
            pos.z += 7.0f;
            FastVecAdd(&pos, &pos, &g_hero_position_block);
            FastVecScale(&tmp_vec, &g_hero_position_block[35], 4.0f);
            FastVecAdd(&pos, &tmp_vec, &pos);
            math_random_planar_offset(&vel, data->drift_speed * (0.020000001f));
            vel.z = -(data->fall_speed * (0.020000001f)) * math_random_float_range(0.8f, 1.2f);
            if (!coll_point_inside_region(&pos, data->group))
                part_spawn_snow_pal(&pos, &vel, 0, 0);
        }
        FastVecScale(&point, &g_hero_position_block[35], 4.0f);
        FastVecAdd(&tmp_vec, &point, &g_hero_position_block);
        FastVecSub(&g_snow_velocity_vec, &tmp_vec, &data->center);
        data->scale = FastVecLength(&g_snow_velocity_vec) * PAL_TO_USA_SPEED(4.0f);
        if (data->scale > 1.0f)
            data->scale = 1.0f;
        else if (data->scale < 0.0f)
            data->scale = 0.0f;
        FastVecScale(&g_snow_velocity_vec, &g_snow_velocity_vec, data->scale);
        qcopy_nc(&data->center, &tmp_vec);
        break;
    case 2:
        if (flag_set_first_pending(moby))
            g_snow_velocity_vec.z -= 60.0f;
        if (g_current_map_index == LEVEL_SIBERIUS && g_cutscene_l07_active_flag != 1) {
            moby_set_state(moby, 1, -1);
            break;
        }
        if (!g_snowfall_target_moby)
            break;
        hero_pos = g_hero_position_block;
        j = *(short *)(g_snowfall_target_moby + 0xAA) - 0x11D9;
        lo = g_snowfall_side_min_table[j * 2];
        hi = g_snowfall_side_max_table[j * 2];
        for (k = 0; k < 6; k++) {
            FastVecScale(&tmp_vec, &data->axis_a, math_random_float_range(-25.0f, 25.0f));
            FastVecAdd(&pos, &tmp_vec, &data->origin);
            FastVecScale(&tmp_vec, &data->axis_b, math_random_float_range(lo, hi));
            FastVecAdd(&pos, &tmp_vec, &pos);
            FastVecAdd(&pos, &pos, hero_pos);
            FastVecSub(&pos, &pos, g_snowfall_target_moby + 0x10);
            pos.z -= g_camera_l07_state[0x148 / 4] - *(float *)(g_snowfall_target_moby + 0x18);
            math_random_planar_offset(&vel, 0.050000004f);
            vel.z = data->fall_speed * (math_random_float_range(0.8f, 1.2f) * (-0.010000001f));
            part_spawn_snow_pal(&pos, &vel, 1, 0);
        }
        FastVecSub(&g_snow_velocity_vec, hero_pos, &data->center);
        FastVecScale(&tmp_vec, g_snowfall_target_moby + 0xC0, 1.2f);
        FastVecAdd(&g_snow_velocity_vec, &tmp_vec, &g_snow_velocity_vec);
        qcopy_nc(&data->center, hero_pos);
        break;
    }
}
