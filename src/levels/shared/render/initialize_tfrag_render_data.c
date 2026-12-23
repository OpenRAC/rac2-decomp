#include "names.h"
/* Adapted from RAC1 src/game/loaders.c, initialize_tfrag_render_data. */
#include "common.h"

extern int g_tfrag_count __attribute__((section(".sdata")));
extern float g_tfrag_scale __attribute__((section(".sdata")));
extern float g_tfrag_scale_params[];
extern int g_tfrag_header_word __attribute__((nosda));
extern unsigned char *g_tfrag_render_data __attribute__((section(".sdata")));
extern int g_vram_clut_third __attribute__((section(".sdata")));
extern void SetTfragDists(void);
extern int log2dim(int);
typedef struct { int x0; int x4; float scale; int extra; } TfragRenderHeader;
typedef struct {
    char pad0[0x10];
    int packet_data;            /* 0x10 */
    char pad14[8];
    unsigned short packet_offset;  /* 0x1C */
    char pad1E[0xA];
    unsigned char packet_count;   /* 0x28 */
    char pad29[0x17];
} TfragRenderRecord;
typedef struct {
    int texture_index;
    char pad4[0xC];
    int lod_k;
    int min_filter;
    char pad18[8];
    int wrap_u;
    int wrap_v;
    char pad28[0x28];
} TfragMaterialPacket;
typedef struct { long lo; long hi; } TfragPacketQword;
typedef struct { short x0; short x2; unsigned short width; short height; short mip_count; short clut_offset; short mip2_offset; short mip3_offset; } TfragTexture;
/* Sets up the level's tfrag (terrain) render data and writes the GS texture setup words for each material. */
void initialize_tfrag_render_data(TfragRenderHeader *hdr, char *textures) {
    char *base;
    float scale;
    int i;
    int j;
    int n;
    int k;

    g_tfrag_count = *(int *)((char *)hdr + 4);
    scale = *(float *)((char *)hdr + 8);
    g_tfrag_scale = scale;
    g_tfrag_header_word = *(int *)((char *)hdr + 12);
    g_tfrag_scale_params[0] = scale * 6.0f;
    g_tfrag_scale_params[1] = scale * 4.0f;
    g_tfrag_scale_params[2] = scale + scale;
    SetTfragDists();
    base = (char *)hdr + *(int *)hdr;
    g_tfrag_render_data = base;
    n = g_tfrag_count;
    for (k = 0; k < n; k++) {
        *(int *)(base + k * 0x40 + 0x10) = (int)base + *(int *)(base + k * 0x40 + 0x10);
    }
    for (i = 0; i < g_tfrag_count; i++) {
        for (j = 0; j < ((TfragRenderRecord *)g_tfrag_render_data)[i].packet_count; j++) {
            TfragRenderRecord *record = (TfragRenderRecord *)((i << 6) + (int)g_tfrag_render_data);
            unsigned long *packet = (unsigned long *)((char *)record->packet_data + record->packet_offset + j * 0x50);
            int texture_index = ((TfragMaterialPacket *)packet)->texture_index;
            int lod_k = ((TfragMaterialPacket *)packet)->lod_k;
            int min_filter = ((TfragMaterialPacket *)packet)->min_filter;
            int wrap_u = ((TfragMaterialPacket *)packet)->wrap_u;
            int wrap_v = ((TfragMaterialPacket *)packet)->wrap_v;
            TfragTexture *texture = (TfragTexture *)(textures + texture_index * 16);
            int t = texture->width << 16;
            int buffer_width = t >> 22;
            int mip_buffer_width = t >> 23;
            long log2_width;
            int log2_height;
            int vram_base;
            unsigned long tex0, tex1, clamp, miptbp1;

            if (!(0 < buffer_width)) {
                buffer_width = 1;
            }
            if (!(0 < mip_buffer_width)) {
                mip_buffer_width = 1;
            }
            log2_width = log2dim(t >> 16);
            log2_height = log2dim(texture->height);
            vram_base = g_vram_clut_third >> 8;
            /* The s64/u64 casts keep every OR chain at three operands of one type, so
               fold's reduce_expression_tree_depth leaves the left-to-right GS word trees
               as written (the same idiom as func_L00_002FFAB8). */
            tex0 = (s64)((u64)((s64)buffer_width << 14 | (s64)0x13 << 20 | (s64)log2_width << 26)
                         | (u64)log2_height << 30 | (u64)1 << 34 | (u64)(texture->clut_offset + vram_base) << 37)
                   | (s64)4 << 61;
            t = texture->mip_count - 1;
            tex1 = (s64)((u64)t << 2 | (u64)1 << 5 | (u64)min_filter << 6) | (s64)(unsigned int)lod_k << 32;
            clamp = (u64)wrap_u | (u64)wrap_v << 2 | (u64)texture_index << 24;
            miptbp1 = (s64)((u64)mip_buffer_width << 14 | (u64)(texture->mip2_offset + vram_base) << 20 | (u64)1 << 34
                         | (u64)(texture->mip3_offset + vram_base) << 40)
                   | (s64)1 << 54;
            *packet = tex0;
            packet += 2;
            *packet = tex1;
            packet += 2;
            *packet = clamp;
            packet += 2;
            *packet = miptbp1;
            ((TfragPacketQword *)packet)[1].lo = 0;
        }
    }
}
