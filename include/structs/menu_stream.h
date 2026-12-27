#ifndef STRUCTS_MENU_STREAM_H
#define STRUCTS_MENU_STREAM_H

#include "common.h"

/* The menu's files that are read from the disc while the menu is open. */

/* A resource on disc: its first sector and its length in sectors. */
typedef struct {
    int sector;
    int count;
} StreamEntry;
/* A menu screen that streams resources from disc into its two buffers. */
typedef struct {
    u8 pad00[0x30];
    StreamEntry *entries;
    int flags;
    u8 pad38[8];
    int *languageBase;
    int state;
    int buffer[2];
    int loaded[2];
    int fixed;
    int frames;
    int offset;
} MenuStream;

#endif
