#include "names.h"
/* Map screen setup: UI map coefficients, then load and unpack the level map.
 * Own unit for -G64 small data and the SN la-addend assembler option. */
#include "common.h"
#include "enums/item_id.h"
extern unsigned int save_test_flag_bit(int);
extern int g_map_overlay_state[];
extern int g_current_map_index_small[] __attribute__((sda));
typedef struct { int sector, size; } MapFile;
typedef struct {
    char pad0[0x36C];
    int base;           /* 0x36C */
    char pad370[0x14F0 - 0x370];
    MapFile files0[28]; /* 0x14F0 */
    MapFile files1[28]; /* 0x15D0 */
} MapToc;
extern char g_copy_setup_data_bytes[];
typedef struct { float x0, y0, x1, y1, u0, v0, u1, v1; } UiMapEndpoints;
typedef struct { float ax, bx, ay, by; } UiMapCoefficients;
extern int g_map_overlay_pairs[][2];
extern UiMapEndpoints g_map_endpoint_table[];
extern UiMapCoefficients g_map_coefficient_table_2[];
extern UiMapEndpoints D_001A93D0_gp[2] SDATA(D_001A93D0);
extern UiMapCoefficients D_001A9428_gp[2] SDATA(D_001A9428);
extern unsigned char g_item_owned_flags[] MACRO_ADDR;
extern char *g_map_scratch_buffer __attribute__((nosda));
extern char g_str_map_gfx_alloc_name[], g_str_map_hud_alloc_name[];
extern unsigned char g_map_occlusion_data[];
extern void map_set_current_and_refresh(int);
extern int load_read_disc_with_pause(void *, int, int);
extern int gfx_alloc_buffer_slot(void *, int, int, char *);
extern int fast_decompress(void *, void *);
extern void *hud_alloc_mem(int, int, char *, int);
extern void FastMemCopy(void *, void *, int);
extern void map_decode_occlusion(char *, unsigned char *, int);
extern void map_build_mask_bitmap(u8 *, u8 *, short *);

