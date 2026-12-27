#ifndef STRUCTS_MOBY_CLASS_FILE_H
#define STRUCTS_MOBY_CLASS_FILE_H

#include "common.h"

/*
 * A moby class as it comes from the disc (structs/moby.h has MobyClass, the loaded one). Its
 * pointers are offsets from its start until moby_class_relocate turns them into addresses.
 */

/* One mesh part of the model. */
typedef struct ClassMeshPart {
    /* 0x00 */ s32 packet; /* the VIF packet */
    /* 0x04 */ s32 packet_size; /* quadwords; high half: how many of them are texture registers */
    /* 0x08 */ s32 data; /* its vertices */
    /* 0x0C */ u8 data_size; /* quadwords */
    /* 0x0D */ u8 pad_0D[3];
} ClassMeshPart;

/* A list of the textures one GIF packet uses. */
typedef struct ClassTextureRun {
    /* 0x00 */ u8 textures[12]; /* up to 0xFF */
    /* 0x0C */ s32 target; /* below 0 in the last run */
} ClassTextureRun;

/* An animation (AnimSeq when loaded). */
typedef struct AnimSeqFile {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u8 nframes;
    /* 0x11 */ u8 pad_11[3];
    /* 0x14 */ s32 triggers; /* from the start of the animation */
    /* 0x18 */ s32 pad_18;
    /* 0x1C */ s32 frames[1]; /* from the start of the class */
} AnimSeqFile;

typedef struct MobyClassFile {
    /* 0x00 */ s32 parts; /* ClassMeshPart: near, far, then metal */
    /* 0x04 */ u8 near_count;
    /* 0x05 */ u8 far_count;
    /* 0x06 */ u8 metal_part_count;
    /* 0x07 */ u8 pad_07[4];
    /* 0x0B */ u8 has_wide_vertices; /* not 0: the vertex data is still to be packed */
    /* 0x0C */ u8 seq_count;
    /* 0x0D */ u8 pad_0D[3];
    /* 0x10 */ s32 collision;
    /* 0x14 */ s32 joints;
    /* 0x18 */ s32 joint_places;
    /* 0x1C */ s32 retarget_table; /* how many, then their offsets */
    /* 0x20 */ s32 gifs; /* ClassTextureRun */
    /* 0x24 */ f32 scale;
    /* 0x28 */ s32 sounds;
    /* 0x2C */ u8 extra_parts; /* quadwords from the start; the second byte there counts more parts */
    /* 0x2D */ u8 size_kb; /* 255: 1 MB */
    /* 0x2E */ s16 pad_2E;
    /* 0x30 */ u8 pad_30[0x18];
    /* 0x48 */ s32 seqs[1]; /* AnimSeqFile */
} MobyClassFile;

#endif /* STRUCTS_MOBY_CLASS_FILE_H */
