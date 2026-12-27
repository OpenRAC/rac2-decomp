#ifndef STRUCTS_GS_PACKET_H
#define STRUCTS_GS_PACKET_H

/*
 * Draw packets for the GS, built by hand: a DMA tag with a VIF code in it (four words), a GIF tag with the list of
 * registers, and then one 64-bit value for each register. rac1-decomp's include/structs/gs_packet.h (GPL-3.0); the
 * numbers are the hardware's.
 */

#define DMA_CNT(quadwords) (0x10000000 | (quadwords)) /* DMA tag: send the quadwords that follow */
#define DMA_REF(quadwords) (0x30000000 | (quadwords)) /* DMA tag: send the quadwords at the address in the next word */
#define DMA_NEXT 0x20000000 /* DMA tag: go on at the address in the next word */
#define DMA_END 0x70000000 /* DMA tag: the last one */

/* A DMA tag as its four words. */
typedef struct DmaTag {
    unsigned int tag;
    unsigned int addr;
    unsigned int vif0;
    unsigned int vif1;
} DmaTag;

/*
 * The four words of the DMA tag at a write cursor. The game reads the cursor again before every word. A store through a
 * DmaTag would let the compiler keep the cursor in a register, so these write plain words.
 */
#define DMA_WORD_TAG(cursor) (*(int *)(cursor))
#define DMA_WORD_ADDR(cursor) (*(int *)((char *)(cursor) + 4))
#define DMA_WORD_VIF0(cursor) (*(int *)((char *)(cursor) + 8))
#define DMA_WORD_VIF1(cursor) (*(int *)((char *)(cursor) + 12))

/* The place to write in a packet (g_dma_packet_cursor). */
union PacketCursor {
    struct DmaTag *tag;
    int *words;
    unsigned char *bytes;
    int addr;
};

#define VIF_STCYCL(cycle, write) \
    (0x1000000 | (write) << 8 | (cycle)) /* VIF code: how UNPACK writes to the memory of the VU */
#define VIF_OFFSET(address) (0x2000000 | (address)) /* VIF code: where the second buffer is */
#define VIF_BASE(address) (0x3000000 | (address)) /* VIF code: where the first one is */
#define VIF_FLUSH 0x11000000 /* VIF code: wait for the VU and for the GS */
#define VIF_FLUSHA 0x13000000 /* VIF code: wait for PATH3 too */
#define VIF_MSCALF(address) (0x15000000 | (address)) /* VIF code: run the program at that address */
#define VIF_UNPACK_V4_32(quadwords, address) (0x6C004000 | (quadwords) << 16 | (address)) /* VIF code: to VU1 data */
#define VIF_DIRECT(quadwords) (0x50000000 | (quadwords)) /* VIF code: give them to the GS */

/* The 64-bit value number n of a packet. The game reads its cursors again after such a write, so the value is not
   written as packet[n]: the compiler would then know that the cursor cannot change. */
#define GS_VALUE(packet, n) (*(long *)((char *)(packet) + (n) * 8))

/* The point that the GS draws round, in 1/16 of a pixel. */
#define GS_CENTRE (2048 * 16)

/* GIF tag in REGLIST mode: count registers, once. END is for the last tag of a packet. */
#define GIF_REGLIST(count) ((long)(((unsigned long)(count) << 60) | (1UL << 58) | 1))
/* The same without the number of times, which is put in afterwards. */
#define GIF_REGLIST_NO_TIMES(count) ((long)(((unsigned long)(count) << 60) | (1UL << 58)))
#define GIF_REGLIST_END(count) (GIF_REGLIST(count) | 0x8000)
/* The same, but all registers `times` times. */
#define GIF_REGLIST_END_TIMES(count, times) (((unsigned long)(count) << 60) | (1UL << 58) | 0x8000 | (times))

