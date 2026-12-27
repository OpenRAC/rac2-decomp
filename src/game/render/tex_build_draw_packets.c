#include "common.h"

typedef struct {
    u64 data;
    u64 tag1;
    u64 tag2;
} TexPacketsPacket;

extern int g_render_group_count MACRO_ADDR;
extern void *g_render_group_ptr MACRO_ADDR;
extern u64 g_tex_fill_table[] MACRO_ADDR;
extern TexPacketsPacket g_tex_draw_packets[];
extern u64 g_gs_register_packet_data __attribute__((sda));
extern char *g_moby_classes[];
extern void tex_relocate_render_groups(void *, int, void *);

/* Builds a list of draw packets from the loaded texture words and sends them off to be drawn. */
void tex_build_draw_packets(void *param)
{
    int i;

    for (i = 0; i < g_render_group_count; i++) {
        g_tex_draw_packets[i].data = g_tex_fill_table[i];
        g_tex_draw_packets[i].tag1 = 0x0000FFA0000000E0ULL;
        g_tex_draw_packets[i].tag2 = 0x0040000400004000ULL;
    }
    tex_relocate_render_groups(g_render_group_ptr, 0, &g_gs_register_packet_data);
    g_moby_classes[0][9] = g_moby_classes[0][8];
}
