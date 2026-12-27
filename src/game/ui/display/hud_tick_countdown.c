#include "common.h"
#include "structs/gs_packet.h"
#include "enums/game_mode.h"

extern unsigned int g_hud_countdown_timer __attribute__((sda));

/* Counts a timer down by one until it reaches zero. */
void hud_tick_countdown(void)
{
    if (g_hud_countdown_timer != 0)
        --g_hud_countdown_timer;
}

typedef struct Task {
    u8 pad00[0x18];
    void (*update)(struct Task *);
    u8 pad1C[0x90 - 0x1C];
} Task;

extern s32 g_weapon_wheel_slot_seven[] __attribute__((sda));
extern s32 g_cutscene_active_flag[] __attribute__((sda));
extern s32 g_hud_sprite_color_word[] __attribute__((sda));
extern s32 g_hud_record_active_a[] __attribute__((sda));
extern s32 g_hud_record_fade[] __attribute__((sda));
extern s32 g_hud_record_timer[] __attribute__((sda));
extern s32 g_current_game_mode[] __attribute__((sda));
extern Task g_hud_elements[];

/* Runs the update function of each of the thirteen HUD records, then fades the HUD overlay in or out. */
void hud_update_record_handlers(void) {
    Task *record;
    s32 i;

    if (g_weapon_wheel_slot_seven[1] != 0 || g_cutscene_active_flag[0] != 0) {
        g_weapon_wheel_slot_seven[1] = 0;
        return;
    }
    record = g_hud_elements;
    g_hud_sprite_color_word[0] = 0xFFFFF0;
    for (i = 12; i >= 0; i--) {
        if (record->update != 0) {
            record->update(record);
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

extern int hud_find_entry_index(int);
extern unsigned short *g_hud_element_table;
extern short *g_hud_texture_pair_table;
extern unsigned int *g_hud_group_entries_b;
extern unsigned int *g_hud_group_entries_a;

/* Looks up the picture number for an icon and frame, or gives zero when it is missing. */
int GetIconFrame(int key, int index)
{
    int number = hud_find_entry_index(key);
    unsigned short *row = (unsigned short *)(number * 8 + (unsigned int)g_hud_element_table);
    if (row[0] == 65535)
        return 0;
    if (index >= row[1])
        return 0;
    {
        unsigned int mask = 0x80000000;
        int offset = row[2] + index;
        short *pair = (short *)(offset * 4 + (unsigned int)*(short *volatile *)&g_hud_texture_pair_table);
        if (!(g_hud_group_entries_b[pair[0] * 2] & mask)) {
            return (g_hud_group_entries_a[pair[1] * 2] & mask) ? 0 : offset;
        }
    }
    return 0;
}


extern int *g_dma_five_quadword_cursor;
extern int g_hud_sprite_depth;
extern int g_screen_offset_x;
extern int g_screen_offset_y;
extern int GetFrameTexture(int);

/* Draws a flat picture on the screen at a pixel position and size, with a see-through amount. */
void hud_draw_sprite(int texture, int x, int y, int width, int height, int alpha)
{
    short *texture_pair = (short *)((texture << 2) + (unsigned int)g_hud_texture_pair_table);
    unsigned char *entry = (unsigned char *)((unsigned int)g_hud_group_entries_a + (texture_pair[1] << 3));
    int texture_width = 1 << entry[6];
    int texture_height = 1 << entry[7];
    int *old_cursor;
    char *packet;
    int texture_word;

    *(int *)g_dma_five_quadword_cursor = DMA_CNT(5);
    *(int *)((char *)g_dma_five_quadword_cursor + 4) = 0;
    *(int *)((char *)g_dma_five_quadword_cursor + 8) = 0;
    *(int *)((char *)g_dma_five_quadword_cursor + 0xC) = VIF_DIRECT(5);
    old_cursor = g_dma_five_quadword_cursor;
    g_dma_five_quadword_cursor = old_cursor + 4;
    packet = (char *)g_dma_five_quadword_cursor;
    *(long long *)(old_cursor + 4) = 0x7400000000008001LL;
    *(long long *)(packet + 8) = GS_REGS_SPRITE;
    texture_word = GetFrameTexture(texture);
    *(long long *)(packet + 16) = texture_word;
    *(long long *)(packet + 24) = 0x156;
    *(long long *)(packet + 32) = ((long long)alpha << 24) | 0x7F7F7F;
    *(long long *)(packet + 40) = 0;
    *(long long *)(packet + 48) = ((x << 4) + g_screen_offset_x - 8) | ((long long)((y << 4) + g_screen_offset_y - 8) << 16) | ((long long)g_hud_sprite_depth << 32);
    *(long long *)(packet + 56) = (texture_height << 20) + (texture_width << 4);
    *(long long *)(packet + 64) = (((x + width) << 4) + g_screen_offset_x - 8) | ((long long)(((y + height) << 4) + g_screen_offset_y - 8) << 16) | ((long long)g_hud_sprite_depth << 32);
    *(long long *)(packet + 72) = 0;
    g_dma_five_quadword_cursor = (int *)((char *)g_dma_five_quadword_cursor + 0x50);
}


/* Draws a picture on the screen like the one above, but the picture size is the size given. */
void hud_draw_sprite_sized_texture(int texture, int x, int y, int width, int height, int alpha)
{
    int *old_cursor;
    char *packet;
    int texture_word;

    *(int *)g_dma_five_quadword_cursor = DMA_CNT(5);
    *(int *)((char *)g_dma_five_quadword_cursor + 4) = 0;
    *(int *)((char *)g_dma_five_quadword_cursor + 8) = 0;
    *(int *)((char *)g_dma_five_quadword_cursor + 0xC) = VIF_DIRECT(5);
    old_cursor = g_dma_five_quadword_cursor;
    g_dma_five_quadword_cursor = old_cursor + 4;
    packet = (char *)g_dma_five_quadword_cursor;
    *(long long *)(old_cursor + 4) = 0x7400000000008001LL;
    *(long long *)(packet + 8) = GS_REGS_SPRITE;
    texture_word = GetFrameTexture(texture);
    *(long long *)(packet + 16) = texture_word;
    *(long long *)(packet + 24) = 0x156;
    *(long long *)(packet + 32) = ((long long)alpha << 24) | 0x7F7F7F;
    *(long long *)(packet + 40) = 0;
    *(long long *)(packet + 48) = ((x << 4) + g_screen_offset_x - 8) | ((long long)((y << 4) + g_screen_offset_y - 8) << 16) | ((long long)g_hud_sprite_depth << 32);
    *(long long *)(packet + 56) = (height << 20) + (width << 4);
    *(long long *)(packet + 64) = (((x + width) << 4) + g_screen_offset_x - 8) | ((long long)(((y + height) << 4) + g_screen_offset_y - 8) << 16) | ((long long)g_hud_sprite_depth << 32);
    *(long long *)(packet + 72) = 0;
    g_dma_five_quadword_cursor = (int *)((char *)g_dma_five_quadword_cursor + 0x50);
}


/* Draws a picture on the screen at a finer-than-pixel position and size, with a see-through amount. */
void hud_draw_sprite_subpixel_no_color(int texture, int x, int y, int width, int height, int alpha)
{
    short *texture_pair = (short *)((texture << 2) + (unsigned int)g_hud_texture_pair_table);
    unsigned char *entry = (unsigned char *)((unsigned int)g_hud_group_entries_a + (texture_pair[1] << 3));
    int texture_width = 1 << entry[6];
    int texture_height = 1 << entry[7];
    int *old_cursor;
    char *packet;
    int texture_word;

    *(int *)g_dma_five_quadword_cursor = DMA_CNT(5);
    *(int *)((char *)g_dma_five_quadword_cursor + 4) = 0;
    *(int *)((char *)g_dma_five_quadword_cursor + 8) = 0;
    *(int *)((char *)g_dma_five_quadword_cursor + 0xC) = VIF_DIRECT(5);
    old_cursor = g_dma_five_quadword_cursor;
    g_dma_five_quadword_cursor = old_cursor + 4;
    packet = (char *)g_dma_five_quadword_cursor;
    *(long long *)(old_cursor + 4) = 0x7400000000008001LL;
    *(long long *)(packet + 8) = GS_REGS_SPRITE;
    texture_word = GetFrameTexture(texture);
    *(long long *)(packet + 16) = texture_word;
    *(long long *)(packet + 24) = 0x156;
    *(long long *)(packet + 32) = ((long long)alpha << 24) | 0x7F7F7F;
    *(long long *)(packet + 40) = 0;
    *(long long *)(packet + 48) = (x + g_screen_offset_x - 8) | ((long long)(y + g_screen_offset_y - 8) << 16) | ((long long)g_hud_sprite_depth << 32);
    *(long long *)(packet + 56) = (texture_height << 20) + (texture_width << 4);
    *(long long *)(packet + 64) = (x + width + g_screen_offset_x - 8) | ((long long)(y + height + g_screen_offset_y - 8) << 16) | ((long long)g_hud_sprite_depth << 32);
    *(long long *)(packet + 72) = 0;
    g_dma_five_quadword_cursor = (int *)((char *)g_dma_five_quadword_cursor + 0x50);
}

/* Draws a picture on the screen at a finer-than-pixel position with a chosen colour and see-through amount. */
void DrawHudSpriteSubpixel(int texture, int x, int y, int width, int height, int alpha, unsigned int color)
{
    short *texture_pair = (short *)((texture << 2) + (unsigned int)g_hud_texture_pair_table);
    unsigned char *entry = (unsigned char *)((unsigned int)g_hud_group_entries_a + (texture_pair[1] << 3));
    int texture_width = 1 << entry[6];
    int texture_height = 1 << entry[7];
    int *old_cursor;
    char *packet;
    int texture_word;
    long long rgba;

    *(int *)g_dma_five_quadword_cursor = DMA_CNT(5);
    *(int *)((char *)g_dma_five_quadword_cursor + 4) = 0;
    *(int *)((char *)g_dma_five_quadword_cursor + 8) = 0;
    *(int *)((char *)g_dma_five_quadword_cursor + 0xC) = VIF_DIRECT(5);
    old_cursor = g_dma_five_quadword_cursor;
    g_dma_five_quadword_cursor = old_cursor + 4;
    packet = (char *)g_dma_five_quadword_cursor;
    *(long long *)(old_cursor + 4) = 0x7400000000008001LL;
    *(long long *)(packet + 8) = GS_REGS_SPRITE;
    texture_word = GetFrameTexture(texture);
    *(long long *)(packet + 16) = texture_word;
    *(long long *)(packet + 24) = 0x156;
    rgba = (unsigned char)color;
    rgba |= (unsigned int)(unsigned char)(color >> 8) << 8;
    rgba |= (long long)(unsigned char)(color >> 16) << 16;
    rgba |= (long long)alpha << 24;
    *(long long *)(packet + 32) = rgba;
    *(long long *)(packet + 40) = 0;
    *(long long *)(packet + 48) = (x + g_screen_offset_x - 8) | ((long long)(y + g_screen_offset_y - 8) << 16) | ((long long)g_hud_sprite_depth << 32);
    *(long long *)(packet + 56) = (texture_height << 20) + (texture_width << 4);
    *(long long *)(packet + 64) = (x + width + g_screen_offset_x - 8) | ((long long)(y + height + g_screen_offset_y - 8) << 16) | ((long long)g_hud_sprite_depth << 32);
    *(long long *)(packet + 72) = 0;
    g_dma_five_quadword_cursor = (int *)((char *)g_dma_five_quadword_cursor + 0x50);
}

/* alpha is copied before a9 is reused for the texture height: retail loads the
   stack argument at the top and sign-extends it in place for the colour word.
   With a9 used only there, combine folds the load into the extension behind the
   header stores, and the colour loses $v1 to the cursor reloads. */
/* Draws part of a picture on the screen, choosing which piece of the picture to show. */
void hud_draw_sprite_region(long long texture_word, int x, int y, int u_width_log2, int v_height_log2, int width, int height, int u, int v, int a9)
{
    int *old_cursor;
    char *packet;
    int alpha = a9;

    a9 = 1 << (v_height_log2 + 4);
    *(int *)g_dma_five_quadword_cursor = DMA_CNT(5);
    *(int *)((char *)g_dma_five_quadword_cursor + 4) = 0;
    *(int *)((char *)g_dma_five_quadword_cursor + 8) = 0;
    *(int *)((char *)g_dma_five_quadword_cursor + 0xC) = VIF_DIRECT(5);
    old_cursor = g_dma_five_quadword_cursor;
    g_dma_five_quadword_cursor = old_cursor + 4;
    packet = (char *)g_dma_five_quadword_cursor;
    *(long long *)(old_cursor + 4) = 0x7400000000008001LL;
    *(long long *)(packet + 8) = GS_REGS_SPRITE;
    *(long long *)(packet + 16) = texture_word;
    *(long long *)(packet + 24) = 0x156;
    *(long long *)(packet + 32) = ((long long)alpha << 24) | 0x7F7F7F;
    *(long long *)(packet + 40) = u | ((long long)v << 16);
    *(long long *)(packet + 48) = (x + g_screen_offset_x - 8) | ((long long)(y + g_screen_offset_y - 8) << 16) | ((long long)g_hud_sprite_depth << 32);
    *(long long *)(packet + 56) = (u + (1 << (u_width_log2 + 4))) | ((long long)(v + a9) << 16);
    *(long long *)(packet + 64) = (x + width + g_screen_offset_x - 8) | ((long long)(y + height + g_screen_offset_y - 8) << 16) | ((long long)g_hud_sprite_depth << 32);
    *(long long *)(packet + 72) = 0;
    g_dma_five_quadword_cursor = (int *)((char *)g_dma_five_quadword_cursor + 0x50);
}


/* The command cursor and the third coordinate word sit at a different address in
   every program, so they are per-level externals named after their level-00 place.
   The retail reaches them with lui+%lo, so they carry no sda attribute here: in this
   -G8 unit the bare symbol form would put them in small data and make the access
   $gp-relative. */
extern int *g_dma_five_quadword_cursor;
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

    *(int *)g_dma_five_quadword_cursor = DMA_CNT(5);
    *(int *)((char *)g_dma_five_quadword_cursor + 4) = 0;
    *(int *)((char *)g_dma_five_quadword_cursor + 8) = 0;
    *(int *)((char *)g_dma_five_quadword_cursor + 0xC) = VIF_DIRECT(5);
    old_cursor = g_dma_five_quadword_cursor;
    g_dma_five_quadword_cursor = old_cursor + 4;
    packet = (char *)g_dma_five_quadword_cursor;
    *(long long *)(old_cursor + 4) = 0x7400000000008001LL;
    *(long long *)(packet + 8) = GS_REGS_SPRITE;
    texture_word = GetFrameTexture(texture);
    *(long long *)(packet + 16) = texture_word;
    *(long long *)(packet + 24) = 0x156;
    *(long long *)(packet + 32) = ((long long)alpha << 24) | 0x7F7F7F;
    *(long long *)(packet + 40) = u0 | ((long long)v0 << 16);
    *(long long *)(packet + 48) = (x0 + g_screen_offset_x - 8) | ((long long)(y0 + g_screen_offset_y - 8) << 16) | ((long long)g_hud_sprite_depth << 32);
    *(long long *)(packet + 56) = u1 | ((long long)v1 << 16);
    *(long long *)(packet + 64) = (x1 + g_screen_offset_x - 8) | ((long long)(y1 + g_screen_offset_y - 8) << 16) | ((long long)g_hud_sprite_depth << 32);
    *(long long *)(packet + 72) = 0;
    g_dma_five_quadword_cursor = (int *)((char *)g_dma_five_quadword_cursor + 0x50);
}