/* GIF tag: `count` pairs of a value and the register (GS_REG_...) it is for. The list is then GIF_REGS_AD. */
#define GIF_AD(count) ((1UL << 60) | (count))
#define GIF_REGS_AD 0xE
/* The same list, long enough for all counts of registers up to seven. */
#define GIF_REGS_AD_ALL 0xEEEEEEE
#define GIF_AD_FOUR ((4UL << 60) | 1) /* GIF tag: four such pairs, more follows */
#define GIF_IMAGE (2UL << 58) /* GIF tag: what follows are pixels */
#define GIF_LAST 0x8000 /* GIF tag: it is the last one of the packet */
/* The number of times in a GIF tag that is in the packet already; it is also the last one. */
#define SET_LAST_GIF_COUNT(tag, times) (*(short *)(tag) = (GIF_LAST | (times)))
/* The second word of a GIF tag that sets PRIM too, for so many registers. */
#define GIF_PRIM_WORD(registers, prim) ((registers) << 28 | (prim) << 15 | 0x4000)
/* The same for up to four pairs, and it sets PRIM too. The list has an 0xE for each. */
#define GIF_AD_PRIM(pairs, prim) (((unsigned long)(pairs) << 60) | ((unsigned long)(prim) << 47) | (1UL << 46) | 1)

/* Register lists, first register in the lowest four bits. */
#define GS_REGS_SPRITE 0x5353106L /* TEX0_1, PRIM, RGBAQ, then UV and XYZ2 for two corners */
#define GS_REGS_QUAD 0x53535353106L /* TEX0_1, PRIM, RGBAQ, then UV and XYZ2 for four corners */
#define GS_REGS_COLOUR 0x10 /* PRIM, RGBAQ */
#define GS_REGS_CORNERS 0x44 /* XYZF2 for two corners */
#define GS_REGS_TEXTURED_CORNERS 0x5353 /* UV and XYZ2 for two corners */
#define GS_REGS_COLOURED_CORNER 0x41 /* RGBAQ, XYZF2 */
#define GS_REGS_TEXTURED_CORNER 0x412 /* STQ, RGBAQ, XYZF2 */
#define GS_REGS_FLAT 0x4410 /* PRIM, RGBAQ, then XYZF2 for two corners */

/* PRIM register. */
#define GS_PRIM_LINE 1
#define GS_PRIM_TRIANGLE_STRIP 4
#define GS_PRIM_TRIANGLE_FAN 5
#define GS_PRIM_SPRITE 6
#define GS_PRIM_SMOOTH 0x8 /* each corner has its own colour */
#define GS_PRIM_TEXTURE 0x10
#define GS_PRIM_FOG 0x20
#define GS_PRIM_BLEND 0x40
#define GS_PRIM_ANTIALIAS 0x80
#define GS_PRIM_UV 0x100 /* texture places in UV, not in STQ */

/* Values of the RGBAQ, UV and XYZ registers. Places are in 16ths of a pixel. */
#define GS_GREY_WITH_ALPHA(alpha) (((long)(alpha) << 24) | 0x7F7F7F)
#define GS_UV(u, v) ((u) | ((long)(v) << 16))
#define GS_XYZ(x, y, z) ((x) | ((long)(y) << 16) | ((long)(z) << 32))

/* The registers that VU1_addGSregister sets. */
#define GS_REG_RGBAQ 0x01 /* colour and alpha */
#define GS_REG_TEX0 0x06
#define GS_REG_TEX0_2 0x07
#define GS_REG_CLAMP 0x08
#define GS_REG_TEX1 0x14
#define GS_REG_FOGCOL 0x3D
#define GS_REG_ALPHA 0x42
#define GS_REG_ALPHA_2 0x43
#define GS_REG_TEST 0x47
#define GS_REG_FBA 0x4A
#define GS_REG_FRAME 0x4C
#define GS_REG_FRAME_2 0x4D
#define GS_REG_ZBUF 0x4E
#define GS_REG_TEXFLUSH 0x3F
/* A copy of a picture into the GS: from where, the corners, the size, and the start of it. */
#define GS_REG_BITBLTBUF 0x50
#define GS_REG_TRXPOS 0x51
#define GS_REG_TRXREG 0x52
#define GS_REG_TRXDIR 0x53
/* Values for them: to a block, in rows of so many times 64 pixels; and the size in pixels. */
#define GS_COPY_TO(block, buffer_width) (((unsigned long)(block) << 32) | ((unsigned long)(buffer_width) << 48))
#define GS_COPY_SIZE(width, height) (((unsigned long)(height) << 32) | (width))

/* GS_REG_CLAMP: what a texture does past its edges. */
#define GS_CLAMP_REPEAT 0
#define GS_CLAMP_EDGE 5
#define GS_CLAMP_REGION(u0, u1, v0, v1) \
    (0xA | ((long)(u0) << 4) | ((long)(u1) << 14) | ((long)(v0) << 24) | ((long)(v1) << 34)) /* only this part of it */
