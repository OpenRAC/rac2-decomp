#ifndef GLOBALS_ITEM_MATRIX_BUFFERS_H
#define GLOBALS_ITEM_MATRIX_BUFFERS_H
#include "common.h"

/* One entry of g_item_matrix_buffers: first second. */
typedef struct ItemMatrixBuffers {
    /* 0x000 */ u8 first[1536];
    /* 0x600 */ u8 second[1536];
} ItemMatrixBuffers;

#endif
