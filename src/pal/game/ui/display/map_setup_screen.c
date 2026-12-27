#include "common.h"
#include "enums/item_id.h"
#include "structs/map_overlay.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/ui.h"
#include "game/system.h"
#include "game/moby.h"
#include "globals/map_coefficient_table2.h"
#include "globals/map_endpoint_entry.h"
/* map_setup_screen_pal: PAL copy of map_setup_screen (src/game/ui/display/map_setup_screen.c),
 * the map screen setup, with the same flags. */
extern MapOverlay g_map_overlay_state;
extern int D_001A7A78_3[] __attribute__((sda)); /* KEPT: its own link name, not g_skill_points_from_24: in PAL it is another variable */
typedef struct { int sector, size; } MapFile;
typedef struct {
    char pad0[0x36C];
    int base;           /* 0x36C */
    char pad370[0x14F0 - 0x370];
    MapFile files0[28]; /* 0x14F0 */
    MapFile files1[28]; /* 0x15D0 */
} MapToc;
extern char D_0014B5C0_1[];
extern int g_map_overlay_pairs[][2];
extern MapEndpointEntry g_map_endpoint_table[];
extern MapCoefficientTable2 g_map_coefficient_table_2[];
extern MapEndpointEntry g_ui_map_endpoint_pairs_gp[2] SDATA(D_001A9490);
extern MapCoefficientTable2 g_ui_map_coefficients_gp[2] SDATA(D_001A94E8);
extern unsigned char g_map_mode_flags[] MACRO_ADDR;
extern char *g_map_scratch_buffer __attribute__((nosda));
extern char g_str_map_gfx_alloc_name[], g_str_map_hud_alloc_name[];
extern unsigned char g_map_occlusion_buffer[];
extern int load_read_disc_with_pause_pal(void *, int, int);
extern int fast_decompress_pal(void *, void *);
extern void map_decode_occlusion(char *, unsigned char *, int);
extern void map_build_mask_bitmap(u8 *, u8 *, short *);