/* GS_REG_TEX1: linear filter, with smaller copies of the texture from far away. */
#define GS_TEX1_SMOOTH 0xFF9000000260L

/* GS_REG_ALPHA: how a pixel mixes with the one behind it. GS_BLEND_FIXED gives the amount for the *_FIXED
   ones; 128 is all of it. */
#define GS_BLEND_MIX 0x44L
#define GS_BLEND_ADD 0x48L
#define GS_BLEND_SUBTRACT 0x42L
#define GS_BLEND_MIX_FIXED 0x64L
#define GS_BLEND_ADD_FIXED 0x68L
#define GS_BLEND_SUBTRACT_FIXED 0x62L
#define GS_BLEND_KEEP 0x4AL /* what is there times the alpha of the new pixel, and none of its colour */
#define GS_BLEND_FIXED(n) ((long)(n) << 32)

/* GS_REG_TEST: which pixels are drawn. GS_TEST_ALPHA takes those with an alpha of at least n, GS_TEST_NO_ALPHA none;
   the GS_FAIL_* say what the others still change. */
#define GS_TEST_ALPHA(n) (0xB | (n) << 4)
#define GS_TEST_NO_ALPHA(n) (0x1 | (n) << 4)
#define GS_TEST_ALPHA_ALWAYS 0x3
#define GS_FAIL_DEPTH 0x2000
#define GS_FAIL_COLOUR_AND_ALPHA 0x1000
#define GS_FAIL_COLOUR 0x3000
#define GS_WHERE_ALPHA_IS_HIGH 0xC000 /* only where the alpha on the screen is 128 or more */
#define GS_DEPTH_OFF 0x20000
#define GS_DEPTH_ALWAYS 0x30000
#define GS_DEPTH_CLOSER 0x50000

/* GS_REG_FRAME: draw to an address of the GS memory (a multiple of 8 KB), with rows of 512 points of 32 bits. */
#define GS_FRAME_512(address) (8 << 16 | (address) >> 13)

/* GS_REG_ZBUF: the depth buffer at an address, with 24 bits for each point. */
#define GS_ZBUF_24(address) (GS_DEPTH_24_BITS | ((address) >> 13))
#define GS_DEPTH_24_BITS 0x1000000
#define GS_DEPTH_NOT_WRITTEN 0x100000000L

/* A place on the screen as the GS wants it, from one in 16ths of a pixel. The file that uses them declares
   int g_screen_extent[]. */
#define SCREEN_X(x) ((x) + g_screen_extent[4] - 8)
#define SCREEN_Y(y) ((y) + g_screen_extent[5] - 8)

/* How a picture is stored in the memory of the GS. */
#define GS_PIXELS_32 0x00
#define GS_PIXELS_16 0x02
#define GS_PIXELS_8 0x13 /* numbers of 256 colours */
#define GS_PIXELS_4 0x14 /* numbers of 16 colours */
#define GS_PIXELS_8H 0x1B /* numbers of 256 colours, in the top 8 bits of 32: they are free in the depth buffer */

#define TEXTURE_MEMORY 0x400000 /* all memory of the GS */

/* What sceGsResetGraph makes the television show. */
#define GS_MODE_NTSC 2
#define GS_MODE_PAL 3

/* The fields of TEX0. Blocks are 256 bytes, and the width of the buffer is in units of 64 pixels. */
#define GS_TEX0_BLOCK_BITS 0x3FFFU /* MIPTBP1 has the block of the first smaller copy in the same bits */
#define GS_TEX0_BUFFER_WIDTH(n) ((u64)(n) << 14)
#define GS_TEX0_PIXELS(format) ((u64)(format) << 20)
#define GS_TEX0_WIDTH_LOG2(n) ((u64)(n) << 26)
#define GS_TEX0_HEIGHT_LOG2(n) ((u64)(n) << 30)
#define GS_TEX0_HAS_ALPHA ((u64)1 << 34)
#define GS_TEX0_NO_SHADE ((u64)1 << 35) /* only the colour of the texture */
#define GS_TEX0_PALETTE_BLOCK(n) ((u64)(n) << 37)
#define GS_TEX0_PALETTE_PIXELS(format) ((u64)(format) << 51)
#define GS_TEX0_LOAD_PALETTE ((u64)4 << 61) /* when it is another one than before */

#endif /* STRUCTS_GS_PACKET_H */
