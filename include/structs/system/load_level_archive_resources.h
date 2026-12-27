#ifndef STRUCTS_SYSTEM_LOAD_LEVEL_ARCHIVE_RESOURCES_H
#define STRUCTS_SYSTEM_LOAD_LEVEL_ARCHIVE_RESOURCES_H

#include "common.h"
#include "structs/vector.h"

typedef union { unsigned char b[0x400]; short h[0x200]; unsigned short uh[0x200]; int i[0x100];
                char *p[0x100]; unsigned long long d[0x80]; VecQuad q[0x40]; } Blk;

typedef struct {
    char *data;
    int count;
    int pad8[2];
} MetalPart;

/* The archive of a level, as far as it is read here. */
typedef struct {
    int offset;
    int size;
} FilePart;

typedef struct {
    FilePart code;
    FilePart index;
    FilePart pictures;
    FilePart others[6];
    FilePart data;
} CoreArchive;

#endif
