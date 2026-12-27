#ifndef STRUCTS_LEVEL_CHUNKS_H
#define STRUCTS_LEVEL_CHUNKS_H
#include "common.h"

/*
 * The ground of some levels has up to three parts, and only one of them is loaded (g_level_chunks, load_scene_chunk).
 * The level file has the planes between them.
 */
typedef struct LevelChunks {
    /* 0x00 */ s32 current;             /* the one that is loaded; saved with a checkpoint */
    /* 0x04 */ s32 collision;           /* where its collision and its ground go */
    /* 0x08 */ s32 tfrags;
    /* 0x0C */ s32 count;               /* planes; 0: the level has one part only */
    /* 0x10 */ s32 tfrag_textures;
    /* 0x14 */ u16 *occlusion_bits;     /* for each occlusion number of the ground */
    /* 0x18 */ s32 occlusion_count;
    /* 0x1C */ s32 use_occlusion;       /* 0: all of the ground is always visible */
    /* 0x20 */ f32 plane_points[2][4];
    /* 0x40 */ f32 plane_normals[2][4];
} LevelChunks;

#endif /* STRUCTS_LEVEL_CHUNKS_H */
