#include "common.h"

typedef int ParticleWord __attribute__((mode(TI)));
typedef union { ParticleWord word; float f[4]; } ParticleVector;
typedef struct { float x,y,z,w; } V4;
extern void FastVecScale(void *, void *, float);

typedef unsigned long long NativeCompactU64;
typedef union {
    s32 field00[4];
    struct {
        NativeCompactU64 field00;
        short field08;
        short field0A;
        unsigned short field0C;
        unsigned short field0E;
    } compact;
} NativeCompactRow16;
typedef struct {
    char pad00[4];
    short field04;
    char pad06[2];
    short field08;
    short field0A;
    char pad0C[0x14];
    u32 field20;
} NativeSpawnHeader;
extern void anim_build_bone_pose(NativeSpawnHeader *, char *, float);
extern void set_identity_matrix(float *);
/* Partial native draw header through the packed-vertex tint field. */
typedef struct {
    short vertexCount, quadCount, boneCount, textureCount, frameCount, boneStride;
    float scale;
    void *vertices;
    u8 *quads;
    NativeCompactRow16 *textures;
    u8 *texels;
    void *bones;
    int packed;
    u32 tint;
} NativeDrawHeaderView;
typedef struct {
    u8 *source;
    unsigned short reserved04, oldPage;
    u8 *secondSource;
    u8 width, height;
    unsigned short newPage;
} TextureUpload;
typedef struct { NativeCompactU64 color, coordinate, position, reserved18; } ScratchVertex;
extern int g_vram_cursor;
extern int g_screen_offset_x[2];
extern u8 g_display_mode_flag;
extern int g_native_tex_upload_count;
extern TextureUpload g_native_tex_uploads[64];
extern float nativeProjection[16] SDATA(ref_00300AA8_02);
extern float g_native_projection_matrix[16] __attribute__((sda));
typedef struct { char pad[0xB0]; float size[2]; char padB8[0x148]; float scale[2]; } NativeDrawView;
extern NativeDrawView g_native_draw_view;
extern ParticleWord g_native_quad_gif_tag SDATA(ref_00300AA8_06);
/* The DMA packet cursor: the DMA controller reads the packets the cursor advances over,
   so the queue is volatile. */
extern volatile unsigned int * volatile g_dma_packet_cursor;
extern volatile unsigned int *nativeQueue SDATA(D_001B22A8);
extern void gfx_begin_packet_chain(void);
extern void FastVecScale(void *, void *, float);
extern void multiply_matrix(void *, void *, void *);
extern void func_0029D258(void *, void *, int, int);
extern void func_0029D398(void *, void *, int, u32, int);

