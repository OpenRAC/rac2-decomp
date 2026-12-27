#ifndef STRUCTS_TEXTURE_RECORD_H
#define STRUCTS_TEXTURE_RECORD_H

#include "common.h"

/* A texture in memory: its size, its 256 colors, then the pixels. */

/* A texture record of the pack: width and height, a 16x16 CLUT and the 8-bit
   image after it. */
typedef struct {
    int pad00[2];
    int width;       /* 0x08 */
    int height;      /* 0x0C */
    int pad10[4];
    char clut[0x400]; /* 0x20 */
    char pixels[1];   /* 0x420 */
} TextureRecord;

#endif
