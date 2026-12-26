#include "common.h"
#include "structs/gs_packet.h"
/* tex_get_effect_descriptor_us2, the USA v2.00 copy of GetEffectTextureDescriptor: the same C, where the entry has u8 width and
 * height at 0xC/0xD and an s16 format at 0xE, and the allocator stops past 0x3FF000. Measured notes:
 * - base is reused as the second upload pointer. That makes it global, so local-alloc serves height_bits
 *   before texel and retail's a2/a3 follow; base takes texel's register by preference, and count falls to t0.
 * - Assigning that pointer inside the store computes the destination address first (needed for v0/v1 there).
 * - (unsigned short)(w + h): zero_extend:HI loads that CSE does not merge with the SI load of shift.
 * - alpha_bit and sign_bit are set before the test: update_equiv_regs sinks them to their single uses.
 * - final is a fresh local live out of the block, so its `or` issues before the lui of the limit. */


typedef unsigned long TextureBits;
typedef struct {
    TextureBits bits;
    unsigned short first_offset;
    unsigned short second_offset;
    unsigned char width_shift;
    unsigned char height_shift;
    short format;
} TextureEntry;


extern int g_vram_cursor;
extern int g_vram_display_address;
extern int g_vram_zbuffer_address;
extern int g_vram_fb_offset __attribute__((sda));
extern TextureBits g_screen_copy_256_tex0 __attribute__((sda));
extern TextureBits g_screen_copy_64_tex0 __attribute__((sda));
extern int g_display_t8h_clut_address __attribute__((sda));
extern char *g_dma_tag_write_cursor;
extern char g_gfx_clear_packet_c[];
extern char g_gfx_clear_packet_d[];
extern TextureEntry g_effect_texture_entries[];
extern int g_effect_texture_upload_count;
extern char *g_effect_texture_data_base;
extern char g_effect_texture_upload_queue[];

/* Incremental descriptor construction follows RAC1 draw.c (GPL-3.0).
 * Resolve a cached texture descriptor, allocating VRAM and queuing its upload
 * when necessary. Negative identifiers select the render-target descriptors. */