/* Sets up the map screen: works out the screen-to-map scaling values, then loads and unpacks the level's map picture. */
void map_setup_screen_pal(void)
{
    int i;
    float u0, y0, v0, x1, u1, x0, y1, v1;
    char *scratch, *packed;
    int record_count;
    int none = -1;

    g_map_overlay_state.unk_010 = 1;
    { int i; for (i = 0; i < 21; i++) {
        g_map_overlay_state.offset_x[i] = g_map_overlay_pairs[i][0];
        g_map_overlay_state.zoom[i] = 0.65f;
        g_map_overlay_state.offset_y[i] = g_map_overlay_pairs[i][1];
    } }
    g_map_overlay_state.own_picture = none;
    map_set_current_and_refresh(D_001A7A78_3[0]);
    { int i; for (i = 0; i < 21; i++) {
        float sx, sy;
        x0 = g_map_endpoint_table[i].x0;
        y0 = g_map_endpoint_table[i].y0;
        x1 = g_map_endpoint_table[i].x1;
        y1 = g_map_endpoint_table[i].y1;
        u0 = g_map_endpoint_table[i].u0;
        v0 = g_map_endpoint_table[i].v0;
        u1 = g_map_endpoint_table[i].u1;
        v1 = g_map_endpoint_table[i].v1;
        sx = (u0 - u1) / (x0 - x1);
        sy = (v0 - v1) / (y0 - y1);
        g_map_coefficient_table_2[i].scale_x = sx;
        g_map_coefficient_table_2[i].offset_x = u0 - sx * x0;
        g_map_coefficient_table_2[i].scale_y = sy;
        g_map_coefficient_table_2[i].offset_y = v0 - sy * y0;
    } }
    { int i; for (i = 0; i < 2; i++) {
        float sx, sy;
        x0 = g_ui_map_endpoint_pairs_gp[i].x0;
        y0 = g_ui_map_endpoint_pairs_gp[i].y0;
        x1 = g_ui_map_endpoint_pairs_gp[i].x1;
        y1 = g_ui_map_endpoint_pairs_gp[i].y1;
        u0 = g_ui_map_endpoint_pairs_gp[i].u0;
        v0 = g_ui_map_endpoint_pairs_gp[i].v0;
        u1 = g_ui_map_endpoint_pairs_gp[i].u1;
        v1 = g_ui_map_endpoint_pairs_gp[i].v1;
        sx = (u0 - u1) / (x0 - x1);
        g_ui_map_coefficients_gp[i].scale_x = sx;
        g_ui_map_coefficients_gp[i].offset_x = u0 - sx * x0;
        sy = (v0 - v1) / (y0 - y1);
        g_ui_map_coefficients_gp[i].scale_y = sy;
        g_ui_map_coefficients_gp[i].offset_y = v0 - sy * y0;
    } }
    if ((((MapToc *)D_0014B5C0_1)->files0[g_map_overlay_state.level].size != 0 && !g_map_mode_flags[ITEM_MAPPER])
        || (((MapToc *)D_0014B5C0_1)->files1[g_map_overlay_state.level].size != 0 && g_map_mode_flags[ITEM_MAPPER])) {
        g_map_overlay_state.has_picture = 1;
        if (g_map_mode_flags[ITEM_MAPPER])
            record_count = ((MapToc *)D_0014B5C0_1)->files1[g_map_overlay_state.level].size << 7;
        else
            record_count = ((MapToc *)D_0014B5C0_1)->files0[g_map_overlay_state.level].size << 7;
        scratch = g_map_scratch_buffer;
        packed = scratch + 0x9A800;
        if (g_map_mode_flags[ITEM_MAPPER]) {
            load_read_disc_with_pause_pal(packed, ((MapToc *)D_0014B5C0_1)->files1[g_map_overlay_state.level].sector + ((MapToc *)D_0014B5C0_1)->base, ((MapToc *)D_0014B5C0_1)->files1[g_map_overlay_state.level].size);
            g_map_overlay_state.own_is_full = 1;
        } else {
            load_read_disc_with_pause_pal(packed, ((MapToc *)D_0014B5C0_1)->files0[g_map_overlay_state.level].sector + ((MapToc *)D_0014B5C0_1)->base, ((MapToc *)D_0014B5C0_1)->files0[g_map_overlay_state.level].size);
            g_map_overlay_state.own_is_full = 0;
        }
        g_map_overlay_state.own_picture = gfx_alloc_buffer_slot(packed, record_count, 0x3C00, g_str_map_gfx_alloc_name);
        g_map_overlay_state.own_size = record_count;
        fast_decompress_pal(packed, scratch);
        {
            int size = ((int *)scratch)[1] - ((int *)scratch)[0];
            g_map_overlay_state.rows = hud_alloc_mem(size, 0, g_str_map_hud_alloc_name, 0x2EB);
            FastMemCopy(g_map_overlay_state.rows, scratch + ((int *)scratch)[0], size);
        }
        g_map_overlay_state.rows += 8;
        g_map_overlay_state.row_offsets = g_map_overlay_state.rows;
        {
            int size = ((int *)scratch)[2] - ((int *)scratch)[1];
            g_map_overlay_state.chunks = hud_alloc_mem(size, 0, g_str_map_hud_alloc_name, 0x2FC);
            FastMemCopy(g_map_overlay_state.chunks, scratch + ((int *)scratch)[1], size);
        }
        g_map_overlay_state.row_buffer = hud_alloc_mem(0x1000, 0, g_str_map_hud_alloc_name, 0x303);
        for (i = 0; i < 8; i++) {
            g_map_overlay_state.cached_rows[i].row = -1;
            g_map_overlay_state.cached_rows[i].frame = -1;
            g_map_overlay_state.cached_rows[i].pixels = g_map_overlay_state.row_buffer + (i << 9);
        }
        g_map_overlay_state.mask = hud_alloc_mem(0x8000, 0, g_str_map_hud_alloc_name, 0x30C);
        if (save_test_flag_bit(g_map_overlay_state.level))
            map_decode_occlusion(g_map_overlay_state.mask, g_map_occlusion_buffer + (g_map_overlay_state.level << 11), g_map_overlay_state.chunks);
        else
            map_build_mask_bitmap(g_map_overlay_state.mask, g_map_overlay_state.rows, g_map_overlay_state.row_offsets);
        {
            int i, j;
            float limit = 256.0f, center = 15.5f;
            for (i = 0; i < 32; i++) {
                float dy = center - (float)i;
                float dy2 = dy * dy;
                for (j = 0; j < 32; j++) {
                    float dx = center - (float)j;
                    if (dx * dx + dy2 > limit)
                        g_map_overlay_state.circle[i][j / 8] |= 1 << (j % 8);
                }
            }
        }
    } else {
        g_map_overlay_state.rows = 0;
        g_map_overlay_state.row_buffer = 0;
        g_map_overlay_state.mask = 0;
        g_map_overlay_state.row_offsets = 0;
        g_map_overlay_state.has_picture = 0;
    }
}
