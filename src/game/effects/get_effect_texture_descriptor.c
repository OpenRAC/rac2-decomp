#include "common.h"
#include "structs/gs_packet.h"

typedef unsigned long TextureBits;
typedef struct {
    TextureBits bits;
    unsigned short first_offset;
    unsigned short second_offset;
    unsigned short width_shift;
    unsigned short height_shift;
} TextureEntry;


/* A picture that goes to video memory before the frame is drawn. */
typedef struct TextureUpload {
    /* 0x0 */ char *palette_data;
    /* 0x4 */ short kind;
    /* 0x6 */ short palette;
    /* 0x8 */ char *pixels;
    /* 0xC */ unsigned char width_shift;
    /* 0xD */ unsigned char height_shift;
    /* 0xE */ short texture;
} TextureUpload;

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
extern TextureUpload g_effect_texture_upload_queue[];

/* Incremental descriptor construction follows RAC1 draw.c (GPL-3.0).
 * Resolve a cached texture descriptor, allocating VRAM and queuing its upload
 * when necessary. Negative identifiers select the render-target descriptors. */
/* Finds the texture settings for a picture, and loads the picture into video memory first if needed. */
TextureBits GetEffectTextureDescriptor(int id)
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
            *(int *)g_dma_tag_write_cursor = DMA_CNT(3);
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
            *(int *)g_dma_tag_write_cursor = DMA_CNT(3);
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
        if (entry->bits == 0) {
            int base = g_vram_cursor;
            int width = (short)entry->width_shift;
            int shift = width - 6;
            int palette, texture, count;
            long bits, width_bits, height_bits, palette_bits;
            if (shift < 0)
                shift = 0;
            palette = base >> 8;
            base += 0x400;
            texture = base >> 8;
            count = g_effect_texture_upload_count;
            bits = ((TextureBits)(1 << shift) << 14);
            bits |= texture;
            width_bits = ((long)((TextureBits)entry->width_shift << 48) >> 22) | 0x01300000L;
            bits |= width_bits;
            height_bits = (long)((TextureBits)entry->height_shift << 48) >> 18;
            bits |= height_bits;
            palette_bits = (TextureBits)palette << 37;
            palette_bits |= (TextureBits)1 << 34;
            width += (short)entry->height_shift;

            bits |= palette_bits;
            bits |= (-9223372036854775807L - 1);
            g_vram_cursor = base + (1 << width);
            entry->bits = bits;
            if (count < 64) {
                TextureUpload *upload = &g_effect_texture_upload_queue[count];
                upload->palette_data = g_effect_texture_data_base + (entry->second_offset << 4);
                upload->palette = palette;
                upload->kind = 0;
                g_effect_texture_upload_queue[count].pixels = g_effect_texture_data_base + (entry->first_offset << 4);
                upload->width_shift = entry->width_shift;
                upload->height_shift = entry->height_shift;
                upload->texture = texture;
                g_effect_texture_upload_count = count + 1;
            }
        }
    }
    return g_effect_texture_entries[id].bits;
}