TextureBits tex_get_effect_descriptor_us2(int id)
{
    if (id < 0) {
        if (id == -5)
            return (g_vram_zbuffer_address >> 8) | 0x27020000UL | (0xC800UL << 19);
        if (id == -8) {
            TextureBits frame = (g_vram_display_address >> 8) | 0x25B20000UL;
            TextureBits palette = ((TextureBits)g_display_t8h_clut_address << 37) | (0xC800UL << 19);
            return frame | palette | (0x8000UL << 46);
        }
        if (id == -7)
            return (g_vram_fb_offset >> 8) | 0x24020000UL | (0xC800UL << 19);
        if (id == -6)
            return (g_vram_display_address >> 8) | 0x24020000UL | (0xC800UL << 19);
        if ((unsigned int)(id + 2) < 2) {
            int base;
            TextureBits result;
            TextureBits frame;
            if (g_screen_copy_256_tex0 != 0)
                return g_screen_copy_256_tex0;
            base = (g_vram_cursor + 0x1FFF) & -0x2000;
            g_vram_cursor = base + 0x20000;
            frame = (base >> 13) | 0x02040000;
            result = (base >> 8) | 0x20210000UL | (0xC000UL << 19);
            *(int *)(g_dma_tag_write_cursor + 0) = DMA_CNT(3);
            *(int *)(g_dma_tag_write_cursor + 4) = 0;
            *(int *)(g_dma_tag_write_cursor + 8) = 0;
            *(int *)(g_dma_tag_write_cursor + 0xC) = VIF_DIRECT(3);
            *(int *)(g_dma_tag_write_cursor + 0x10) = 0x8001;
            *(int *)(g_dma_tag_write_cursor + 0x14) = 0x20000000;
            *(int *)(g_dma_tag_write_cursor + 0x18) = 0xEE;
            *(int *)(g_dma_tag_write_cursor + 0x1C) = 0;
            *(TextureBits *)(g_dma_tag_write_cursor + 0x20) = frame;
            *(int *)(g_dma_tag_write_cursor + 0x28) = 0x4D;
            *(int *)(g_dma_tag_write_cursor + 0x2C) = 0;
            *(TextureBits *)(g_dma_tag_write_cursor + 0x30) =
                (g_vram_display_address >> 8) | 0x24020000UL | (0xC800UL << 19);
            *(int *)(g_dma_tag_write_cursor + 0x38) = 7;
            *(int *)(g_dma_tag_write_cursor + 0x3C) = 0;
            *(int *)(g_dma_tag_write_cursor + 0x40) = DMA_REF(47);
            *(char **)(g_dma_tag_write_cursor + 0x44) = g_gfx_clear_packet_c;
            *(int *)(g_dma_tag_write_cursor + 0x48) = 0;
            *(int *)(g_dma_tag_write_cursor + 0x4C) = VIF_DIRECT(47);
            g_screen_copy_256_tex0 = result;
            g_dma_tag_write_cursor += 80;
            return result;
        }
        if ((unsigned int)(id + 4) < 2) {
            int base;
            TextureBits result;
            TextureBits frame;
            if (g_screen_copy_64_tex0 != 0)
                return g_screen_copy_64_tex0;
            base = (g_vram_cursor + 0x1FFF) & -0x2000;
            g_vram_cursor = base + 0x2000;
            frame = (base >> 13) | 0x02010000;
            result = (base >> 8) | 0x18204000UL | (0xB000UL << 19);
            *(int *)(g_dma_tag_write_cursor + 0) = DMA_CNT(3);
            *(int *)(g_dma_tag_write_cursor + 4) = 0;
            *(int *)(g_dma_tag_write_cursor + 8) = 0;
            *(int *)(g_dma_tag_write_cursor + 0xC) = VIF_DIRECT(3);
            *(int *)(g_dma_tag_write_cursor + 0x10) = 0x8002;
            *(int *)(g_dma_tag_write_cursor + 0x14) = DMA_CNT(0);
            *(int *)(g_dma_tag_write_cursor + 0x18) = 0xEE;
            *(int *)(g_dma_tag_write_cursor + 0x1C) = 0;
            *(TextureBits *)(g_dma_tag_write_cursor + 0x20) = frame;
            *(int *)(g_dma_tag_write_cursor + 0x28) = 0x4D;
            *(int *)(g_dma_tag_write_cursor + 0x2C) = 0;
            *(TextureBits *)(g_dma_tag_write_cursor + 0x30) =
                (g_vram_display_address >> 8) | 0x24020000UL | (0xC800UL << 19);
            *(int *)(g_dma_tag_write_cursor + 0x38) = 7;
            *(int *)(g_dma_tag_write_cursor + 0x3C) = 0;
            *(int *)(g_dma_tag_write_cursor + 0x40) = DMA_REF(47);
            *(char **)(g_dma_tag_write_cursor + 0x44) = g_gfx_clear_packet_d;
            *(int *)(g_dma_tag_write_cursor + 0x48) = 0;
            *(int *)(g_dma_tag_write_cursor + 0x4C) = VIF_DIRECT(47);
            g_screen_copy_64_tex0 = result;
            g_dma_tag_write_cursor += 80;
            return result;
        }
    } else {
        TextureEntry *entry = &g_effect_texture_entries[id];
        long alpha_bit = (TextureBits)1 << 34;
        long sign_bit = -9223372036854775807L - 1;
        if (entry->bits == 0) {
            int base = g_vram_cursor;
            int shift = entry->width_shift - 6;
            int palette, texture, count, texel;
            long bits, final, width_bits, height_bits, palette_bits;
            if (shift < 0)
                shift = 0;
            palette = base >> 8;
            texel = base + 0x400;
            texture = texel >> 8;
            texel += 1 << (unsigned short)(entry->width_shift + entry->height_shift);
            g_vram_cursor = texel;
            bits = ((TextureBits)(1 << shift) << 14);
            bits |= texture;
            bits |= (long)entry->format << 20;
            width_bits = entry->width_shift;
            width_bits <<= 26;
            bits |= width_bits;
            height_bits = (TextureBits)entry->height_shift << 30;
            palette_bits = (TextureBits)palette << 37;
            palette_bits |= alpha_bit;
            bits |= height_bits;
            bits |= palette_bits;
            final = bits | sign_bit;
            entry->bits = final;
            if (texel > 0x3FF000)
                return final;
            count = g_effect_texture_upload_count;
            if (count < 64) {
                char *upload = g_effect_texture_upload_queue + (count << 4);
                *(unsigned int *)(upload + 0) = (unsigned int)(g_effect_texture_data_base + (entry->second_offset << 4));
                *(short *)(upload + 6) = palette;
                *(short *)(upload + 4) = 0;
                *(unsigned int *)(g_effect_texture_upload_queue + (count << 4) + 8) = base = (int)(g_effect_texture_data_base + (entry->first_offset << 4));
                *(unsigned char *)(upload + 0xC) = entry->width_shift;
                *(unsigned char *)(upload + 0xD) = entry->height_shift;
                *(short *)(upload + 0xE) = texture;
                g_effect_texture_upload_count = count + 1;
            }
        }
    }
    return g_effect_texture_entries[id].bits;
}
