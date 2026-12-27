#include "common.h"
#include "globals/upload_slots.h"

extern UploadSlots g_upload_slots[];
extern u32 g_palette_upload_count __attribute__((sda));

/* Builds the GS TEX0 value of an 8-bit texture of size 2^width_log2 by 2^height_log2, with its
   pixels and palette at the given VRAM addresses. While the 64-entry upload table has room, also
   queues the upload of the palette and pixel data. Returns the TEX0 value. */
u64 register_8bit_texture(int width_log2, int height_log2, void *clut_data, void *texel_data, int clut_address, int texel_address)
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
        g_upload_slots[count].palette = clut_data;
        g_upload_slots[count].palette_address = clut_address >> 8;
        g_upload_slots[count].zero = 0;
        g_upload_slots[count].image = texel_data;
        g_upload_slots[count].width = width_log2;
        g_upload_slots[count].height = height_log2;
        g_upload_slots[count].image_address = texel_address >> 8;
        g_palette_upload_count = count + 1;
    }
    return result;
}
