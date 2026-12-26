#ifndef GLOBALS_LOADER_ARCHIVES_H
#define GLOBALS_LOADER_ARCHIVES_H
#include "common.h"

/* One entry of g_loader_archives: LoaderArchive array. */
typedef struct LoaderArchives {
    /* 0x000 */ s32 stage;
    /* 0x004 */ s32 busy;
    /* 0x008 */ s32 *archive0;
    /* 0x00C */ s32 archive1;
} LoaderArchives;

#endif
