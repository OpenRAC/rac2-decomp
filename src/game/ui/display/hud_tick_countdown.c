#include "common.h"
#include "structs/hud.h"
#include "structs/gs_packet.h"
#include "game/ui.h"
#include "enums/game_mode.h"

extern unsigned int g_hud_countdown_timer __attribute__((sda));

/* Counts a timer down by one until it reaches zero. */
void hud_tick_countdown(void)
{
    if (g_hud_countdown_timer != 0)
        --g_hud_countdown_timer;
}

extern s32 g_weapon_wheel_slot_seven[] __attribute__((sda));
extern s32 g_cutscene_active_flag[] __attribute__((sda));
extern s32 g_hud_z[] __attribute__((sda));
extern s32 g_hud_record_active_a[] __attribute__((sda));
extern s32 g_hud_record_fade[] __attribute__((sda));
extern s32 g_hud_record_timer[] __attribute__((sda));
extern s32 g_current_game_mode[] __attribute__((sda));
extern HudElement g_hud_elements[];

/* Runs the draw function of each of the thirteen HUD records, then fades the HUD overlay in or out. */
void hud_update_record_handlers(void) {
    HudElement *record;
    s32 i;

    if (g_weapon_wheel_slot_seven[1] != 0 || g_cutscene_active_flag[0] != 0) {
        g_weapon_wheel_slot_seven[1] = 0;
        return;
    }
    record = g_hud_elements;
    g_hud_z[0] = 0xFFFFF0;
    for (i = HUD_ELEMENT_COUNT - 1; i >= 0; i--) {
        if (record->draw != 0) {
            record->draw(record);
        }
        record++;
    }
    if ((g_hud_record_active_a[0] != 0 || g_hud_record_fade[0] != 0) && g_current_game_mode[0] == GAME_MODE_PLAY) {
        if (g_hud_record_active_a[0] != 0) {
            g_hud_record_fade[0] += 0x10;
            if (g_hud_record_fade[0] > 0x80) {
                g_hud_record_fade[0] = 0x80;
            }
        } else {
            g_hud_record_fade[0] -= 0x10;
            if (g_hud_record_fade[0] < 0) {
                g_hud_record_fade[0] = 0;
            }
        }
        if (g_hud_record_active_a[0] != 0) {
            g_hud_record_active_a[0]--;
        }
        if (g_hud_record_active_a[0] == 1000) {
            g_hud_record_active_a[0] = 0;
        }
    } else {
        g_hud_record_timer[0] = 100;
    }
}

extern HudIcon *g_hud_icons;
extern HudFrame *g_hud_frames;
extern HudTexture *g_hud_palettes;
extern HudTexture *g_hud_images;

/* Looks up the picture number for an icon and frame, or gives zero when it is missing. */
int GetIconFrame(int key, int index)
{
    int number = hud_find_icon_index(key);
    unsigned short *row = (unsigned short *)(number * 8 + (unsigned int)g_hud_icons);
    if (row[0] == 65535)
        return 0;
    if (index >= row[1])
        return 0;
    {
        unsigned int mask = 0x80000000;
        int offset = row[2] + index;
        short *pair = (short *)(offset * 4 + (unsigned int)*(short *volatile *)&g_hud_frames);
        if (!(g_hud_palettes[pair[0]].data & mask)) {
            return (g_hud_images[pair[1]].data & mask) ? 0 : offset;
        }
    }
    return 0;
}

extern union PacketCursor g_dma_five_quadword_cursor;
extern int g_hud_sprite_depth;
extern int g_screen_offset_x;
extern int g_screen_offset_y;
extern int GetFrameTexture(int);