/* Upload referenced textures, transform the native vertices and submit each quad. */
void DrawNativeQuads(char *object, float x, float y, int flags, float frame, float *transform)
{
    NativeDrawHeaderView *header=(NativeDrawHeaderView *)object;
    float matrix[16] __attribute__((aligned(16)));
    NativeCompactRow16 *texture;
    TextureUpload *upload;
    ScratchVertex *scratch;
    u8 *quad;
    /* Packet words the DMA controller reads once the chain is kicked. */
    volatile u32 *packet, *tagPacket;
    volatile NativeCompactU64 *payload;
    NativeCompactU64 *source;
    NativeCompactU64 command;
    int index, quadIndex, oldCursor, page, width, height, queued, vertex;
    unsigned int shift;
    if (!(flags >> 24)) return;
    for (index=0; index<header->textureCount; ++index) {
        NativeCompactU64 tex0_word;
        long width_bits, palette_bits;
        int one=1; /* set here, ahead of the clamp: both shifts use it */
        texture=&header->textures[index];
        width=(short)texture->compact.field0C;
        shift=width-6;
        oldCursor=g_vram_cursor>>8;
        page=g_vram_cursor+0x400;
        height=page>>8;
        queued=g_native_tex_upload_count;
        if ((int)shift<0) shift=0;
        shift=one << shift;
        tex0_word=(NativeCompactU64)(int)shift<<14;
        tex0_word|=height;
        width_bits=((long)((NativeCompactU64)texture->compact.field0C<<48)>>22)|0x01300000;
        tex0_word|=width_bits;
        width+=(short)texture->compact.field0E;
        tex0_word|=(long)((NativeCompactU64)texture->compact.field0E<<48)>>18;
        palette_bits=(NativeCompactU64)oldCursor<<37;
        palette_bits|=(NativeCompactU64)1<<34;
        tex0_word|=palette_bits;
        tex0_word|=(NativeCompactU64)1<<63;
        /* width stays one register; the copy keeps page as the first addend. */
        width=one<<width;
        shift=width;
        width=page+shift;
        g_vram_cursor=width;
        texture->compact.field00=tex0_word;
        if (queued<64) {
            upload=&g_native_tex_uploads[queued];
            upload->source=header->texels+(unsigned short)texture->compact.field0A*16;
            upload->oldPage=oldCursor;
            upload->reserved04=0;
            /* Written through the row offset, as the RAC1 upload queue does. */
            *(u8 **)((u8 *)g_native_tex_uploads+queued*16+8)=header->texels+(unsigned short)texture->compact.field08*16;
            upload->width=texture->compact.field0C;
            upload->height=texture->compact.field0E;
            upload->newPage=height;
            g_native_tex_upload_count=queued+1;
        }
    }
    gfx_begin_packet_chain();
    FastVecScale(transform+12,transform+12,166.66600036621094f);
    nativeProjection[0]=g_native_draw_view.scale[0]/g_native_draw_view.size[0];
    g_native_projection_matrix[9]=-(g_native_draw_view.scale[1]/g_native_draw_view.size[1]);
    if (g_display_mode_flag) g_native_projection_matrix[9]*=0.7500000596046448f;
    multiply_matrix(matrix,nativeProjection,transform);
    matrix[12]+=(float)g_screen_offset_x[0]+x*16.0f;
    matrix[13]+=(float)g_screen_offset_x[1]+y*16.0f;
    /* PS2 scratchpad identity matrix and expanded skinning records. */
    set_identity_matrix((float *)0x70001fc0);
    if (header->frameCount) anim_build_bone_pose((NativeSpawnHeader *)header,(char *)0x70002000,frame);
    if (!header->packed) func_0029D258(header->vertices,matrix,header->vertexCount,flags);
    else func_0029D398(header->vertices,matrix,header->vertexCount,header->tint,flags);
    scratch=(ScratchVertex *)0x70000000;
    command=0x80000004cc007ffbULL;
    quad=header->quads;
    for (quadIndex=0; quadIndex<header->quadCount; ++quadIndex,quad+=4) {
        if (*(int *)quad>>8 == -1) {
            if ((short)quad[0]<header->textureCount) command=header->textures[quad[0]].compact.field00;
            else command=0x80000004cc007ffbULL;
            --quadIndex;
        } else {
            nativeQueue[0]=0x10000008;
            g_dma_packet_cursor[1]=0;
            g_dma_packet_cursor[2]=0;
            g_dma_packet_cursor[3]=0x50000008;
            tagPacket=g_dma_packet_cursor+4;
            g_dma_packet_cursor=tagPacket;
            qcopy((void *)tagPacket,&g_native_quad_gif_tag);
            packet=tagPacket+4;
            g_dma_packet_cursor=packet;
            payload=(volatile NativeCompactU64 *)packet;
            payload[0]=command;
            payload[1]=0x5c;
            vertex=quad[0];
            source=&scratch[vertex].color;
            payload[2]=*source++; payload[3]=source[0]; payload[4]=source[1];
            vertex=quad[1];
            source=&scratch[vertex].color;
            payload[5]=*source++; payload[6]=source[0]; payload[7]=source[1];
            vertex=quad[3];
            source=&scratch[vertex].color;
            payload[8]=*source++; payload[9]=source[0]; payload[10]=source[1];
            vertex=quad[2];
            source=&scratch[vertex].color;
            payload[11]=*source++; payload[12]=source[0]; payload[13]=source[1];
            g_dma_packet_cursor+=0x1c;
        }
    }
}
