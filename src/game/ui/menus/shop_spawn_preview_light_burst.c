#include "include_asm.h"
#include "names.h"

extern int g_vector_parent_moby __attribute__((sda));
extern unsigned char g_hero_moby[];
extern int moby_get_parent_transformed_point(int, int, int, int);

typedef int s32;

typedef float f32;

/* func_00300048 lives in the boot and in every level, but the vector it scales, the
   four constants it passes and the five functions it calls all sit at a different
   address in every program.  They are therefore named without an address: the
   linker reads their value from the retail bytes of the program it builds.
   The four constants are small data, so they are reached through $gp. */

extern float ref_L00_00300048_06 __attribute__((sda));

extern float ref_L00_00300048_07 __attribute__((sda));

extern float ref_L00_00300048_08 __attribute__((sda));

extern float ref_L00_00300048_09 __attribute__((sda));

extern float g_light_burst_direction[];

extern void ref_L00_00300048_01(f32 *, f32 *, f32);

extern void ref_L00_00300048_02(f32 *, f32 *, f32 *);

extern void ref_L00_00300048_03(f32 *, f32, f32);

extern int ref_L00_00300048_04(int, int);

extern void ref_L00_00300048_05(f32 *, f32 *, int, int, int, int, int, int, f32, f32, f32, f32);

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
        ref_L00_00300048_01(offset, direction, 9.0f);
        ref_L00_00300048_02(start, origin, offset);
        ref_L00_00300048_03(end, 0.1f, 3.0f);
        ref_L00_00300048_01(offset, direction, 3.0f);
        ref_L00_00300048_02(end_base, origin, offset);
        ref_L00_00300048_02(end, end_base, end);
        ret = ref_L00_00300048_04(8, 12);
        ref_L00_00300048_05(start, end, ret, 0x00808080, 0x00808080, 0x00FF1010, 0x00FF1010,
                            0x00FF1010, ref_L00_00300048_06, ref_L00_00300048_07,
                            ref_L00_00300048_08, ref_L00_00300048_09);
        i--;
    } while (i >= 0);
}

/* If the current state value is non-zero, passes it and both arguments to
   moby_get_parent_transformed_point for the hero moby; probably fetches a point on the hero for
   that state. */
void shop_trigger_current_state_effect(int a0, int a1) {
    int state = g_vector_parent_moby;
    if (state != 0)
        moby_get_parent_transformed_point(*(int *)g_hero_moby, state, a1, a0);
}

typedef unsigned short u16;

/* The 16-byte box the walk below steps through: three coordinates and two
   half extents, the last two read as unsigned shorts. */
typedef struct {
    int x;
    int y;
    int z;
    u16 halfwidth;
    u16 halfheight;
} Box;

/* The 0x1190-byte record the boxes select: two coordinates at the front and
   a set of flags at 0x1E.  The walk keeps its byte offset in a register, so
   the record's size has to be 0x1190. */
typedef struct {
    float x;
    float y;
    char pad0[0x1E - 0x08];
    u16 flags;
    char pad1[0x1190 - 0x20];
} Record;

extern int g_surface_box_count;
extern Box *g_surface_box_table;
extern Record *g_surface_height_tiles;
extern float g_disturb_grid_params;
extern float g_surface_box_origin_y;
extern float g_surface_box_cell_x;
extern float g_surface_box_cell_y;
extern int FloatToInt(float value);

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

    for (i = 0; i < g_surface_box_count; i++, box++) {
        if (px >= box->x && py >= box->y && pz >= box->z &&
            px < box->x + box->halfwidth && py < box->y + box->halfheight &&
            pz < box->z + 0x800) {
            Record *record = g_surface_height_tiles + i;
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