/* Draws a flat picture on the screen at a pixel position and size, with a see-through amount. */
void hud_draw_sprite(int texture, int x, int y, int width, int height, int alpha)
{
    HudFrame *frame = (HudFrame *)((texture << 2) + (unsigned int)g_hud_frames);
    HudTexture *image = &g_hud_images[frame->image];
    int texture_width = 1 << image->width_log2;
    int texture_height = 1 << image->height_log2;
    int *old_cursor;
    char *packet;
    int texture_word;

    g_dma_five_quadword_cursor.tag->tag = DMA_CNT(5);
    g_dma_five_quadword_cursor.tag->addr = 0;
    g_dma_five_quadword_cursor.tag->vif0 = 0;
    g_dma_five_quadword_cursor.tag->vif1 = VIF_DIRECT(5);
    old_cursor = g_dma_five_quadword_cursor.words;
    g_dma_five_quadword_cursor.words = old_cursor + 4;
    packet = g_dma_five_quadword_cursor.bytes;
    GS_VALUE(packet, 0) = GIF_REGLIST_END(7);
    GS_VALUE(packet, 1) = GS_REGS_SPRITE;
    texture_word = GetFrameTexture(texture);
    GS_VALUE(packet, 2) = texture_word;
    GS_VALUE(packet, 3) = GS_PRIM_SPRITE | GS_PRIM_TEXTURE | GS_PRIM_BLEND | GS_PRIM_UV;
    GS_VALUE(packet, 4) = GS_GREY_WITH_ALPHA(alpha);
    GS_VALUE(packet, 5) = 0;
    GS_VALUE(packet, 6) = GS_XYZ((x << 4) + g_screen_offset_x - 8, (y << 4) + g_screen_offset_y - 8, g_hud_sprite_depth);
    GS_VALUE(packet, 7) = (texture_height << 20) + (texture_width << 4);
    GS_VALUE(packet, 8) = GS_XYZ(((x + width) << 4) + g_screen_offset_x - 8, ((y + height) << 4) + g_screen_offset_y - 8, g_hud_sprite_depth);
    GS_VALUE(packet, 9) = 0;
    g_dma_five_quadword_cursor.addr += 0x50;
}

/* Draws a picture on the screen like the one above, but the picture size is the size given. */
void hud_draw_sprite_sized_texture(int texture, int x, int y, int width, int height, int alpha)
{
    int *old_cursor;
    char *packet;
    int texture_word;

    g_dma_five_quadword_cursor.tag->tag = DMA_CNT(5);
    g_dma_five_quadword_cursor.tag->addr = 0;
    g_dma_five_quadword_cursor.tag->vif0 = 0;
    g_dma_five_quadword_cursor.tag->vif1 = VIF_DIRECT(5);
    old_cursor = g_dma_five_quadword_cursor.words;
    g_dma_five_quadword_cursor.words = old_cursor + 4;
    packet = g_dma_five_quadword_cursor.bytes;
    GS_VALUE(packet, 0) = GIF_REGLIST_END(7);
    GS_VALUE(packet, 1) = GS_REGS_SPRITE;
    texture_word = GetFrameTexture(texture);
    GS_VALUE(packet, 2) = texture_word;
    GS_VALUE(packet, 3) = GS_PRIM_SPRITE | GS_PRIM_TEXTURE | GS_PRIM_BLEND | GS_PRIM_UV;
    GS_VALUE(packet, 4) = GS_GREY_WITH_ALPHA(alpha);
    GS_VALUE(packet, 5) = 0;
    GS_VALUE(packet, 6) = GS_XYZ((x << 4) + g_screen_offset_x - 8, (y << 4) + g_screen_offset_y - 8, g_hud_sprite_depth);
    GS_VALUE(packet, 7) = (height << 20) + (width << 4);
    GS_VALUE(packet, 8) = GS_XYZ(((x + width) << 4) + g_screen_offset_x - 8, ((y + height) << 4) + g_screen_offset_y - 8, g_hud_sprite_depth);
    GS_VALUE(packet, 9) = 0;
    g_dma_five_quadword_cursor.addr += 0x50;
}

