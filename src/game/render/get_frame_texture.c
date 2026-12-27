#include "common.h"
#include "structs/hud.h"
#include "globals/upload_slots.h"

extern HudFrame *g_hud_frames;
extern HudTexture *g_hud_palettes, *g_hud_images;
extern int g_palette_upload_count;
extern UploadSlots g_upload_slots[];
/* Retail reads the allocation cursor absolutely, then updates the same word
   through small data, as in RAC1's GetFrameTex. */
extern int g_vram_cursor;
extern int g_vram_cursor_gp SDATA(D_001A72D0);
extern int g_vram_display_address;

/* Finds a picture in video memory, sending it there first if it is not loaded yet, and gives the drawing setting for it. */
u64 GetFrameTexture(int index)
{
    HudFrame *frame = (HudFrame *)((index << 2) + (u32)g_hud_frames);
    HudTexture *palette = &g_hud_palettes[frame->palette];
    HudTexture *image = &g_hud_images[frame->image];
    int queued = 0;
    int shift, format;
    u64 result;
    u64 paletteWord;

    if (!palette->gs_block || !image->gs_block) {
        UploadSlots *slot = &g_upload_slots[g_palette_upload_count];
        slot->palette = palette->data;
        slot->zero = 0;
        slot->palette_address = 0x3ff0;
        g_upload_slots[g_palette_upload_count].image = palette->data;
        slot->width = 5;
        slot->height = 5;
        slot->image_address = 0x3ff0;
    }
    if (!palette->gs_block) {
        palette->gs_block = g_vram_cursor >> 8;
        g_vram_cursor_gp = g_vram_cursor + 0x400;
        if (g_palette_upload_count < 64) {
            UploadSlots *slot = &g_upload_slots[g_palette_upload_count];
            queued = 1;
            slot->palette = palette->data;
            slot->zero = 0;
            slot->palette_address = palette->gs_block;
        }
    }
    if (!image->gs_block) {
        int base = g_vram_cursor_gp;
        u8 ih = image->height_log2;
        u8 iw = image->width_log2;
        image->gs_block = base >> 8;
        if (ih < iw) {
            ih += iw - ih;
        }
        g_vram_cursor_gp = base + (1 << (ih * 2));
        if (g_palette_upload_count < 64) {
            UploadSlots *slot = &g_upload_slots[g_palette_upload_count];
            queued = 1;
            g_upload_slots[g_palette_upload_count].image = image->data;
            slot->width = image->width_log2;
            slot->height = image->height_log2;
            slot->image_address = image->gs_block;
        }
    }
    if (queued)
        g_palette_upload_count++;
    shift = image->width_log2 - 6;
    if (shift < 0)
        shift = 0;
    format = 0x13;
    if (image->gs_block < (g_vram_display_address >> 8))
        format = 0x1b;
    shift = 1 << shift;
    result = image->gs_block | ((u64)shift << 14);
    result |= (u64)format << 20;
    result |= (u64)image->width_log2 << 26;
    result |= (u64)image->height_log2 << 30;
    paletteWord = (u64)palette->gs_block << 37;
    paletteWord |= (u64)0x8000 << 19;
    result |= paletteWord;
    return result | 0x8000000000000000ULL;
}
