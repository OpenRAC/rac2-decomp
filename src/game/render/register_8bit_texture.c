#include "common.h"

/* QueueGsTextureUpload: builds the 64-bit GS word for a texture upload and, while the queue has room, records the upload in the next slot. */
typedef struct {
    u32 clut_source;
    u16 half4;
    u16 cbp;
    u32 pixel_source;
    u8 tw;
    u8 th;
    u16 tbp;
} GsTextureUploadSlot;

extern GsTextureUploadSlot g_upload_slots[];
extern u32 g_palette_upload_count __attribute__((sda));

/* Builds the GS TEX0 value of an 8-bit texture of size 2^width_log2 by 2^height_log2, with its
   pixels and palette at the given VRAM addresses. While the 64-entry upload table has room, also
   queues the upload of the palette and pixel data. Returns the TEX0 value. */
u64 register_8bit_texture(int width_log2, int height_log2, u32 clut_data, u32 texel_data, int clut_address, int texel_address)
{
    int buffer_width;
    u64 tex0;
    u64 format_bits;
    u64 clut_bits;
    u64 result;
    int count;

    buffer_width = width_log2 - 6;
    buffer_width = (buffer_width >= 0) ? buffer_width : 0;
    buffer_width = 1 << buffer_width;
    tex0 = (u64)buffer_width << 14;
    tex0 |= (u64)(texel_address >> 8);
    format_bits = (u64)width_log2 << 26;
    format_bits |= 0x01300000;
    tex0 |= format_bits;
    tex0 |= (u64)height_log2 << 30;
    clut_bits = (u64)(clut_address >> 8) << 37;
    clut_bits |= 0x400000000ULL;
    tex0 |= clut_bits;
    result = tex0 | 0x8000000000000000ULL;
    count = g_palette_upload_count;
    if (count < 0x40) {
        g_upload_slots[count].clut_source = clut_data;
        g_upload_slots[count].cbp = clut_address >> 8;
        g_upload_slots[count].half4 = 0;
        g_upload_slots[count].pixel_source = texel_data;
        g_upload_slots[count].tw = width_log2;
        g_upload_slots[count].th = height_log2;
        g_upload_slots[count].tbp = texel_address >> 8;
        g_palette_upload_count = count + 1;
    }
    return result;
}