/* Draws a picture on the screen at a finer-than-pixel position and size, with a see-through amount. */
void hud_draw_sprite_subpixel_no_color(int texture, int x, int y, int width, int height, int alpha)
{
    HudFrame *frame = (HudFrame *)((texture << 2) + (unsigned int)g_hud_frames);
    HudTexture *image = &g_hud_images[frame->image];
    int texture_width = 1 << image->width_log2;
    int texture_height = 1 << image->height_log2;
    int *old_cursor;
    char *packet;
    int texture_word;

    g_dma_five_quadword_cursor.tag->tag = DMA_CNT(5);
    g_dma_five_quadword_cursor.tag->addr = 0;
    g_dma_five_quadword_cursor.tag->vif0 = 0;
    g_dma_five_quadword_cursor.tag->vif1 = VIF_DIRECT(5);
    old_cursor = g_dma_five_quadword_cursor.words;
    g_dma_five_quadword_cursor.words = old_cursor + 4;
    packet = g_dma_five_quadword_cursor.bytes;
    GS_VALUE(packet, 0) = GIF_REGLIST_END(7);
    GS_VALUE(packet, 1) = GS_REGS_SPRITE;
    texture_word = GetFrameTexture(texture);
    GS_VALUE(packet, 2) = texture_word;
    GS_VALUE(packet, 3) = GS_PRIM_SPRITE | GS_PRIM_TEXTURE | GS_PRIM_BLEND | GS_PRIM_UV;
    GS_VALUE(packet, 4) = GS_GREY_WITH_ALPHA(alpha);
    GS_VALUE(packet, 5) = 0;
    GS_VALUE(packet, 6) = GS_XYZ(x + g_screen_offset_x - 8, y + g_screen_offset_y - 8, g_hud_sprite_depth);
    GS_VALUE(packet, 7) = (texture_height << 20) + (texture_width << 4);
    GS_VALUE(packet, 8) = GS_XYZ(x + width + g_screen_offset_x - 8, y + height + g_screen_offset_y - 8, g_hud_sprite_depth);
    GS_VALUE(packet, 9) = 0;
    g_dma_five_quadword_cursor.addr += 0x50;
}

/* Draws a picture on the screen at a finer-than-pixel position with a chosen colour and see-through amount. */
void DrawHudSpriteSubpixel(int texture, int x, int y, int width, int height, int alpha, unsigned int color)
{
    HudFrame *frame = (HudFrame *)((texture << 2) + (unsigned int)g_hud_frames);
    HudTexture *image = &g_hud_images[frame->image];
    int texture_width = 1 << image->width_log2;
    int texture_height = 1 << image->height_log2;
    int *old_cursor;
    char *packet;
    int texture_word;
    long long rgba;

    g_dma_five_quadword_cursor.tag->tag = DMA_CNT(5);
    g_dma_five_quadword_cursor.tag->addr = 0;
    g_dma_five_quadword_cursor.tag->vif0 = 0;
    g_dma_five_quadword_cursor.tag->vif1 = VIF_DIRECT(5);
    old_cursor = g_dma_five_quadword_cursor.words;
    g_dma_five_quadword_cursor.words = old_cursor + 4;
    packet = g_dma_five_quadword_cursor.bytes;
    GS_VALUE(packet, 0) = GIF_REGLIST_END(7);
    GS_VALUE(packet, 1) = GS_REGS_SPRITE;
    texture_word = GetFrameTexture(texture);
    GS_VALUE(packet, 2) = texture_word;
    GS_VALUE(packet, 3) = GS_PRIM_SPRITE | GS_PRIM_TEXTURE | GS_PRIM_BLEND | GS_PRIM_UV;
    rgba = (unsigned char)color;
    rgba |= (unsigned int)(unsigned char)(color >> 8) << 8;
    rgba |= (long long)(unsigned char)(color >> 16) << 16;
    rgba |= (long long)alpha << 24;
    GS_VALUE(packet, 4) = rgba;
    GS_VALUE(packet, 5) = 0;
    GS_VALUE(packet, 6) = GS_XYZ(x + g_screen_offset_x - 8, y + g_screen_offset_y - 8, g_hud_sprite_depth);
    GS_VALUE(packet, 7) = (texture_height << 20) + (texture_width << 4);
    GS_VALUE(packet, 8) = GS_XYZ(x + width + g_screen_offset_x - 8, y + height + g_screen_offset_y - 8, g_hud_sprite_depth);
    GS_VALUE(packet, 9) = 0;
    g_dma_five_quadword_cursor.addr += 0x50;
}

/* alpha is copied before alpha_or_height is reused for the texture height: retail loads the
   stack argument at the top and sign-extends it in place for the colour word.
   With alpha_or_height used only there, combine folds the load into the extension behind the
   header stores, and the colour loses $v1 to the cursor reloads. */
