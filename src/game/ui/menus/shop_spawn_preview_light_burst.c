#include "common.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/particles.h"
#include "globals/surface_height_tiles.h"

extern int g_vector_parent_moby __attribute__((sda));

/* shop_spawn_preview_light_burst lives in the boot and in every level, but the vector it scales, the
   four constants it passes and the five functions it calls all sit at a different
   address in every program.  They are therefore named without an address: the
   linker reads their value from the retail bytes of the program it builds.
   The four constants are small data, so they are reached through $gp. */

extern float g_preview_burst_ribbon_value_a __attribute__((sda));

extern float g_preview_burst_ribbon_value_b __attribute__((sda));

extern float g_preview_burst_ribbon_value_c __attribute__((sda));

extern float g_preview_burst_ribbon_value_d __attribute__((sda));

extern float g_light_burst_direction[];

/* Spawns six light streaks with fixed colors. Each starts 9 units along a fixed direction from
   an origin vector and ends at a random offset from the point 3 units along it. The argument is
   ignored. */
/* The carrying USA preview callers supply their object in a0; retail
 * ignores that input while generating the shared effect. */
/* Spawns a short burst of light effects using a fixed set of colours. */
void shop_spawn_preview_light_burst(void *unused_object)
{
    f32 offset[4], start[4], end[4], end_base[4];
    f32 *direction = g_light_burst_direction;
    f32 *origin = direction - 140;
    s32 i;
    s32 ret;

    i = 5;
    do {
        FastVecScale(offset, direction, 9.0f);
        FastVecAdd(start, origin, offset);
        vec_random_direction(end, 0.1f, 3.0f);
        FastVecScale(offset, direction, 3.0f);
        FastVecAdd(end_base, origin, offset);
        FastVecAdd(end, end_base, end);
        ret = math_random_int_range(8, 12);
        part_spawn_ribbon_effect_moby(start, end, ret, 0x00808080, 0x00808080, 0x00FF1010, 0x00FF1010,
                            0x00FF1010, g_preview_burst_ribbon_value_a, g_preview_burst_ribbon_value_b,
                            g_preview_burst_ribbon_value_c, g_preview_burst_ribbon_value_d);
        i--;
    } while (i >= 0);
}

/* If the current state value is non-zero, passes it and both arguments to
   moby_get_parent_transformed_point for the hero moby; probably fetches a point on the hero for
   that state. */
void shop_trigger_current_state_effect(int a0, int a1) {
    int state = g_vector_parent_moby;
    if (state != 0)
        moby_get_parent_transformed_point((int)g_hero.moby, state, a1, a0);
}

/* The 16-byte box the walk below steps through: three coordinates and two
   half extents, the last two read as unsigned shorts. */
typedef struct {
    int x;
    int y;
    int z;
    u16 halfwidth;
    u16 halfheight;
} Box;

extern int g_ripple_surface_count;
extern Box *g_surface_box_table;
extern SurfaceHeightTiles *g_ripple_surfaces;
extern float g_disturb_grid_params;
extern float g_surface_box_origin_y;
extern float g_surface_box_cell_x;
extern float g_surface_box_cell_y;

/* The three coordinates arrive scaled by 1024 and are truncated to the grid
   the boxes are laid out in.  The walk returns the index of the first box
   that holds the point, or -1 when none does.  The count of the boxes is read
   again on every pass, and the record a box selects is reached through the
   byte offset the loop carries. */
/* Finds which surface patch box contains a point and returns its number, or -1 if none. */
int coll_find_surface_box_at_point(float x, float y, float z) {
    int px = FloatToInt(x * 1024.0f);
    int py = FloatToInt(y * 1024.0f);
    int pz = FloatToInt(z * 1024.0f);
    Box *box = (Box *)g_surface_box_table;
    int i;

    for (i = 0; i < g_ripple_surface_count; i++, box++) {
        if (px >= box->x && py >= box->y && pz >= box->z &&
            px < box->x + box->halfwidth && py < box->y + box->halfheight &&
            pz < box->z + 0x800) {
            SurfaceHeightTiles *record = g_ripple_surfaces + i;
            int column = FloatToInt((x - (record->x + g_disturb_grid_params)) / g_surface_box_cell_x);
            int row = FloatToInt((y - (record->y + g_surface_box_origin_y)) / g_surface_box_cell_y);
            unsigned int mask = 1 << (((column >> 2) & 3) | (row & 0xC));
            if (record->flags & mask) {
                return i;
            }
        }
    }
    return -1;
}
