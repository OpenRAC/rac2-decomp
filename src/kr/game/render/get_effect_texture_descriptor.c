#include "common.h"
#include "structs/gs_packet.h"
#include "globals/upload_slots.h"

typedef struct {
    u64 bits;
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
extern u64 g_screen_copy_256_tex0 __attribute__((sda));
extern u64 g_screen_copy_64_tex0 __attribute__((sda));
extern int g_display_t8h_clut_address __attribute__((sda));
extern char *g_dma_tag_write_cursor;
extern char g_gfx_clear_packet_c[];
extern char g_gfx_clear_packet_d[];
extern TextureEntry g_effect_texture_entries[];
extern int g_effect_texture_upload_count;
extern char *g_effect_texture_data_base;
extern UploadSlots g_effect_texture_upload_queue[];
extern void gfx_append_vu1_preset_a(void);

/* The last entry of the upload queue. The count is read again each time. */
#define LAST_UPLOAD g_effect_texture_upload_queue[g_effect_texture_upload_count]

/* A packet that sends one image to the GS: where it goes, its size, the direction, and a tag that points to the data. */
#define PACKET_ADDRESS(packet) (*(u16 *)((packet) + 0x24))
#define PACKET_BUFFER_WIDTH(packet) (*(u8 *)((packet) + 0x26))
#define PACKET_FORMAT(packet) (*(u8 *)((packet) + 0x27))
#define PACKET_WIDTH(packet) (*(int *)((packet) + 0x30))
#define PACKET_HEIGHT(packet) (*(int *)((packet) + 0x34))
#define PACKET_DIRECTION_REGISTER(packet) (*(int *)((packet) + 0x48))
#define PACKET_IMAGE_TAG(packet) (*(int *)((packet) + 0x50))
#define PACKET_DATA_TAG(packet) (*(int *)((packet) + 0x60))
#define PACKET_DATA(packet) (*(int *)((packet) + 0x64))
#define PACKET_DATA_VIF(packet) (*(int *)((packet) + 0x6C))
#define IMAGE_PACKET_SIZE 0x70

#define GS_PSM_T4 0x14
#define GS_REG_TRXDIR 0x53

/* The fixed parts of the packet. */
extern u8 g_image_packet_dma_tag_kr[], g_image_packet_gif_tag_kr[], g_image_packet_blit_kr[], g_image_packet_size_kr[];
extern u8 g_image_packet_image_tag_kr[];

#define COPY_IMAGE_PACKET(packet)                                             \
    qcopy_nc(packet, g_image_packet_dma_tag_kr);                              \
    qcopy_nc(packet + 0x10, g_image_packet_gif_tag_kr);                       \
    qcopy_nc(packet + 0x20, g_image_packet_blit_kr);                          \
    qcopy_nc(packet + 0x30, g_image_packet_size_kr);                          \
    qzero_nc(packet + 0x40);                                                  \
    qcopy_nc(g_dma_tag_write_cursor + 0x50, g_image_packet_image_tag_kr);     \
    qzero_nc(g_dma_tag_write_cursor + 0x60)

/* Incremental descriptor construction follows RAC1 draw.c (GPL-3.0).
 * Resolve a cached texture descriptor, allocating VRAM and queuing its upload
 * when necessary. Negative identifiers select the render-target descriptors.
 * Only the Korean release has 4-bit textures (the pages with Korean letters). They take half the space, and they are
 * sent at once: first the palette, then the image. */
u64 GetEffectTextureDescriptor_kr(int id)
{
    if (id < 0) {
        if (id == -5)
            return (g_vram_zbuffer_address >> 8) | 0x27020000UL | (0xC800UL << 19);
        if (id == -8) {
            u64 frame = (g_vram_display_address >> 8) | 0x25B20000UL;
            u64 palette = ((u64)g_display_t8h_clut_address << 37) | (0xC800UL << 19);
            return frame | palette | (0x8000UL << 46);
        }
        if (id == -7)
            return (g_vram_fb_offset >> 8) | 0x24020000UL | (0xC800UL << 19);
        if (id == -6)
            return (g_vram_display_address >> 8) | 0x24020000UL | (0xC800UL << 19);
        if ((unsigned int)(id + 2) < 2) {
            int base;
            u64 result;
            u64 frame;
            if (g_screen_copy_256_tex0 != 0)
                return g_screen_copy_256_tex0;
            base = (g_vram_cursor + 0x1FFF) & -0x2000;
            g_vram_cursor = base + 0x20000;
            frame = (base >> 13) | 0x02040000;
            result = (base >> 8) | 0x20210000UL | (0xC000UL << 19);
            DMA_WORD_TAG(g_dma_tag_write_cursor) = DMA_CNT(3);
            DMA_WORD_ADDR(g_dma_tag_write_cursor) = 0;
            DMA_WORD_VIF0(g_dma_tag_write_cursor) = 0;
            DMA_WORD_VIF1(g_dma_tag_write_cursor) = VIF_DIRECT(3);
            *(int *)(g_dma_tag_write_cursor + 0x10) = 0x8001;
            *(int *)(g_dma_tag_write_cursor + 0x14) = 0x20000000;
            *(int *)(g_dma_tag_write_cursor + 0x18) = 0xEE;
            *(int *)(g_dma_tag_write_cursor + 0x1C) = 0;
            *(u64 *)(g_dma_tag_write_cursor + 0x20) = frame;
            *(int *)(g_dma_tag_write_cursor + 0x28) = GS_REG_FRAME_2;
            *(int *)(g_dma_tag_write_cursor + 0x2C) = 0;
            *(u64 *)(g_dma_tag_write_cursor + 0x30) =
                (g_vram_display_address >> 8) | 0x24020000UL | (0xC800UL << 19);
            *(int *)(g_dma_tag_write_cursor + 0x38) = GS_REG_TEX0_2;
            *(int *)(g_dma_tag_write_cursor + 0x3C) = 0;
            DMA_WORD_TAG(g_dma_tag_write_cursor + 0x40) = DMA_REF(47);
            *(char **)(g_dma_tag_write_cursor + 0x44) = g_gfx_clear_packet_c;
            DMA_WORD_VIF0(g_dma_tag_write_cursor + 0x40) = 0;
            DMA_WORD_VIF1(g_dma_tag_write_cursor + 0x40) = VIF_DIRECT(47);
            g_screen_copy_256_tex0 = result;
            g_dma_tag_write_cursor += 80;
            return result;
        }
        if ((unsigned int)(id + 4) < 2) {
            int base;
            u64 result;
            u64 frame;
            if (g_screen_copy_64_tex0 != 0)
                return g_screen_copy_64_tex0;
            base = (g_vram_cursor + 0x1FFF) & -0x2000;
            g_vram_cursor = base + 0x2000;
            frame = (base >> 13) | 0x02010000;
            result = (base >> 8) | 0x18204000UL | (0xB000UL << 19);
            DMA_WORD_TAG(g_dma_tag_write_cursor) = DMA_CNT(3);
            DMA_WORD_ADDR(g_dma_tag_write_cursor) = 0;
            DMA_WORD_VIF0(g_dma_tag_write_cursor) = 0;
            DMA_WORD_VIF1(g_dma_tag_write_cursor) = VIF_DIRECT(3);
            *(int *)(g_dma_tag_write_cursor + 0x10) = 0x8002;
            *(int *)(g_dma_tag_write_cursor + 0x14) = DMA_CNT(0);
            *(int *)(g_dma_tag_write_cursor + 0x18) = 0xEE;
            *(int *)(g_dma_tag_write_cursor + 0x1C) = 0;
            *(u64 *)(g_dma_tag_write_cursor + 0x20) = frame;
            *(int *)(g_dma_tag_write_cursor + 0x28) = GS_REG_FRAME_2;
            *(int *)(g_dma_tag_write_cursor + 0x2C) = 0;
            *(u64 *)(g_dma_tag_write_cursor + 0x30) =
                (g_vram_display_address >> 8) | 0x24020000UL | (0xC800UL << 19);
            *(int *)(g_dma_tag_write_cursor + 0x38) = GS_REG_TEX0_2;
            *(int *)(g_dma_tag_write_cursor + 0x3C) = 0;
            DMA_WORD_TAG(g_dma_tag_write_cursor + 0x40) = DMA_REF(47);
            *(char **)(g_dma_tag_write_cursor + 0x44) = g_gfx_clear_packet_d;
            DMA_WORD_VIF0(g_dma_tag_write_cursor + 0x40) = 0;
            DMA_WORD_VIF1(g_dma_tag_write_cursor + 0x40) = VIF_DIRECT(47);
            g_screen_copy_64_tex0 = result;
            g_dma_tag_write_cursor += 80;
            return result;
        }
    } else {
        TextureEntry *entry = &g_effect_texture_entries[id];
        if (entry->bits == 0) {
            int base = g_vram_cursor;
            int buffer_width = entry->width_shift - 6;
            int palette, texture, count, texel, size, format;
            long final, bits, width_bits, height_bits, palette_bits;
            if (buffer_width < 0)
                buffer_width = 0;
            buffer_width = 1 << buffer_width;
            palette = base >> 8;
            texel = base + 0x400;
            texture = texel >> 8;
            size = 1 << (unsigned short)(entry->width_shift + entry->height_shift);
            format = entry->format;
            if (format == GS_PSM_T4)
                size >>= 1;
            texel += size;
            g_vram_cursor = texel;
            bits = texture;
            bits |= (long)buffer_width << 14;
            bits |= (long)entry->format << 20;
            width_bits = entry->width_shift;
            width_bits <<= 26;
            bits |= width_bits;
            height_bits = (long)((u64)entry->height_shift << 48) >> 18;
            bits |= height_bits;
            palette_bits = (u64)palette << 37;
            palette_bits |= 1UL << 34;
            bits |= palette_bits;
            final = bits | 0x8000000000000000UL;
            entry->bits = final;
            if (texel > 0x3FF000)
                return final;
            count = g_effect_texture_upload_count;
            if (count < 64) {
                g_effect_texture_upload_queue[count].palette = (u32)(g_effect_texture_data_base + (entry->second_offset << 4));
                g_effect_texture_upload_queue[count].palette_address = palette;
                g_effect_texture_upload_queue[count].zero = 0;
                g_effect_texture_upload_queue[count].image = (u32)(g_effect_texture_data_base + (entry->first_offset << 4));
                g_effect_texture_upload_queue[count].width = entry->width_shift;
                g_effect_texture_upload_queue[count].height = entry->height_shift;
                g_effect_texture_upload_queue[count].image_address = texture;
                if (format == GS_PSM_T4) {
                    char *packet, *image_packet;
                    int quadwords;

                    packet = g_dma_tag_write_cursor;
                    COPY_IMAGE_PACKET(packet);
                    g_dma_tag_write_cursor += IMAGE_PACKET_SIZE;
                    PACKET_DIRECTION_REGISTER(packet) = GS_REG_TRXDIR;
                    PACKET_ADDRESS(packet) = LAST_UPLOAD.palette_address;
                    PACKET_FORMAT(packet) = LAST_UPLOAD.zero;
                    PACKET_WIDTH(packet) = 8;
                    PACKET_HEIGHT(packet) = 2;
                    PACKET_IMAGE_TAG(packet) = 0x8004;
                    PACKET_DATA_TAG(packet) = DMA_REF(4);
                    PACKET_DATA(packet) = LAST_UPLOAD.palette;
                    PACKET_DATA_VIF(packet) = VIF_DIRECT(4);

                    image_packet = g_dma_tag_write_cursor;
                    COPY_IMAGE_PACKET(image_packet);
                    quadwords = (1 << (LAST_UPLOAD.width + LAST_UPLOAD.height)) >> 5;
                    g_dma_tag_write_cursor += IMAGE_PACKET_SIZE;
                    PACKET_DIRECTION_REGISTER(image_packet) = GS_REG_TRXDIR;
                    PACKET_ADDRESS(image_packet) = LAST_UPLOAD.image_address;
                    PACKET_BUFFER_WIDTH(image_packet) = buffer_width;
                    PACKET_FORMAT(image_packet) = GS_PSM_T4;
                    PACKET_WIDTH(image_packet) = 1 << LAST_UPLOAD.width;
                    PACKET_HEIGHT(image_packet) = 1 << LAST_UPLOAD.height;
                    PACKET_IMAGE_TAG(image_packet) = quadwords | 0x8000;
                    PACKET_DATA_TAG(image_packet) = DMA_REF(quadwords);
                    PACKET_DATA(image_packet) = LAST_UPLOAD.image;
                    PACKET_DATA_VIF(image_packet) = VIF_DIRECT(quadwords);
                    gfx_append_vu1_preset_a();
                    return g_effect_texture_entries[id].bits;
                } else {
                    g_effect_texture_upload_count = count + 1;
                }
            }
        }
    }
    return g_effect_texture_entries[id].bits;
}