/* Draws part of a picture on the screen, choosing which piece of the picture to show. */
void hud_draw_sprite_region(long long texture_word, int x, int y, int u_width_log2, int v_height_log2, int width, int height, int u, int v, int alpha_or_height)
{
    int *old_cursor;
    char *packet;
    int alpha = alpha_or_height;

    alpha_or_height = 1 << (v_height_log2 + 4);
    g_dma_five_quadword_cursor.tag->tag = DMA_CNT(5);
    g_dma_five_quadword_cursor.tag->addr = 0;
    g_dma_five_quadword_cursor.tag->vif0 = 0;
    g_dma_five_quadword_cursor.tag->vif1 = VIF_DIRECT(5);
    old_cursor = g_dma_five_quadword_cursor.words;
    g_dma_five_quadword_cursor.words = old_cursor + 4;
    packet = g_dma_five_quadword_cursor.bytes;
    GS_VALUE(packet, 0) = GIF_REGLIST_END(7);
    GS_VALUE(packet, 1) = GS_REGS_SPRITE;
    GS_VALUE(packet, 2) = texture_word;
    GS_VALUE(packet, 3) = GS_PRIM_SPRITE | GS_PRIM_TEXTURE | GS_PRIM_BLEND | GS_PRIM_UV;
    GS_VALUE(packet, 4) = GS_GREY_WITH_ALPHA(alpha);
    GS_VALUE(packet, 5) = u | ((long long)v << 16);
    GS_VALUE(packet, 6) = GS_XYZ(x + g_screen_offset_x - 8, y + g_screen_offset_y - 8, g_hud_sprite_depth);
    GS_VALUE(packet, 7) = (u + (1 << (u_width_log2 + 4))) | ((long long)(v + alpha_or_height) << 16);
    GS_VALUE(packet, 8) = GS_XYZ(x + width + g_screen_offset_x - 8, y + height + g_screen_offset_y - 8, g_hud_sprite_depth);
    GS_VALUE(packet, 9) = 0;
    g_dma_five_quadword_cursor.addr += 0x50;
}

/* The command cursor and the third coordinate word sit at a different address in
   every program, so they are per-level externals named after their level-00 place.
   The retail reaches them with lui+%lo, so they carry no sda attribute here: in this
   -G8 unit the bare symbol form would put them in small data and make the access
   $gp-relative. */
extern union PacketCursor g_dma_five_quadword_cursor;
extern int g_hud_sprite_depth;
extern int g_screen_offset_x;
extern int g_screen_offset_y;
extern int GetFrameTexture(int);

/* Draws a picture between two screen corners, using a chosen part of the picture. */
void hud_draw_quad_uv(int texture, int x0, int y0, int x1, int y1, int u0, int v0, int u1, int v1, int alpha)
{
    int *old_cursor;
    char *packet;
    int texture_word;

    g_dma_five_quadword_cursor.tag->tag = DMA_CNT(5);
    g_dma_five_quadword_cursor.tag->addr = 0;
    g_dma_five_quadword_cursor.tag->vif0 = 0;
    g_dma_five_quadword_cursor.tag->vif1 = VIF_DIRECT(5);
    old_cursor = g_dma_five_quadword_cursor.words;
    g_dma_five_quadword_cursor.words = old_cursor + 4;
    packet = g_dma_five_quadword_cursor.bytes;
    GS_VALUE(packet, 0) = GIF_REGLIST_END(7);
    GS_VALUE(packet, 1) = GS_REGS_SPRITE;
    texture_word = GetFrameTexture(texture);
    GS_VALUE(packet, 2) = texture_word;
    GS_VALUE(packet, 3) = GS_PRIM_SPRITE | GS_PRIM_TEXTURE | GS_PRIM_BLEND | GS_PRIM_UV;
    GS_VALUE(packet, 4) = GS_GREY_WITH_ALPHA(alpha);
    GS_VALUE(packet, 5) = u0 | ((long long)v0 << 16);
    GS_VALUE(packet, 6) = GS_XYZ(x0 + g_screen_offset_x - 8, y0 + g_screen_offset_y - 8, g_hud_sprite_depth);
    GS_VALUE(packet, 7) = u1 | ((long long)v1 << 16);
    GS_VALUE(packet, 8) = GS_XYZ(x1 + g_screen_offset_x - 8, y1 + g_screen_offset_y - 8, g_hud_sprite_depth);
    GS_VALUE(packet, 9) = 0;
    g_dma_five_quadword_cursor.addr += 0x50;
}