/* Sets up the map screen: works out the screen-to-map scaling values, then loads and unpacks the level's map picture. */
void map_setup_screen(void)
{
    int i;
    float u0, y0, v0, x1, u1, x0, y1, v1;
    char *scratch, *packed;
    int record_count;
    int none = -1;

    g_map_overlay_state[4] = 1;
    { int i; for (i = 0; i < 21; i++) {
        g_map_overlay_state[0x108 / 4 + i] = g_map_overlay_pairs[i][0];
        ((float *)g_map_overlay_state)[0xB4 / 4 + i] = 0.65f;
        g_map_overlay_state[0x15C / 4 + i] = g_map_overlay_pairs[i][1];
    } }
    g_map_overlay_state[0x238 / 4] = none;
    map_set_current_and_refresh(g_current_map_index_small[0]);
    { int i; for (i = 0; i < 21; i++) {
        float scale_x, scale_y;
        x0 = g_map_endpoint_table[i].x0;
        y0 = g_map_endpoint_table[i].y0;
        x1 = g_map_endpoint_table[i].x1;
        y1 = g_map_endpoint_table[i].y1;
        u0 = g_map_endpoint_table[i].u0;
        v0 = g_map_endpoint_table[i].v0;
        u1 = g_map_endpoint_table[i].u1;
        v1 = g_map_endpoint_table[i].v1;
        scale_x = (u0 - u1) / (x0 - x1);
        scale_y = (v0 - v1) / (y0 - y1);
        g_map_coefficient_table_2[i].bx = scale_x;
        g_map_coefficient_table_2[i].ax = u0 - scale_x * x0;
        g_map_coefficient_table_2[i].by = scale_y;
        g_map_coefficient_table_2[i].ay = v0 - scale_y * y0;
    } }
    { int i; for (i = 0; i < 2; i++) {
        float scale_x, scale_y;
        x0 = D_001A93D0_gp[i].x0;
        y0 = D_001A93D0_gp[i].y0;
        x1 = D_001A93D0_gp[i].x1;
        y1 = D_001A93D0_gp[i].y1;
        u0 = D_001A93D0_gp[i].u0;
        v0 = D_001A93D0_gp[i].v0;
        u1 = D_001A93D0_gp[i].u1;
        v1 = D_001A93D0_gp[i].v1;
        scale_x = (u0 - u1) / (x0 - x1);
        D_001A9428_gp[i].bx = scale_x;
        D_001A9428_gp[i].ax = u0 - scale_x * x0;
        scale_y = (v0 - v1) / (y0 - y1);
        D_001A9428_gp[i].by = scale_y;
        D_001A9428_gp[i].ay = v0 - scale_y * y0;
    } }
    if ((((MapToc *)g_copy_setup_data_bytes)->files0[g_map_overlay_state[0x230 / 4]].size != 0 && !g_item_owned_flags[ITEM_MAPPER])
        || (((MapToc *)g_copy_setup_data_bytes)->files1[g_map_overlay_state[0x230 / 4]].size != 0 && g_item_owned_flags[ITEM_MAPPER])) {
        g_map_overlay_state[0x28 / 4] = 1;
        if (g_item_owned_flags[ITEM_MAPPER])
            record_count = ((MapToc *)g_copy_setup_data_bytes)->files1[g_map_overlay_state[0x230 / 4]].size << 7;
        else
            record_count = ((MapToc *)g_copy_setup_data_bytes)->files0[g_map_overlay_state[0x230 / 4]].size << 7;
        scratch = g_map_scratch_buffer;
        packed = scratch + 0x9A800;
        if (g_item_owned_flags[ITEM_MAPPER]) {
            load_read_disc_with_pause(packed, ((MapToc *)g_copy_setup_data_bytes)->files1[g_map_overlay_state[0x230 / 4]].sector + ((MapToc *)g_copy_setup_data_bytes)->base, ((MapToc *)g_copy_setup_data_bytes)->files1[g_map_overlay_state[0x230 / 4]].size);
            g_map_overlay_state[0x23C / 4] = 1;
        } else {
            load_read_disc_with_pause(packed, ((MapToc *)g_copy_setup_data_bytes)->files0[g_map_overlay_state[0x230 / 4]].sector + ((MapToc *)g_copy_setup_data_bytes)->base, ((MapToc *)g_copy_setup_data_bytes)->files0[g_map_overlay_state[0x230 / 4]].size);
            g_map_overlay_state[0x23C / 4] = 0;
        }
        g_map_overlay_state[0x238 / 4] = gfx_alloc_buffer_slot(packed, record_count, 0x3C00, g_str_map_gfx_alloc_name);
        g_map_overlay_state[0x240 / 4] = record_count;
        fast_decompress(packed, scratch);
        {
            int size = ((int *)scratch)[1] - ((int *)scratch)[0];
            g_map_overlay_state[0] = (int)hud_alloc_mem(size, 0, g_str_map_hud_alloc_name, 0x2EB);
            FastMemCopy((void *)g_map_overlay_state[0], scratch + ((int *)scratch)[0], size);
        }
        g_map_overlay_state[0] += 8;
        g_map_overlay_state[1] = g_map_overlay_state[0];
        {
            int size = ((int *)scratch)[2] - ((int *)scratch)[1];
            g_map_overlay_state[5] = (int)hud_alloc_mem(size, 0, g_str_map_hud_alloc_name, 0x2FC);
            FastMemCopy((void *)g_map_overlay_state[5], scratch + ((int *)scratch)[1], size);
        }
        g_map_overlay_state[2] = (int)hud_alloc_mem(0x1000, 0, g_str_map_hud_alloc_name, 0x303);
        for (i = 0; i < 8; i++) {
            g_map_overlay_state[0x30 / 4 + i * 4] = -1;
            g_map_overlay_state[0x34 / 4 + i * 4] = -1;
            g_map_overlay_state[0x38 / 4 + i * 4] = g_map_overlay_state[2] + (i << 9);
        }
        g_map_overlay_state[3] = (int)hud_alloc_mem(0x8000, 0, g_str_map_hud_alloc_name, 0x30C);
        if (save_test_flag_bit(g_map_overlay_state[0x230 / 4]))
            map_decode_occlusion((char *)g_map_overlay_state[3], g_map_occlusion_data + (g_map_overlay_state[0x230 / 4] << 11), g_map_overlay_state[5]);
        else
            map_build_mask_bitmap((u8 *)g_map_overlay_state[3], (u8 *)g_map_overlay_state[0], (short *)g_map_overlay_state[1]);
        {
            int i, j;
            float limit = 256.0f, center = 15.5f;
            for (i = 0; i < 32; i++) {
                float dy = center - (float)i;
                float dy2 = dy * dy;
                for (j = 0; j < 32; j++) {
                    float dx = center - (float)j;
                    if (dx * dx + dy2 > limit)
                        ((u8 *)g_map_overlay_state + 0x1B0)[j / 8 + (i << 2)] |= 1 << (j % 8);
                }
            }
        }
    } else {
        g_map_overlay_state[0] = 0;
        g_map_overlay_state[2] = 0;
        g_map_overlay_state[3] = 0;
        g_map_overlay_state[1] = 0;
        g_map_overlay_state[0x28 / 4] = 0;
    }
}
