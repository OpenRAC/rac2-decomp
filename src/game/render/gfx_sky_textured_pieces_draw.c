#include "common.h"
#include "structs/gs_packet.h"
#include "game/render.h"

/* The sky's two piece renderers, called by gfx_process_view_entry: gfx_sky_textured_pieces_draw draws textured pieces,
   gfx_sky_gouraud_pieces_draw Gouraud-shaded ones. Each visible piece is copied by toSPR DMA into one of two
   scratchpad buffers while the previous one is transformed and drawn from the other. They read
   $gp small data (the buffer pair and its toggle), so this file is built with -G8. */

typedef struct {
    u8 pad[0x20];
    int data;           /* main-memory address of the piece's data, uploaded by DMA */
    s16 vertex_count;
    s16 face_count;
    s16 vertices;       /* byte offsets into the uploaded copy */
    s16 face_data;      /* texture ST (textured) or vertex colours (Gouraud) */
    s16 faces;
    s16 size;           /* upload size in bytes, a whole number of quadwords */
} SkyPiece;

typedef struct {
    int count;
} Sky;

#define PIECE(sky, k) ((SkyPiece *)((char *)(sky) + ((k) << 5)))

#define SKY_VERTEX_RECORDS 0x70002000   /* scratchpad: the transformed vertex records */

extern unsigned char *g_dma_packet_cursor;           /* the DMA packet cursor */
extern char g_gfx_sky_gouraud_packet[];
extern char g_gfx_sky_textured_packet[];
extern int g_sky_spr_buffers[2] __attribute__((sda));  /* the two scratchpad buffers */
extern int g_sky_spr_buffer_index __attribute__((sda));     /* which buffer receives the next upload */
extern int g_vram_zbuffer_address;

extern void vec_transform_vectors_vu0_alt(void *, int, void *);
extern int gfx_process_render_entry_a(int, int, int);
extern void gfx_process_render_entry_b(int, int, int, int);
extern void gfx_process_render_entry_c(int, int, int, int);
extern void DmaToSpr(int, int, int);
extern void DmaToSprSync(void);

/* Draws the textured pieces of the sky, loading each piece into fast memory while the previous one is drawn. */
void gfx_sky_textured_pieces_draw(Sky *sky)
{
    int count = sky->count;
    u8 visible[count];
    int i;

    if (count == 0)
        return;
    vec_transform_vectors_vu0_alt((char *)sky + 0x10, count, visible);
    DMA_WORD_TAG(g_dma_packet_cursor) = DMA_REF(7);
    DMA_WORD_ADDR(g_dma_packet_cursor) = (int)g_gfx_sky_textured_packet;
    DMA_WORD_VIF0(g_dma_packet_cursor) = 0;
    DMA_WORD_VIF1(g_dma_packet_cursor) = VIF_DIRECT(7);
    g_dma_packet_cursor = g_dma_packet_cursor + 16;
    g_sky_spr_buffer_index = 1 - g_sky_spr_buffer_index;
    if (visible[0] == 1)
        DmaToSpr(PIECE(sky, 0)->data, PIECE(sky, 0)->size >> 4, g_sky_spr_buffers[g_sky_spr_buffer_index]);
    for (i = 0; i < sky->count; i++) {
        if (visible[i] == 1)
            DmaToSprSync();
        g_sky_spr_buffer_index = 1 - g_sky_spr_buffer_index;
        if (i + 1 < sky->count && visible[i + 1] == 1)
            DmaToSpr(PIECE(sky, i + 1)->data, PIECE(sky, i + 1)->size >> 4,
                          g_sky_spr_buffers[g_sky_spr_buffer_index]);
        if (visible[i] == 1) {
            int base = g_sky_spr_buffers[1 - g_sky_spr_buffer_index];
            int faces, st, vertices, face_list, st_list;

            faces = PIECE(sky, i)->faces;
            vertices = PIECE(sky, i)->vertices;
            st = PIECE(sky, i)->face_data;
            face_list = base + faces;
            st_list = base + st;
            if (gfx_process_render_entry_a(base + vertices, SKY_VERTEX_RECORDS, PIECE(sky, i)->vertex_count) == 0)
                gfx_process_render_entry_c(PIECE(sky, i)->face_count, face_list, st_list, SKY_VERTEX_RECORDS);
        }
    }
}

/* Draws the colour-shaded pieces of the sky, loading each piece into fast memory while the previous one is drawn. */
void gfx_sky_gouraud_pieces_draw(Sky *sky)
{
    int count = sky->count;
    u8 visible[count];
    int i;

    if (count == 0)
        return;
    vec_transform_vectors_vu0_alt((char *)sky + 0x10, count, visible);
    DMA_WORD_TAG(g_dma_packet_cursor) = DMA_REF(7);
    DMA_WORD_ADDR(g_dma_packet_cursor) = (int)g_gfx_sky_gouraud_packet;
    DMA_WORD_VIF0(g_dma_packet_cursor) = 0;
    DMA_WORD_VIF1(g_dma_packet_cursor) = VIF_DIRECT(7);
    g_dma_packet_cursor = g_dma_packet_cursor + 16;
    g_sky_spr_buffer_index = 1 - g_sky_spr_buffer_index;
    if (visible[0] == 1)
        DmaToSpr(PIECE(sky, 0)->data, PIECE(sky, 0)->size >> 4, g_sky_spr_buffers[g_sky_spr_buffer_index]);
    for (i = 0; i < sky->count; i++) {
        if (visible[i] == 1)
            DmaToSprSync();
        g_sky_spr_buffer_index = 1 - g_sky_spr_buffer_index;
        if (i + 1 < sky->count && visible[i + 1] == 1)
            DmaToSpr(PIECE(sky, i + 1)->data, PIECE(sky, i + 1)->size >> 4,
                          g_sky_spr_buffers[g_sky_spr_buffer_index]);
        if (visible[i] == 1) {
            int base = g_sky_spr_buffers[1 - g_sky_spr_buffer_index];
            int faces, colours, vertices, face_list, colour_list;

            faces = PIECE(sky, i)->faces;
            vertices = PIECE(sky, i)->vertices;
            colours = PIECE(sky, i)->face_data;
            face_list = base + faces;
            colour_list = base + colours;
            if (gfx_process_render_entry_a(base + vertices, SKY_VERTEX_RECORDS, PIECE(sky, i)->vertex_count) == 0)
                gfx_process_render_entry_b(PIECE(sky, i)->face_count, face_list, colour_list, SKY_VERTEX_RECORDS);
        }
    }
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(128) | GS_FAIL_COLOUR_AND_ALPHA | GS_DEPTH_ALWAYS);
    VU1_addGSregister(GS_REG_ZBUF, (long)(g_vram_zbuffer_address >> 13) | 0x1000000 | 0x100000000L);
}
