#include "common.h"
typedef struct {
    float vertices[16];
    u32 colors[4];
    float uv[8];
    u64 regs[4];
} MuseumPacket;
extern int g_flicker_sprite_frame[] __attribute__((sda));
extern float g_flicker_uv_table[8] __attribute__((sda));
extern struct { char pad[0x158]; short texture; } g_screen_adjust_offsets;
extern int g_vram_fb_offset;
extern int func_002F4BA8(int);
extern void gfx_l30_draw_facing_sprite(void *,void *,float,float);
/* Draws a flickering sprite at the object's position, with texture coordinates that change over time. */
void gfx_draw_flicker_sprite(char *moby) {
    MuseumPacket packet;
    int uv_index=g_flicker_sprite_frame[0] >> 1;
    int width_log2,height_log2;
    packet.uv[0]=g_flicker_uv_table[uv_index&7];
    packet.uv[1]=g_flicker_uv_table[(uv_index+=2)&7];
    packet.uv[2]=g_flicker_uv_table[(uv_index+=3)&7];
    packet.uv[3]=1.0f-g_flicker_uv_table[(uv_index+=1)&7];
    packet.uv[4]=1.0f-g_flicker_uv_table[(uv_index+=1)&7];
    packet.uv[5]=g_flicker_uv_table[(uv_index+=2)&7];
    packet.uv[6]=1.0f-g_flicker_uv_table[(uv_index+=1)&7];
    packet.uv[7]=1.0f-g_flicker_uv_table[(uv_index+=1)&7];
    packet.colors[3]=packet.colors[2]=packet.colors[1]=packet.colors[0]=0x60808080;
    width_log2=func_002F4BA8(g_screen_adjust_offsets.texture);
    height_log2=func_002F4BA8(0x200);
    packet.regs[1]=((s64)g_vram_fb_offset>>8);
    packet.regs[1] |= ((s64)(g_screen_adjust_offsets.texture>>6)<<14);
    packet.regs[1] |= ((s64)width_log2<<26);
    packet.regs[1] |= ((s64)height_log2<<30);
    packet.regs[2]=0x60;
    packet.regs[3]=0x4000000048LL;
    packet.regs[0]=0;
    gfx_l30_draw_facing_sprite(moby+0x10,&packet,6.0f,0.08f);
}
