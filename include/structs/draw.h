#ifndef STRUCTS_DRAW_H
#define STRUCTS_DRAW_H

/*
 * The numbers of RenderFrame. Names and meanings are rac1-decomp's (include/structs/draw.h, GPL-3.0): RAC2 draws a frame
 * in the same order with the same numbers. See docs/game/render.md.
 */

/* What a frame shows: g_draw_enable_mask. */
enum DrawMask {
    DRAW_SKY = 0x1,
    DRAW_TFRAGS = 0x2,
    DRAW_TIES = 0x4,
    DRAW_SHRUBS = 0x8,
    DRAW_MOBYS = 0x10,
    DRAW_EFFECTS = 0x20,
    DRAW_OVERLAYS = 0x40,
    DRAW_HUD = 0x80,
    DRAW_LETTERBOX = 0x100, /* new in RAC2: the black bars without the HUD */
    DRAW_EMPTY_HOOK = 0x10000, /* called an empty function in RAC1; nothing looks at it here */
    DRAW_GAME_SCENE = 0x7F /* all but the HUD */
};

/* The program that is in the VU1 now: g_loaded_vu1_program. */
enum VuProgram {
    VU_PROGRAM_NONE = -1,
    VU_PROGRAM_MOBYS = 6,
    VU_PROGRAM_TEXT = 8, /* what font_queue_vu_state sends */
    VU_PROGRAM_PARTS = 9 /* 8 in RAC1 */
};

/* The parts of a frame that VU1_syncChain can wait for. */
enum ChainPart { CHAIN_END = 1, CHAIN_TFRAGS = 2, CHAIN_TIES = 4, CHAIN_SHRUBS = 8, CHAIN_MOBYS = 16 };

/* For append_dma_tag: the tag behind a part. The DMA stops there with an interrupt, which marks the part as done. */
#define CHAIN_PART_DONE(part) (0x2000000 | (part) << 15)

#endif /* STRUCTS_DRAW_H */
